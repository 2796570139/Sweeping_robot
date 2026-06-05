#include "carpaintwidget.h"

CarPaintWidget::CarPaintWidget(QWidget *parent)
    : QWidget{parent}
{
    m_isMousePressed = false;
    m_Car = new CRobot();
    // 设置背景色，方便确认Widget是否显示
    this->setStyleSheet("background-color: #f0f0f0;");

    // 允许接收鼠标事件
    this->setMouseTracking(true);

}

void CarPaintWidget::resetCarPaint()
{
    // // 重置绘制中心（让paintEvent重新初始化）
    // m_drawCenter = QPoint();
    // // 如果有Car实例，强制重置其原点和缩放
    // if (m_Car != nullptr) {
    //     m_Car->m_YD = QPoint();
    //     m_Car->m_kx = m_initScaleX;
    //     m_Car->m_ky = m_initScaleY;
    //     // 调用CRobot的InitData（如果你有这个重置数据的函数）
    //     m_Car->InitData();
    // }
    // // 刷新绘制，恢复初始状态
    // this->update();
    if (m_Car != nullptr) {
        // 1. 先把数据清零（位置归零）
        m_Car->InitData();

        // 2. 【核心】根据当前窗口大小，自动把小车算到正中间，并计算合适的缩放
        autoFitCar();
    }
    // 3. 强制刷新界面
    this->update();
}

void CarPaintWidget::autoFitCar()
{
    if (m_Car == nullptr) return;

    int mainWidth = this->width();
    int mainHeight = this->height();
    if (mainWidth <= 0 || mainHeight <= 0) return;

    // 1. 计算绘制区域 (和原来逻辑一致)
    int drawX = mainWidth * 0.1;
    int drawY = mainHeight * 0.1;
    int drawW = mainWidth * 0.4;
    int drawH = mainHeight * 0.8;

    // 2. 计算缩放系数
    float baseScale = qMin(drawW, drawH);
    float scaleX = baseScale / 5.0f;
    float scaleY = -baseScale / 5.0f;

    // 3. 应用到小车 (仅在此处重置位置)
    m_Car->m_kx = scaleX;
    m_Car->m_ky = scaleY;

    // 4. 设置原点到中心
    m_Car->m_YD.setX(drawX + drawW/2);
    m_Car->m_YD.setY(drawY + drawH/2);

    // 5. 更新初始记录 (用于reset功能)
    m_drawCenter = QPoint(drawX + drawW/2, drawY + drawH/2);
    m_initScaleX = scaleX;
    m_initScaleY = scaleY;

    this->update();
}

void CarPaintWidget::paintEvent(QPaintEvent *)
{
    // 1. QSS样式支持
    QStyleOption opt;
    opt.initFrom(this);
    QPainter p(this);
    style()->drawPrimitive(QStyle::PE_Widget, &opt, &p, this);

    if(m_Car == nullptr) return;

    // 2. 创建 Painter
    QPainter m_p(this);
    m_p.setRenderHint(QPainter::Antialiasing);

    // 3. 直接绘制！不要在这里计算 m_kx 或 m_YD，否则会覆盖鼠标操作
    m_Car->Draw(&m_p);
}

void CarPaintWidget::wheelEvent(QWheelEvent *event)
{
    if (m_Car == nullptr) return;

    int delta = event->angleDelta().y();
    float scaleFactor = (delta > 0) ? SCALE_STEP : 1/SCALE_STEP;

    // 记录鼠标位置（相对于绘制区域）
    QPoint mousePos = event->position().toPoint();;
    float mouseX_inDraw = mousePos.x() - m_Car->m_YD.x();
    float mouseY_inDraw = mousePos.y() - m_Car->m_YD.y();

    // 缩放前的偏移量
    float offsetX = mouseX_inDraw / m_Car->m_kx;
    float offsetY = mouseY_inDraw / m_Car->m_ky;

    // 更新缩放值
    float newKx = qBound(MIN_SCALE, m_Car->m_kx * scaleFactor, MAX_SCALE);
    float newKy = qBound(-MAX_SCALE, m_Car->m_ky * scaleFactor, -MIN_SCALE);

    // 调整小车原点，让缩放围绕鼠标位置
    m_Car->m_YD.setX(mousePos.x() - offsetX * newKx);
    m_Car->m_YD.setY(mousePos.y() - offsetY * newKy);
    m_Car->m_kx = newKx;
    m_Car->m_ky = newKy;

    this->update();
    event->accept();
}

void CarPaintWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && m_Car != nullptr) {
        m_isMousePressed = true;
        m_lastMousePos = event->pos(); // 记录鼠标按下时的局部坐标
        m_lastCarYD = m_Car->m_YD;     // 记录小车当前的原点坐标
        this->setCursor(Qt::ClosedHandCursor); // 鼠标样式改为“抓握”
    }
    event->accept();
}

void CarPaintWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (m_isMousePressed && m_Car != nullptr) {
        // 计算鼠标移动的偏移量
        QPoint deltaPos = event->pos() - m_lastMousePos;

        // ========== 关键：直接更新m_YD，不再被paintEvent重置 ==========
        m_Car->m_YD.setX(m_lastCarYD.x() + deltaPos.x());
        m_Car->m_YD.setY(m_lastCarYD.y() + deltaPos.y());

        qDebug() << "拖动后小车原点：" << m_Car->m_YD;
        this->update(); // 刷新绘制（小车+轨迹同步移动）
    }
    event->accept();
}

void CarPaintWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_isMousePressed = false;
        this->setCursor(Qt::ArrowCursor); // 恢复鼠标样式
    }
    event->accept();
}

void CarPaintWidget::resizeEvent(QResizeEvent *event)
{
    // 调用父类处理
    QWidget::resizeEvent(event);
    // 重新计算小车位置和缩放以适应新窗口
    autoFitCar();
}

void CarPaintWidget::ongetCar(CRobot *m_Car)
{
    // === 关键修改 ===
    // 如果传入的小车指针和当前保存的是同一个，说明是串口刷新带来的重复信号
    // 此时直接退出，绝对不要调用 autoFitCar()，否则会重置你的拖拽！
    if (this->m_Car == m_Car) {
        this->update(); // 仅刷新画面
        return;
    }

    // 只有第一次收到新小车（比如软件刚启动）时，才进行赋值和自适应
    this->m_Car = m_Car;
    autoFitCar();
}
