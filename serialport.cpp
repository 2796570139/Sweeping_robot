#include "serialport.h"

SerialPort::SerialPort()
{
    m_serialPort = new QSerialPort(this);  // ← 在构造函数中创建 serialPort 对象
    m_imuData = new SIMUData;  // ← 在构造函数中创建 serialPort 对象
}

void SerialPort::InitialPortBit()
{
    m_serialPort->setBaudRate(QSerialPort::Baud115200);
    m_serialPort->setDataBits(QSerialPort::Data8);
    m_serialPort->setParity(QSerialPort::NoParity);
    m_serialPort->setStopBits(QSerialPort::OneStop);
    m_serialPort->setFlowControl(QSerialPort::NoFlowControl);
    connect(m_serialPort, &QSerialPort::readyRead, this, &SerialPort::onDataReceived);
}

bool SerialPort::checkPacket(const QByteArray &packet)
{
    if (packet.size() != sizeof(SMsgReportFuseData))
        return false;

    quint8 sum = 0;
    for (int i = 0; i < packet.size() - 1; ++i) {
        sum += static_cast<quint8>(packet[i]);
    }

    quint8 checksum = static_cast<quint8>(packet[packet.size() - 1]);

    // 打印调试
    quint16 head = *reinterpret_cast<const quint16*>(packet.constData());
    qDebug() << QString("包头: 0x%1 校验和计算: 0x%2 校验和包内: 0x%3")
                    .arg(head, 4, 16, QChar('0'))
                    .arg(sum, 2, 16, QChar('0'))
                    .arg(checksum, 2, 16, QChar('0'));

    return sum == checksum;
}

void SerialPort::onDataReceived()
{
    QByteArray data = m_serialPort->readAll();
    m_buffer.append(data);
    // qDebug() << "接收数据长度:" << data.size() << "缓冲区大小:" << m_buffer.size();

    const int packetSize = sizeof(SMsgReportFuseData);

    // 包头字节序是 0xAAEF，但因为是小端，数据流中顺序是 EF AA
    const QByteArray packetHeader("\xEF\xAA", 2);

    while (m_buffer.size() >= packetSize){
        int index = m_buffer.indexOf(packetHeader);
        if (index == -1) {
            m_buffer.clear();  // 找不到包头，清空缓存
            return;
        }
        if (index > 0) {
            m_buffer.remove(0, index);  // 去掉无用数据
        }
        if (m_buffer.size() < packetSize) {
            // 不够一个包，等待更多数据
            return;
        }

        QByteArray packet = m_buffer.left(packetSize);
        // 解析数据包
        SMsgReportFuseData msg;
        memcpy(&msg, packet.constData(), packetSize);

        // 把数据复制到成员变量 m_imuData
        for (int i = 0; i < 3; ++i) {
            m_imuData->acc[i] = msg.imu_data.acc[i];
            m_imuData->gyr[i] = msg.imu_data.gyr[i];
            m_imuData->mag[i] = msg.imu_data.mag[i];
            m_imuData->eul[i] = msg.imu_data.eul[i];
        }
        // qDebug() << QString("acc: [%1, %2, %3], gyr: [%4, %5, %6], mag: [%7, %8, %9], eul: [%10, %11, %12]")
        //     .arg(m_imuData->acc[0], 0, 'f', 3)
        //     .arg(m_imuData->acc[1], 0, 'f', 3)
        //     .arg(m_imuData->acc[2], 0, 'f', 3)
        //     .arg(m_imuData->gyr[0], 0, 'f', 3)
        //     .arg(m_imuData->gyr[1], 0, 'f', 3)
        //     .arg(m_imuData->gyr[2], 0, 'f', 3)
        //     .arg(m_imuData->mag[0], 0, 'f', 3)
        //     .arg(m_imuData->mag[1], 0, 'f', 3)
        //     .arg(m_imuData->mag[2], 0, 'f', 3)
        //     .arg(m_imuData->eul[0], 0, 'f', 3)
        //     .arg(m_imuData->eul[1], 0, 'f', 3)
        //     .arg(m_imuData->eul[2], 0, 'f', 3);


        m_buffer.remove(0, packetSize);  // 移除已处理数据
    }


    emit imuDataUpdated();

}
