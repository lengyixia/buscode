#include "qtsingleapplication.h"
#include "mainwindow.h"
#include "globalconstants.h"
#include "settingsmanager.h"
#include "app_version.h"
#include "QsLog.h"
#include "QsLogDest.h"
#include "QsLogDestConsole.h"
#include "WinSock2.h"
#ifdef QDEBUG_BREAKPOINT_ENABLE
#include "QAppLogging.h"
#endif

//#include <QApplication>
#include <QMessageBox>
#include <QDebug>


using namespace QsLogging;

//#ifdef QT_NO_DEBUG
#include <QMessageBox>
#include "ccrashstack.h"

static QString getDatePrefixedName(QString baseName)
{
    return QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss_") + baseName;
}

long __stdcall crashCallback(_EXCEPTION_POINTERS* excp)
{
    CCrashStack crashStack(excp);
    QString sCrashInfo = crashStack.GetExceptionInfo();
    QString sFileName = getDatePrefixedName("eiCrash.RPT");
    QString sDir = SettingsManager::getLogDir(true);
    QString sFilePath = sDir + QLatin1Char('/') + sFileName;

    QFile file(sFilePath);
    if (file.open(QIODevice::WriteOnly|QIODevice::Truncate)) {
        file.write(QString("busInsight version: %1\n").arg(Core::Constants::APP_VERSION_LONG).toUtf8());
        file.write(sCrashInfo.toUtf8());
        file.close();
    }

    //qDebug()<<"Error:\n"<<sCrashInfo;
    QMessageBox msgBox;
    msgBox.setText(QString::fromUtf8(
                       "A problem caused the program to stop working correctly.\n"
                       "Windows will close the program and notify you if a solution is \n"
                       "available. \n"
                       "Core dump file has been generated at \n"
                       "%1"
                       ).arg(sFilePath)
                   );
    msgBox.exec();

    return EXCEPTION_EXECUTE_HANDLER;
}
//#endif

int main(int argc, char *argv[])
{
    WSADATA WSAData;
    if (WSAStartup(MAKEWORD(2, 2), &WSAData) != 0) {
        printf("init WINSOCK Error");
        return -1;
    }

    SetUnhandledExceptionFilter(crashCallback);
    QtSingleApplication a("iEngine_Pro", argc, argv);
    if (a.sendMessage(a.applicationFilePath())) {
        return -1;
    }

    MainWindow w;
    QObject::connect(&a, &QtSingleApplication::messageReceived, &w, &MainWindow::qsaMessageReceived);

    w.show();

    int ret=a.exec();
    WSACleanup();

    return ret;
}
