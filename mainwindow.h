#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "serialport.h"
#include "CRobot.h"
#include "datashow.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QDateTime>
#include <QTcpSocket>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QTimer>
#include <QResizeEvent>
#include <QSize>
#include <QFormLayout>
#include <QLineSeries>
#include <QChart>
#include <QChartView>
#include <QValueAxis>
#include <QColor>
#include <QCloseEvent>
#include <algorithm>
#define CURVE_BUFFER_SIZE 1200

enum Curve
{
    // 加速度，速度，航向
    AXC,VC,JDC
};

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void InitUI();
    void InitialPort();      //用于初始化整个数据
    void SetLabel();
    void ReadTxt(QString filePath);
    QSize calculate43Size(const QSize &currentSizes);
    void ChartsShow();
    void InitUICursorOnly();
    void UpdateCurveHighlight();
    void PolishChart(QChart *chart, QLineSeries *series, QValueAxis *axisX, QValueAxis *axisY, const QColor &color);


    DataShow *m_dataShow;
    SerialPort m_serPort;
    CRobot *m_Car;
    QTimer *m_timer;
    float m_g;
    double m_aspectRatio; // 窗口宽高比

    // 计算时间差来当deltaT
    qint64 lastTime;
    qint64 nowTime;


    // ========== 新增QCharts相关变量 ==========
    QLineSeries *m_axSeries;    // AX加速度折线系列
    QChart *m_axChart;          // 图表容器
    QChartView *m_axChartView;  // 图表视图（用于显示）
    QValueAxis *m_axisX;        // X轴（时间/数据索引）
    QValueAxis *m_axisY;        // Y轴（加速度值）
    qreal m_totalTime;          // 累计时间（用于X轴显示时间）
    int m_SecCur;
    QLineSeries *m_vSeries;    // 速度折线系列
    QChart *m_vChart;          // 图表容器
    QValueAxis *m_visX;     // 新增：速度图表的X轴
    QValueAxis *m_visY;     // 新增：速度图表的Y轴
    QLineSeries *m_jSeries;    // 航向角折线系列
    QChart *m_jChart;          // 图表容器
    QValueAxis *m_jisX;     // 新增：航向角图表的X轴
    QValueAxis *m_jisY;     // 新增：航向角图表的Y轴

protected:
    void paintEvent(QPaintEvent*);

    void resizeEvent(QResizeEvent* event); // 窗口缩放事件

    void closeEvent(QCloseEvent *event);

signals:
    void sendCarVar(CRobot *m_Car);

    void sendPortVar(SerialPort *m_serPort);

private slots:
    void ontimer();

    void on_ptb_openPort_clicked();

    void on_ptb_closePort_clicked();

    void UpDateTableWidget_Datas();//更新数据

    void on_ptb_SelectText_clicked();

    void on_ptb_StartTime_clicked();

    void on_ptb_reStart_clicked();

    void on_ptb_Change_clicked();

    void on_ptb_dataShow_clicked();

    void on_ptb_CurV_clicked();

    void on_ptb_CurYAW_clicked();

    void on_ptb_CurAX_clicked();

private:
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
