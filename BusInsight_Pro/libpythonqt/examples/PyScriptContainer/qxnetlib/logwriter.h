#ifndef LOGWRITER_H
#define LOGWRITER_H

#include "frframe.h"
#include <QObject>
#include <QIODevice>
#include <QFile>
#include <QDataStream>

XNL_BEGIN_NAMESPACE

class LogWriter : public QObject
{
public:
    explicit LogWriter(const QString &fileName, quint32 maxfileSize, quint32 maxBackupFiles, QObject *parent = nullptr);
    virtual ~LogWriter();
    virtual void writeFrame(const FrFrame &dataFrame){}
    virtual void closeFile();
protected:
    bool rollOver();
    virtual bool openFile();
    QString buildFileName(int fileIndex = 0);
    QFile *m_file;
    QString m_fileName;
    quint32 m_maxFileSize;
    quint32 m_maxBackupFiles;
    quint32 m_curFileIndex;
    quint32 m_fileSize;
    QString m_fileBase;
    QString m_fileExt;
    bool m_isFirstWrite;
    QIODevice::OpenMode m_mode;
};

class FrFrameBINLogWriter : public LogWriter
{
public:
    explicit FrFrameBINLogWriter(const QString &fileName, quint32 maxfileSize, quint32 maxBackupFiles, QObject *parent = nullptr);
    ~FrFrameBINLogWriter();
    void writeFrame(const QSharedPointer<FrFrame> &frFrame);
private:
    quint8 getBusInfo(const FrFrame &frame);
    QDataStream *m_stream;
};

//class LogWriter : public QObject
//{
//    Q_OBJECT
//public:
//    explicit LogWriter(QObject *parent = nullptr);

//signals:

//public slots:
//};
XNL_END_NAMESPACE
#endif // LOGWRITER_H
