#ifndef LOGWRITER_H
#define LOGWRITER_H

#include <QObject>
#include <QFile>
#include <QTextStream>

class LogWriter : public QObject
{
    Q_OBJECT
public:
    explicit LogWriter(const QString& name,QObject *parent = nullptr);
    ~LogWriter();
    void writeLog(const QStringList& logData);
private:
    QFile logFile;
    QTextStream stream;

signals:
};

#endif // LOGWRITER_H
