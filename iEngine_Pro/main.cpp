#include "qtsingleapplication.h"
#include "mainwindow.h"
#include "globalconstants.h"
#include "settingsmanager.h"
#include "app_version.h"
#include "QsLog.h"
#include "QsLogDest.h"
#include "QsLogDestConsole.h"
#include "WinSock2.h"
#include <QMessageBox>
#include <QDebug>


extern "C" void ExcHndlInit(const char *pCrashFileName);

using namespace QsLogging;

#include <QMessageBox>

bool showWindow=true;
int main(int argc, char *argv[])
{

    WSADATA WSAData;
    if (WSAStartup(MAKEWORD(2, 2), &WSAData) != 0) {
        printf("init WINSOCK Error");
        return -1;
    }

    QtSingleApplication a("iEngine_Pro", argc, argv);

    QStringList argvList=QCoreApplication::arguments();
    qDebug()<<"argvList:"<<argvList;
    if(argvList.size()>=2&&argvList.at(1)=="-hide")
        showWindow=false;
    if (a.sendMessage(a.applicationFilePath())) {
        return -1;
    }
    QString path=SettingsManager::getLogDir(true)+a.applicationName() + ".RPT";
    ExcHndlInit(path.toLatin1().data());//设置崩溃转储
    MainWindow w;
    QObject::connect(&a, &QtSingleApplication::messageReceived, &w, &MainWindow::qsaMessageReceived);
    if(showWindow)
        w.show();

    int ret=a.exec();
    WSACleanup();

    return ret;
}
