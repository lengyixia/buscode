#include"EcuWidget.h"
#include"Debus_Common.h"
#include"lasaLog.h"
#include"DebusXcplib.h"
#include<QApplication>
#include<QApplication>
#include<QProcess>
#include<QDir>
#include<QMessageBox>
#include<QStandardPaths>
#include<QTranslator>
#include<QThread>
#include<QDebug>

static const char ICITS_ENGINE_NAME[] = "SDeviceManager.exe";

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
    if(file.exists()) {
        QProcess busEngine;
        busEngine.startDetached("\"" + f + "\"");
        QThread::msleep(1000);
        return true;
    }
    return false;
}

bool openBusEngine(){
    if (isTaskExist(ICITS_ENGINE_NAME)) {
        return true;
    }

    // not already exist, try to execute
    //QSettings settings;
    QString path = qApp->applicationDirPath()+"/";
    if (executeFile(path + ICITS_ENGINE_NAME) == true) {
        return true;
    }

    QString appPath=qApp->applicationDirPath();  //IENGINE 和businsight 放在同一个目录下
    if (executeFile(appPath + ICITS_ENGINE_NAME)) {
        return true;
    }

    return false;
}

int main(int argc, char *argv[])
{
   // qInstallMessageHandler(outputMessage);//安装日志输出函数
    QApplication a(argc, argv);

    openBusEngine();
    auto initRet{DebusLibInit()};
    xcpDllInit();
    sainfo<<"wbLibInit:"<<initRet;
    EcuWidget w;
    w.showMaximized();
    auto ret{a.exec()};
    xcpDllExit();
    auto exitRet{DebusLibExit()};
    sainfo<<"wbLibExit:"<<exitRet;
    return ret;
}
