#include "mainwindow.h"
#include "Debus_Common.h"
#include "channel.h"
#include "busdataframe.h"
#include "globalconstants.h"
#include "SysVar.h"
#include "SettingsManager.h"
#include "periodicmsgreceiver.h"
#include "someipmanager.h"
#include "Debus_Doip.h"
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
static const char ICITS_ENGINE_NAME[] = "iEngine_Pro.exe";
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

int main(int argc, char *argv[])
{
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QCoreApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QGuiApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);

    QApplication a(argc, argv);
    //a.setStyle(QStyleFactory::create("fusion"));//影响QToolButton动画效果
    qRegisterMetaType<SysVar>("SysVar");
    qRegisterMetaType<SysVar*>("SysVar*");
    QString path=getConfigPath()+"/"+a.applicationName() + ".RPT";
    // QString path=getConfigPath()+"/"+"Debus Explorer" + ".RPT";
    ExcHndlInit(path.toLatin1().data());//设置崩溃转储

    registerAll();
    QString appPath=qApp->applicationDirPath()+"/"+ICITS_ENGINE_NAME;  //IENGINE 和businsight 放在同一个目录下
    int ret=DebusLibInitExt(appPath.toUtf8().data(),true);
    qDebug()<<"init ret:"<<ret;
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

    ret = 0;
    { //确保窗口的析构函数已经调用，已经停止调用SDK的API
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

    DebusLibExit();

    dopIpExit();

    SomeIpManager::WillStopSomeIP();

    return ret;
}
