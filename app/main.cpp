#include "mainwindow.h"

#include <QApplication>
#include "wizbus_basic.h"
#include "channel.h"
#include "busdataframe.h"
#include <QProcess>
#include <QDir>
#include <QMessageBox>


//注册自定义类型的信号
static const char ICITS_ENGINE_NAME[] = "iEngine.exe";
void registerAll()
{
    qRegisterMetaType<std::vector<std::shared_ptr<wizbus::RxDataMessage>>>("std::vector<std::shared_ptr<wizbus::RxDataMessage>>");
    qRegisterMetaType<QList<Channel>>("QList<Channel>");
    qRegisterMetaType<std::vector<std::shared_ptr<BusDataFrame>>>("std::vector<std::shared_ptr<BusDataFrame>>");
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
        Sleep(1000);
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

    QString path1 = "C:\\Program Files\\busInsight\\";
    QString path2 = "C:\\Program Files (x86)\\busInsight\\";
    if (executeFile(path1 + ICITS_ENGINE_NAME) ||
        executeFile(path2 + ICITS_ENGINE_NAME)) {
        return true;
    }

    return false;
}

int main(int argc, char *argv[])
{
    openBusEngine();

    registerAll();
    wbLibInit();
    QApplication a(argc, argv);
    a.setFont(QFont("等线",9));
    int ret = 0;
    {
        MainWindow w;
        w.showMaximized();
        w.show();
        ret = a.exec();
    }
    wbLibExit();
    return ret;
}
