#ifndef LOGPARSER_H
#define LOGPARSER_H

#include <QList>
#include <QFile>
#include <QDataStream>
#include <QTextStream>
#include <QObject>
#include "busdataframe.h"
#include <QMutex>
#include <QMutexLocker>
#include <QQueue>
#include "binlog.h"

enum LogVersion {
    LogVersionInvalid = -1,
    LogVersion0 = 0,
    LogVersion1,
    LogVersion2
};
enum LogHeadVersion {
    LogHeadVersion0 = 0,
    LogHeadVersion1,
    LogHeadVersion2
};

//解析日志文件
class LogParser : public QObject
{
    Q_OBJECT
public:
    enum ParsingState {
        ParseReady,   //就绪，初始化时状态
        ParseRunning, //正在转化
        ParseStopped  //转换停止
    };
    explicit LogParser(const QString &fileName, QObject *parent = nullptr);
    ~LogParser(){}
    virtual bool parseFileToList(){return false;}
    virtual bool startParse(bool isConvert = false){
        m_isConvert = isConvert;
        return parseFileToList();
    }
    virtual bool stopParse() {
        m_running = false;
        return true;
    }

public:
    ParsingState m_parseState = ParseReady;
    bool m_running = true;
    bool m_isConvert = false;
    size_t getDataReadSize();
    void pushBack(const BusDataFrame &newdata);
    BusDataFrame getFirst();
    BusDataFrame refFirst();
    bool dataEmpty();
    void clearAlldata();

    QList<BusDataFrame> getQueue();
    void freeQueue();

signals:
    void sigCurrentParseProgress(int value);
    void sigParseDone();
    void resolvedDate(QList<BusDataFrame>dataframes,bool ok);
    void readFinish();
public slots:
    void cancelParse();
protected:
    const QString m_wizBusVersionName = "WIZBUS.L";
    QList<BusDataFrame> allLogData;
    QString m_fileName;
    LogVersion m_logVersion = LogVersionInvalid;
    LogHeadVersion m_logHeadVersion;
    const int m_headLen = 12;
    const int m_maxFramesNum = 30000;  //最大3万条
};

//解析ASC日志文件
class ASCLogParser : public LogParser
{
public:
    ASCLogParser(const QString &fileName,QObject *parent = nullptr);
    virtual ~ASCLogParser();
    static bool parseLineToFrame(QString &line, BusDataFrame *frame);
    static bool parseLineToFrFrame(QString &line, BusDataFrame *frame);
    bool parseFileToList() override;
    quint8 getHeadLines();
    quint64 skipToFrameAndGetPos(quint64 n);

private:
    QFile *ascFile;
    QTextStream *stream;
public:

};

//解析BLF日志文件
class BLFLogParser : public LogParser
{
  public:
    BLFLogParser(const QString &fileName, QObject *parent = nullptr);
    virtual ~BLFLogParser();
    bool parseObjectToCanFrame(BusDataFrame *busframe,const VBLCANMessage1 &canMsg, qint64 StartTimeStamp);
    bool parseObjectToCanFrame(BusDataFrame *busframe,const VBLCANErrorFrameExt &canErrMsg, qint64 StartTimeStamp);
    bool parseObjectToCanFdFrame(BusDataFrame *busframe,const VBLCANFDErrorFrame64 &canFdErrMsg, qint64 StartTimeStamp);
    bool parseObjectToCanFdFrame(BusDataFrame *busframe,const VBLCANFDMessage64_1 &canFdMsg,qint64 StartTimeStamp);
    bool parseObjectToFlexRayFrame(BusDataFrame* busframe,const VBLFLEXRAYVFrReceiveMsgEx &flexRayMsg,qint64 StartTimeStamp);
    bool parseObjectToLinFrame(BusDataFrame *busframe,const VBLLINMessage &linMsg,qint64 StartTimeStamp);

    bool parseFileToList() override;
//    bool skipToFrameObiect(int index);
//    void parseBlfLogPosToFrameIndex();

    qint64 calCurrentTime(qint64 cur,qint64 orignalTime);
    qint64 calRelativeTime(qint64 cur);

private:
//    HANDLE m_blfFile=nullptr;
    quint64 totalObjectsNum = 0;
//    VBLFileStatisticsEx m_Statistic;

    qint64 m_lastTime = 0;  //记录第一帧的相对时间
    qint64 m_firstTime = 0;
    bool m_isFirst;

    bool sendTime = true;
};

//解析CSV日志文件
class CSVLogParser : public LogParser
{
  public:
    CSVLogParser(const QString &fileName, QObject *parent = nullptr);
    virtual ~CSVLogParser(){}
    static bool parseLineToFrame(QString &line, BusDataFrame *frame);
    bool parseFileToList();
};

//解析BIN日志文件
class BINLogParser : public LogParser
{
  public:
    BINLogParser(const QString &fileName, QObject *parent = nullptr);
    ~BINLogParser(){}
    static bool parseSegToFrame(QDataStream &stream, BusDataFrame *fd);
    bool parseFileToList();
    bool parseLogHead(QDataStream &stream, QFile &file);
};


#endif // LOGPARSER_H
