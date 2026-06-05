#ifndef DATASHOW_H
#define DATASHOW_H

#include <QWidget>
#include "serialport.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QDateTime>

namespace Ui {
class DataShow;
}

class DataShow : public QWidget
{
    Q_OBJECT

public:
    explicit DataShow(QWidget *parent = nullptr);
    ~DataShow();
    void SetTableWidget_Datas();//布局设置
    void ClearData();

    SerialPort *m_serPort;

private slots:
    void UpDateTableWidget_Datas();//更新数据

    void on_ptb_closeDatas_clicked();

    void on_ptb_saveDatas_clicked();

public slots:
    void onGetPortVar(SerialPort *port);

private:
    Ui::DataShow *ui;
};

#endif // DATASHOW_H
