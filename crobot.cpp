#include "crobot.h"

#include <vector>

CRobot::CRobot() {
    InitData();

    memset(m_jd_HX, 0, sizeof(m_jd_HX));  // 缓冲区数据初始化为0
    memset(m_jd_HG, 0, sizeof(m_jd_HG));  // 缓冲区数据初始化为0
    memset(m_jd_FY, 0, sizeof(m_jd_FY));  // 缓冲区数据初始化为0
    memset(Data_ax, 0, sizeof(Data_ax));
}

void CRobot::InitData()
{
    accx=0.0;
    accy=0.0;
    gyrz=0.0;

    gyrx = 0.0f;
    gyry = 0.0f;
    m_nCK = 0;
    jd = 0;
    m_S = 0.0;

    W = 0.5;
    L = 1;
    r = W/4;
    sumx =0.0;
    sumy =0.0;

    m_YD.setX(50);
    m_YD.setY(600);

    m_kx = 100/1.0;//100像素代表一米
    m_ky = -m_kx;


    m_x = 0;
    m_y = 0 ;

    m_v = 0;
    m_vx = 0;
    m_vy = 0;
    //m_vx = m_v * cos(jd * PI/180);
    //m_vy = m_v * sin(jd * PI/180);

    /*	m_vx = -1;
    m_vy = 0;*/

    m_t = 0;
    m_nGJ = 0;
    m_N = 5;

    m_ex = 0.02;//x加速度最大误差
    m_ey = 0.04;//0.04

    m_HG = 0.0f;
    m_HX = 0.0f;
    m_FY = 0.0f;
    jd_FY = 0.0f;
    jd_HG = 0.0f;
    m_JSD_z = 0;

    m = 0.2;
    m_Stop = false;
    m_g = 9.8f;

    // 新增：环形缓冲区初始化
    m_curveHead = 0;          // 初始写入位置为0
    m_curveSize = 0;          // 初始无有效数据

    ///////////////////////////////////////////////////////////
    m_nTXT = 0;
    m_total = 0;
    m_txtAllow = 0;

    // 静止与匀速变量
    m_vxL = 0.1;
    m_vyL = 0.1;
    m_numX = 0;
    m_numY = 0;

    // 连续帧与阻尼变量
    m_uniSpeedCount = 0;//满足静止条件的帧数
    m_maxuSC = 5;//判定静止的最小连续帧数
    m_vDamping = 0.65;// 微小速度阻尼系数

    // 滑动平均滤波
    m_naxTen = 0;
    m_nayTen = 0;

    //////////////
    /// // PDR 变量初始化 (假设传感器单位是 g, 静止时模值约为 1.0)
    accz = 0.0f;
    m_accMag = 0.0f;
    m_accMagFilt = 1.0f;     // 初始设为重力值，防止滤波初始跳变
    m_stepThreshold = 1.30f; // 阈值：比重力(1.0)高一点，行走时通常会波峰到 1.2~1.5
    m_lastStepTime = 0.0f;
    m_minStepInterval = 0.55f;//
    // m_fixedStepLength = 0.65f;// 成年人平均步长约 0.65米

    // 动态步长初始化
    m_stepMaxAcc = 0.0f;
    m_stepMinAcc = 100.0f; // 初始设大一点，方便被最小值替换
    m_K_Weinberg = 0.45f;  // 经验系数，你可以试着调大调小来校准距离

}

void CRobot::PDR_Update(float deltaT)
{
    // 1. 计算合加速度
    m_accMag = sqrt(accx*accx + accy*accy + accz*accz);

    // 2. 滤波
    float alpha = 0.1f;
    m_accMagFilt = m_accMagFilt * (1.0f - alpha) + m_accMag * alpha;

    // ================== 新增：动态步长数据收集 ==================
    // 无论是否迈步，只要在动，就实时刷新这一段时间内的极值
    if (m_accMagFilt > m_stepMaxAcc) m_stepMaxAcc = m_accMagFilt;
    if (m_accMagFilt < m_stepMinAcc) m_stepMinAcc = m_accMagFilt;
    // ========================================================

    m_t += deltaT;
    static bool isStepHigh = false;

    // 3. 波峰检测逻辑
    if (m_accMagFilt > m_stepThreshold)
    {
        if (!isStepHigh) // 上升沿触发
        {
            if (m_t - m_lastStepTime > m_minStepInterval)
            {
                // === 真正迈出一步，开始结算步长 ===
                m_lastStepTime = m_t;
                isStepHigh = true;

                // ================== 核心修改：Weinberg 步长计算 ==================
                float diff = m_stepMaxAcc - m_stepMinAcc;

                // 简单的防噪：如果极差太小，可能是手抖，不算有效起伏
                if (diff < 0.2f) diff = 0.2f;

                // 公式: SL = K * (Amax - Amin)^(1/4)
                float currentStepLength = m_K_Weinberg * pow(diff, 0.25f);

                // --- 安全限幅 (Safety Clamp) ---
                // 防止算出来一步 3米 或者 0.1米 这种离谱数据
                if (currentStepLength > 1.2f) currentStepLength = 1.2f;
                if (currentStepLength < 0.3f) currentStepLength = 0.3f;
                // ==============================================================

                // 计算位移
                float currentYawRad = jd * PI / 180.0f;
                float dx = currentStepLength * cos(currentYawRad);
                float dy = currentStepLength * sin(currentYawRad);

                m_x += dx;
                m_y += dy;
                m_S += currentStepLength; // 累加的是动态步长

                // 存轨迹
                if(m_nGJ < 100000) {
                    m_GJ[m_nGJ][0] = m_x;
                    m_GJ[m_nGJ][1] = m_y;
                    m_nGJ++;
                }

                qDebug() << "迈步! 步长:" << currentStepLength << "m (Max:" << m_stepMaxAcc << " Min:" << m_stepMinAcc << ")";

                // === 关键：一步结算完，必须重置极值，为下一步做准备 ===
                m_stepMaxAcc = 0.0f;
                m_stepMinAcc = 100.0f;
            }
        }
    }
    else
    {
        // 滞后区间，防止反复横跳
        if (m_accMagFilt < (m_stepThreshold - 0.05f))
        {
            isStepHigh = false;
        }
    }
}


void CRobot::ZhuangTaiShiBie()
{
    // 最小速度阈值（解决浮点精度问题，与之前区分匀速/静止的阈值一致）
    const float min_speed = sqrt(m_vxL * m_vxL + m_vyL * m_vyL);
    // 旋转角速度滤波（原有逻辑保留，避免微小噪声误判旋转）
    if(fabs(gyrz) < 0.4)
        gyrz = 0;

    // 状态判断（优先级：旋转 > 静止 > 移动（加速/匀速/减速））
    // 判断旋转状态（左转/右转）
    if(gyrz > 0)
    {
        m_zt = Left;
        m_uniSpeedCount = 0;
    }
    else if(gyrz < 0)
    {
        m_zt = Right;
        m_uniSpeedCount = 0;
    }
    // 第二步：判断静止（速度<最小阈值，无论加速度如何）
    else if(fabs(m_v) < min_speed || m_uniSpeedCount >= m_maxuSC/2)
    { // 改用整体速度m_v判断，而非仅m_vx
        m_zt = JingZhi;
    }
    // 第三步：判断移动状态（前进/倒车 + 加速/匀速/减速）
    else
    {
        // 匀速判定需满足“加速度≈0 + 速度稳定”
        bool is_uniform = (fabs(m_ax) < 0.001) && (fabs(m_v - m_vx/cos(jd*PI/180)) < 0.001);
        if(m_v > 0) {
            if(is_uniform)
                m_zt = YunSuQianJin;
            else if(m_ax > 0)
                m_zt = JiaSuQianJin;
            else
                m_zt = JianSuQianJin;
        }
        else
        {
            if(is_uniform)
                m_zt = YunSuDaoChe;
            else if(m_ax < 0)
                m_zt = JiaSuDaoChe;
            else
                m_zt = JianSuDaoChe;
        }
    }
}

void CRobot::DrawCarGJ()
{
    float x,y;
    int i;
    for(i=0;i<m_nGJ-1;i++)
    {
        x = m_YD.x() + m_GJ[i][0] * m_kx;
        y = m_YD.y() + m_GJ[i][1] * m_ky;
        m_p->drawLine(x,y,m_YD.x() + m_GJ[i+1][0] * m_kx,m_YD.y() + m_GJ[i+1][1] * m_ky);
    }
}

void CRobot::DrawBoard()
{
    float x,y;
    x = 50;
    y = 50;
    float len = 600;
    float wid = 800;
    m_p->drawRect(x,y,wid,len);
}

// void CRobot::DrawCar()
// {
//     // 基础参数（保留原有缩放/旋转逻辑）
//     float jd_rad = jd * PI / 180;
//     float cos_jd = cos(jd_rad);
//     float sin_jd = sin(jd_rad);
//     float halfL = L / 2.0f;    // 车身半长
//     float halfW = W / 2.0f;    // 车身半宽
//     float wheelR = W / 6.0f;   // 轮子半径（缩小更协调）
//     float wheelOffset = 0.8f;  // 轮子偏离中心的比例（0~1）

//     // ========== 1. 计算小车中心点的屏幕坐标（核心：m_x/m_y是中心点） ==========
//     float carCenterX = m_YD.x() + m_x * m_kx;
//     float carCenterY = m_YD.y() + m_y * m_ky;

//     // ========== 2. 绘制车身（流线型梯形+填充色） ==========
//     QPainterPath carBody;
//     // 修复：每个顶点是QPointF(x,y)，不能拆分float
//     QPointF bodyPts[4] = {
//         // 左后角
//         QPointF(
//             carCenterX + (-halfL * cos_jd + halfW * sin_jd) * m_kx,
//             carCenterY + (-halfL * sin_jd - halfW * cos_jd) * m_ky
//             ),
//         // 右后角
//         QPointF(
//             carCenterX + (-halfL * cos_jd - halfW * sin_jd) * m_kx,
//             carCenterY + (-halfL * sin_jd + halfW * cos_jd) * m_ky
//             ),
//         // 右前角（略窄，形成流线型）
//         QPointF(
//             carCenterX + (halfL * cos_jd - 0.7f * halfW * sin_jd) * m_kx,
//             carCenterY + (halfL * sin_jd + 0.7f * halfW * cos_jd) * m_ky
//             ),
//         // 左前角（尖角车头）
//         QPointF(
//             carCenterX + (halfL * cos_jd + 0.7f * halfW * sin_jd) * m_kx,
//             carCenterY + (halfL * sin_jd - 0.7f * halfW * cos_jd) * m_ky
//             )
//     };
//     // 构建车身路径（闭合）
//     carBody.moveTo(bodyPts[0]);
//     carBody.lineTo(bodyPts[1]);
//     carBody.lineTo(bodyPts[2]);
//     carBody.lineTo(bodyPts[3]);
//     carBody.closeSubpath();

//     // 车身样式（浅蓝填充+深灰边框，带圆角更柔和）
//     m_p->setPen(QPen(QColor(50, 50, 80), 2));  // 深灰边框
//     m_p->setBrush(QBrush(QColor(100, 180, 255, 180))); // 半透明浅蓝填充
//     m_p->drawPath(carBody);

//     // ========== 3. 绘制四个轮子（对称分布+深色填充） ==========
//     m_p->setBrush(QBrush(QColor(40, 40, 40))); // 轮子填充色（深灰）
//     // 轮子位置偏移（前左/前右/后左/后右）
//     QPointF wheelOffsets[4] = {
//         { halfL * wheelOffset,  halfW * wheelOffset }, // 前左轮
//         { halfL * wheelOffset, -halfW * wheelOffset }, // 前右轮
//         { -halfL * wheelOffset, halfW * wheelOffset }, // 后左轮
//         { -halfL * wheelOffset, -halfW * wheelOffset }  // 后右轮
//     };
//     for (int i = 0; i < 4; i++) {
//         // 轮子坐标（基于中心点旋转）
//         float wheelX = carCenterX + (wheelOffsets[i].x() * cos_jd - wheelOffsets[i].y() * sin_jd) * m_kx;
//         float wheelY = carCenterY + (wheelOffsets[i].x() * sin_jd + wheelOffsets[i].y() * cos_jd) * m_ky;
//         // 绘制圆形轮子（缩放适配m_kx/m_ky）
//         float wheelScreenR = wheelR * m_kx; // 轮子屏幕半径
//         m_p->drawEllipse(QPointF(wheelX, wheelY), wheelScreenR, wheelScreenR);
//     }

//     // ========== 4. 绘制车头航向箭头（体现jd角度，醒目） ==========
//     m_p->setPen(QPen(QColor(255, 0, 0), 3)); // 红色箭头
//     // 修复：arrowStart/arrowEnd是QPointF，直接计算x/y
//     QPointF arrowStart(
//         carCenterX + (halfL * cos_jd) * m_kx,
//         carCenterY + (halfL * sin_jd) * m_ky
//         );
//     QPointF arrowEnd(
//         carCenterX + (halfL + 0.2f * L) * cos_jd * m_kx,
//         carCenterY + (halfL + 0.2f * L) * sin_jd * m_ky
//         );
//     // 绘制箭头线
//     m_p->drawLine(arrowStart, arrowEnd);
//     // 绘制箭头三角（指向航向）
//     QPointF arrowHead[3] = {
//         arrowEnd,
//         QPointF(
//             arrowEnd.x() - (0.1f * L * cos_jd + 0.1f * L * sin_jd) * m_kx,
//             arrowEnd.y() - (0.1f * L * sin_jd - 0.1f * L * cos_jd) * m_ky
//             ),
//         QPointF(
//             arrowEnd.x() - (0.1f * L * cos_jd - 0.1f * L * sin_jd) * m_kx,
//             arrowEnd.y() - (0.1f * L * sin_jd + 0.1f * L * cos_jd) * m_ky
//             )
//     };
//     m_p->drawPolygon(arrowHead, 3);

//     // ========== 5. 恢复画笔默认样式（不影响轨迹绘制） ==========
//     m_p->setPen(QPen(Qt::black, 1));
//     m_p->setBrush(Qt::NoBrush);
// }

/*void CRobot::DrawCar()
{
    // 1. 保存画笔状态（是个好习惯，防止污染外部画笔设置）
    m_p->save();

    // 开启抗锯齿，线条更平滑
    m_p->setRenderHint(QPainter::Antialiasing);

    // ---------------------------------------------------------
    // 坐标变换核心：这一步极大地简化了绘图逻辑
    // ---------------------------------------------------------

    // 1.1 计算屏幕上的中心坐标
    float screenX = m_YD.x() + m_x * m_kx;
    float screenY = m_YD.y() + m_y * m_ky;

    // 1.2 将坐标原点平移到小车中心
    m_p->translate(screenX, screenY);

    // 1.3 旋转坐标系 (注意：Qt的旋转方向通常是顺时针，而数学角度jd通常是逆时针，所以取反)
    // 根据你的坐标系设定(Y轴向上为正还是向下)，如果发现转反了，去掉负号即可
    m_p->rotate(-jd);

    // 1.4 准备尺寸 (转为屏幕像素大小)
    // 注意：因为m_ky可能是负数，我们取绝对值作为绘图的尺寸
    float pixelL = L * fabs(m_kx);  // 车长像素
    float pixelW = W * fabs(m_kx);  // 车宽像素

    // ---------------------------------------------------------
    // 开始绘制 (此时原点(0,0)就是车中心，X轴向右是车头方向)
    // ---------------------------------------------------------

    // A. 绘制前大灯光束 (半透明扇形)
    // ---------------------------------------------------
    QRadialGradient lightGrad(pixelL/2, 0, pixelL * 1.5);
    lightGrad.setColorAt(0, QColor(255, 255, 200, 150)); // 中心亮黄
    lightGrad.setColorAt(1, QColor(255, 255, 200, 0));   // 边缘透明
    m_p->setBrush(lightGrad);
    m_p->setPen(Qt::NoPen);
    // 绘制一个锥形光束
    QPainterPath lightPath;
    lightPath.moveTo(pixelL/4, 0);
    lightPath.lineTo(pixelL * 2.0, -pixelL * 0.8);
    lightPath.lineTo(pixelL * 2.0, pixelL * 0.8);
    lightPath.closeSubpath();
    m_p->drawPath(lightPath);


    // B. 绘制四个轮子 (黑色圆角矩形)
    // ---------------------------------------------------
    m_p->setBrush(QColor(30, 30, 30)); // 轮胎黑
    m_p->setPen(QColor(10, 10, 10));

    float wheelL = pixelL * 0.35f; // 轮子长度
    float wheelW = pixelW * 0.25f; // 轮子宽度
    float wheelOffsetX = pixelL * 0.3f; // 前后轮距离中心的X偏移
    float wheelOffsetY = pixelW * 0.5f; // 左右轮距离中心的Y偏移 (稍微突出车身)

    // 绘制四个轮子 (相对于中心点的坐标)
    m_p->drawRoundedRect(-wheelOffsetX - wheelL/2, -wheelOffsetY - wheelW/2, wheelL, wheelW, 2, 2); // 后左
    m_p->drawRoundedRect(-wheelOffsetX - wheelL/2,  wheelOffsetY - wheelW/2, wheelL, wheelW, 2, 2); // 后右
    m_p->drawRoundedRect( wheelOffsetX - wheelL/2, -wheelOffsetY - wheelW/2, wheelL, wheelW, 2, 2); // 前左
    m_p->drawRoundedRect( wheelOffsetX - wheelL/2,  wheelOffsetY - wheelW/2, wheelL, wheelW, 2, 2); // 前右


    // C. 绘制车身主体 (金属质感)
    // ---------------------------------------------------
    // 创建一个线性渐变，模拟金属光泽
    QLinearGradient bodyGrad(0, -pixelW/2, 0, pixelW/2);
    bodyGrad.setColorAt(0.0, QColor(100, 120, 160)); // 边缘深蓝灰
    bodyGrad.setColorAt(0.5, QColor(200, 210, 230)); // 中间高光
    bodyGrad.setColorAt(1.0, QColor(100, 120, 160)); // 边缘深蓝灰

    m_p->setBrush(bodyGrad);
    m_p->setPen(QPen(QColor(50, 60, 80), 2)); // 深色边框

    // 绘制车身底盘 (圆角矩形)
    m_p->drawRoundedRect(-pixelL/2, -pixelW/2, pixelL, pixelW, pixelW/4, pixelW/4);


    // D. 绘制车窗/驾驶舱 (深色玻璃，标识车头)
    // ---------------------------------------------------
    // 在车身前部画一个梯形或半圆表示挡风玻璃
    m_p->setBrush(QColor(20, 30, 40)); // 深黑色玻璃
    m_p->setPen(Qt::NoPen);

    QRectF glassRect(0, -pixelW * 0.35, pixelL * 0.3, pixelW * 0.7);
    m_p->drawRoundedRect(glassRect, 5, 5);


    // E. 绘制车尾灯 (红色矩形)
    // ---------------------------------------------------
    m_p->setBrush(QColor(255, 50, 50)); // 亮红
    // 左尾灯
    m_p->drawRect(-pixelL/2, -pixelW * 0.4, pixelL * 0.05, pixelW * 0.25);
    // 右尾灯
    m_p->drawRect(-pixelL/2,  pixelW * 0.15, pixelL * 0.05, pixelW * 0.25);


    // F. 绘制中心点 (调试用，方便看实际物理中心)
    // ---------------------------------------------------
    m_p->setPen(QPen(Qt::green, 2));
    m_p->drawPoint(0, 0);

    // 恢复画笔状态
    m_p->restore();
}*/

void CRobot::DrawCar()
{
    // 1. 保存画笔状态
    m_p->save();
    m_p->setRenderHint(QPainter::Antialiasing); // 抗锯齿

    // 2. 坐标变换：平移 + 旋转
    float screenX = m_YD.x() + m_x * m_kx;
    float screenY = m_YD.y() + m_y * m_ky;
    m_p->translate(screenX, screenY);
    m_p->rotate(-jd);

    float pixelL = L * fabs(m_kx);
    float pixelW = W * fabs(m_kx);

    // ==========================
    // 1. 绘制前大灯（光束效果）
    // ==========================
    QRadialGradient lightGrad(pixelL/2, 0, pixelL * 1.6);
    lightGrad.setColorAt(0, QColor(255, 255, 220, 160));
    lightGrad.setColorAt(1, QColor(255, 255, 200, 0));
    m_p->setBrush(lightGrad);
    m_p->setPen(Qt::NoPen);

    QPainterPath lightPath;
    lightPath.moveTo(pixelL/3, 0);
    lightPath.lineTo(pixelL * 2.2, -pixelL * 0.85);
    lightPath.lineTo(pixelL * 2.2, pixelL * 0.85);
    lightPath.closeSubpath();
    m_p->drawPath(lightPath);

    // ==========================
    // 2. 绘制轮子（更精致）
    // ==========================
    m_p->setBrush(QColor(25, 25, 30));
    m_p->setPen(QColor(10, 10, 15));

    float wheelL = pixelL * 0.36f;
    float wheelW = pixelW * 0.26f;
    float wheelX = pixelL * 0.32f;
    float wheelY = pixelW * 0.52f;

    m_p->drawRoundedRect(-wheelX - wheelL/2, -wheelY - wheelW/2, wheelL, wheelW, 3, 3);
    m_p->drawRoundedRect(-wheelX - wheelL/2,  wheelY - wheelW/2, wheelL, wheelW, 3, 3);
    m_p->drawRoundedRect( wheelX - wheelL/2, -wheelY - wheelW/2, wheelL, wheelW, 3, 3);
    m_p->drawRoundedRect( wheelX - wheelL/2,  wheelY - wheelW/2, wheelL, wheelW, 3, 3);

    // ==========================
    // 3. 车身主体（渐变金属质感）
    // ==========================
    QLinearGradient bodyGrad(-pixelL/2, 0, pixelL/2, 0);
    bodyGrad.setColorAt(0.0, QColor(70, 85, 110));
    bodyGrad.setColorAt(0.5, QColor(160, 180, 210));
    bodyGrad.setColorAt(1.0, QColor(70, 85, 110));

    m_p->setBrush(bodyGrad);
    m_p->setPen(QPen(QColor(40, 50, 70), 2));
    m_p->drawRoundedRect(-pixelL/2, -pixelW/2, pixelL, pixelW, pixelW/3.5, pixelW/3.5);

    // ==========================
    // 4. 车顶线条（运动感）
    // ==========================
    m_p->setPen(QPen(QColor(220, 225, 235), 3));
    m_p->drawRoundedRect(-pixelL*0.35, -pixelW*0.35, pixelL*0.7, pixelW*0.7, 8, 8);

    // ==========================
    // 5. 深色驾驶舱
    // ==========================
    m_p->setBrush(QColor(25, 35, 50));
    m_p->setPen(Qt::NoPen);
    m_p->drawRoundedRect(0, -pixelW*0.32, pixelL*0.35, pixelW*0.64, 6, 6);

    // ==========================
    // 6. 车尾灯（红色）
    // ==========================
    m_p->setBrush(QColor(255, 40, 60));
    m_p->drawRect(-pixelL/2, -pixelW*0.40, 4, pixelW*0.25);
    m_p->drawRect(-pixelL/2,  pixelW*0.15, 4, pixelW*0.25);

    // ==========================
    // 7. 车头方向箭头（醒目）
    // ==========================
    m_p->setPen(QPen(QColor(255, 80, 80), 3));
    QPointF arrowP1(pixelL/2 + 8, 0);
    QPointF arrowP2(pixelL/2 + 28, 0);
    m_p->drawLine(arrowP1, arrowP2);

    // 箭头三角
    QPointF head[3] = {
        arrowP2,
        QPointF(arrowP2.x() - 8, arrowP2.y() - 6),
        QPointF(arrowP2.x() - 8, arrowP2.y() + 6)
    };
    m_p->setBrush(QColor(255, 80, 80));
    m_p->drawPolygon(head, 3);

    // ==========================
    // 8. 中心点标记
    // ==========================
    m_p->setPen(QPen(Qt::green, 2));
    m_p->drawPoint(0, 0);

    // 恢复状态
    m_p->restore();
}

void CRobot::Draw(QPainter *p)
{
    m_p = p;

    //DrawBoard();
    DrawCar();
    DrawCarGJ();
    //DrawCurve(300,700);
    //DrawSignleCurve();
}

void CRobot::Move()
{
    //如果z轴角加速度足够小就是误差，不管
    //角度用航向角
    int i;
    float deltaT = 1.0f/104.0f;

    ax = accx;
    ay = accy;
    qDebug()<<"x:"<<ax;

    float jd_rad = jd * PI /180;
    float cos_jd = cos(jd_rad);
    float sin_jd = sin(jd_rad);

    // 错误改一
    // 由于之前将两者分开会导致出现一个问题，如果ax大于误差，而ay
    // 小于误差，那ax的y分量就没法传到ay上，导致丢失速度
    if(fabs(ax) < m_ex)
    {
        ax = 0.0;
    }
    if(fabs(ay) < m_ey)
    {
        ay = 0.0;
    }

    m_ax = (ax * cos_jd - ay * sin_jd);
    m_ay = (ax * sin_jd + ay * cos_jd);
    m_vx += m_ax * deltaT * m_g;
    m_vy += m_ay * deltaT * m_g;


    // if(fabs(ax) > m_ex || fabs(ay) > m_ey)
    // {
    //     m_ax = (ax * cos_jd - ay * sin_jd);
    //     m_ay = (ax * sin_jd + ay * cos_jd);
    //     m_vx += m_ax * deltaT * m_g;
    //     m_vy += m_ay * deltaT * m_g;
    // }

    //改1：利用速度叠加出来的最终速度，强制修改使得速度方向统一
    m_v = m_vx * m_vx + m_vy * m_vy;
    m_v = sqrt(m_v);

    // 有问题 12.12号，未发现具体，可能是判断方向阈值有点大0.01
    // 改2：判断速度方向，使用航向角直接判断
    // 计算速度向量（m_vx,m_vy）在航向方向上的投影
    // 投影为证 -> 速度与航向通向(同向);为负 -> 反向（后退）
    float speed_proj = m_vx * cos_jd+ m_vy * sin_jd;
    // 大于微小阈值，避免噪声干扰
    if(speed_proj > 0.01)
    {
        m_v = fabs(m_v);
    }
    else if(speed_proj < -0.01)
    {
        m_v = -fabs(m_v);
    }


    m_vx = m_v * cos_jd;
    m_vy = m_v * sin_jd;

    // 停止
    // 错误改二
    // 因为m_CK数组收集的是近200个ax，ay，而由于我们按照ax方向移动小车
    // ay的收集m_CK[i][1]几乎都是0，这就导致必定会走源代码的m_vy = 0这条语句，导致数据错误。

    // 滞后清零，如果芯片在停止的时候前后加速度没抵消掉，就会向着大的一方继续移动，知道符合条件
    sumx = 0.0;
    sumy = 0.0;
    if((m_nCK>m_N))
    {
        for(i=0;i<m_N;i++)
        {
            sumx += fabs(m_CK[i][0]);
            sumy += fabs(m_CK[i][1]);
        }
    }
    else if(m_nCK < m_N)
    {
        for(i=0;i<m_nCK;i++)
        {
            sumx += fabs(m_CK[i][0]);
            sumy += fabs(m_CK[i][1]);
        }

    }

    // 谁那边累计误差不到谁停
    if(m_nCK>m_N)
    {
        //当速度小于某个阈值的时候，且加速度也在误差内时，应为停止状态
        //若大于阈值，加速度为零应为匀速或者正在减速
        //此处测试要使用模拟的摩擦力
        if(sumx < m_ex * m_N)
        {
            if(fabs(m_vx) < m_vxL)
                m_vx = 0;
        }


        if(sumy < m_ey * m_N)
        {
            if(fabs(m_vy) < m_vyL)
                m_vy = 0;
        }

    }
    else if(m_nCK<m_N)
    {
        if(sumx < m_ex * m_nCK)
        {
            if(fabs(m_vx) < m_vxL)
                m_vx = 0;
        }


        if(sumy < m_ey * m_nCK)
        {
            if(fabs(m_vy) < m_vyL)
                m_vy = 0;
        }
    }

    // if(m_nCK>m_N)
    // {
    //     //当速度小于某个阈值的时候，且加速度也在误差内时，应为停止状态
    //     //若大于阈值，加速度为零应为匀速或者正在减速
    //     //此处测试要使用模拟的摩擦力
    //     if(sumx < m_ex * m_N)
    //     {
    //         m_vx = 0;
    //     }


    //     if(sumy < m_ey * m_N)
    //     {
    //         m_vy = 0;
    //     }

    // }
    // else if(m_nCK<m_N)
    // {
    //     if(sumx < m_ex * m_nCK)
    //     {
    //         m_vx = 0;
    //     }


    //     if(sumy < m_ey * m_nCK)
    //     {
    //         m_vy = 0;
    //     }
    // }


    // 改3：每帧的位移量用来计算位移
    float dx = m_vx * deltaT;
    float dy = m_vy * deltaT;
    float ds = sqrt(dx*dx + dy*dy);
    if(m_v > 0)
        ds = fabs(ds);
    else
        ds = -fabs(ds);
    m_S += ds;
    m_x += dx;
    m_y += dy;

    m_GJ[m_nGJ][0] = m_x;
    m_GJ[m_nGJ][1] = m_y;
    m_nGJ++;

    m_t += deltaT;

    ////////////////////////////////

    qDebug() << QString("帧号：%1 | ax=%2, speed_proj=%3 | m_vx=%4, sumx=%5 | m_x=%6")
                    .arg(m_nGJ)                  // %1 匹配整数 m_nGJ
                    .arg(ax, 0, 'f', 4)          // %2 匹配浮点数 ax，保留4位小数
                    .arg(speed_proj, 0, 'f', 4)  // %3 匹配 speed_proj，保留4位小数
                    .arg(m_vx, 0, 'f', 4)        // %4 匹配 m_vx，保留4位小数
                    .arg(sumx, 0, 'f', 4)        // %5 匹配 sumx，保留4位小数
                    .arg(m_x, 0, 'f', 4);        // %6 匹配 m_x，保留4位小数
}

void CRobot::MoveSmoth(float deltaT)
{
    //如果z轴角加速度足够小就是误差，不管
    //角度用航向角
    int i;
    // float deltaT = 1.0f/104.0f;

    float jd_rad = jd * PI /180;
    float cos_jd = cos(jd_rad);
    float sin_jd = sin(jd_rad);

    // 错误改一
    // 由于之前将两者分开会导致出现一个问题，如果ax大于误差，而ay
    // 小于误差，那ax的y分量就没法传到ay上，导致丢失速度
    if(fabs(ax) < m_ex)
    {
        ax = 0.0;
    }
    if(fabs(ay) < m_ey)
    {
        ay = 0.0;
    }

    m_ax = (ax * cos_jd - ay * sin_jd);
    m_ay = (ax * sin_jd + ay * cos_jd);
    m_vx += m_ax * deltaT * m_g;
    m_vy += m_ay * deltaT * m_g;

    //改1：利用速度叠加出来的最终速度，强制修改使得速度方向统一
    m_v = m_vx * m_vx + m_vy * m_vy;
    m_v = sqrt(m_v);

    // 有问题 12.12号，未发现具体，可能是判断方向阈值有点大0.01
    // 改2：判断速度方向，使用航向角直接判断
    // 计算速度向量（m_vx,m_vy）在航向方向上的投影
    // 投影为证 -> 速度与航向通向(同向);为负 -> 反向（后退）
    float speed_proj = m_vx * cos_jd+ m_vy * sin_jd;
    // 大于微小阈值，避免噪声干扰
    if(speed_proj > 0.01)
    {
        m_v = fabs(m_v);
    }
    else if(speed_proj < -0.01)
    {
        m_v = -fabs(m_v);
    }


    m_vx = m_v * cos_jd;
    m_vy = m_v * sin_jd;

    // 停止
    // 错误改二
    // 因为m_CK数组收集的是近200个ax，ay，而由于我们按照ax方向移动小车
    // ay的收集m_CK[i][1]几乎都是0，这就导致必定会走源代码的m_vy = 0这条语句，导致数据错误。

    // 滞后清零，如果芯片在停止的时候前后加速度没抵消掉，就会向着大的一方继续移动，知道符合条件
    sumx = 0.0;
    sumy = 0.0;
    if((m_nCK>m_N))
    {
        for(i=0;i<m_N;i++)
        {
            sumx += fabs(m_CK[i][0]);
            sumy += fabs(m_CK[i][1]);
        }
    }
    else if(m_nCK < m_N)
    {
        for(i=0;i<m_nCK;i++)
        {
            sumx += fabs(m_CK[i][0]);
            sumy += fabs(m_CK[i][1]);
        }

    }

    // // 先对微小速度进行阻尼衰减
    // // 启动时由于累计速度没有超过阈值1.5倍，会受到阻尼影响，进行衰减！---？？？
    // if(fabs(m_vx) < m_vxL *1.5)
    //     m_vx *= m_vDamping;
    // if(fabs(m_vy) < m_vyL *1.5)
    //     m_vy *= m_vDamping;

    // // 计算当前是否满足“静止候选条件”（加速度误差内 + 速度接近零）
    // bool is_x_static = (sumx < (m_nCK>m_N ? m_ex*m_N : m_ex*m_nCK)) && (fabs(m_vx) < m_vxL);
    // bool is_y_static = (sumy < (m_nCK>m_N ? m_ey*m_N : m_ey*m_nCK)) && (fabs(m_vy) < m_vyL);
    // bool is_candidate_static = is_x_static && is_y_static;

    // // 连续帧校验：只有连续N帧满足静止候选，才判定为静止（清零速度）
    // if (is_candidate_static) {
    //     m_uniSpeedCount++; // 满足条件，帧数+1
    //     // 连续帧数达标，才清零速度（彻底消除漂移）
    //     if (m_uniSpeedCount >= m_maxuSC) {
    //         m_vx = 0;
    //         m_vy = 0;
    //         m_uniSpeedCount = m_maxuSC; // 防止溢出
    //     }
    // }
    // else
    // {
    //     m_uniSpeedCount = 0; // 不满足，帧数清零
    // }
////////////////////////////////////////////////////////////
    // 谁那边累计误差不到谁停
    if(m_nCK>m_N)
    {
        //当速度小于某个阈值的时候，且加速度也在误差内时，应为停止状态
        //若大于阈值，加速度为零应为匀速或者正在减速
        if(sumx < m_ex * m_N)
        {
            if(fabs(m_vx) < m_vxL * 1.5)
                m_vx = 0;
        }


        if(sumy < m_ey * m_N)
        {
            if(fabs(m_vy) < m_vyL * 1.5)
                m_vy = 0;
        }

    }
    else if(m_nCK<m_N)
    {
        if(sumx < m_ex * m_nCK)
        {
            if(fabs(m_vx) < m_vxL)
                m_vx = 0;
        }


        if(sumy < m_ey * m_nCK)
        {
            if(fabs(m_vy) < m_vyL)
                m_vy = 0;
        }
    }
////////////////////////////////////////////////////

    // // 1.加速度连续 N 帧小于误差阈值
    // // 2.增加速度阈值分层：
    // if(ax < m_ex)
    //     m_numX++;
    // else
    //     m_numX = 0;

    // if(ay < m_ey)
    //     m_numY++;
    // else
    //     m_numY = 0;
///////////////////////////////////////////////////////
    // if(m_nCK>m_N)
    // {
    //     //当速度小于某个阈值的时候，且加速度也在误差内时，应为停止状态
    //     //若大于阈值，加速度为零应为匀速或者正在减速
    //     //此处测试要使用模拟的摩擦力
    //     if(sumx < m_ex * m_N)
    //     {
    //         m_vx = 0;
    //     }


    //     if(sumy < m_ey * m_N)
    //     {
    //         m_vy = 0;
    //     }

    // }
    // else if(m_nCK<m_N)
    // {
    //     if(sumx < m_ex * m_nCK)
    //     {
    //         m_vx = 0;
    //     }


    //     if(sumy < m_ey * m_nCK)
    //     {
    //         m_vy = 0;
    //     }
    // }


    // 改3：每帧的位移量用来计算位移
    float dx = m_vx * deltaT;
    float dy = m_vy * deltaT;
    float ds = sqrt(dx*dx + dy*dy);
    if(m_v > 0)
        ds = fabs(ds);
    else
        ds = -fabs(ds);
    m_S += ds;
    m_x += dx;
    m_y += dy;

    m_GJ[m_nGJ][0] = m_x;
    m_GJ[m_nGJ][1] = m_y;
    m_nGJ++;

    m_t += deltaT;

    ////////////////////////////////

    // qDebug() << QString("帧号：%1 | ax=%2, speed_proj=%3 | m_vx=%4, sumx=%5 | m_x=%6")
    //                 .arg(m_nGJ)                  // %1 匹配整数 m_nGJ
    //                 .arg(ax, 0, 'f', 4)          // %2 匹配浮点数 ax，保留4位小数
    //                 .arg(speed_proj, 0, 'f', 4)  // %3 匹配 speed_proj，保留4位小数
    //                 .arg(m_vx, 0, 'f', 4)        // %4 匹配 m_vx，保留4位小数
    //                 .arg(sumx, 0, 'f', 4)        // %5 匹配 sumx，保留4位小数
    //                 .arg(m_x, 0, 'f', 4);        // %6 匹配 m_x，保留4位小数
}

//平滑数组
void CRobot::SmothArray(float numax,float numay)
{
    m_axTen[m_naxTen%N] = numax;
    m_ayTen[m_nayTen%N] = numay;
    m_naxTen++;
    m_nayTen++;

    float tempx=0.0,tempy=0.0;
    if(m_naxTen < N)
    {
        for(int i = 0;i<m_naxTen;i++)
        {
            tempx += m_axTen[i];
            tempy += m_ayTen[i];
        }
        ax = tempx / m_naxTen;
        ay = tempy / m_naxTen;
    }
    else
    {
        // 得到了近N个了
        for(int i = 0;i<N;i++)
        {
            tempx += m_axTen[i];
            tempy += m_ayTen[i];
        }
        ax = tempx / N;
        ay = tempy / N;
    }
}

void CRobot::MoveTXT()
{
    //如果z轴角加速度足够小就是误差，不管
    //角度用航向角
    int i;
    float deltaT = 1.0f/104.0f;
    //float oldjd = jd;  // 保存旧的航向角用于计算角度变化
    /////////////////////////////////////////////////////////////////////////

    ax = m_TXT[m_nTXT][0];
    ay = m_TXT[m_nTXT][1];
    float jd_rad = m_TXT[m_nTXT][8] * PI /180;
    float cos_jd = cos(jd_rad);
    float sin_jd = sin(jd_rad);

    m_ax = ax * cos_jd - ay * sin_jd;
    m_ay = ax * sin_jd + ay * cos_jd;

    // 错误改一
    // 由于之前将两者分开会导致出现一个问题，如果ax大于误差，而ay
    // 小于误差，那ax的y分量就没法传到ay上，导致丢失速度
    if(fabs(ax) > m_ex || fabs(ay) > m_ey)
    {
        m_ax = -(ax * cos_jd - ay * sin_jd);
        m_ay = -(ax * sin_jd + ay * cos_jd);
        m_vx += m_ax * deltaT * m_g;
        m_vy += m_ay * deltaT * m_g;
    }

    //改1：利用速度叠加出来的最终速度，强制修改使得速度方向统一
    m_v = m_vx * m_vx + m_vy * m_vy;
    m_v = sqrt(m_v);

    // 改2：判断速度方向，使用航向角直接判断
    // 计算速度向量（m_vx,m_vy）在航向方向上的投影
    // 投影为证 -> 速度与航向通向(同向);为负 -> 反向（后退）
    float speed_proj = m_vx * cos_jd+ m_vy * sin_jd;
    // 大于微小阈值，避免噪声干扰
    if(speed_proj > 0.01)
    {
        m_v = fabs(m_v);
    }
    else if(speed_proj < -0.01)
    {
        m_v = -fabs(m_v);
    }

    m_vx = m_v * cos_jd;
    m_vy = m_v * sin_jd;

    // 停止
    // 错误改二

    sumx = 0.0;

    if((m_nTXT>m_N) && (m_nTXT < m_total))
    {
        for(i=m_nTXT;i>=m_nTXT-m_N+1;i--)
        {
            sumx += fabs(m_TXT[i][0]);
        }
    }
    else if(m_nTXT < m_N && m_nTXT < m_total)
    {
        for(i=0;i<m_nTXT;i++)
        {
            sumx += fabs(m_TXT[i][0]);
        }

    }



    if(m_total >= m_N)
    {
        if(sumx < m_ex * m_N)
        {
            m_vx =0;
            m_vy =0;
        }
    }
    else if(m_total < m_N)
    {
        if(sumx < m_ey * m_total)
        {
            m_vx =0;
            m_vy =0;
        }
    }

    // 改3：每帧的位移量用来计算位移
    float dx = m_vx * deltaT;
    float dy = m_vy * deltaT;
    float ds = sqrt(dx*dx + dy*dy);
    if(m_v > 0)
        ds = fabs(ds);
    else
        ds = -fabs(ds);
    m_S += ds;
    m_x += dx;
    m_y += dy;

    m_GJ[m_nGJ][0] = m_x;
    m_GJ[m_nGJ][1] = m_y;
    m_nGJ++;

    m_t += deltaT;
    m_nTXT++;
}

void CRobot::CKData()
{
    m_CK[m_nCK%m_N][0] = accx;
    m_CK[m_nCK%m_N][1] = accy;
    m_CK[m_nCK%m_N][2] = gyrz;
    m_nCK++;
}

void CRobot::DrawCurve(float x,float y)//drawCurve
{
    // 1. 配置绘制原点和缩放比例（确保1000个数据能完整显示）
    m_YD.setX(x);                          // 曲线绘制原点X（左偏移50）
    m_YD.setY(y);                         // 曲线绘制原点Y（下偏移700）
    const float xWidth = 600;          // X轴总宽度（适配1000个数据点）
    const float yHeight = 300;          // Y轴总高度（根据角度范围调整）
    float m_kx1 = xWidth / CURVE_BUFFER_SIZE;  // X轴缩放：每个数据点的X偏移
    float m_ky1 = -yHeight / 360.0f;    // Y轴缩放（总范围360度：从-180到180）

    // 2. 绘制坐标轴（X轴：时间/数据索引，Y轴：角度）
    // 2.1 绘制X轴基线和刻度（适配1000个数据，每100个点一个刻度）
    m_p->drawLine(m_YD.x(), m_YD.y() - yHeight/2, m_YD.x() + xWidth, m_YD.y() - yHeight/2);
    int tickXInterval = CURVE_BUFFER_SIZE / 10;  // X轴刻度间隔（每100个数据点）
    for (int i = 0; i <= CURVE_BUFFER_SIZE; i += tickXInterval) {
        float x = m_YD.x() + i * m_kx1;
        float y = m_YD.y() - yHeight/2;
        m_p->drawLine(x, y, x, y - 5);  // 刻度线（向下延伸5像素）
        // 刻度值：显示对应时间（每个数据点间隔1/104秒，见Move函数deltaT）
        //float time = i * (1.0f / 104.0f);  // 数据点对应的时间（秒）
        //m_p->drawText(x - 15, y + 15, QString::asprintf("%.1f", time));  // 格式化显示
    }
    m_p->drawText(m_YD.x() + xWidth/2 - 20, m_YD.y() + 30, QString("时间(秒)"));  // X轴标签

    // 2.2 绘制Y轴基线和刻度（角度范围：-180~180度，每30度一个刻度）
    m_p->drawLine(m_YD.x(), m_YD.y(), m_YD.x(), m_YD.y() - yHeight);
    // 计算原点位置（Y=0度对应的屏幕坐标）
    float zeroY = m_YD.y() + 180 * m_ky1;
    // 绘制0度参考线（虚线）
    m_p->setPen(Qt::DotLine);
    m_p->drawLine(m_YD.x(), zeroY, m_YD.x() + xWidth, zeroY);
    m_p->setPen(Qt::SolidLine);  // 恢复实线

    for (int angle = -180; angle <= 180; angle += 30) {
        float y = m_YD.y() + (angle + 180) * m_ky1;  // 计算角度对应的Y坐标
        float x = m_YD.x();
        m_p->drawLine(x, y, x + 5, y);  // 刻度线（向右延伸5像素）
        m_p->drawText(x - 30, y + 5, QString::number(angle));  // 刻度值
    }

    // 3. 从环形缓冲区读取有效数据（按时间顺序排列）
    if (m_curveSize == 0) {
        return;  // 无数据，不绘制曲线
    }
    std::vector<float> validData1;  // 存储按时间顺序排列的有效数据
    validData1.reserve(m_curveSize);  // 预留空间，提升效率

    if (m_curveSize < CURVE_BUFFER_SIZE) {
        // 场景1：缓冲区未满（数据从0到m_curveSize-1，无循环）
        for (int i = 0; i < m_curveSize; i++) {
            validData1.push_back(m_jd_HX[i]);
        }
    } else {
        // 场景2：缓冲区已满（数据分两段：从head到末尾 + 从0到head-1）
        for (int i = m_curveHead; i < CURVE_BUFFER_SIZE; i++) {
            validData1.push_back(m_jd_HX[i]);
        }
        for (int i = 0; i < m_curveHead; i++) {
            validData1.push_back(m_jd_HX[i]);
        }
    }

    // 4. 绘制曲线（连接有效数据的相邻点）
    if (validData1.size() < 2) {
        return;  // 至少2个点才需要绘制直线
    }
    m_p->setPen(QColor(255, 0, 0));  // 曲线颜色设为红色
    for (int i = 0; i < validData1.size() - 1; i++) {
        // 当前点坐标
        float x1 = m_YD.x() + i * m_kx1;
        float y1 = m_YD.y() + (validData1[i] + 180) * m_ky1;  // 调整Y坐标计算方式
        // 下一个点坐标
        float x2 = m_YD.x() + (i + 1) * m_kx1;
        float y2 = m_YD.y() + (validData1[i + 1] + 180) * m_ky1;  // 调整Y坐标计算方式
        // 绘制两点之间的直线
        m_p->drawLine(x1, y1, x2, y2);
    }

    //下一个曲线
    std::vector<float> validData2;  // 存储按时间顺序排列的有效数据
    validData2.reserve(m_curveSize);  // 预留空间，提升效率

    if (m_curveSize < CURVE_BUFFER_SIZE) {
        // 场景1：缓冲区未满（数据从0到m_curveSize-1，无循环）
        for (int i = 0; i < m_curveSize; i++) {
            validData2.push_back(m_jd_HG[i]);
        }
    } else {
        // 场景2：缓冲区已满（数据分两段：从head到末尾 + 从0到head-1）
        for (int i = m_curveHead; i < CURVE_BUFFER_SIZE; i++) {
            validData2.push_back(m_jd_HG[i]);
        }
        for (int i = 0; i < m_curveHead; i++) {
            validData2.push_back(m_jd_HG[i]);
        }
    }

    // 4. 绘制曲线（连接有效数据的相邻点）
    if (validData2.size() < 2) {
        return;  // 至少2个点才需要绘制直线
    }
    m_p->setPen(QColor(0, 255, 0));  // 曲线颜色设为红色
    for (int i = 0; i < validData2.size() - 1; i++) {
        // 当前点坐标
        float x1 = m_YD.x() + i * m_kx1;
        float y1 = m_YD.y() + (validData2[i] + 180) * m_ky1;  // 调整Y坐标计算方式
        // 下一个点坐标
        float x2 = m_YD.x() + (i + 1) * m_kx1;
        float y2 = m_YD.y() + (validData2[i + 1] + 180) * m_ky1;  // 调整Y坐标计算方式
        // 绘制两点之间的直线
        m_p->drawLine(x1, y1, x2, y2);
    }

    //下一个曲线
    std::vector<float> validData3;  // 存储按时间顺序排列的有效数据
    validData3.reserve(m_curveSize);  // 预留空间，提升效率

    if (m_curveSize < CURVE_BUFFER_SIZE) {
        // 场景1：缓冲区未满（数据从0到m_curveSize-1，无循环）
        for (int i = 0; i < m_curveSize; i++) {
            validData3.push_back(m_jd_FY[i]);
        }
    } else {
        // 场景2：缓冲区已满（数据分两段：从head到末尾 + 从0到head-1）
        for (int i = m_curveHead; i < CURVE_BUFFER_SIZE; i++) {
            validData3.push_back(m_jd_FY[i]);
        }
        for (int i = 0; i < m_curveHead; i++) {
            validData3.push_back(m_jd_FY[i]);
        }
    }

    // 4. 绘制曲线（连接有效数据的相邻点）
    if (validData3.size() < 2) {
        return;  // 至少2个点才需要绘制直线
    }
    m_p->setPen(QColor(0, 0, 255));  // 曲线颜色设为红色
    for (int i = 0; i < validData3.size() - 1; i++) {
        // 当前点坐标
        float x1 = m_YD.x() + i * m_kx1;
        float y1 = m_YD.y() + (validData3[i] + 180) * m_ky1;  // 调整Y坐标计算方式
        // 下一个点坐标
        float x2 = m_YD.x() + (i + 1) * m_kx1;
        float y2 = m_YD.y() + (validData3[i + 1] + 180) * m_ky1;  // 调整Y坐标计算方式
        // 绘制两点之间的直线
        m_p->drawLine(x1, y1, x2, y2);
    }
    m_p->setPen(QColor(0, 0, 0));  // 恢复画笔颜色为黑色
}

void CRobot::AddToCurveBuffer(float value1,float value2,float value3)
{
    // 1. 写入当前数据到“写入位置”
    m_jd_HX[m_curveHead] = value1;
    m_jd_HG[m_curveHead] = value2;
    m_jd_FY[m_curveHead] = value3;

    // 2. 更新写入位置（循环：超过缓冲区大小后回到0）
    m_curveHead = (m_curveHead + 1) % CURVE_BUFFER_SIZE;

    // 3. 更新有效数据量（未满时增加，满后保持1000）
    if (m_curveSize < CURVE_BUFFER_SIZE) {
        m_curveSize++;
    }
}

void CRobot::AddToCurveBuffer(float value)
{
    // 1. 写入当前数据到“写入位置”
    Data_ax[m_curveHead] = value;

    // 2. 更新写入位置（循环：超过缓冲区大小后回到0）
    m_curveHead = (m_curveHead + 1) % CURVE_BUFFER_SIZE;

    // 3. 更新有效数据量（未满时增加，满后保持1000）
    if (m_curveSize < CURVE_BUFFER_SIZE) {
        m_curveSize++;
    }
}

void CRobot::DrawSignleCurve()
{
    // 1. 配置绘制原点和缩放比例（确保1000个数据能完整显示）
    m_YD.setX(300);                          // 曲线绘制原点X（左偏移50）
    m_YD.setY(350);                         // 曲线绘制原点Y（下偏移700）
    const float xAxisWidth = 600;          // X轴总宽度（适配1000个数据点）
    const float yAxisHeight = 300;          // Y轴总高度（根据加速度范围调整）
    float m_kx1 = xAxisWidth / CURVE_BUFFER_SIZE;  // X轴缩放：每个数据点的X偏移
    float m_ky1 = -yAxisHeight / 6.0f;     // Y轴缩放（负号：屏幕Y轴向下，数据Y轴向上）

    // 2. 绘制坐标轴（X轴：时间/数据索引，Y轴：加速度m_LD）
    // 2.1 绘制X轴基线和刻度（适配1000个数据，每100个点一个刻度）
    m_p->drawLine(m_YD.x(), m_YD.y() - yAxisHeight/2, m_YD.x() + xAxisWidth, m_YD.y() - yAxisHeight/2);
    int tickXInterval = CURVE_BUFFER_SIZE / 10;  // X轴刻度间隔（每100个数据点）
    for (int i = 0; i <= CURVE_BUFFER_SIZE; i += tickXInterval) {
        float x = m_YD.x() + i * m_kx1;
        float y = m_YD.y() - yAxisHeight/2;
        m_p->drawLine(x, y, x, y - 5);  // 刻度线（向下延伸5像素）
        // 刻度值：显示对应时间（每个数据点间隔1/104秒，见Move函数deltaT）
        float time = i * (1.0f / 104.0f);  // 数据点对应的时间（秒）
        m_p->drawText(x - 15, y + 15, QString::asprintf("%.1f", time));  // 格式化显示
    }
    m_p->drawText(m_YD.x() + xAxisWidth/2 - 20, m_YD.y() + 30, QString("时间(秒)"));  // X轴标签

    // 2.2 绘制Y轴基线和刻度（加速度范围：0~20 m_LD，每5个单位一个刻度）
    m_p->drawLine(m_YD.x(), m_YD.y(), m_YD.x(), m_YD.y() - yAxisHeight);
    for (int i = 0; i <= 6; i += 1) {
        float y = m_YD.y() + i * m_ky1;
        float x = m_YD.x();
        m_p->drawLine(x, y, x + 5, y);  // 刻度线（向右延伸5像素）
        m_p->drawText(x - 30, y + 5, QString::number(i-3));  // 刻度值
    }

    // 3. 从环形缓冲区读取有效数据（按时间顺序排列）
    if (m_curveSize == 0) {
        return;  // 无数据，不绘制曲线
    }
    std::vector<float> validData;  // 存储按时间顺序排列的有效数据
    validData.reserve(m_curveSize);  // 预留空间，提升效率

    if (m_curveSize < CURVE_BUFFER_SIZE) {
        // 场景1：缓冲区未满（数据从0到m_curveSize-1，无循环）
        for (int i = 0; i < m_curveSize; i++) {
            validData.push_back(Data_ax[i]);
        }
    } else {
        // 场景2：缓冲区已满（数据分两段：从head到末尾 + 从0到head-1）
        for (int i = m_curveHead; i < CURVE_BUFFER_SIZE; i++) {
            validData.push_back(Data_ax[i]);
        }
        for (int i = 0; i < m_curveHead; i++) {
            validData.push_back(Data_ax[i]);
        }
    }

    // 4. 绘制曲线（连接有效数据的相邻点）
    if (validData.size() < 2) {
        return;  // 至少2个点才需要绘制直线
    }
    m_p->setPen(QColor(255, 0, 0));  // 曲线颜色设为红色（可选）
    for (int i = 0; i < validData.size() - 1; i++) {
        // 当前点坐标
        float x1 = m_YD.x() + i * m_kx1;
        float y1 = m_YD.y() + validData[i] * m_ky1 - yAxisHeight/2;
        // 下一个点坐标
        float x2 = m_YD.x() + (i + 1) * m_kx1;
        float y2 = m_YD.y() + validData[i + 1] * m_ky1 - yAxisHeight/2;
        // 绘制两点之间的直线
        m_p->drawLine(x1, y1, x2, y2);
    }
    m_p->setPen(QColor(0, 0, 0));  // 恢复画笔颜色为黑色（不影响其他绘制）
}
