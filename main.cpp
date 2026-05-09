#include "mainwindow.h"
#include "databasemanager.h"
#include "logindialog.h"
#include <QApplication>
#include <QResource>
#include <QFile>
#include <QDebug>

// 检查当前编译模式：Debug / Release
void checkBuildMode()
{
#ifdef QT_DEBUG
    qDebug() << "========================================";
    qDebug() << "        当前模式：【Debug 调试模式】";
    qDebug() << "========================================";
#else
    qDebug() << "========================================";
    qDebug() << "        当前模式：【Release 发布模式】";
    qDebug() << "========================================";
#endif
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    checkBuildMode();
    // QResource::registerResource("resource.rcc");
    DataBaseManager::instance();
    // QFile styleFile(":/style/style.qss");
    // if(styleFile.open(QFile::ReadOnly)) {
    //     QString styleSheet = QString(styleFile.readAll());
    //     a.setStyleSheet(styleSheet);
    //     styleFile.close();
    // }
    // else {
    //     qWarning() << "Failed to load stylesheet." << styleFile.errorString();
    // }

    LoginDialog loginDlg;
    if(loginDlg.exec() == QDialog::Accepted) {
        MainWindow w;
        w.show();
        return a.exec();
    }
    return 0;
}
