#ifndef LOGWRITER_H
#define LOGWRITER_H

#include <QObject>
#include <QFile>
#include "framedata.h"
#include "udsserviceobject.h"
#include "logformat.h"
#include "iproject.h"
#include "binlog.h"
/// @date: 2023.08.30 change by name
/// @brief:

class QTextStream;
class QDataStream;

#if 0
template<typename T>
class FrameTraits;
template<>
class FrameTraits<int> {
public:
    static QString stringlize(int &f) {
        return QString::number(f);
    }
    static int unstringlize(const QString &s, int *f) {
        *f = s.toInt();
        return 0;
    }
};

template<>
class FrameTraits<const FrameData> {
public:
    static QString stringlize(const FrameData &f) {
#ifdef LOG_OLDFMT
        QString s = f.dir + " " + f.ts + " " + f.message_id + " " + f.data.toHex();
#else
        double d_ts = f.ts.toDouble();
        QString trs_ts = QString::number(d_ts, 'f', 6);

        QString msgId = QString::number(f.message_id.toUInt(nullptr, 16), 16);

        //f.chn "CAN 1" or "CAN 2"
        QString s = trs_ts + " " + f.chn.mid(4) + "  " + msgId + "             " + f.dir + "    " + "d" + " " +f.dataLen + " ";
        //+ f.data.toHex();
        QString msg = f.data.toHex();
        for(int i = 0; i < msg.size(); i+=2) {
            s += msg.mid(i,2);
            if(i != (msg.size() - 2))
                s += " ";
        }
#endif
        return s;
    }
    static int unstringlize(const QString &s, FrameData *f) {
        //*f = s.toInt();
        return 0;
    }
};
#endif
class LogWriter : public QObject
{
public:
    explicit LogWriter(const QString &fileName, quint32 maxfileSize, quint32 maxBackupFiles, QObject *parent = nullptr);
    virtual ~LogWriter();
    virtual void writeFrame(const FrameData &dataFrame){}
    virtual void closeFile();
protected:
    bool rollOver();
    virtual bool openFile();
    QString buildFileName(int fileIndex = 0);
    QFile *m_file = nullptr;
    HANDLE m_blfFile;
    QString m_fileName;
    quint32 m_maxFileSize;
    quint32 m_maxBackupFiles;
    quint32 m_curFileIndex;
    quint32 m_fileSize;
    QString m_fileBase;
    QString m_fileExt;
    bool m_isFirstWrite;
    bool m_bSuccess = TRUE;
    VBLFileStatisticsEx fileStatistics = { sizeof(fileStatistics)};
    QIODevice::OpenMode m_mode;
};

class CANASCLogWriter : public LogWriter
{
public:
    explicit CANASCLogWriter(const QString &fileName, quint32 maxfileSize, quint32 maxBackupFiles, QObject *parent = nullptr);
    ~CANASCLogWriter();
    void writeFrame(const FrameData &frame);
    void closeFile();
private:
    void TransformFrameToCanoeFormat(const FrameData &frame);
    void writeHead();
    void writeTail();
    void writeWithFieldWidth(int width, QString content);
    void writeSpace();
    void writeNewLine();

    const int m_timeStampFieldWidth = 10;
    const int m_canFdBusFieldWidth = 7;
    const int m_channelFieldWidth = 1;
    const int m_dirFieldWidth = 2;
    const int m_canFdMsgIdFieldWidth = 10;
    const int m_symbolicNameFieldWidth = 32;
    const int m_canFdBRSFieldWidth = 1;
    const int m_canFdESIFieldWidth = 1;
    const int m_canFdDLCFieldWidth = 1;
    const int m_canFdDataLenFieldWidth = 2;
    const int m_stdMsgIdFieldWidth = 15;
    const int m_stdDFieldWidth = 15;
    const int m_stdDataLenFieldWidth = 2;
    const int m_canFdFlagsWidth = 4;
    const int m_singleCharFieldWidth = 1;
    const int m_canFdMsgDurationWidth = 6;
    const int m_canFdMsgLenWidth = 3;
    const QString m_space = " ";
    const QString m_newLine = "\n";
    const QString m_canFdBusFormat = "CANFD";

    QTextStream *m_stream;
};

class CANBlfLogWritter : public LogWriter {
public:
    explicit CANBlfLogWritter(const QString &fileName, quint32 maxFileSize, quint32 maxBackupFiles, QObject *parent = nullptr);
    ~CANBlfLogWritter();
    void writeFrame(const FrameData &frame);
    void setHead();
    void closeFile();
private:
    VBLCANMessage2 m_canFrm;
    VBLCANFDMessage64_2 m_canFdFrm;
};

class BINLogWriter : public LogWriter
{
public:
    explicit BINLogWriter(const QString &fileName, quint32 maxfileSize, quint32 maxBackupFiles, QObject *parent = nullptr);
    ~BINLogWriter();
    void writeFrame(const FrameData &frame);
private:
    quint8 getBusInfo(const FrameData &frame);
    QDataStream *m_stream;
};

class UDSLogWriter : public LogWriter {
public:
    explicit UDSLogWriter(const QString &fileName, quint32 maxFileSize, quint32 maxBackupFiles, QObject *parent = nullptr);
    ~UDSLogWriter();
    void writeFrame(const UdsLogFormat &logFrame);
    void closeFile();
private:
    QString parseUdsLogState(int state);
    void writeHead();
    void writeTail();
    QTextStream *m_stream;
};

class LINBlfLogerWriter : public LogWriter {
public:
    explicit LINBlfLogerWriter(const QString &fileName, quint32 maxFileSize, quint32 maxBackupFiles, QObject *parent = nullptr);
    ~LINBlfLogerWriter();
    void writeFrame(const FrameData &frame);
    void setHead();
    void closeFile();
private:
    VBLLINMessage2 m_linFrm;
};

class FlexrayAscLogWriter : public LogWriter {
public:

    explicit FlexrayAscLogWriter(const QString &fileName, quint32 maxFileSize, quint32 maxBackupFiles, IProject *p,  QObject *parent = nullptr);
    ~FlexrayAscLogWriter();

    void writeFrame(const FrameData &frame);
    void closeFile();
private:
    void writeHead();
    void writeTail();
    QTextStream *m_stream = nullptr;
    IProject *m_pro = nullptr;
};


class FlexrayBlfLogWriter : public LogWriter {
public:
    explicit FlexrayBlfLogWriter(const QString &fileName, quint32 maxFileSize, quint32 maxBackupFiles, IProject *p, QObject *parent = nullptr);
    ~FlexrayBlfLogWriter();
    void writeFrame(const FrameData &frame);
    void setHead();
    void closeFile();
private:
    IProject *m_pro = nullptr;
    VBLFLEXRAYVFrReceiveMsgEx m_flexrayFrm;
};

class BlfLogWritter : public LogWriter {
public:
    explicit BlfLogWritter(const QString &fileName, quint32 maxFileSize, quint32 maxBackupFiles, QObject *parent = nullptr);
    ~BlfLogWritter();
    void writeFrame(const FrameData &frame);
    void setHead();
    void closeFile();
private:
    VBLCANMessage2 m_canFrm;
    VBLCANFDMessage64_2 m_canFdFrm;
    VBLFLEXRAYVFrReceiveMsgEx m_flexrayFrm;
};


#endif // LOGWRITER_H
