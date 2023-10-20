#ifndef XFRAMELOGGER_H
#define XFRAMELOGGER_H

#include <QObject>
#include <QFile>
#include <QTextStream>
#include <QMutexLocker>
#include <QDateTime>
#include <QDebug>

#include "framedata.h"
#include "logwriter.h"

/// @date: 2023.08.30 change by name
/// @brief:

class IProject;

const QString FRAMELOG_ASC =	"asc";
const QString FRAMELOG_BIN =	"bin";
const QString FRAMELOG_CSV =    "csv";
const QString FRAMELOG_BLF =    "blf";

class XFrameLogger
{
public:
    explicit XFrameLogger(IProject *p = nullptr);
    virtual ~XFrameLogger();
    virtual void startLog(const QString &fileName, quint32 maxFileSize = 0, quint32 maxBackupFiles = 0) = 0;
    virtual void stopLog() = 0;
    virtual void writeFrame(const FrameData &f) {};
protected:
    bool m_isLogging;
    QMutex m_loggerMutex;
    IProject *m_pro = nullptr;
};

class XCANFrameLogger : public XFrameLogger
{
public:
    explicit XCANFrameLogger();
    virtual ~XCANFrameLogger();
    virtual void startLog(const QString &fileName, quint32 maxFileSize = 0, quint32 maxBackupFiles = 0);
    virtual void stopLog();
    void writeFrame(const FrameData &f);
private:
    LogWriter *m_canLogWriter = nullptr;
};

class XBLFFrameLogger : public XFrameLogger
{
public:
    explicit XBLFFrameLogger();
    virtual ~XBLFFrameLogger();
    virtual void startLog(const QString &fileName, quint32 maxFileSize = 0, quint32 maxBackupFiles = 0);
    virtual void stopLog();
    void writeFrame(const FrameData &f);
private:
    LogWriter *m_blfLogWriter = nullptr;
};

class XLINFrameLogger : public XFrameLogger
{
public:
    explicit XLINFrameLogger();
    virtual ~XLINFrameLogger();
    virtual void startLog(const QString &fileName, quint32 maxFileSize = 0, quint32 maxBackupFiles = 0);
    virtual void stopLog();
    void writeFrame(const FrameData &f);
private:
    LogWriter *m_linLogWriter = nullptr;
};

class XUDSFrameLogger : public XFrameLogger
{
public:
    explicit XUDSFrameLogger();
    virtual ~XUDSFrameLogger();
    virtual void startLog(const QString &fileName, quint32 maxFileSize = 0, quint32 maxBackupFiles = 0);
    virtual void stopLog();
    void writeFrame(const UdsLogFormat &f);

private:
    UDSLogWriter *m_udsLogWriter = nullptr;
};

class XFlexRayFrameLogger : public XFrameLogger
{
public:
    explicit XFlexRayFrameLogger(IProject *p = nullptr);
    virtual ~XFlexRayFrameLogger();
    virtual void startLog(const QString &fileName, quint32 maxFileSize = 0, quint32 maxBackupFiles = 0);
    virtual void stopLog();
    void writeFrame(const FrameData &f);
private:
    LogWriter *m_flexRayLogWriter = nullptr;
};

#endif // XFRAMELOGGER_H
