#include "mainwindow.h"
#include "gbldata.h"
#include <QApplication>

#ifndef F_DISABLE_CRASHDUMP
#include <QMessageBox>
#include "ccrashstack.h"

long __stdcall   callback(_EXCEPTION_POINTERS*   excp)
{
    CCrashStack crashStack(excp);
    QString sCrashInfo = crashStack.GetExceptionInfo();
    QString sFileName = "dbcBrowserCrash.log";

    QFile file(sFileName);
    if (file.open(QIODevice::WriteOnly|QIODevice::Truncate))
    {
        file.write(sCrashInfo.toUtf8());
        file.close();
    }

    qDebug()<<"Error:\n"<<sCrashInfo;
    //MessageBox(0,L"Error",L"error",MB_OK);
    QMessageBox msgBox;
    msgBox.setText(QString::fromUtf8("The application is crashed, please send the log to provider."));
    msgBox.exec();

    return EXCEPTION_EXECUTE_HANDLER;
}
#endif

#ifdef F_ENABLE_TRACEFILE
#include <QMutex>
#include <QDateTime>

/**
 * Function registed for log to file with qDebug/qWarning/qCritical/qFatal
 * @param type    [description]
 * @param context [description]
 * @param msg     [description]
 */
void outputMessage(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    Q_UNUSED(context);

    static QMutex mutex;
    mutex.lock();

    QString text;
    switch(type)
    {
        case QtInfoMsg:
            text = QString("Info:");
            break;

        case QtDebugMsg:
            text = QString("Debug:");
            break;

        case QtWarningMsg:
            text = QString("Warning:");
            break;

        case QtCriticalMsg:
            text = QString("Critical:");
            break;

        case QtFatalMsg:
            text = QString("Fatal:");
            break;
    }

    //QString context_info = QString("File:(%1) Line:(%2)").arg(QString(context.file)).arg(context.line);
    //QString current_date_time = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss ddd");
    //QString current_date = QString("(%1)").arg(current_date_time);
    //QString message = QString("%1 %2 %3 %4").arg(text).arg(context_info).arg(msg).arg(current_date);
    QString current_date_time = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString message = QString("[%1] %2 %3").arg(current_date_time).arg(text).arg(msg);

    QFile file("traceLog_db.txt");
    file.open(QIODevice::WriteOnly | QIODevice::Append);
    QTextStream text_stream(&file);
    text_stream << message.toUtf8().constData() << "\r\n";
    file.flush();
    file.close();

    mutex.unlock();
}
#endif

int main(int argc, char *argv[])
{
#ifndef F_DISABLE_CRASHDUMP
    SetUnhandledExceptionFilter(callback);
#endif
#ifdef F_ENABLE_TRACEFILE
    qInstallMessageHandler(outputMessage);
    qDebug() << "dbcBrowser is initializing ...";
#endif
    QApplication a(argc, argv);
    MainWindow w;

    GblData::initVariables();
    if (argc > 1)
    {
        qDebug()<<"argv:"<<argv[1];
        //QString fullFileName(argv[1]);
        QString fullFileName=QString::fromLocal8Bit(argv[1]);
        w.openDbFile(fullFileName);
    }
	
	QFile qssFile("./styleSheet.qss");
	if (qssFile.open(QFile::ReadOnly)) {
		qApp->setStyleSheet(qssFile.readAll());
		qssFile.close();
#ifndef F_NO_DEBUG
		qDebug() << "read qss file successfully.";
#endif
	}

    w.show();

    return a.exec();
}
