#include "mainwindow.h"
#include "wizbus_basic.h"
#include "channel.h"
#include "busdataframe.h"
#include "globalconstants.h"
#include "SysVar.h"
#include "SettingsManager.h"
#include "periodicmsgreceiver.h"
#include "someipmanager.h"
#include "dydoip.h"
#include <QStyleFactory>
#include <QThread>
#include <QTranslator>
#include <QProcess>
#include <QDir>
#include <QMessageBox>
#include <QStandardPaths>
#include <QApplication>

extern "C" void ExcHndlInit(const char *pCrashFileName);
bool isChinese = false;
//注册自定义类型的信号
static const char ICITS_ENGINE_NAME[] = "SDeviceManager.exe";
void registerAll()
{
    qRegisterMetaType<PRxhMsg>("PRxhMsg");
    qRegisterMetaType<QList<Channel>>("QList<Channel>");
    qRegisterMetaType<Channel>("Channel");
    qRegisterMetaType<PDataFrames>("PDataFrames");
    qRegisterMetaType<SysVar>("SysVar");
    qRegisterMetaType<SysVar*>("SysVar*");
    qRegisterMetaType<UdsTraceData>("UdsTraceData");
    qRegisterMetaType<UdsTraceData*>("UdsTraceData*");
    qRegisterMetaType<pUTD>("pUTD");
}

//通过执行系统命令来检查任务是否存在
static bool isTaskExist(QString taskName)
{
    QString cmdStr, resStr;
    QProcess pros;

    cmdStr = "tasklist -fi \"imagename eq " + taskName + "\"";
    pros.start(cmdStr);
    pros.waitForFinished();
    resStr = pros.readAllStandardOutput();
    if (resStr.contains(taskName)) {
        return true;
    }
    return false;
}

bool executeFile(QString f)
{
    QFileInfo file(f);
#ifndef F_NO_DEBUG
    qDebug() << QObject::tr("f = %1").arg(f);
#endif
    if(file.exists()) {
        QProcess busEngine;
        busEngine.startDetached("\"" + f + "\"");
        QThread::msleep(2500);
        return true;
    }
    return false;
}

bool openBusEngine(){
    if (isTaskExist(ICITS_ENGINE_NAME)) {
        return true;
    }

    // not already exist, try to execute
    QSettings settings;
    QString path = settings.value("InstallPath", QDir::currentPath().replace("/", "\\")).toString() + "\\";
    if (executeFile(path + ICITS_ENGINE_NAME) == true) {
        return true;
    }

    QString appPath=qApp->applicationDirPath();  //IENGINE 和businsight 放在同一个目录下
    if (executeFile(appPath + "/"+ICITS_ENGINE_NAME)) {
        return true;
    }

    return false;
}

static inline QString getConfigPath()
{
    QString configPath;

    configPath = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation);
#if defined(Q_OS_UNIX) && !defined(Q_OS_MAC)
    configPath += QLatin1String("/data");
#endif
    configPath += QLatin1Char('/')
            + QLatin1String("DyProject");

    return configPath;
}

#include "lasaLog.h"
int main(int argc, char *argv[])
{
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QCoreApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QGuiApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);

    QApplication a(argc, argv);
    //a.setStyle(QStyleFactory::create("fusion"));//影响QToolButton动画效果
        qRegisterMetaType<SysVar>("SysVar");
        qRegisterMetaType<SysVar*>("SysVar*");
    QString path=getConfigPath()+a.applicationName() + ".RPT";
    ExcHndlInit(path.toLatin1().data());//设置崩溃转储

    //openBusEngine();
    registerAll();
    QString appPath=qApp->applicationDirPath()+"/"+ICITS_ENGINE_NAME;  //IENGINE 和businsight 放在同一个目录下
    wbLibInitAndStartIengine(appPath.toUtf8().data(),true);
    doIpInit();
    pMsgReciever=new PeriodicMsgReceiver(nullptr);

    a.setFont(QFont("等线",9));

    QSettings *settings = new QSettings(getConfigPath()+QLatin1Char('/')+Constants::CONFIG_FILENAME,
                                        QSettings::IniFormat);
    qDebug()<<getConfigPath()+QLatin1Char('/')+Constants::CONFIG_FILENAME;
    QTranslator translator;
    isChinese=settings->value("languagesetting",false).toBool();
    translator.load(isChinese?":/resource/busCN.qm":":/resource/busEN.qm");

    a.installTranslator(&translator);
    SettingsManager::instance()->setSettings(settings);

    int ret = 0;
    {
        MainWindow w;
        w.showMaximized();
        if (a.arguments().size() > 1)
        {
            QString projectFilePath = a.arguments().at(1); // 第一个参数是文件路径
            w.openPorject(projectFilePath);
        }
        ret = a.exec();
    }
    delete pMsgReciever;

    wbLibExit();

    dopIpExit();

    SomeIpManager::WillStopSomeIP();

    return ret;
}
