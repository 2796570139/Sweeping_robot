#ifndef CARPAINTWIDGET_H
#define CARPAINTWIDGET_H

#include <QWidget>
#include "crobot.h"
#include <QStyleOption>
#include <QWheelEvent>

class CarPaintWidget : public QWidget
{
    Q_OBJECT
public:
    explicit CarPaintWidget(QWidget *parent = nullptr);
    CRobot *m_Car;

    // 拖动相关变量
    bool m_isMousePressed;       // 鼠标左键是否按下
    QPoint m_lastMousePos;       // 鼠标按下时的局部坐标
    QPointF m_lastCarYD;         // 鼠标按下时小车的原点坐标（m_YD）
    const float SCALE_STEP = 1.1f; // 滚轮缩放步长（每次缩放10%）
    const float MIN_SCALE = 10.0f; // 最小缩放值（避免缩太小）
    const float MAX_SCALE = 500.0f;// 最大缩放值（避免缩太大）
    // 绘制区域参数（避免paintEvent重复计算）
    QPoint m_drawCenter;        // 绘制区域初始中心（仅初始化一次）
    float m_initScaleX;          // 初始缩放X
    float m_initScaleY;          // 初始缩放Y

    void resetCarPaint();
    void autoFitCar(); // 新增：专门用于计算自适应的函数

protected:
    void paintEvent(QPaintEvent *);
    // 鼠标滚轮
    void wheelEvent(QWheelEvent *event);
    // 鼠标按下
    void mousePressEvent(QMouseEvent *event);
    // 鼠标移动
    void mouseMoveEvent(QMouseEvent *event);
    // 鼠标释放
    void mouseReleaseEvent(QMouseEvent *event);
    // 窗口放缩事件
    void resizeEvent(QResizeEvent *event) ;

public slots:
    void ongetCar(CRobot *m_Car);
};

#endif // CARPAINTWIDGET_H
