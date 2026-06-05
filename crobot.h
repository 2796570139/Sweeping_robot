#ifndef CROBOT_H
#define CROBOT_H

#include <QPoint>
#include <QPainter>
#include <QDebug>
#include <QtCharts/QChart>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>
#include <QtCharts/QChartView>
#define PI 3.1415926
#define N 11

enum ZT
{
    JingZhi,          // 静止（优先级最高，避免误判）
    Left,             // 左转
    Right,            // 右转
    JiaSuQianJin,     // 加速前进
    YunSuQianJin,     // 匀速前进
    JianSuQianJin,    // 减速前进
    JiaSuDaoChe,      // 加速倒车
    YunSuDaoChe,      // 匀速倒车
    JianSuDaoChe      // 减速倒车
};

class CRobot
{
public:
    CRobot();
    void ZhuangTaiShiBie();
    void DrawCarGJ();
    void DrawBoard();
    void DrawCar();
    void Draw(QPainter* p);
    void Move();
    void MoveSmoth(float deltaT);
    void SmothArray(float numax,float numay);
    void MoveTXT();
    void CKData();//最近200各数据的收集
    void DrawCurve(float x,float y);
    //环形缓冲区数据入队函数
    void AddToCurveBuffer(float value1,float value2,float value3);
    //环形缓冲区数据入队函数//存单个数据的
    void AddToCurveBuffer(float value);
    void DrawSignleCurve();
    void InitData();

    QPainter *m_p;
    float accx,accy,gyrz,gyrx,gyry;
    float m_CK[200][3];//存储的近几个数据具体多少看m_N，200是设的
    int m_nCK;
    float m_ax,m_ay;//房间方向的加速读
    float m_vx,m_vy;//房间方向
    float m_v;
    float m_x,m_y;//房间方向的
    float sumx,sumy;
    float ax,ay;//小车的坐标系加速度
    float jd;//车坐标系与房子坐标系夹角
    float W,L;
    float r;//tou banjing
    float m_S;//位移
    float m_HG;
    float m_FY;
    float m_HX;
    float jd_FY;//俯仰角
    float jd_HG;//角度：航向角
    float m_g;

    float m_GJ[100000][2];

    int m_nGJ;
    int m_N;

    float m_ex;//加速度最大误差
    float m_ey;

    float m_kx,m_ky;
    QPoint m_YD;

    float m_t;

    float m_JSD_z;//度每秒

    float m;

    int m_zt;//小车状态
    bool m_Stop;
    // 新增：环形缓冲区配置（只保留最近1000个数据）
    static const int CURVE_BUFFER_SIZE = 1200;  // 缓冲区固定大小
    float m_jd_HX[CURVE_BUFFER_SIZE];           // 存储航向角数据的环形缓冲区
    float m_jd_HG[CURVE_BUFFER_SIZE];   // 存储横滚角数据的环形缓冲区
    float m_jd_FY[CURVE_BUFFER_SIZE];   // 存储俯仰角数据的环形缓冲区

    float Data_ax[CURVE_BUFFER_SIZE];
    int m_curveHead;                             // 下一个数据的写入位置（循环索引）
    int m_curveSize;                             // 当前缓冲区中的有效数据量
////////////////////////////////////////////////////////////////////////
/// 读文本运动所需变量
    float m_TXT[10000][9];
    int m_nTXT;
    int m_total;
    int m_txtAllow;
    // 静止与匀速所需变量
    float m_vxL;//limit
    float m_vyL;
    int m_numX;
    int m_numY;

    // 连续帧判断+阻尼==>用来区分匀速与静止
    int m_uniSpeedCount;//满足静止条件的帧数
    int m_maxuSC;//判定静止的最小连续帧数
    float m_vDamping;// 微小速度阻尼系数


    // 滑动平均滤波变量
    // N点平滑
    float m_axTen[N];
    float m_ayTen[N];
    int m_naxTen;
    int m_nayTen;

    ////////////////////////////////
    /// // ================= PDR (行人导航) 专用变量 =================
    float accz;             // 必须补上Z轴加速度，计算合力需要
    float m_accMag;         // 当前加速度模值 (Magnitude)
    float m_accMagFilt;     // 滤波后的加速度模值
    float m_stepThreshold;  // 迈步检测阈值 (例如 1.2g)
    float m_lastStepTime;   // 上一次迈步的时间 (用于防抖)
    float m_minStepInterval;// 最小迈步间隔 (人不可能0.2秒走两步)
    float m_fixedStepLength;// 固定步长 (初期建议固定，调通后再用模型)

    // PDR 核心更新函数
    void PDR_Update(float deltaT);
    // =========================================================
    // 动态步长专用变量
    float m_stepMaxAcc;     // 记录当前这一步周期的最大加速度
    float m_stepMinAcc;     // 记录当前这一步周期的最小加速度
    float m_K_Weinberg;     // 步长模型系数 K
};

#endif // CROBOT_H
