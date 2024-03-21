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

enum ConvertFinishedState {
    ConvertStoppedParsing,
    ConvertStoppedCollecting,
    ConvertStoppedWriting,
    ConvertWriteFailed,
    ConvertSuccess
};

class ConvertorWorker;

class LogToCsvConvertor : public QObject
{
    Q_OBJECT
public:
    explicit LogToCsvConvertor(QObject *parent = nullptr);
    ~LogToCsvConvertor();
    void startConvert();
    void cancelConvert();
    void setInputLogName(const QString &logName);
signals:
    void sigCurrentParseProgress(int value);
    void sigCollectingFrameProgress(int value);
    void sigCurrentWriteProgress(int value);
    void sigStartConvert();
    void sigCancelConvert();
    void sigSetInputLogName(const QString &logName);
    void sigConvertFinished(const ConvertFinishedState &state);

private:
    ConvertorWorker *m_convertorWorker;
    QThread *m_workThread;
    QString m_logName;
};

class ConvertorWorker : public QObject
{
    Q_OBJECT
public:
    enum ConvertState {
        ConvertStopped,
        ConvertParsing,
        ConvertCollecting,
        ConvertWriting
    };


    explicit ConvertorWorker( QObject *parent = nullptr);
    ~ConvertorWorker();

    void startConvert();
    void cancelConvert();

signals:

    void sigCurrentParseProgress(int value);
    void sigCurrentCollectingFrameProgress(int value);
    void sigCurrentWriteProgress(int value);
    void sigCancelParsing();
    void sigWorkerFinished(const ConvertFinishedState &state);
public slots:
    void setInputLogName(const QString &logName);
    void writeData(QList<BusDataFrame>dataframes,bool ok);
    void writeFinish();

private:
    bool collectFrameToStringData(QtCSV::StringData &strData, QList<BusDataFrame> &m_frameList,bool ok);
    bool wirteToCsv(const QtCSV::StringData &strData);
    void parseFromDBC(QtCSV::StringData &strData, BusDataFrame &fd);
    QString formatHexNumber(uint64_t input);
    QString formatByteArray(const void* data, int length);
    const QString SUFFIX_CSV = ".csv";
    QString m_inputLogName;
    LogParser *m_logParser;
    QtCSV::Notifier *m_notifier;
    ConvertState m_convertState = ConvertStopped;
    QList<BusDataFrame> m_frameList;
    QtCSV::StringData strData;
    int m_time = 0;
};
Q_DECLARE_METATYPE(ConvertFinishedState)

#endif // LOGTOCSVCONVERTOR_H
