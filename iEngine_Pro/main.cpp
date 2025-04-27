#include "qtsingleapplication.h"
#include "mainwindow.h"
#include "globalconstants.h"
#include "settingsmanager.h"
#include "app_version.h"
#include "QsLog.h"
#include "QsLogDest.h"
#include "QsLogDestConsole.h"
#include <QMessageBox>
#include <QDebug>

#ifdef __WIN32__
#include <Windows.h>
extern "C" void ExcHndlInit(const char *pCrashFileName);
#endif

using namespace QsLogging;

#include <QMessageBox>

int main(int argc, char *argv[])
{

#ifdef __WIN32__
    WSADATA WSAData;
    if (WSAStartup(MAKEWORD(2, 2), &WSAData) != 0) {
        printf("init WINSOCK Error");
        return -1;
    }
#endif

    QtSingleApplication a("iEngine_Pro", argc, argv);

    QStringList argvList=QCoreApplication::arguments();
    qDebug()<<"argvList:"<<argvList;
    bool showWindow=true;
    if(argvList.size()>=2&&argvList.at(1)=="-hide")
        showWindow=false;
    if (a.sendMessage(a.applicationFilePath(),showWindow)) {
        return -1;
    }
#ifdef __WIN32__
    QString path=SettingsManager::getLogDir(true)+a.applicationName() + ".RPT";
    ExcHndlInit(path.toLatin1().data());//设置崩溃转储
#endif
    MainWindow w;
    QObject::connect(&a, &QtSingleApplication::messageReceived, &w, &MainWindow::qsaMessageReceived);
    if(showWindow)
        w.show();

    int ret=a.exec();
#ifdef __WIN32__
    WSACleanup();
#endif

    return ret;
}
