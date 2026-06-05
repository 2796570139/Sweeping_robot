/********************************************************************************
** Form generated from reading UI file 'datashow.ui'
**
** Created by: Qt User Interface Compiler version 6.5.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DATASHOW_H
#define UI_DATASHOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_DataShow
{
public:
    QWidget *layoutWidget_2;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *ptb_saveDatas;
    QPushButton *ptb_closeDatas;
    QTableWidget *tableWidget_Datas;

    void setupUi(QWidget *DataShow)
    {
        if (DataShow->objectName().isEmpty())
            DataShow->setObjectName("DataShow");
        DataShow->resize(975, 627);
        layoutWidget_2 = new QWidget(DataShow);
        layoutWidget_2->setObjectName("layoutWidget_2");
        layoutWidget_2->setGeometry(QRect(10, 0, 195, 30));
        horizontalLayout_2 = new QHBoxLayout(layoutWidget_2);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        ptb_saveDatas = new QPushButton(layoutWidget_2);
        ptb_saveDatas->setObjectName("ptb_saveDatas");

        horizontalLayout_2->addWidget(ptb_saveDatas);

        ptb_closeDatas = new QPushButton(layoutWidget_2);
        ptb_closeDatas->setObjectName("ptb_closeDatas");

        horizontalLayout_2->addWidget(ptb_closeDatas);

        tableWidget_Datas = new QTableWidget(DataShow);
        tableWidget_Datas->setObjectName("tableWidget_Datas");
        tableWidget_Datas->setGeometry(QRect(10, 40, 791, 481));

        retranslateUi(DataShow);

        QMetaObject::connectSlotsByName(DataShow);
    } // setupUi

    void retranslateUi(QWidget *DataShow)
    {
        DataShow->setWindowTitle(QCoreApplication::translate("DataShow", "Form", nullptr));
        ptb_saveDatas->setText(QCoreApplication::translate("DataShow", "\344\277\235\345\255\230\346\225\260\346\215\256", nullptr));
        ptb_closeDatas->setText(QCoreApplication::translate("DataShow", "\346\270\205\351\231\244\346\225\260\346\215\256", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DataShow: public Ui_DataShow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DATASHOW_H
