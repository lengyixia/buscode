#include "logwriter.h"
#include <QFileInfo>
#include <QDebug>
#include <QDateTime>
#include <QDir>

XNL_BEGIN_NAMESPACE

LogWriter::LogWriter(const QString &fileName, quint32 maxfileSize, quint32 maxBackupFiles, QObject *parent)
    : QObject(parent),
      m_file(nullptr),
      m_fileName(fileName),
      m_maxFileSize(maxfileSize),
      m_maxBackupFiles(maxBackupFiles),
      m_curFileIndex(0),
      m_fileSize(0),
      m_isFirstWrite(true),
      m_mode(QIODevice::WriteOnly)
{
    QFileInfo fileInfo(fileName);
    m_fileBase = fileInfo.path() + "/" + fileInfo.completeBaseName();
    m_fileExt = fileInfo.suffix();
}

LogWriter::~LogWriter()
{

}

QString LogWriter::buildFileName(int fileIndex)
{
    QStringList strList = QDateTime::currentDateTime().toString("yyyy MM dd hh-mm-ss-z").split(" ");
    QString year = strList.at(0);
    QString month = strList.at(1);
    QString day = strList.at(2);
    QString hms = strList.at(3);
    QString path = year + "/" + month + "/" + day + "/";
    QString fileName = hms + ".bin";
    QDir dir;
    if (!dir.exists(path)) {
        dir.mkpath(path);
    }
    return path + fileName;
}


void LogWriter::closeFile()
{
    if (m_file != nullptr && m_file->isOpen()) {
        m_file->close();
        delete m_file;
        m_file = nullptr;
    }
}

bool LogWriter::openFile()
{
    m_fileName = buildFileName(m_curFileIndex);
    m_file = new QFile(m_fileName);
    if (!m_file->open(m_mode)) {
#ifdef F_NO_DEBUG
        qDebug() << "open file failed";
#endif
        return false;
    }
#ifdef F_NO_DEBUG
    qDebug() << "open file " << m_fileName << " sucessfully";
#endif
    return true;
}


bool LogWriter::rollOver()
{
    closeFile();
    if (m_curFileIndex > m_maxBackupFiles) {
#ifndef F_NO_DEBUG
        qDebug() << "file has reach max count";
#endif
        m_curFileIndex = 0;
    } else {
        ++m_curFileIndex;
    }

    m_fileSize = 0;
    m_isFirstWrite = true;

    return openFile();
}

FrFrameBINLogWriter::FrFrameBINLogWriter(const QString &fileName, quint32 maxfileSize, quint32 maxBackupFiles, QObject *parent)
    :LogWriter(fileName, maxfileSize, maxBackupFiles, parent),
      m_stream(new QDataStream)
{

}

FrFrameBINLogWriter::~FrFrameBINLogWriter()
{
    closeFile();
    if (m_stream) {
        delete m_stream;
    }
}

void FrFrameBINLogWriter::writeFrame(const QSharedPointer<FrFrame> &frFrame)
{
//    quint16 m_flags;
//    quint8 m_baseCycle;
//    quint8 m_repetition;
//    quint8 m_cycleCount;
//    quint8 m_channel;
    FrFrame *frame = frFrame.data();
    if (frame == nullptr) {
        qInfo() << "cast to frame failed";
        return;
    }
    //timestamp slotid m_channel m_flags m_baseCycle m_repetition m_cycleCount len data completecode
//    qInfo() << "timestamp:" << frame->m_timestamp;
//    qInfo() << "id:" << frame->m_slotId;
//    qInfo() << "tx:" << frame->m_txMode;
//    qInfo() << "channel:" << frame->m_channel;
//    qInfo() << "data:" << frame->data().toHex(' ');


    if(m_isFirstWrite) {
         if (!openFile()) {
            return;
        }
        m_stream->setDevice(m_file);
        m_isFirstWrite = false;
    }
    quint64 ts = frame->m_timestamp;
    quint16 slotId = frame->m_slotId;
    quint8 channel = frame->m_channel;
    quint16 flag = frame->m_flags;
    quint8 baseCycle = frame->m_baseCycle;
    quint8 repetition = frame->m_repetition;
    quint8 cycleCount = frame->m_cycleCount;
    quint8 dataLen = frame->data().size();

    (*m_stream) << ts << slotId << channel << flag << baseCycle \
                << repetition << cycleCount << dataLen;

    for (int i = 0; i < dataLen; i++) {
        (*m_stream) << (quint8)(frame->data().at(i));
    }

    (*m_stream) << frame->m_completeCode;

    m_fileSize += (sizeof(ts) + sizeof(slotId) + sizeof(channel) + sizeof(flag) \
                   + sizeof(baseCycle) + sizeof(repetition) + sizeof(cycleCount)\
                   + dataLen + sizeof(frame->m_completeCode));
//    qInfo() << "m_fileSize:" << m_fileSize;
//    qInfo() << "m_maxFileSize: "<< m_maxFileSize;

    if ((m_maxFileSize > 0) && (m_fileSize > m_maxFileSize)) {
        if (!rollOver()) {
            return;
        }
    }
/*

    bool ok = false;
    //ts 1.234s to ms
    quint32 ts = frame.m_timestamp * 1000;
    if (!ok) {
        return;
    }

    (*m_stream) << ts;

    quint8 dataLen = frame.dataLen.toUInt(&ok, 10);
    if (!ok) {
        return;
    }
    quint32 id = frame.message_id.toUInt(&ok, 16);
    if (!ok) {
        return;
    }
    quint8 busInfo = getBusInfo(frame);
    quint8 idLen = 0;
    quint8 totalLen;
    if (id > 0x7FF) {
        //extended id
        idLen = sizeof(id);

        id |= (1<<31);
        totalLen = dataLen + idLen + 2; //busInfo and error code
        (*m_stream) << totalLen << busInfo << id;
    } else {
        //normal id
        quint16 normalId = id;
        idLen = sizeof(normalId);
        totalLen = dataLen + idLen + 2;
        (*m_stream) << totalLen << busInfo << normalId;
    }
    for (int i = 0; i < dataLen; i++) {
        (*m_stream) << (quint8)frame.data.at(i);
    }

    (*m_stream) << frame.m_completeCode;

    //qDebug() << m_stream->status();
    //qDebug() << ts << " " << dataLen + idLen << " " << QString(id, 16) << " " << frame.data.toHex(' ') ;
    m_fileSize += sizeof(quint32) + sizeof(quint8) + idLen + dataLen;

    if ((m_maxFileSize > 0) && (m_fileSize > m_maxFileSize)) {
        if (!rollOver()) {
            return;
        }
    }
*/
}

XNL_END_NAMESPACE
