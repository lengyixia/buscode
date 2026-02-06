#include "logwriter.h"
#include <QDebug>

LogWriter::LogWriter(const QString& name,QObject *parent)
    : QObject{parent},logFile(name),m_logFilePath(name)
{
    qDebug()<<"logfile name:"<<name;
    if(logFile.open(QIODevice::WriteOnly|QIODevice::Append))
    {
        stream.setDevice(&logFile);
    }
}

LogWriter::~LogWriter()
{
    stream.flush();
    logFile.close();
}

void LogWriter::writeLog(const QStringList &logData)
{
    for(auto& str:logData)
        stream<<str<<" ";
    stream<<endl;
}

QString LogWriter::getLogFilePath() const
{
    return m_logFilePath;
}
