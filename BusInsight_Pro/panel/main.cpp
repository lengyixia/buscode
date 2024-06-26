#include "PanelWindow.h"
#include"lasaLog.h"
#include <QApplication>
bool isChinese = false;
int main(int argc, char *argv[])
{
    //qInstallMessageHandler(outputMessage);//安装日志输出函数
    QApplication a(argc, argv);
    PanelWindow w;
    w.showMaximized();
    return a.exec();
}
