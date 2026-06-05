#include "datashow.h"
#include "ui_datashow.h"

DataShow::DataShow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DataShow)
{
    ui->setupUi(this);
    SetTableWidget_Datas();
}

DataShow::~DataShow()
{
    delete ui;
}

void DataShow::SetTableWidget_Datas()
{
    // 创建一个主垂直布局
    QVBoxLayout *mainLayout = new QVBoxLayout();

    // 创建一个水平布局，用于排布按钮和 cbB_chosePort
    QHBoxLayout *buttonLayout = new QHBoxLayout();

    buttonLayout->addWidget(ui->ptb_closeDatas);
    buttonLayout->addWidget(ui->ptb_saveDatas);

    // 添加水平布局到主垂直布局中
    mainLayout->addLayout(buttonLayout);

    // 创建 QTableWidget
    ui->tableWidget_Datas = new QTableWidget(this);
    ui->tableWidget_Datas->setColumnCount(12);
    ui->tableWidget_Datas->setHorizontalHeaderLabels({"x方向加速度", "y方向加速度", "z方向加速度", "x角加速度", "y角加速度", "z角加速度", "磁力计x", "磁力计y","磁力计z","俯仰","横滚","航向"});

    // 将 QTableWidget 添加到主布局
    mainLayout->addWidget(ui->tableWidget_Datas);

    // 创建一个中央控件并应用主布局
    QWidget *centralWidget = new QWidget(this);
    centralWidget->setLayout(mainLayout);

    // 将 centralWidget 设置为主窗口的中央控件
    this->setLayout(mainLayout);
}

void DataShow::ClearData()
{
    // 1.清空表格
    ui->tableWidget_Datas->setRowCount(0);
    // 2. 清零 m_imuData 的数据
    if (m_serPort->m_imuData) {
        memset(m_serPort->m_imuData, 0, sizeof(SIMUData));
    }

    // 可选调试信息
    qDebug() << "数据已清空。";
}

void DataShow::UpDateTableWidget_Datas()
{
    // 安全检查：如果指针是空的，或者窗口没显示，就不更新，节省性能
    if (!m_serPort || this->isHidden()) return;

    int newRow = ui->tableWidget_Datas->rowCount();
    ui->tableWidget_Datas->insertRow(newRow);

    auto fToStr = [](float v) {
        return QString::number(v, 'f', 3);
    };

    // 注意：这里所有的 m_serPort. 改成了 m_serPort->
    for (int i = 0; i < 3; ++i)
        ui->tableWidget_Datas->setItem(newRow, i, new QTableWidgetItem(fToStr(m_serPort->m_imuData->acc[i])));

    for (int i = 0; i < 3; ++i)
        ui->tableWidget_Datas->setItem(newRow, 3 + i, new QTableWidgetItem(fToStr(m_serPort->m_imuData->gyr[i])));

    for (int i = 0; i < 3; ++i)
        ui->tableWidget_Datas->setItem(newRow, 6 + i, new QTableWidgetItem(fToStr(m_serPort->m_imuData->mag[i])));

    for (int i = 0; i < 3; ++i)
        ui->tableWidget_Datas->setItem(newRow, 9 + i, new QTableWidgetItem(fToStr(m_serPort->m_imuData->eul[i])));

    // 自动滚动到底部
    ui->tableWidget_Datas->scrollToBottom();
}

void DataShow::on_ptb_closeDatas_clicked()
{
    ClearData();
}

void DataShow::on_ptb_saveDatas_clicked()
{
    if (ui->tableWidget_Datas->rowCount() == 0) {
        QMessageBox::information(this, "提示", "当前无数据可保存！");
        return;
    }

    QString fileName = QFileDialog::getSaveFileName(
        this,
        "保存IMU数据",
        QString("IMU_Data_%1.txt").arg(QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss")),
        "文本文件 (*.txt);;所有文件 (*)");

    if (fileName.isEmpty()) {
        return; // 用户取消保存
    }

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "错误", "无法打开文件进行写入！");
        return;
    }

    QTextStream out(&file);

    // 可选：写入表头
    out << "ax\tay\taz\tgx\tgy\tgz\tmx\tmy\tmz\t俯仰\t横滚\t航向\n";

    for (int row = 0; row < ui->tableWidget_Datas->rowCount(); ++row) {
        QStringList rowData;
        for (int col = 0; col < ui->tableWidget_Datas->columnCount(); ++col) {
            QTableWidgetItem *item = ui->tableWidget_Datas->item(row, col);
            rowData << (item ? item->text() : "0.000");
        }
        out << rowData.join("\t") << "\n";
    }

    file.close();
    QMessageBox::information(this, "保存成功", QString("数据已保存到：\n%1").arg(fileName));
}

void DataShow::onGetPortVar(SerialPort *port)
{
    this->m_serPort = port;

    // 收到指针后，立刻连接信号：串口有数据 -> 这里就更新表格
    connect(m_serPort, &SerialPort::imuDataUpdated, this, &DataShow::UpDateTableWidget_Datas);
}
