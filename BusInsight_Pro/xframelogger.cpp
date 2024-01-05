#include "xframelogger.h"
#include "iproject.h"

#include <QFile>
#include <QFileInfo>
#include <QDebug>
#include <QMessageBox>
/// @date: 2023.08.30 change by name
/// @brief:
XFrameLogger::XFrameLogger(IProject *p) :
    m_isLogging(false),
    m_pro(p)
{

}

XFrameLogger::~XFrameLogger()
{

}

/*************************CAN**************************************************************/
XCANFrameLogger::XCANFrameLogger()
    :XFrameLogger()
{

}

XCANFrameLogger::~XCANFrameLogger()
{
    if (m_canLogWriter) {
        delete m_canLogWriter;
    }
}

void XCANFrameLogger::startLog(const QString &fileName, quint32 maxFileSize, quint32 maxBackupFiles)
{
    if (fileName.endsWith(QString("asc"), Qt::CaseInsensitive)) {
        m_canLogWriter = new CANASCLogWriter(fileName, maxFileSize, maxBackupFiles);
    } else if (fileName.endsWith(QString("bin"), Qt::CaseInsensitive)) {
        m_canLogWriter = new BINLogWriter(fileName, maxFileSize, maxBackupFiles);
    } else if(fileName.endsWith(QString("blf"), Qt::CaseInsensitive)) {
        m_canLogWriter= new CANBlfLogWritter(fileName, maxFileSize, maxBackupFiles);
    } else {
        return;
    }
    m_isLogging = true;
}

void XCANFrameLogger::stopLog()
{
    m_isLogging = false;
    if (m_canLogWriter) {
        delete m_canLogWriter;
        m_canLogWriter = nullptr;
    }
}

void XCANFrameLogger::writeFrame(const FrameData &f)
{
    if (!m_isLogging || m_canLogWriter == nullptr) {
        return;
    }
    QMutexLocker locker(&m_loggerMutex);
    m_canLogWriter->writeFrame(f);
}
/*************************CAN end*************************************************************/

/************************LIN******************************************************************/
XLINFrameLogger::XLINFrameLogger()
    :XFrameLogger()
{

}

XLINFrameLogger::~XLINFrameLogger()
{
    if (m_linLogWriter) {
        delete m_linLogWriter;
    }
}

void XLINFrameLogger::startLog(const QString &fileName, quint32 maxFileSize, quint32 maxBackupFiles)
{
    if (fileName.endsWith(QString("asc"), Qt::CaseInsensitive)) {
        QMessageBox::information(new QWidget(), "Information", "the ASC format of Lin bus log have not been supported");
        return;
//        m_linLogWriter = new CANASCLogWriter(fileName, maxFileSize, maxBackupFiles);
    } else if (fileName.endsWith(QString("bin"), Qt::CaseInsensitive)) {
        QMessageBox::information(new QWidget(), "Information", "the BIN format of Lin bus log have not been supported");
        return;
//        m_linLogWriter = new BINLogWriter(fileName, maxFileSize, maxBackupFiles);
    } else if(fileName.endsWith(QString("blf"), Qt::CaseInsensitive)) {
        m_linLogWriter= new LINBlfLogerWriter(fileName, maxFileSize, maxBackupFiles);
    } else {
        return;
    }
    m_isLogging = true;
}

void XLINFrameLogger::stopLog()
{
    m_isLogging = false;
    if (m_linLogWriter) {
        delete m_linLogWriter;
        m_linLogWriter = nullptr;
    }
}

void XLINFrameLogger::writeFrame(const FrameData &f)
{
    if (!m_isLogging || m_linLogWriter == nullptr) {
        return;
    }
    QMutexLocker locker(&m_loggerMutex);
    m_linLogWriter->writeFrame(f);
}
/***********************LIN end***************************************************************/

/************************UDS *****************************************************************/
XUDSFrameLogger::XUDSFrameLogger()
    :XFrameLogger()
{

}

XUDSFrameLogger::~XUDSFrameLogger()
{
    if (m_udsLogWriter) {
        delete m_udsLogWriter;
    }
}

void XUDSFrameLogger::startLog(const QString &fileName, quint32 maxFileSize, quint32 maxBackupFiles)
{
    if (fileName.endsWith(QString("uds"), Qt::CaseInsensitive)){
        m_udsLogWriter =  new UDSLogWriter(fileName, maxFileSize, maxBackupFiles);
    } else {
        return;
    }
    m_isLogging = true;
}

void XUDSFrameLogger::stopLog()
{
    m_isLogging = false;
    if (m_udsLogWriter) {
        delete m_udsLogWriter;
        m_udsLogWriter = nullptr;
    }
}

void XUDSFrameLogger::writeFrame(const UdsLogFormat &f)
{
    if (!m_isLogging || m_udsLogWriter == nullptr) {
        return;
    }
    QMutexLocker locker(&m_loggerMutex);
    m_udsLogWriter->writeFrame(f);
}
/**************************UDS end********************************************************/

/**************************FlexRay********************************************************/
XFlexRayFrameLogger::XFlexRayFrameLogger(IProject *p)
    :XFrameLogger(p)
{

}

XFlexRayFrameLogger::~XFlexRayFrameLogger()
{

}

void XFlexRayFrameLogger::startLog(const QString &fileName, quint32 maxFileSize, quint32 maxBackupFiles)
{
    if (fileName.endsWith(QString("asc"), Qt::CaseInsensitive)) {
        m_flexRayLogWriter = new FlexrayAscLogWriter(fileName, maxFileSize, maxBackupFiles, m_pro);
    } else if (fileName.endsWith(QString("blf"),Qt::CaseInsensitive)) {
        m_flexRayLogWriter = new FlexrayBlfLogWriter(fileName, maxFileSize, maxBackupFiles, m_pro);
    } else {
        return;
    }
    m_isLogging = true;
}

void XFlexRayFrameLogger::stopLog()
{
    m_isLogging = false;
    if (m_flexRayLogWriter) {
        delete m_flexRayLogWriter;
        m_flexRayLogWriter = nullptr;
    }
}

void XFlexRayFrameLogger::writeFrame(const FrameData &f)
{
    if (!m_isLogging || m_flexRayLogWriter == nullptr) {
        return;
    }
    QMutexLocker locker(&m_loggerMutex);
    m_flexRayLogWriter->writeFrame(f);
}
/**********************FlexRay end***********************************************/

XBLFFrameLogger::XBLFFrameLogger()
{

}

XBLFFrameLogger::~XBLFFrameLogger()
{
    if (m_blfLogWriter != nullptr) {
        delete m_blfLogWriter;
        m_blfLogWriter = nullptr;
    }
}

void XBLFFrameLogger::startLog(const QString &fileName, quint32 maxFileSize, quint32 maxBackupFiles)
{
    if (fileName.endsWith(QString("blf"), Qt::CaseInsensitive)) {
        m_blfLogWriter = new BlfLogWritter(fileName, maxFileSize, maxBackupFiles, m_pro);
    } else {
        return;
    }
    m_isLogging = true;
}

void XBLFFrameLogger::stopLog()
{
    m_isLogging = false;
    if (m_blfLogWriter) {
        delete m_blfLogWriter;
        m_blfLogWriter = nullptr;
    }
}

void XBLFFrameLogger::writeFrame(const FrameData &f)
{
    if (!m_isLogging || m_blfLogWriter == nullptr) {
        return;
    }
    QMutexLocker locker(&m_loggerMutex);
    m_blfLogWriter->writeFrame(f);
}
