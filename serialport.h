#ifndef SERIALPORT_H
#define SERIALPORT_H

#include <QSerialPort>
#include <QSerialPortInfo>
#include <QDebug>
#include <QByteArray>
#include <QSerialPort>

// 1字节对齐结构体定义
#pragma pack(1)
struct SIMUData {
    float acc[3];   // ax, ay, az
    float gyr[3];   // gx, gy, gz
    float mag[3];   // mx, my, mz
    float eul[3];   // 欧拉角，pitch roll yaw
};

struct SProHead {
    uint16_t head;  // 0xAAEF 固定包头
    uint8_t cmd;    // 命令字
    uint16_t len;   // 数据长度
};

struct SMsgReportFuseData {
    SProHead head;
    SIMUData imu_data;
    uint8_t checksum;
};
#pragma pack()


class SerialPort : public QObject
{
    Q_OBJECT
public:
    SerialPort();
    void InitialPortBit();
    bool checkPacket(const QByteArray &packet);

    QSerialPort *m_serialPort;
    QByteArray m_buffer;
    SIMUData *m_imuData;

signals:
    void imuDataUpdated();

private slots:
    void onDataReceived();

};

#endif // SERIALPORT_H
