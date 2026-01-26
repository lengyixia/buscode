#include "logwriter.h"

LogWriter::LogWriter(const QString& name,QObject *parent)
    : QObject{parent},logFile(name)
{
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
