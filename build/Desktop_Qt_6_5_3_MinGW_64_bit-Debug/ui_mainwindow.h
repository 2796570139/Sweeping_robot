/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.5.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCharts/QChartView>
#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "carpaintwidget.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout;
    QComboBox *cbB_chosePort;
    QPushButton *ptb_openPort;
    QPushButton *ptb_closePort;
    QPushButton *ptb_StartTime;
    QPushButton *ptb_SelectText;
    QPushButton *ptb_reStart;
    QPushButton *ptb_Change;
    QPushButton *ptb_dataShow;
    QHBoxLayout *horizontalLayout_2;
    QWidget *leftWidget;
    QVBoxLayout *verticalLayout_4;
    CarPaintWidget *carWidget;
    QLabel *label_6;
    QChartView *chartWidget;
    QWidget *midWidget;
    QVBoxLayout *verticalLayout;
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *horizontalLayout_3;
    QLabel *Label;
    QLabel *label_7;
    QHBoxLayout *horizontalLayout_4;
    QLabel *xLabel;
    QLabel *label_m_x;
    QHBoxLayout *horizontalLayout_5;
    QLabel *yLabel;
    QLabel *label_m_y;
    QHBoxLayout *horizontalLayout_6;
    QPushButton *ptb_CurAX;
    QLabel *label;
    QHBoxLayout *horizontalLayout_7;
    QLabel *m_axLabel;
    QLabel *label_3;
    QHBoxLayout *horizontalLayout_8;
    QLabel *ayLabel;
    QLabel *label_2;
    QHBoxLayout *horizontalLayout_9;
    QLabel *m_ayLabel;
    QLabel *label_9;
    QHBoxLayout *horizontalLayout_10;
    QLabel *xLabel_2;
    QLabel *label_5;
    QHBoxLayout *horizontalLayout_11;
    QLabel *yLabel_2;
    QLabel *label_8;
    QHBoxLayout *horizontalLayout_12;
    QPushButton *ptb_CurV;
    QLabel *label_m_v;
    QHBoxLayout *horizontalLayout_13;
    QPushButton *ptb_CurYAW;
    QLabel *label_4;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1079, 876);
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(MainWindow->sizePolicy().hasHeightForWidth());
        MainWindow->setSizePolicy(sizePolicy);
        MainWindow->setMinimumSize(QSize(800, 600));
        MainWindow->setLayoutDirection(Qt::LeftToRight);
        MainWindow->setStyleSheet(QString::fromUtf8("/* \347\252\227\345\217\243\350\203\214\346\231\257\357\274\210\345\256\214\345\205\250\344\270\215\345\217\230\357\274\211 */\n"
"QMainWindow {\n"
"    background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #f5f7fa, stop:1 #e6e9ef);\n"
"}\n"
"/* \346\214\211\351\222\256\346\240\267\345\274\217\357\274\210\345\256\214\345\205\250\344\270\215\345\217\230\357\274\211 */\n"
"QPushButton {\n"
"    background-color: #409EFF;\n"
"    color: white;\n"
"    border-radius: 4px;\n"
"    border: none;\n"
"    padding: 6px 12px;\n"
"    font-size: 12px;\n"
"}\n"
"QPushButton:hover {background-color: #66b1ff;}\n"
"QPushButton:pressed {background-color: #337ecc;}\n"
"/* \345\210\206\347\273\204\346\241\206\357\274\210\344\273\205\350\260\203\345\244\247\346\240\207\351\242\230\345\255\227\344\275\223\357\274\214\345\205\266\344\273\226\344\270\215\345\217\230\357\274\211 */\n"
"QGroupBox {\n"
"    font-weight: bold;\n"
"    color: #303133;\n"
"    border: 1px solid #dcdfe6;\n"
"    border-radius: 4px;\n"
"    margin-top"
                        ": 10px;\n"
"    padding: 10px;\n"
"    font-size: 14pt; /* \346\226\260\345\242\236\357\274\232\350\260\203\345\244\247\345\210\206\347\273\204\346\241\206\346\240\207\351\242\230\345\255\227\344\275\223 */\n"
"}\n"
"/* \347\247\273\345\212\250\347\212\266\346\200\201\346\240\207\347\255\276\357\274\210\346\240\270\345\277\203\346\224\276\345\244\247+\345\215\240\346\273\241\346\241\206 + \345\216\273\346\216\211\350\276\271\346\241\206\357\274\211 */\n"
"QLabel#label_6 {\n"
"    color: #F56C6C;\n"
"    font: bold 36pt \"Microsoft YaHei UI\"; /* 22pt\342\206\22236pt\357\274\214\345\212\240bold\346\233\264\351\245\261\346\273\241 */\n"
"    text-align: center; /* \346\226\207\345\255\227\345\261\205\344\270\255 */\n"
"    vertical-align: middle; /* \345\236\202\347\233\264\345\261\205\344\270\255 */\n"
"    padding: 0; /* \345\216\273\346\216\211\344\270\212\344\270\213padding\357\274\214\350\256\251\346\226\207\345\255\227\345\215\240\346\273\241\345\236\202\347\233\264\347\251\272\351\227\264 */\n"
"    margi"
                        "n: 0;\n"
"    width: 100%; /* \346\260\264\345\271\263\345\215\240\346\273\241 */\n"
"    height: 100%; /* \345\236\202\347\233\264\345\215\240\346\273\241 */\n"
"    border: none; /* \346\226\260\345\242\236\357\274\232\345\274\272\345\210\266\345\216\273\346\216\211\346\211\200\346\234\211\350\276\271\346\241\206 */\n"
"    /* \345\274\272\345\210\266\346\226\207\345\255\227\350\207\252\351\200\202\345\272\224\345\256\271\345\231\250\357\274\210\345\217\257\351\200\211\357\274\214\351\230\262\346\255\242\346\226\207\345\255\227\346\272\242\345\207\272\357\274\211 */\n"
"    qproperty-wordWrap: true;\n"
"}\n"
"/* \345\217\202\346\225\260\346\240\207\347\255\276\357\274\210\346\240\270\345\277\203\346\224\276\345\244\247+\345\215\240\346\273\241\345\215\225\345\205\203\346\240\274\357\274\211 */\n"
"QLabel[objectName^=\"label_\"], QLabel#label_m_x, QLabel#label_m_y {\n"
"    font: bold 18pt \"Microsoft YaHei UI\"; /* 12pt\342\206\22218pt\357\274\214\345\212\240bold\346\233\264\351\206\222\347\233\256 */\n"
"  "
                        "  text-align: center; /* \346\226\207\345\255\227\345\261\205\344\270\255\357\274\214\345\215\240\346\273\241\345\215\225\345\205\203\346\240\274\350\247\206\350\247\211 */\n"
"    vertical-align: middle;\n"
"    padding: 0; /* \345\216\273\346\216\211\345\206\205\350\276\271\350\267\235 */\n"
"    margin: 0;\n"
"    width: 100%; /* \346\260\264\345\271\263\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"    height: 100%; /* \345\236\202\347\233\264\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"    /* \345\274\272\345\210\266\346\226\207\345\255\227\350\207\252\351\200\202\345\272\224\357\274\210\345\217\257\351\200\211\357\274\211 */\n"
"    qproperty-wordWrap: true;\n"
"}\n"
"/* \346\225\260\346\215\256\346\230\276\347\244\272*/\n"
"#groupBox {\n"
"    border: 1px solid #dcdfe6;\n"
"    border-radius: 4px;\n"
"    background-color: white;\n"
"    padding: 5px;\n"
"}"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout_2 = new QVBoxLayout(centralwidget);
        verticalLayout_2->setSpacing(15);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(10, 10, 10, 10);
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(10);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(5, 5, 5, 5);
        cbB_chosePort = new QComboBox(centralwidget);
        cbB_chosePort->setObjectName("cbB_chosePort");

        horizontalLayout->addWidget(cbB_chosePort);

        ptb_openPort = new QPushButton(centralwidget);
        ptb_openPort->setObjectName("ptb_openPort");

        horizontalLayout->addWidget(ptb_openPort);

        ptb_closePort = new QPushButton(centralwidget);
        ptb_closePort->setObjectName("ptb_closePort");

        horizontalLayout->addWidget(ptb_closePort);

        ptb_StartTime = new QPushButton(centralwidget);
        ptb_StartTime->setObjectName("ptb_StartTime");

        horizontalLayout->addWidget(ptb_StartTime);

        ptb_SelectText = new QPushButton(centralwidget);
        ptb_SelectText->setObjectName("ptb_SelectText");

        horizontalLayout->addWidget(ptb_SelectText);

        ptb_reStart = new QPushButton(centralwidget);
        ptb_reStart->setObjectName("ptb_reStart");

        horizontalLayout->addWidget(ptb_reStart);

        ptb_Change = new QPushButton(centralwidget);
        ptb_Change->setObjectName("ptb_Change");

        horizontalLayout->addWidget(ptb_Change);

        ptb_dataShow = new QPushButton(centralwidget);
        ptb_dataShow->setObjectName("ptb_dataShow");

        horizontalLayout->addWidget(ptb_dataShow);


        verticalLayout_2->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        leftWidget = new QWidget(centralwidget);
        leftWidget->setObjectName("leftWidget");
        sizePolicy.setHeightForWidth(leftWidget->sizePolicy().hasHeightForWidth());
        leftWidget->setSizePolicy(sizePolicy);
        verticalLayout_4 = new QVBoxLayout(leftWidget);
        verticalLayout_4->setSpacing(5);
        verticalLayout_4->setObjectName("verticalLayout_4");
        verticalLayout_4->setContentsMargins(5, 5, 5, 5);
        carWidget = new CarPaintWidget(leftWidget);
        carWidget->setObjectName("carWidget");
        sizePolicy.setHeightForWidth(carWidget->sizePolicy().hasHeightForWidth());
        carWidget->setSizePolicy(sizePolicy);
        carWidget->setMinimumSize(QSize(300, 200));
        carWidget->setStyleSheet(QString::fromUtf8("border: 1px solid #dcdfe6;\n"
"    border-radius: 4px;\n"
"    background-color: white;\n"
"    padding: 5px;"));
        label_6 = new QLabel(carWidget);
        label_6->setObjectName("label_6");
        label_6->setGeometry(QRect(480, 10, 181, 61));
        QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::Expanding);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(label_6->sizePolicy().hasHeightForWidth());
        label_6->setSizePolicy(sizePolicy1);
        label_6->setStyleSheet(QString::fromUtf8("color: rgb(255, 0, 0);\n"
"font: 25pt \"Microsoft YaHei UI\";\n"
"border:none;"));

        verticalLayout_4->addWidget(carWidget);

        chartWidget = new QChartView(leftWidget);
        chartWidget->setObjectName("chartWidget");
        sizePolicy.setHeightForWidth(chartWidget->sizePolicy().hasHeightForWidth());
        chartWidget->setSizePolicy(sizePolicy);
        chartWidget->setMinimumSize(QSize(300, 200));
        chartWidget->setStyleSheet(QString::fromUtf8("border: 1px solid #dcdfe6;\n"
"    border-radius: 4px;\n"
"    background-color: white;\n"
"    padding: 5px;"));

        verticalLayout_4->addWidget(chartWidget);


        horizontalLayout_2->addWidget(leftWidget);

        midWidget = new QWidget(centralwidget);
        midWidget->setObjectName("midWidget");
        sizePolicy.setHeightForWidth(midWidget->sizePolicy().hasHeightForWidth());
        midWidget->setSizePolicy(sizePolicy);
        verticalLayout = new QVBoxLayout(midWidget);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setObjectName("verticalLayout_3");
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        Label = new QLabel(midWidget);
        Label->setObjectName("Label");
        QSizePolicy sizePolicy2(QSizePolicy::Expanding, QSizePolicy::Preferred);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(Label->sizePolicy().hasHeightForWidth());
        Label->setSizePolicy(sizePolicy2);
        Label->setStyleSheet(QString::fromUtf8("font: bold 18pt \"Microsoft YaHei UI\"; /* 12pt\342\206\22218pt\357\274\214\345\212\240bold\346\233\264\351\206\222\347\233\256 */\n"
"    text-align: center; /* \346\226\207\345\255\227\345\261\205\344\270\255\357\274\214\345\215\240\346\273\241\345\215\225\345\205\203\346\240\274\350\247\206\350\247\211 */\n"
"    vertical-align: middle;\n"
"    padding: 0; /* \345\216\273\346\216\211\345\206\205\350\276\271\350\267\235 */\n"
"    margin: 0;\n"
"    width: 100%; /* \346\260\264\345\271\263\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"    height: 100%; /* \345\236\202\347\233\264\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"    /* \345\274\272\345\210\266\346\226\207\345\255\227\350\207\252\351\200\202\345\272\224\357\274\210\345\217\257\351\200\211\357\274\211 */\n"
"    qproperty-wordWrap: true;"));
        Label->setAlignment(Qt::AlignCenter);

        horizontalLayout_3->addWidget(Label);

        label_7 = new QLabel(midWidget);
        label_7->setObjectName("label_7");
        sizePolicy2.setHeightForWidth(label_7->sizePolicy().hasHeightForWidth());
        label_7->setSizePolicy(sizePolicy2);
        label_7->setAlignment(Qt::AlignCenter);

        horizontalLayout_3->addWidget(label_7);


        verticalLayout_3->addLayout(horizontalLayout_3);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        xLabel = new QLabel(midWidget);
        xLabel->setObjectName("xLabel");
        sizePolicy2.setHeightForWidth(xLabel->sizePolicy().hasHeightForWidth());
        xLabel->setSizePolicy(sizePolicy2);
        xLabel->setStyleSheet(QString::fromUtf8("font: bold 18pt \"Microsoft YaHei UI\"; /* 12pt\342\206\22218pt\357\274\214\345\212\240bold\346\233\264\351\206\222\347\233\256 */\n"
"    text-align: center; /* \346\226\207\345\255\227\345\261\205\344\270\255\357\274\214\345\215\240\346\273\241\345\215\225\345\205\203\346\240\274\350\247\206\350\247\211 */\n"
"    vertical-align: middle;\n"
"    padding: 0; /* \345\216\273\346\216\211\345\206\205\350\276\271\350\267\235 */\n"
"    margin: 0;\n"
"    width: 100%; /* \346\260\264\345\271\263\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"    height: 100%; /* \345\236\202\347\233\264\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"    /* \345\274\272\345\210\266\346\226\207\345\255\227\350\207\252\351\200\202\345\272\224\357\274\210\345\217\257\351\200\211\357\274\211 */\n"
"    qproperty-wordWrap: true;"));
        xLabel->setAlignment(Qt::AlignCenter);

        horizontalLayout_4->addWidget(xLabel);

        label_m_x = new QLabel(midWidget);
        label_m_x->setObjectName("label_m_x");
        sizePolicy2.setHeightForWidth(label_m_x->sizePolicy().hasHeightForWidth());
        label_m_x->setSizePolicy(sizePolicy2);
        label_m_x->setAlignment(Qt::AlignCenter);

        horizontalLayout_4->addWidget(label_m_x);


        verticalLayout_3->addLayout(horizontalLayout_4);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        yLabel = new QLabel(midWidget);
        yLabel->setObjectName("yLabel");
        sizePolicy2.setHeightForWidth(yLabel->sizePolicy().hasHeightForWidth());
        yLabel->setSizePolicy(sizePolicy2);
        yLabel->setStyleSheet(QString::fromUtf8("font: bold 18pt \"Microsoft YaHei UI\"; /* 12pt\342\206\22218pt\357\274\214\345\212\240bold\346\233\264\351\206\222\347\233\256 */\n"
"    text-align: center; /* \346\226\207\345\255\227\345\261\205\344\270\255\357\274\214\345\215\240\346\273\241\345\215\225\345\205\203\346\240\274\350\247\206\350\247\211 */\n"
"    vertical-align: middle;\n"
"    padding: 0; /* \345\216\273\346\216\211\345\206\205\350\276\271\350\267\235 */\n"
"    margin: 0;\n"
"    width: 100%; /* \346\260\264\345\271\263\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"    height: 100%; /* \345\236\202\347\233\264\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"    /* \345\274\272\345\210\266\346\226\207\345\255\227\350\207\252\351\200\202\345\272\224\357\274\210\345\217\257\351\200\211\357\274\211 */\n"
"    qproperty-wordWrap: true;"));
        yLabel->setAlignment(Qt::AlignCenter);

        horizontalLayout_5->addWidget(yLabel);

        label_m_y = new QLabel(midWidget);
        label_m_y->setObjectName("label_m_y");
        sizePolicy2.setHeightForWidth(label_m_y->sizePolicy().hasHeightForWidth());
        label_m_y->setSizePolicy(sizePolicy2);
        label_m_y->setAlignment(Qt::AlignCenter);

        horizontalLayout_5->addWidget(label_m_y);


        verticalLayout_3->addLayout(horizontalLayout_5);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setSpacing(0);
        horizontalLayout_6->setObjectName("horizontalLayout_6");
        ptb_CurAX = new QPushButton(midWidget);
        ptb_CurAX->setObjectName("ptb_CurAX");
        sizePolicy.setHeightForWidth(ptb_CurAX->sizePolicy().hasHeightForWidth());
        ptb_CurAX->setSizePolicy(sizePolicy);
        ptb_CurAX->setStyleSheet(QString::fromUtf8("font: bold 18pt \"Microsoft YaHei UI\"; /* 12pt\342\206\22218pt\357\274\214\345\212\240bold\346\233\264\351\206\222\347\233\256 */\n"
"text-align: center; /* \346\226\207\345\255\227\345\261\205\344\270\255\357\274\214\345\215\240\346\273\241\345\215\225\345\205\203\346\240\274\350\247\206\350\247\211 */\n"
"vertical-align: middle;\n"
"padding: 0; /* \345\216\273\346\216\211\345\206\205\350\276\271\350\267\235 */\n"
"margin: 0;\n"
"width: 100%; /* \346\260\264\345\271\263\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"background:none;\n"
"color:black;\n"
"border-radius: 0px;"));

        horizontalLayout_6->addWidget(ptb_CurAX);

        label = new QLabel(midWidget);
        label->setObjectName("label");
        sizePolicy2.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy2);
        label->setStyleSheet(QString::fromUtf8("font: bold 18pt \"Microsoft YaHei UI\"; /* 12pt\342\206\22218pt\357\274\214\345\212\240bold\346\233\264\351\206\222\347\233\256 */\n"
"    text-align: center; /* \346\226\207\345\255\227\345\261\205\344\270\255\357\274\214\345\215\240\346\273\241\345\215\225\345\205\203\346\240\274\350\247\206\350\247\211 */\n"
"    vertical-align: middle;\n"
"    padding: 0; /* \345\216\273\346\216\211\345\206\205\350\276\271\350\267\235 */\n"
"    margin: 0;\n"
"    width: 100%; /* \346\260\264\345\271\263\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"    height: 100%; /* \345\236\202\347\233\264\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"    /* \345\274\272\345\210\266\346\226\207\345\255\227\350\207\252\351\200\202\345\272\224\357\274\210\345\217\257\351\200\211\357\274\211 */\n"
"    qproperty-wordWrap: true;"));
        label->setAlignment(Qt::AlignCenter);

        horizontalLayout_6->addWidget(label);


        verticalLayout_3->addLayout(horizontalLayout_6);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName("horizontalLayout_7");
        m_axLabel = new QLabel(midWidget);
        m_axLabel->setObjectName("m_axLabel");
        sizePolicy2.setHeightForWidth(m_axLabel->sizePolicy().hasHeightForWidth());
        m_axLabel->setSizePolicy(sizePolicy2);
        m_axLabel->setStyleSheet(QString::fromUtf8("font: bold 18pt \"Microsoft YaHei UI\"; /* 12pt\342\206\22218pt\357\274\214\345\212\240bold\346\233\264\351\206\222\347\233\256 */\n"
"    text-align: center; /* \346\226\207\345\255\227\345\261\205\344\270\255\357\274\214\345\215\240\346\273\241\345\215\225\345\205\203\346\240\274\350\247\206\350\247\211 */\n"
"    vertical-align: middle;\n"
"    padding: 0; /* \345\216\273\346\216\211\345\206\205\350\276\271\350\267\235 */\n"
"    margin: 0;\n"
"    width: 100%; /* \346\260\264\345\271\263\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"    height: 100%; /* \345\236\202\347\233\264\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"    /* \345\274\272\345\210\266\346\226\207\345\255\227\350\207\252\351\200\202\345\272\224\357\274\210\345\217\257\351\200\211\357\274\211 */\n"
"    qproperty-wordWrap: true;"));
        m_axLabel->setAlignment(Qt::AlignCenter);

        horizontalLayout_7->addWidget(m_axLabel);

        label_3 = new QLabel(midWidget);
        label_3->setObjectName("label_3");
        sizePolicy2.setHeightForWidth(label_3->sizePolicy().hasHeightForWidth());
        label_3->setSizePolicy(sizePolicy2);
        label_3->setAlignment(Qt::AlignCenter);

        horizontalLayout_7->addWidget(label_3);


        verticalLayout_3->addLayout(horizontalLayout_7);

        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setObjectName("horizontalLayout_8");
        ayLabel = new QLabel(midWidget);
        ayLabel->setObjectName("ayLabel");
        sizePolicy2.setHeightForWidth(ayLabel->sizePolicy().hasHeightForWidth());
        ayLabel->setSizePolicy(sizePolicy2);
        ayLabel->setStyleSheet(QString::fromUtf8("font: bold 18pt \"Microsoft YaHei UI\"; /* 12pt\342\206\22218pt\357\274\214\345\212\240bold\346\233\264\351\206\222\347\233\256 */\n"
"    text-align: center; /* \346\226\207\345\255\227\345\261\205\344\270\255\357\274\214\345\215\240\346\273\241\345\215\225\345\205\203\346\240\274\350\247\206\350\247\211 */\n"
"    vertical-align: middle;\n"
"    padding: 0; /* \345\216\273\346\216\211\345\206\205\350\276\271\350\267\235 */\n"
"    margin: 0;\n"
"    width: 100%; /* \346\260\264\345\271\263\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"    height: 100%; /* \345\236\202\347\233\264\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"    /* \345\274\272\345\210\266\346\226\207\345\255\227\350\207\252\351\200\202\345\272\224\357\274\210\345\217\257\351\200\211\357\274\211 */\n"
"    qproperty-wordWrap: true;"));
        ayLabel->setAlignment(Qt::AlignCenter);

        horizontalLayout_8->addWidget(ayLabel);

        label_2 = new QLabel(midWidget);
        label_2->setObjectName("label_2");
        sizePolicy2.setHeightForWidth(label_2->sizePolicy().hasHeightForWidth());
        label_2->setSizePolicy(sizePolicy2);
        label_2->setAlignment(Qt::AlignCenter);

        horizontalLayout_8->addWidget(label_2);


        verticalLayout_3->addLayout(horizontalLayout_8);

        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setObjectName("horizontalLayout_9");
        m_ayLabel = new QLabel(midWidget);
        m_ayLabel->setObjectName("m_ayLabel");
        sizePolicy2.setHeightForWidth(m_ayLabel->sizePolicy().hasHeightForWidth());
        m_ayLabel->setSizePolicy(sizePolicy2);
        m_ayLabel->setStyleSheet(QString::fromUtf8("font: bold 18pt \"Microsoft YaHei UI\"; /* 12pt\342\206\22218pt\357\274\214\345\212\240bold\346\233\264\351\206\222\347\233\256 */\n"
"    text-align: center; /* \346\226\207\345\255\227\345\261\205\344\270\255\357\274\214\345\215\240\346\273\241\345\215\225\345\205\203\346\240\274\350\247\206\350\247\211 */\n"
"    vertical-align: middle;\n"
"    padding: 0; /* \345\216\273\346\216\211\345\206\205\350\276\271\350\267\235 */\n"
"    margin: 0;\n"
"    width: 100%; /* \346\260\264\345\271\263\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"    height: 100%; /* \345\236\202\347\233\264\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"    /* \345\274\272\345\210\266\346\226\207\345\255\227\350\207\252\351\200\202\345\272\224\357\274\210\345\217\257\351\200\211\357\274\211 */\n"
"    qproperty-wordWrap: true;"));
        m_ayLabel->setAlignment(Qt::AlignCenter);

        horizontalLayout_9->addWidget(m_ayLabel);

        label_9 = new QLabel(midWidget);
        label_9->setObjectName("label_9");
        sizePolicy2.setHeightForWidth(label_9->sizePolicy().hasHeightForWidth());
        label_9->setSizePolicy(sizePolicy2);
        label_9->setAlignment(Qt::AlignCenter);

        horizontalLayout_9->addWidget(label_9);


        verticalLayout_3->addLayout(horizontalLayout_9);

        horizontalLayout_10 = new QHBoxLayout();
        horizontalLayout_10->setObjectName("horizontalLayout_10");
        xLabel_2 = new QLabel(midWidget);
        xLabel_2->setObjectName("xLabel_2");
        sizePolicy2.setHeightForWidth(xLabel_2->sizePolicy().hasHeightForWidth());
        xLabel_2->setSizePolicy(sizePolicy2);
        xLabel_2->setStyleSheet(QString::fromUtf8("font: bold 18pt \"Microsoft YaHei UI\"; /* 12pt\342\206\22218pt\357\274\214\345\212\240bold\346\233\264\351\206\222\347\233\256 */\n"
"    text-align: center; /* \346\226\207\345\255\227\345\261\205\344\270\255\357\274\214\345\215\240\346\273\241\345\215\225\345\205\203\346\240\274\350\247\206\350\247\211 */\n"
"    vertical-align: middle;\n"
"    padding: 0; /* \345\216\273\346\216\211\345\206\205\350\276\271\350\267\235 */\n"
"    margin: 0;\n"
"    width: 100%; /* \346\260\264\345\271\263\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"    height: 100%; /* \345\236\202\347\233\264\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"    /* \345\274\272\345\210\266\346\226\207\345\255\227\350\207\252\351\200\202\345\272\224\357\274\210\345\217\257\351\200\211\357\274\211 */\n"
"    qproperty-wordWrap: true;"));
        xLabel_2->setAlignment(Qt::AlignCenter);

        horizontalLayout_10->addWidget(xLabel_2);

        label_5 = new QLabel(midWidget);
        label_5->setObjectName("label_5");
        sizePolicy2.setHeightForWidth(label_5->sizePolicy().hasHeightForWidth());
        label_5->setSizePolicy(sizePolicy2);
        label_5->setAlignment(Qt::AlignCenter);

        horizontalLayout_10->addWidget(label_5);

        horizontalLayout_10->setStretch(0, 1);
        horizontalLayout_10->setStretch(1, 1);

        verticalLayout_3->addLayout(horizontalLayout_10);

        horizontalLayout_11 = new QHBoxLayout();
        horizontalLayout_11->setObjectName("horizontalLayout_11");
        yLabel_2 = new QLabel(midWidget);
        yLabel_2->setObjectName("yLabel_2");
        sizePolicy2.setHeightForWidth(yLabel_2->sizePolicy().hasHeightForWidth());
        yLabel_2->setSizePolicy(sizePolicy2);
        yLabel_2->setStyleSheet(QString::fromUtf8("font: bold 18pt \"Microsoft YaHei UI\"; /* 12pt\342\206\22218pt\357\274\214\345\212\240bold\346\233\264\351\206\222\347\233\256 */\n"
"    text-align: center; /* \346\226\207\345\255\227\345\261\205\344\270\255\357\274\214\345\215\240\346\273\241\345\215\225\345\205\203\346\240\274\350\247\206\350\247\211 */\n"
"    vertical-align: middle;\n"
"    padding: 0; /* \345\216\273\346\216\211\345\206\205\350\276\271\350\267\235 */\n"
"    margin: 0;\n"
"    width: 100%; /* \346\260\264\345\271\263\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"    height: 100%; /* \345\236\202\347\233\264\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"    /* \345\274\272\345\210\266\346\226\207\345\255\227\350\207\252\351\200\202\345\272\224\357\274\210\345\217\257\351\200\211\357\274\211 */\n"
"    qproperty-wordWrap: true;"));
        yLabel_2->setAlignment(Qt::AlignCenter);

        horizontalLayout_11->addWidget(yLabel_2);

        label_8 = new QLabel(midWidget);
        label_8->setObjectName("label_8");
        sizePolicy2.setHeightForWidth(label_8->sizePolicy().hasHeightForWidth());
        label_8->setSizePolicy(sizePolicy2);
        label_8->setAlignment(Qt::AlignCenter);

        horizontalLayout_11->addWidget(label_8);


        verticalLayout_3->addLayout(horizontalLayout_11);

        horizontalLayout_12 = new QHBoxLayout();
        horizontalLayout_12->setSpacing(0);
        horizontalLayout_12->setObjectName("horizontalLayout_12");
        ptb_CurV = new QPushButton(midWidget);
        ptb_CurV->setObjectName("ptb_CurV");
        sizePolicy.setHeightForWidth(ptb_CurV->sizePolicy().hasHeightForWidth());
        ptb_CurV->setSizePolicy(sizePolicy);
        ptb_CurV->setStyleSheet(QString::fromUtf8("font: bold 18pt \"Microsoft YaHei UI\"; /* 12pt\342\206\22218pt\357\274\214\345\212\240bold\346\233\264\351\206\222\347\233\256 */\n"
"text-align: center; /* \346\226\207\345\255\227\345\261\205\344\270\255\357\274\214\345\215\240\346\273\241\345\215\225\345\205\203\346\240\274\350\247\206\350\247\211 */\n"
"vertical-align: middle;\n"
"padding: 0; /* \345\216\273\346\216\211\345\206\205\350\276\271\350\267\235 */\n"
"margin: 0;\n"
"width: 100%; /* \346\260\264\345\271\263\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"border-radius: 0px;\n"
"background:none;\n"
"color:black;"));

        horizontalLayout_12->addWidget(ptb_CurV);

        label_m_v = new QLabel(midWidget);
        label_m_v->setObjectName("label_m_v");
        sizePolicy2.setHeightForWidth(label_m_v->sizePolicy().hasHeightForWidth());
        label_m_v->setSizePolicy(sizePolicy2);
        label_m_v->setAlignment(Qt::AlignCenter);

        horizontalLayout_12->addWidget(label_m_v);


        verticalLayout_3->addLayout(horizontalLayout_12);

        horizontalLayout_13 = new QHBoxLayout();
        horizontalLayout_13->setSpacing(0);
        horizontalLayout_13->setObjectName("horizontalLayout_13");
        ptb_CurYAW = new QPushButton(midWidget);
        ptb_CurYAW->setObjectName("ptb_CurYAW");
        sizePolicy.setHeightForWidth(ptb_CurYAW->sizePolicy().hasHeightForWidth());
        ptb_CurYAW->setSizePolicy(sizePolicy);
        ptb_CurYAW->setStyleSheet(QString::fromUtf8("font: bold 18pt \"Microsoft YaHei UI\"; /* 12pt\342\206\22218pt\357\274\214\345\212\240bold\346\233\264\351\206\222\347\233\256 */\n"
"text-align: center; /* \346\226\207\345\255\227\345\261\205\344\270\255\357\274\214\345\215\240\346\273\241\345\215\225\345\205\203\346\240\274\350\247\206\350\247\211 */\n"
"vertical-align: middle;\n"
"padding: 0; /* \345\216\273\346\216\211\345\206\205\350\276\271\350\267\235 */\n"
"margin: 0;\n"
"width: 100%; /* \346\260\264\345\271\263\345\215\240\346\273\241\346\211\200\345\234\250\345\215\225\345\205\203\346\240\274 */\n"
"background:none;\n"
"color:black;\n"
"border-radius: 0px;"));

        horizontalLayout_13->addWidget(ptb_CurYAW);

        label_4 = new QLabel(midWidget);
        label_4->setObjectName("label_4");
        sizePolicy2.setHeightForWidth(label_4->sizePolicy().hasHeightForWidth());
        label_4->setSizePolicy(sizePolicy2);
        label_4->setAlignment(Qt::AlignCenter);

        horizontalLayout_13->addWidget(label_4);


        verticalLayout_3->addLayout(horizontalLayout_13);

        verticalLayout_3->setStretch(0, 1);
        verticalLayout_3->setStretch(1, 1);
        verticalLayout_3->setStretch(2, 1);
        verticalLayout_3->setStretch(3, 1);
        verticalLayout_3->setStretch(4, 1);
        verticalLayout_3->setStretch(5, 1);
        verticalLayout_3->setStretch(6, 1);
        verticalLayout_3->setStretch(7, 1);
        verticalLayout_3->setStretch(8, 1);
        verticalLayout_3->setStretch(9, 1);
        verticalLayout_3->setStretch(10, 1);

        verticalLayout->addLayout(verticalLayout_3);


        horizontalLayout_2->addWidget(midWidget);

        horizontalLayout_2->setStretch(0, 2);
        horizontalLayout_2->setStretch(1, 1);

        verticalLayout_2->addLayout(horizontalLayout_2);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1079, 25));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        ptb_openPort->setText(QCoreApplication::translate("MainWindow", "\346\211\223\345\274\200\344\270\262\345\217\243", nullptr));
        ptb_closePort->setText(QCoreApplication::translate("MainWindow", "\345\205\263\351\227\255\344\270\262\345\217\243", nullptr));
        ptb_StartTime->setText(QCoreApplication::translate("MainWindow", "\345\274\200\345\247\213", nullptr));
        ptb_SelectText->setText(QCoreApplication::translate("MainWindow", "\347\247\273\345\212\250\346\226\207\346\234\254\351\200\211\346\213\251", nullptr));
        ptb_reStart->setText(QCoreApplication::translate("MainWindow", "\351\207\215\346\226\260\345\274\200\345\247\213", nullptr));
        ptb_Change->setText(QCoreApplication::translate("MainWindow", "\345\210\207\346\215\242", nullptr));
        ptb_dataShow->setText(QCoreApplication::translate("MainWindow", "\346\237\245\347\234\213\346\225\260\346\215\256", nullptr));
        label_6->setText(QCoreApplication::translate("MainWindow", "\347\247\273\345\212\250\347\212\266\346\200\201", nullptr));
        Label->setText(QCoreApplication::translate("MainWindow", "\344\275\215\347\247\273", nullptr));
        label_7->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        xLabel->setText(QCoreApplication::translate("MainWindow", "x\345\235\220\346\240\207", nullptr));
        label_m_x->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        yLabel->setText(QCoreApplication::translate("MainWindow", "y\345\235\220\346\240\207", nullptr));
        label_m_y->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        ptb_CurAX->setText(QCoreApplication::translate("MainWindow", "ax", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        m_axLabel->setText(QCoreApplication::translate("MainWindow", "m_ax", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        ayLabel->setText(QCoreApplication::translate("MainWindow", "ay", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        m_ayLabel->setText(QCoreApplication::translate("MainWindow", "m_ay", nullptr));
        label_9->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        xLabel_2->setText(QCoreApplication::translate("MainWindow", "x\351\200\237\345\272\246", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        yLabel_2->setText(QCoreApplication::translate("MainWindow", "y\351\200\237\345\272\246", nullptr));
        label_8->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        ptb_CurV->setText(QCoreApplication::translate("MainWindow", "V\351\200\237\345\272\246", nullptr));
        label_m_v->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        ptb_CurYAW->setText(QCoreApplication::translate("MainWindow", "\350\210\252\345\220\221\350\247\222", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
