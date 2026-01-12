#include "qtsingleapplication.h"
#include "mainwindow.h"
#include "settingsmanager.h"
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
bool runAsUi=true;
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

    //iengine启动逻辑：由配置文件决定iengine 的启动方式
    //再根据用户的启动参数确定此次是否显示页面
    QSettings settings(SettingsManager::getConfigFilePath(),QSettings::IniFormat);
    runAsUi = settings.value("LaunchMode",false).toBool();
    bool startBySDK;

    if(argvList.size()>=2) //用户指定了启动参数，一般为-hide,这里不限制参数，只要有参数即可，一般是由SDK启动的
        startBySDK=true;
    else
        startBySDK=false;
    bool showThisTime=startBySDK?false:true;
    if (a.sendMessage(a.applicationFilePath(),showThisTime)) {    //iengine 已存在
        return -1;
    }
#ifdef __WIN32__
    QString path=SettingsManager::getLogDir(true)+a.applicationName() + ".RPT";
    ExcHndlInit(path.toLatin1().data());//设置崩溃转储
#endif
    MainWindow w;
    QObject::connect(&a, &QtSingleApplication::messageReceived, &w, &MainWindow::qsaMessageReceived);
    //iengine 之前不存在
    /// @date: 2026.01.12 change by mahg
    /// @brief:逻辑：当为UI时，软件启动第一次显示，之后不显示，手动启动一直显示
    /// 当为非UI时：软件启动总是不显示，手动启动一直显示
    if(startBySDK)        
    {
        if(runAsUi)
          w.show();
    }
    else //手动启动
        w.show();

    int ret=a.exec();
#ifdef __WIN32__
    WSACleanup();
#endif

    return ret;
}
