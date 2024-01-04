#ifndef LOGPARSER_H
#define LOGPARSER_H

#include <QList>
#include <QFile>
#include <QDataStream>
#include <QTextStream>
#include <QObject>
#include "xtrigger.h"
//#include "replayfilter.h"
#include "binlog.h"
#include <QMutex>
#include <QMutexLocker>
#include <QQueue>

#include "replaythread.h"
#include "iproject.h"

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

enum ReplayMode {
    ReplayRx,
    ReplayTx,
    ReplayRxAndTx
};

class LogParser : public QObject
{
    Q_OBJECT
public:
    enum ParsingState {
        ParseReady,   //就绪，初始化时状态
        ParseRunning, //正在转化
        ParseStopped  //转换停止
    };
    explicit LogParser(IProject *pro, const QString &fileName, QObject *parent = nullptr);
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
    void pushBack(const XFrameData& newdata);
    XFrameData getFirst();
    XFrameData refFirst();
    bool dataEmpty();

    QQueue<XFrameData> getQueue();

signals:
    void sigCurrentParseProgress(int value);
    void sigParseDone();
public slots:
    void cancelParse();
protected:
    const QString m_wizBusVersionName = "WIZBUS.L";
    QQueue<XFrameData> allLogData;
    IProject *m_pro = nullptr;
    QString m_fileName;
    LogVersion m_logVersion = LogVersionInvalid;
    LogHeadVersion m_logHeadVersion;
    const int m_headLen = 12;
    const int m_maxFramesNum = 30000;  //最大3万条
    mutable QMutex mutex;
};

//解析ASC日志文件
class ASCLogParser : public LogParser
{
  public:
    ASCLogParser(IProject *pro, const QString &fileName,QObject *parent = nullptr);
    virtual ~ASCLogParser();
    static bool parseLineToFrame(QString &line, XFrameData *frame);
    static bool parseLineToFrFrame(QString &line, XFrameData *frame);
    bool parseFileToList() override;
    quint8 getHeadLines();
    quint64 skipToFrameAndGetPos(quint64 n);
    bool isCan(QString );
private:
    QFile *ascFile;
    QTextStream *stream;
public:

};

//解析BLF日志文件
class BLFLogParser : public LogParser
{
  public:
    BLFLogParser(IProject *pro, const QString &fileName, QObject *parent = nullptr);
    virtual ~BLFLogParser();
    static bool parseObjectToCanFrame(bool IsCAN, VBLCANMessage2 &canMsg, VBLCANFDMessage64_2 &canFdMsg, XFrameData *frame);
    static bool parseObjectToFlexRayFrame(VBLFLEXRAYVFrReceiveMsgEx &flexRayMsg, XFrameData *frame);
    static bool parseObjectToLinFrame(VBLLINMessage2 &linMsg, XFrameData *frame);
    bool parseFileToList() override;
    bool skipToFrameObiect(int index);
    void parseBlfLogPosToFrameIndex(const QByteArray& arr);


private:
    HANDLE blfFile;
    quint64 totalObjectsNum = 0;
 //   int extendDLC[16] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 12, 16, 20, 24, 32, 48, 64};


    // LogParser interface
public:

};

//解析CSV日志文件
class CSVLogParser : public LogParser
{
  public:
    CSVLogParser(IProject *pro, const QString &fileName, QObject *parent = nullptr);
    virtual ~CSVLogParser(){}
    static bool parseLineToFrame(QString &line, XFrameData *frame);
    bool parseFileToList();
};

//解析BIN日志文件
class BINLogParser : public LogParser
{
  public:
    BINLogParser(IProject *pro, const QString &fileName, QObject *parent = nullptr);
    ~BINLogParser(){}
    static bool parseSegToFrame(QDataStream &stream, XFrameData *fd);
    bool parseFileToList();
    bool parseLogHead(QDataStream &stream, QFile &file);
};

#endif // LOGPARSER_H
