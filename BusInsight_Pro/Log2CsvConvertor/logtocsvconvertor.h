#ifndef LOGTOCSVCONVERTOR_H
#define LOGTOCSVCONVERTOR_H

#define SAPA_SUPPORT
#include <QObject>
#include <QMetaType>

#include "writer.h"
#include "stringdata.h"
#include "notifier.h"
#include "busdataframe.h"
#include "logparser.h"
#include "replaythread.h"

enum ConvertFinishedState {
    ConvertStoppedParsing,
    ConvertStoppedCollecting,
    ConvertStoppedWriting,
    ConvertWriteFailed,
    ConvertSuccess
};

class ConvertorWorker;

class LogToCsvConvertor : public QThread
{
    Q_OBJECT
public:
    explicit LogToCsvConvertor(const ReplayInfo &info,QObject *parent = nullptr);
    ~LogToCsvConvertor();
    void startConvert();
    void cancelConvert();
    void setInputLogName(const QString &logName);

    /// @date: 2024.08.23 change by jyq
    /// @brief:通过调用回访解析log文件线程来此处解析日志文件
    bool canSend();
    void resetReplayInfo(const ReplayInfo &info);

    /// @date: 2024.08.23 change by jyq
    /// @brief:停止解析
    void stopSend();

protected:
    void run() override;

signals:
    void sigCurrentWriteProgress(int value);
    void sigSetInputLogName(const QString &logName);
    void sigConvertFinished(const ConvertFinishedState &state);

    void replayOver(bool ispause);
private:
    ConvertorWorker *m_convertorWorker;
    QString m_logName;
    QString m_inputLogName;
    const QString SUFFIX_CSV = ".csv";

    void readLinesFromeFile();
    void readLineFromeAscFile();
    void readLineFromeBlfFile();
    void startParse();
    void parseLogFrame(std::vector<std::shared_ptr<BusDataFrame>> &dataFrames);

    /// @date: 2024.08.23 change by jyq
    /// @brief:把解析的帧转化为可见文本格式
    void collectFrameToStringData(QtCSV::StringData &strData,std::vector<std::shared_ptr<BusDataFrame> > &dataFrames);

    /// @date: 2024.08.23 change by jyq
    /// @brief:将解析出来的可见文本写入一个csv文件中
    bool wirteToCsv(const QtCSV::StringData &strData);
    QString formatHexNumber(uint64_t input);
    QString formatByteArray(const void* data, int length);

    ReplayInfo m_replayInfo;
    bool m_running = false;
    ReplayParseThread *m_parseThread = nullptr;
    QMutex m_mutex;
    QQueue<std::shared_ptr<BusDataFrame>> m_dataQueue;

    QtCSV::StringData strData;
    QtCSV::Notifier *m_notifier;
    bool isFirstWrite = true;
    int index = 1;
    quint64 TotalLines = 0;
};
Q_DECLARE_METATYPE(ConvertFinishedState)

#endif // LOGTOCSVCONVERTOR_H
