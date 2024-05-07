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

    bool canSend();
    void resetReplayInfo(const ReplayInfo &info);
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

    void collectFrameToStringData(QtCSV::StringData &strData,std::vector<std::shared_ptr<BusDataFrame> > &dataFrames);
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
