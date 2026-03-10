/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.9.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QHBoxLayout *horizontalLayout;
    QWidget *widget;
    QVBoxLayout *verticalLayout;
    QToolButton *btnStudentInfo;
    QToolButton *btnSchedule;
    QToolButton *btnFinance;
    QToolButton *btnHonour;
    QToolButton *btnSysSetting;
    QSpacerItem *verticalSpacer;
    QStackedWidget *stackedWidget;
    QWidget *page_StudentInfo;
    QPushButton *pushButton_5;
    QWidget *page_Schedule;
    QPushButton *pushButton_4;
    QWidget *page_Finance;
    QPushButton *pushButton_3;
    QWidget *page_Honour;
    QPushButton *pushButton_2;
    QWidget *page_SysSetting;
    QPushButton *pushButton;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(620, 478);
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/ico/school.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        MainWindow->setWindowIcon(icon);
        MainWindow->setStyleSheet(QString::fromUtf8("QWidget {\n"
"	font-family: \"Roboto\", \"Segoe UI\", sans-serif;\n"
"	font-size: 12px;\n"
"	color: #ffffff;\n"
"	background-color: #424242\n"
"}"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        horizontalLayout = new QHBoxLayout(centralwidget);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, -1, -1, -1);
        widget = new QWidget(centralwidget);
        widget->setObjectName("widget");
        widget->setMinimumSize(QSize(80, 80));
        verticalLayout = new QVBoxLayout(widget);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, -1, 0, -1);
        btnStudentInfo = new QToolButton(widget);
        btnStudentInfo->setObjectName("btnStudentInfo");
        btnStudentInfo->setMinimumSize(QSize(80, 0));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/ico/1.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        btnStudentInfo->setIcon(icon1);
        btnStudentInfo->setIconSize(QSize(40, 40));
        btnStudentInfo->setCheckable(true);
        btnStudentInfo->setToolButtonStyle(Qt::ToolButtonStyle::ToolButtonTextUnderIcon);

        verticalLayout->addWidget(btnStudentInfo);

        btnSchedule = new QToolButton(widget);
        btnSchedule->setObjectName("btnSchedule");
        btnSchedule->setMinimumSize(QSize(80, 0));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/ico/6.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        btnSchedule->setIcon(icon2);
        btnSchedule->setIconSize(QSize(40, 40));
        btnSchedule->setCheckable(true);
        btnSchedule->setToolButtonStyle(Qt::ToolButtonStyle::ToolButtonTextUnderIcon);

        verticalLayout->addWidget(btnSchedule);

        btnFinance = new QToolButton(widget);
        btnFinance->setObjectName("btnFinance");
        btnFinance->setMinimumSize(QSize(80, 0));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/ico/3.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        btnFinance->setIcon(icon3);
        btnFinance->setIconSize(QSize(40, 40));
        btnFinance->setCheckable(true);
        btnFinance->setToolButtonStyle(Qt::ToolButtonStyle::ToolButtonTextUnderIcon);

        verticalLayout->addWidget(btnFinance);

        btnHonour = new QToolButton(widget);
        btnHonour->setObjectName("btnHonour");
        btnHonour->setMinimumSize(QSize(80, 0));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/ico/4.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        btnHonour->setIcon(icon4);
        btnHonour->setIconSize(QSize(40, 40));
        btnHonour->setCheckable(true);
        btnHonour->setToolButtonStyle(Qt::ToolButtonStyle::ToolButtonTextUnderIcon);

        verticalLayout->addWidget(btnHonour);

        btnSysSetting = new QToolButton(widget);
        btnSysSetting->setObjectName("btnSysSetting");
        btnSysSetting->setMinimumSize(QSize(80, 0));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/ico/5.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        btnSysSetting->setIcon(icon5);
        btnSysSetting->setIconSize(QSize(40, 40));
        btnSysSetting->setCheckable(true);
        btnSysSetting->setToolButtonStyle(Qt::ToolButtonStyle::ToolButtonTextUnderIcon);

        verticalLayout->addWidget(btnSysSetting);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(verticalSpacer);


        horizontalLayout->addWidget(widget);

        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");
        stackedWidget->setMinimumSize(QSize(80, 0));
        stackedWidget->setStyleSheet(QString::fromUtf8("QWidget {\n"
"	font-family: \"Roboto\", \"Segoe UI\", \"sans-serif\";\n"
"	font-size: 12px;\n"
"	color: \"#ffffff\";\n"
"	background-color: \"#202020\";\n"
"}\n"
"\n"
"QToolButton {\n"
"	padding: 8px;\n"
"	border: none;\n"
"	background-color: #303030;\n"
"}\n"
"\n"
"QToolButton:hover {\n"
"	background-color: #750075;\n"
"}\n"
"\n"
"QToolButton:ressed {\n"
"	background-color: #9e9eff;\n"
"}\n"
"\n"
"QLabel {\n"
"	color: #ffffff;\n"
"}"));
        page_StudentInfo = new QWidget();
        page_StudentInfo->setObjectName("page_StudentInfo");
        pushButton_5 = new QPushButton(page_StudentInfo);
        pushButton_5->setObjectName("pushButton_5");
        pushButton_5->setGeometry(QRect(180, 190, 80, 18));
        stackedWidget->addWidget(page_StudentInfo);
        page_Schedule = new QWidget();
        page_Schedule->setObjectName("page_Schedule");
        pushButton_4 = new QPushButton(page_Schedule);
        pushButton_4->setObjectName("pushButton_4");
        pushButton_4->setGeometry(QRect(190, 230, 80, 18));
        stackedWidget->addWidget(page_Schedule);
        page_Finance = new QWidget();
        page_Finance->setObjectName("page_Finance");
        pushButton_3 = new QPushButton(page_Finance);
        pushButton_3->setObjectName("pushButton_3");
        pushButton_3->setGeometry(QRect(200, 210, 80, 18));
        stackedWidget->addWidget(page_Finance);
        page_Honour = new QWidget();
        page_Honour->setObjectName("page_Honour");
        pushButton_2 = new QPushButton(page_Honour);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setGeometry(QRect(180, 210, 80, 18));
        stackedWidget->addWidget(page_Honour);
        page_SysSetting = new QWidget();
        page_SysSetting->setObjectName("page_SysSetting");
        pushButton = new QPushButton(page_SysSetting);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(150, 190, 80, 18));
        stackedWidget->addWidget(page_SysSetting);

        horizontalLayout->addWidget(stackedWidget);

        MainWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        stackedWidget->setCurrentIndex(2);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\345\255\246\347\224\237\346\225\231\345\255\246\347\256\241\347\220\206\347\263\273\347\273\237", nullptr));
        btnStudentInfo->setText(QCoreApplication::translate("MainWindow", "\345\255\246\345\221\230\344\277\241\346\201\257", nullptr));
        btnSchedule->setText(QCoreApplication::translate("MainWindow", "\350\257\276\347\250\213\345\256\211\346\216\222", nullptr));
        btnFinance->setText(QCoreApplication::translate("MainWindow", "\350\264\242\345\212\241", nullptr));
        btnHonour->setText(QCoreApplication::translate("MainWindow", "\350\215\243\350\252\211\345\242\231", nullptr));
        btnSysSetting->setText(QCoreApplication::translate("MainWindow", "\347\263\273\347\273\237\350\256\276\347\275\256", nullptr));
        pushButton_5->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        pushButton_4->setText(QCoreApplication::translate("MainWindow", "1", nullptr));
        pushButton_3->setText(QCoreApplication::translate("MainWindow", "2", nullptr));
        pushButton_2->setText(QCoreApplication::translate("MainWindow", "3", nullptr));
        pushButton->setText(QCoreApplication::translate("MainWindow", "4", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
