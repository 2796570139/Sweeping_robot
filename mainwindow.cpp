#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    m_Car = new CRobot();
    m_dataShow = new DataShow();
    m_timer = new QTimer();
    m_timer->setInterval(1.0/104.0 * 1000.0);
    m_g = 9.8f;
    m_SecCur = AXC;
    SetLabel();
    InitialPort();
    InitUI();
    ChartsShow();

    connect(m_timer,SIGNAL(timeout()),this,SLOT(ontimer()));
    connect(&m_serPort, &SerialPort::imuDataUpdated, this, &MainWindow::UpDateTableWidget_Datas);
    connect(this, &MainWindow::sendCarVar,ui->carWidget,&CarPaintWidget::ongetCar);
    connect(this, &MainWindow::sendPortVar, m_dataShow, &DataShow::onGetPortVar);
    emit sendCarVar(m_Car);
    emit sendPortVar(&m_serPort);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::InitUI()
{
    setWindowTitle("IMU Motion Dashboard");
    resize(1180, 885);

    setStyleSheet(R"(
        QMainWindow {
            background: #edf2f7;
            font-family: "Microsoft YaHei UI", "Segoe UI", sans-serif;
            color: #1f2937;
        }
        QWidget#centralwidget {
            background: #edf2f7;
        }
        QWidget#leftWidget, QWidget#midWidget {
            background: transparent;
        }
        QComboBox {
            min-height: 34px;
            padding: 0 32px 0 12px;
            border: 1px solid #cbd5e1;
            border-radius: 6px;
            background: #ffffff;
            color: #0f172a;
            font-size: 13px;
        }
        QComboBox:hover {
            border-color: #60a5fa;
        }
        QComboBox:focus {
            border: 1px solid #2563eb;
        }
        QPushButton {
            min-height: 34px;
            padding: 0 14px;
            border: 1px solid #2563eb;
            border-radius: 6px;
            background: #2563eb;
            color: #ffffff;
            font-size: 13px;
            font-weight: 600;
        }
        QPushButton:hover {
            background: #1d4ed8;
            border-color: #1d4ed8;
        }
        QPushButton:pressed {
            background: #1e40af;
            border-color: #1e40af;
        }
        QPushButton[flatMetric="true"] {
            min-height: 44px;
            border: 0;
            border-radius: 6px 0 0 6px;
            background: #f8fafc;
            color: #475569;
            font-size: 15px;
            font-weight: 700;
            padding: 0 10px;
            text-align: center;
        }
        QPushButton[flatMetric="true"]:hover {
            background: #eef6ff;
            color: #1d4ed8;
        }
        QPushButton[activeMetric="true"] {
            background: #dbeafe;
            color: #1d4ed8;
            border-left: 4px solid #2563eb;
        }
        QLabel[metricName="true"] {
            min-height: 44px;
            border-radius: 6px 0 0 6px;
            background: #f8fafc;
            color: #64748b;
            font-size: 15px;
            font-weight: 700;
            padding: 0 10px;
        }
        QLabel[metricValue="true"] {
            min-height: 44px;
            border-radius: 0 6px 6px 0;
            background: #ffffff;
            color: #0f172a;
            font-size: 18px;
            font-weight: 700;
            padding: 0 12px;
            border-left: 1px solid #e2e8f0;
        }
        QLabel[activeMetric="true"] {
            background: #dbeafe;
            color: #1d4ed8;
        }
        CarPaintWidget#carWidget, QChartView#chartWidget {
            background: #ffffff;
            border: 1px solid #d8e1ec;
            border-radius: 8px;
        }
        QLabel#label_6 {
            color: #dc2626;
            background: rgba(255, 255, 255, 210);
            border: 1px solid #fecaca;
            border-radius: 8px;
            font: 700 22pt "Microsoft YaHei UI";
            padding: 4px 12px;
        }
        QStatusBar {
            background: #edf2f7;
            color: #64748b;
        }
    )");

    ui->centralwidget->layout()->setContentsMargins(14, 14, 14, 10);
    ui->centralwidget->layout()->setSpacing(12);
    ui->label_6->setAlignment(Qt::AlignCenter);
    ui->label_6->setFixedSize(190, 58);

    QList<QPushButton*> topButtons = {
        ui->ptb_openPort, ui->ptb_closePort, ui->ptb_StartTime, ui->ptb_SelectText,
        ui->ptb_reStart, ui->ptb_Change, ui->ptb_dataShow
    };
    foreach (QPushButton* btn, topButtons) {
        btn->setCursor(Qt::PointingHandCursor);
    }

    QList<QPushButton*> chartButtons = {ui->ptb_CurV, ui->ptb_CurAX, ui->ptb_CurYAW};
    foreach (QPushButton* btn, chartButtons) {
        btn->setProperty("flatMetric", true);
        btn->setCursor(Qt::PointingHandCursor);
        btn->setStyleSheet("");
    }

    QList<QLabel*> metricNames = {
        ui->Label, ui->xLabel, ui->yLabel, ui->m_axLabel, ui->ayLabel,
        ui->m_ayLabel, ui->xLabel_2, ui->yLabel_2
    };
    foreach (QLabel* label, metricNames) {
        label->setProperty("metricName", true);
        label->setAlignment(Qt::AlignCenter);
        label->setStyleSheet("");
    }

    QList<QLabel*> metricValues = {
        ui->label, ui->label_2, ui->label_3, ui->label_4, ui->label_5,
        ui->label_7, ui->label_8, ui->label_9, ui->label_m_x,
        ui->label_m_y, ui->label_m_v
    };
    foreach (QLabel* label, metricValues) {
        label->setProperty("metricValue", true);
        label->setAlignment(Qt::AlignCenter);
        label->setStyleSheet("");
    }

    ui->carWidget->setStyleSheet("");
    ui->chartWidget->setStyleSheet("");
    statusBar()->showMessage("Ready");
    UpdateCurveHighlight();
}

void MainWindow::InitUICursorOnly()
{
    // 遍历按钮列表（更简洁）
    QList<QPushButton*> btnList = {ui->ptb_CurV, ui->ptb_CurAX, ui->ptb_CurYAW};
    foreach (QPushButton* btn, btnList) {
        btn->setCursor(Qt::PointingHandCursor);
    }
}

void MainWindow::UpdateCurveHighlight()
{
    QList<QWidget*> trackedWidgets = {
        ui->ptb_CurAX, ui->label, ui->ptb_CurV, ui->label_m_v, ui->ptb_CurYAW, ui->label_4
    };

    foreach (QWidget* widget, trackedWidgets) {
        widget->setProperty("activeMetric", false);
        widget->style()->unpolish(widget);
        widget->style()->polish(widget);
        widget->update();
    }

    QWidget *activeButton = ui->ptb_CurAX;
    QWidget *activeValue = ui->label;
    if (m_SecCur == VC) {
        activeButton = ui->ptb_CurV;
        activeValue = ui->label_m_v;
    } else if (m_SecCur == JDC) {
        activeButton = ui->ptb_CurYAW;
        activeValue = ui->label_4;
    }

    activeButton->setProperty("activeMetric", true);
    activeValue->setProperty("activeMetric", true);
    QList<QWidget*> activeWidgets = {activeButton, activeValue};
    foreach (QWidget* widget, activeWidgets) {
        widget->style()->unpolish(widget);
        widget->style()->polish(widget);
        widget->update();
    }
}

void MainWindow::PolishChart(QChart *chart, QLineSeries *series, QValueAxis *axisX, QValueAxis *axisY, const QColor &color)
{
    QPen linePen(color, 2.4);
    linePen.setCapStyle(Qt::RoundCap);
    linePen.setJoinStyle(Qt::RoundJoin);
    series->setPen(linePen);
    series->setPointsVisible(false);

    QFont titleFont("Microsoft YaHei UI", 11, QFont::DemiBold);
    QFont labelFont("Microsoft YaHei UI", 8);

    chart->setBackgroundVisible(false);
    chart->setDropShadowEnabled(false);
    chart->setMargins(QMargins(6, 6, 6, 6));
    chart->setTitleFont(titleFont);
    chart->setTitleBrush(QBrush(QColor("#1f2937")));
    chart->legend()->setVisible(false);
    chart->setAnimationOptions(QChart::NoAnimation);

    QList<QValueAxis*> axes = {axisX, axisY};
    foreach (QValueAxis* axis, axes) {
        axis->setLabelsFont(labelFont);
        axis->setLabelsColor(QColor("#64748b"));
        axis->setTitleBrush(QBrush(QColor("#64748b")));
        axis->setGridLineColor(QColor("#e2e8f0"));
        axis->setMinorGridLineColor(QColor("#f1f5f9"));
        axis->setLinePenColor(QColor("#cbd5e1"));
        axis->setTickCount(6);
    }
}

void MainWindow::InitialPort()
{
    // 获取当前系统中所有可用串口
    foreach (const QSerialPortInfo &info, QSerialPortInfo::availablePorts())
    {
        ui->cbB_chosePort->addItem(info.portName());  // 将串口名称添加到 QComboBox 中
    }

    // 如果有可用串口，设置默认选项为第一个串口
    if (ui->cbB_chosePort->count() > 0)
    {
        ui->cbB_chosePort->setCurrentIndex(0);  // 默认选中第一个串口
    }
    else
    {
        qDebug() << "没有找到可用串口";
    }
    m_serPort.InitialPortBit();
}

void MainWindow::SetLabel()
{
    ui->label->setText(QString::number(m_serPort.m_imuData->acc[0], 'f', 2));
    ui->label_2->setText(QString::number(m_serPort.m_imuData->acc[1], 'f', 2));
    ui->label_3->setText(QString::number(m_Car->m_ax, 'f', 2));
    ui->label_9->setText(QString::number(m_Car->m_ay, 'f', 2));
    ui->label_4->setText(QString::number(m_Car->jd));
    ui->label_5->setText(QString::number(m_Car->m_vx, 'f', 2));
    ui->label_8->setText(QString::number(m_Car->m_vy, 'f', 2));
    ui->label_7->setText(QString::number(m_Car->m_S, 'f', 2));
    ui->label_m_x->setText(QString::number(m_Car->m_x, 'f', 2));
    ui->label_m_y->setText(QString::number(m_Car->m_y, 'f', 2));
    ui->label_m_v->setText(QString::number(m_Car->m_v, 'f', 2));

    m_Car->ZhuangTaiShiBie();
    switch(m_Car->m_zt)
    {
    case JingZhi: // 调整顺序，与枚举一致，避免漏判
        ui->label_6->setText(QString("静止"));
        break;
    case Left:
        ui->label_6->setText(QString("左转"));
        break;
    case Right:
        ui->label_6->setText(QString("右转"));
        break;
    case JiaSuQianJin:
        ui->label_6->setText(QString("加速前进"));
        break;
    case YunSuQianJin: // 新增匀速前进
        ui->label_6->setText(QString("匀速前进"));
        break;
    case JianSuQianJin:
        ui->label_6->setText(QString("减速前进"));
        break;
    case JiaSuDaoChe:
        ui->label_6->setText(QString("加速倒车"));
        break;
    case YunSuDaoChe: // 新增匀速倒车
        ui->label_6->setText(QString("匀速倒车"));
        break;
    case JianSuDaoChe:
        ui->label_6->setText(QString("减速倒车"));
        break;
    default: // 兜底，避免未知状态
        ui->label_6->setText(QString("未知状态"));
        break;
    }

    UpdateCurveHighlight();
}

void MainWindow::ReadTxt(QString filePath)
{
    // 1. 打开文件（Qt原生文件操作）
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "文件打开失败：" << file.errorString();
        return;
    }

    // 2. 创建文本流（处理跨平台换行符、编码）
    QTextStream in(&file);
    #if (QT_VERSION >= QT_VERSION_CHECK(6, 0, 0))
    in.setEncoding(QStringConverter::Utf8);  // Qt6 编码设置
    #else
    in.setCodec("UTF-8");                   // Qt5 编码设置
    #endif

    // 3. 初始化索引
    m_Car->m_nTXT = 0;  // 确保索引从0开始
    const int MAX_ROWS = 10000;    // 数组最大行数（匹配m_TXT[10000][9]）
    const int ARRAY_COLS = 9;      // 数组列数
    const int SKIP_COL_INDEX = 6;  // 要跳过的第七列（索引从0开始，6对应第七列）

    // 4. 逐行读取文件
    while (!in.atEnd()) {
        QString line = in.readLine();
        line = line.trimmed();  // 去除首尾空格/换行符
        if (line.isEmpty()) {
            continue;  // 跳过空行
        }

        // 5. 按制表符分割行数据（关键：原数据是\t分隔，不是逗号）
        QStringList parts = line.split("\t", Qt::SkipEmptyParts);  // 跳过空分割项（避免连续制表符）
        qDebug() << "当前行分割结果：" << parts;  // 调试用，可删除

        // 校验：原始数据至少有10列（因为要取除第7列外的9列）
        if (parts.size() < 10) {
            qDebug() << "行数据格式错误（列数不足）：" << line << "，实际列数：" << parts.size();
            continue;
        }

        // 防数组行越界
        if (m_Car->m_nTXT >= MAX_ROWS) {
            qWarning() << "数据行数超过数组最大限制（10000行），停止读取";
            break;
        }

        // 6. 解析并存储数据（跳过第七列，其余按顺序存入m_TXT[9列]）
        bool parseOk = true;
        int arrayCol = 0;  // 目标数组的列索引
        for (int srcCol = 0; srcCol < parts.size() && arrayCol < ARRAY_COLS; srcCol++) {
            // 跳过第七列（索引6）
            if (srcCol == SKIP_COL_INDEX) {
                continue;
            }

            // 字符串转浮点型（带合法性校验）
            bool ok = false;
            float val = parts[srcCol].toFloat(&ok);
            if (!ok) {
                parseOk = false;
                qDebug() << "第" << srcCol+1 << "列数据解析失败（非浮点型）：" << parts[srcCol];
                break;
            }

            // 存入目标数组
            m_Car->m_TXT[m_Car->m_nTXT][arrayCol] = val;
            arrayCol++;
        }

        // 校验：是否成功解析9列数据
        if (parseOk && arrayCol == ARRAY_COLS) {
            m_Car->m_nTXT++;  // 仅成功解析9列时递增行索引
        } else {
            qDebug() << "行数据解析失败，未填满9列：" << line;
        }
    }

    // 7. 关闭文件
    file.close();

    // 8. 赋值总行数，重置索引
    m_Car->m_total = m_Car->m_nTXT;
    m_Car->m_nTXT = 0;

    qDebug() << "文件读取完成，有效总行数：" << m_Car->m_total;

}

QSize  MainWindow::calculate43Size(const QSize &currentSize)
{
    int targetWidth = currentSize.width();
    // 按4:3计算目标高度 = 宽度 × 3 / 4
    int targetHeight = targetWidth * 3 / 4;

    // 高度优先（固定高度，调整宽度）
    // int targetHeight = currentSize.height();
    // int targetWidth = targetHeight * 4 / 3;

    return QSize(targetWidth, targetHeight);
}

void MainWindow::ChartsShow()
{
    // ================== 1. 配置 AX (加速度) 图表 ==================
    m_axSeries = new QLineSeries();
    m_axSeries->setName("X轴加速度 (g)");

    m_axChart = new QChart();
    m_axChart->addSeries(m_axSeries);
    m_axChart->setTitle("传感器X轴加速度实时曲线");
    m_axChart->legend()->setAlignment(Qt::AlignBottom);

    // AX 的坐标轴
    m_axisX = new QValueAxis();
    m_axisX->setTitleText("时间 (s)");
    m_axisX->setRange(0, 10);
    m_axisX->setLabelFormat("%.1f");

    m_axisY = new QValueAxis();
    m_axisY->setTitleText("加速度 (g)");
    m_axisY->setRange(-3, 3);

    m_axChart->addAxis(m_axisX, Qt::AlignBottom); // 把X轴加到底部
    m_axChart->addAxis(m_axisY, Qt::AlignLeft);   // 把Y轴加到左边
    m_axSeries->attachAxis(m_axisX);              // 线条绑定X轴
    m_axSeries->attachAxis(m_axisY);              // 线条绑定Y轴

    // ================== 2. 配置 V (速度) 图表 ==================
    m_vSeries = new QLineSeries();
    m_vSeries->setName("速度 (m/s)");

    m_vChart = new QChart();
    m_vChart->addSeries(m_vSeries);
    m_vChart->setTitle("速度实时曲线"); // 不同的标题
    m_vChart->legend()->setAlignment(Qt::AlignBottom);

    // V 的坐标轴 (必须新建，不能共用上面的指针)
    m_visX = new QValueAxis();
    m_visX->setTitleText("时间 (s)");
    m_visX->setRange(0, 10);
    m_visX->setLabelFormat("%.1f");

    m_visY = new QValueAxis();
    m_visY->setTitleText("速度 (m/s)");
    m_visY->setRange(-5, 5); // 速度范围可能更大

    m_vChart->addAxis(m_visX, Qt::AlignBottom);
    m_vChart->addAxis(m_visY, Qt::AlignLeft);
    m_vSeries->attachAxis(m_visX);
    m_vSeries->attachAxis(m_visY);

    // ================== 3. 配置 航向角 (度) 图表 ==================
    m_jSeries = new QLineSeries();
    m_jSeries->setName("航向角(度)");

    m_jChart = new QChart();
    m_jChart->addSeries(m_jSeries);
    m_jChart->setTitle("航向角实时曲线"); // 不同的标题
    m_jChart->legend()->setAlignment(Qt::AlignBottom);

    // 航向角 的坐标轴 (必须新建，不能共用上面的指针)
    m_jisX = new QValueAxis();
    m_jisX->setTitleText("时间 (s)");
    m_jisX->setRange(0, 10);
    m_jisX->setLabelFormat("%.1f");

    m_jisY = new QValueAxis();
    m_jisY->setTitleText("航向角 (度)");
    m_jisY->setRange(-180, 180);

    m_jChart->addAxis(m_jisX, Qt::AlignBottom);
    m_jChart->addAxis(m_jisY, Qt::AlignLeft);
    m_jSeries->attachAxis(m_jisX);
    m_jSeries->attachAxis(m_jisY);

    PolishChart(m_axChart, m_axSeries, m_axisX, m_axisY, QColor("#2563eb"));
    PolishChart(m_vChart, m_vSeries, m_visX, m_visY, QColor("#10b981"));
    PolishChart(m_jChart, m_jSeries, m_jisX, m_jisY, QColor("#f97316"));

    // ================== 3. 公共设置 ==================
    // 关闭动画以提高性能
    m_axChart->setAnimationOptions(QChart::NoAnimation);
    m_vChart->setAnimationOptions(QChart::NoAnimation);
    m_jChart->setAnimationOptions(QChart::NoAnimation);

    ui->chartWidget->setRenderHint(QPainter::Antialiasing);
    ui->chartWidget->setMinimumSize(600, 300);
    ui->chartWidget->setBackgroundBrush(QBrush(QColor("#ffffff")));

    // ================== 4. 初始显示 ==================
    // 根据当前模式设置显示的图表
    if (m_SecCur == AXC)
    {
        ui->chartWidget->setChart(m_axChart);
    }
    else if (m_SecCur == VC)
    {
        ui->chartWidget->setChart(m_vChart);
    }
    else
    {
        ui->chartWidget->setChart(m_jChart);
    }
}

void MainWindow::paintEvent(QPaintEvent *)
{
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    // 1. 调用父类处理
    QMainWindow::resizeEvent(event);

    // ==========================================
    // Part 1: 保持窗口 4:3 比例 (保持不变)
    // ==========================================
    QSize newSize = event->size();
    QSize targetSize = calculate43Size(newSize);

    if (qAbs(newSize.width() - targetSize.width()) > 1 ||
        qAbs(newSize.height() - targetSize.height()) > 1)
    {
        this->resize(targetSize);
        return;
    }

    // ==========================================
    // Part 2: 核心修改 —— 只让位置自适应（始终吸附右上角）
    // ==========================================
    if (ui->carWidget != nullptr)
    {
        // 获取父容器(小车窗口)的宽度
        int W = ui->carWidget->width();

        // 获取标签当前的宽高（保持原大小不变）
        int lbW = ui->label_6->width();
        int lbH = ui->label_6->height();

        // 计算坐标：
        // X = 父宽 - 标签宽 - 10 (这样才能保证标签在框内靠右)
        int lbX = W - lbW - 10;
        int lbY = 10; // 靠上 10

        // 只移动位置，不改变大小
        ui->label_6->move(lbX, lbY);

        // 如果你需要它必须在顶层显示，可以加一句 raise
        ui->label_6->raise();
    }
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    // 如果 m_dataShow 已经被创建了，就把它关掉
    if (m_dataShow != nullptr)
    {
        m_dataShow->close();
    }

    // 同时也把小车线程或者其他后台停止（这是一个好习惯）
    if (m_timer->isActive())
    {
        m_timer->stop();
    }

    // 接受关闭事件，主窗口正式关闭
    event->accept();
}

void MainWindow::ontimer()
{
    if(m_Car->m_txtAllow == 0)
        m_Car->MoveTXT();

    if(m_Car->m_nTXT == m_Car->m_total)
    {
        m_timer->stop();
        QMessageBox::information (this, "提示", "移动完成");
    }
    ui->label_7->setText("位移"+QString::number(m_Car->m_S));
    update();
}



void MainWindow::UpDateTableWidget_Datas()
{
    SetLabel();

    m_Car->accx = m_serPort.m_imuData->acc[0];
    m_Car->accy = m_serPort.m_imuData->acc[1];
    m_Car->accz = m_serPort.m_imuData->acc[2];
    // qDebug()<<"串口:"<<m_serPort.m_imuData->acc[0];
    // m_Car->accx = 0.03;
    // m_Car->accy = 1;
    m_Car->gyrx = m_serPort.m_imuData->gyr[0];
    m_Car->gyry = m_serPort.m_imuData->gyr[1];
    m_Car->gyrz = m_serPort.m_imuData->gyr[2];

    //m_Car->m_axRe[m_Car->m_naxRe++] = m_Car->accx;
    m_Car->AddToCurveBuffer(m_Car->accx);
    // m_Car->AddToCurveBuffer(m_serPort.m_imuData->eul[2],m_serPort.m_imuData->eul[0],m_serPort.m_imuData->eul[1]);

    // 关键修改：用串口欧拉角直接更新小车的航向角、横滚角、俯仰角（替换原角速度积分逻辑）
    m_Car->jd = m_serPort.m_imuData->eul[2];       // 欧拉角eul[2] = yaw（航向角）→ 小车朝向角jd
    // m_Car->jd = 0;       // 欧拉角eul[2] = yaw（航向角）→ 小车朝向角jd
    m_Car->jd_HG = m_serPort.m_imuData->eul[0];    // 欧拉角eul[0] = roll（横滚角）→ 小车横滚角jd_HG
    m_Car->jd_FY = m_serPort.m_imuData->eul[1];    // 欧拉角eul[1] = pitch（俯仰角）→ 小车俯仰角jd_FY

    if(m_Car->m_txtAllow == 1)
    {
        // m_Car->CKData();
        // // m_Car->Move();
        // m_Car->SmothArray(m_serPort.m_imuData->acc[0],m_serPort.m_imuData->acc[1]);
        nowTime = QDateTime::currentMSecsSinceEpoch();
        double deltaT = qBound(0.001, (nowTime - lastTime)/1000.0, 0.1);
        // m_Car->MoveSmoth((nowTime - lastTime)/1000.0);//(nowTime - lastTime)/1000.0

        m_Car->PDR_Update(deltaT);

        m_totalTime += deltaT; // 从0开始正向累加
        qDebug()<<nowTime - lastTime;
        lastTime = nowTime;
    }

    // 1. 只有当时间有效时才添加数据
    if (m_totalTime > 0) {

        // --- 更新加速度数据 (AX) ---
        double axValue = m_Car->m_accMagFilt;
        if (!qIsNaN(axValue) && !qIsInf(axValue)) {
            m_axSeries->append(m_totalTime, axValue);
        }

        // --- 更新速度数据 (V) ---
        // 注意：这里必须同时更新，不能用 if(m_SecCur == VC) 包裹
        // 否则后台不记录数据，切换过去就是空的
        double vValue = m_Car->m_v;
        if (!qIsNaN(vValue) && !qIsInf(vValue)) {
            m_vSeries->append(m_totalTime, vValue);
        }

        // --- 更新数据 (航向角) ---
        double jValue = m_serPort.m_imuData->eul[2];
        if (!qIsNaN(jValue) && !qIsInf(jValue)) {
            m_jSeries->append(m_totalTime, jValue);
        }
    }

    // 2. 坐标轴滚动与清理逻辑
    const int MAX_POINTS = 1200;
    const double DISPLAY_DURATION = 10.0;

    // --- 处理 AX 图表的滚动 ---
    if (m_axSeries->count() > MAX_POINTS) m_axSeries->remove(0);
    if (!m_axSeries->points().isEmpty()) {
        double latestX = m_axSeries->points().last().x();
        double minX = qMax(0.0, latestX - DISPLAY_DURATION);

        m_axisX->setRange(minX, latestX);

        // [AX 自适应 Y 轴]
        QList<QPointF> points = m_axSeries->points();
        double minY = points.first().y();
        double maxY = points.first().y();
        for (const QPointF& p : points) {
            if (p.y() < minY) minY = p.y();
            if (p.y() > maxY) maxY = p.y();
        }
        double margin = (maxY - minY) * 0.1;
        if (margin < 0.1) margin = 0.5;
        m_axisY->setRange(minY - margin, maxY + margin);
    }

    // --- 处理 V 图表的滚动 ---
    if (m_vSeries->count() > MAX_POINTS) m_vSeries->remove(0);
    if (!m_vSeries->points().isEmpty()) {
        double latestX = m_vSeries->points().last().x();
        double minX = qMax(0.0, latestX - DISPLAY_DURATION);

        m_visX->setRange(minX, latestX);

        // [V 自适应 Y 轴]
        QList<QPointF> points = m_vSeries->points();
        double minY = points.first().y();
        double maxY = points.first().y();
        for (const QPointF& p : points) {
            if (p.y() < minY) minY = p.y();
            if (p.y() > maxY) maxY = p.y();
        }
        double margin = (maxY - minY) * 0.1;
        if (margin < 0.1) margin = 0.5;
        m_visY->setRange(minY - margin, maxY + margin);
    }

    // --- 处理 航向角 图表的滚动 ---
    if (m_jSeries->count() > MAX_POINTS) m_jSeries->remove(0);
    if (!m_jSeries->points().isEmpty()) {
        double latestX = m_jSeries->points().last().x();
        double minX = qMax(0.0, latestX - DISPLAY_DURATION);

        m_jisX->setRange(minX, latestX);

        // [V 自适应 Y 轴]
        QList<QPointF> points = m_jSeries->points();
        double minY = points.first().y();
        double maxY = points.first().y();
        for (const QPointF& p : points) {
            if (p.y() < minY) minY = p.y();
            if (p.y() > maxY) maxY = p.y();
        }
        double margin = (maxY - minY) * 0.1;
        if (margin < 0.1) margin = 0.5;
        m_jisY->setRange(minY - margin, maxY + margin);
    }

    // 3. 仅刷新当前可见的图表 (节省性能)
    if (m_SecCur == AXC)
    {
        m_axChart->update();
    }
    else if (m_SecCur == VC)
    {
        m_vChart->update();
    }
    else
    {
        m_jChart->update();
    }

    emit sendCarVar(m_Car);
    update();
    ui->carWidget->update();
}

void MainWindow::on_ptb_openPort_clicked()
{
    m_timer->stop();

    QString portName = ui->cbB_chosePort->currentText();
    m_serPort.m_serialPort->setPortName(portName);  // 设置串口名称
    if (m_serPort.m_serialPort->open(QIODevice::ReadWrite))
    {
        qDebug() << "串口打开成功";
    }
    else
    {
        qDebug() << "打开串口失败:" << m_serPort.m_serialPort->errorString();
    }
    m_Car->m_txtAllow = 1;
    // 初始化累计时间和lastTime ==========
    lastTime = QDateTime::currentMSecsSinceEpoch();
    m_totalTime = 0.0; // 重置累计时间
}


void MainWindow::on_ptb_closePort_clicked()
{
    if (m_serPort.m_serialPort->isOpen())
    {
        m_serPort.m_serialPort->close();
        qDebug() << "串口已关闭";
    }
}

void MainWindow::on_ptb_SelectText_clicked()
{
    QString filePath = "";
    QString defaultPath = "C:\\Users\\lenovo\\Desktop\\datashow";
    QFileDialog txtSelect;
    filePath = txtSelect.getOpenFileName(
        nullptr,                 // 父窗口（nullptr 则居中显示）
        "选择要打开的文件",         // 对话框标题
        defaultPath,             // 默认路径（QDir::homePath() 是用户主目录）
        "文本文件 (*.txt);"       // 文件过滤器
        );

    if (!filePath.isEmpty()) {
        qDebug() << "选中的文件路径：" << filePath;
    } else {
        qDebug() << "用户取消了选择";
    }

    ReadTxt(filePath);
    qDebug()<<"1";
}


void MainWindow::on_ptb_StartTime_clicked()
{
    m_timer->start();
    m_Car->m_txtAllow = 0;
}


void MainWindow::on_ptb_reStart_clicked()
{
    // 清空数据
    m_axSeries->clear();
    m_vSeries->clear();
    m_jSeries->clear();

    m_totalTime = 0.0;

    // 恢复图表的默认坐标轴范围
    m_axisX->setRange(0, 10);
    m_axisY->setRange(-3, 3);

    m_visX->setRange(0, 10);
    m_visY->setRange(-5, 5);

    m_jisX->setRange(0, 10);
    m_jisY->setRange(-180, 180);

    m_axChart->update();
    m_vChart->update();
    m_jChart->update();
    ui->chartWidget->repaint();

    // 1. 停止定时器
    m_timer->stop();

    // 2. 关闭串口（如果打开）
    if (m_serPort.m_serialPort->isOpen()) {
        m_serPort.m_serialPort->close();
        qDebug() << "串口已关闭（重启）";
    }

    // 3. 重置CRobot核心数据（位置/速度/状态/缩放等）
    if (m_Car != nullptr) {
        m_Car->InitData(); // 调用你自己的CRobot初始化函数（关键）
    }

    // 4. 重置CarPaintWidget的绘制状态（恢复初始位置/缩放）
    ui->carWidget->resetCarPaint(); // 调用第一步添加的重置接口

    // 5. 清空UI数据显示（可选，让标签回到初始）
    ui->label->setText("ax：0");
    ui->label_2->setText("ay：0");
    ui->label_3->setText("m_ax：0");
    ui->label_9->setText("m_ay：0");
    ui->label_4->setText("0");
    ui->label_5->setText("x速度：0");
    ui->label_8->setText("y速度：0");
    ui->label_7->setText("位移：0");
    ui->label_m_x->setText("x位置：0");
    ui->label_m_y->setText("y位置：0");
    ui->label_6->setText("静止");
    ui->label_m_v->setText("V速度：0");

    // 6. 删掉所有数据显示
    m_dataShow->ClearData();

    // 7. 刷新界面
    this->update();
    qDebug() << "重启完成：串口关闭+定时器停止+小车重置+绘制恢复初始";
}

void MainWindow::on_ptb_Change_clicked()
{
    // 1. 切换状态标志
    m_SecCur++;
    if(m_SecCur > JDC)
        m_SecCur = 0;

    // 2. 真正执行界面切换
    if (m_SecCur == AXC)
    {
        ui->chartWidget->setChart(m_axChart);
    }
    else if (m_SecCur == VC)
    {
        ui->chartWidget->setChart(m_vChart);
    }
    else
    {
        ui->chartWidget->setChart(m_jChart);
    }

    // 3. 强制重绘，防止界面残留
    ui->chartWidget->repaint();

    UpdateCurveHighlight();

    update();
}


void MainWindow::on_ptb_dataShow_clicked()
{
    m_dataShow->show();
}


void MainWindow::on_ptb_CurV_clicked()
{
    m_SecCur = VC;
    ui->chartWidget->setChart(m_vChart);
    UpdateCurveHighlight();
    ui->chartWidget->repaint();
}


void MainWindow::on_ptb_CurYAW_clicked()
{
    m_SecCur = JDC;
    ui->chartWidget->setChart(m_jChart);
    UpdateCurveHighlight();
    ui->chartWidget->repaint();
}


void MainWindow::on_ptb_CurAX_clicked()
{
    m_SecCur = AXC;
    ui->chartWidget->setChart(m_axChart);
    UpdateCurveHighlight();
    ui->chartWidget->repaint();
}

