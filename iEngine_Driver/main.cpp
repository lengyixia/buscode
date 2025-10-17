#include "qtsingleCoreapplication.h"
#include "enginedriver.h"
#include "globalconstants.h"
#include "settingsmanager.h"
#include "app_version.h"
#include "QsLog.h"
#include "QsLogDest.h"
#include "QsLogDestConsole.h"
#include <QDebug>

#ifdef __WIN32__
#include <Windows.h>
extern "C" void ExcHndlInit(const char *pCrashFileName);
#endif

using namespace QsLogging;

int main(int argc, char *argv[])
{

#ifdef __WIN32__
    WSADATA WSAData;
    if (WSAStartup(MAKEWORD(2, 2), &WSAData) != 0) {
        printf("init WINSOCK Error");
        return -1;
    }
#endif

    QtSingleCoreApplication a("iEngine_Pro", argc, argv);
    if (a.sendMessage(a.applicationFilePath(),0)) {    //iengine 已存在
        return -1;
    }
#ifdef __WIN32__
    QString path=SettingsManager::getLogDir(true)+a.applicationName() + ".RPT";
    ExcHndlInit(path.toLatin1().data());//设置崩溃转储
#endif
    EngineDriver w;
    QObject::connect(&a, &QtSingleCoreApplication::messageReceived, &w, &EngineDriver::qsaMessageReceived);

    int ret=a.exec();
#ifdef __WIN32__
    WSACleanup();
#endif

    return ret;
}
