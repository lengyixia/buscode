#ifndef LOGTOCSVCONVERTOR_H
#define LOGTOCSVCONVERTOR_H

#define SAPA_SUPPORT
#include <QObject>
#include <QMetaType>
#include "xtrigger.h"

#include "writer.h"
#include "stringdata.h"
#include "notifier.h"
#include "logparser.h"
#include "iproject.h"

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
    explicit LogToCsvConvertor(IProject *pro, QObject *parent = nullptr);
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


    explicit ConvertorWorker(IProject *pro, QObject *parent = nullptr);
    ~ConvertorWorker();

    void startConvert();
    void cancelConvert();

    void run();

signals:

    void sigCurrentParseProgress(int value);
    void sigCurrentCollectingFrameProgress(int value);
    void sigCurrentWriteProgress(int value);
    void sigCancelParsing();
    void sigWorkerFinished(const ConvertFinishedState &state);
public slots:
    void setInputLogName(const QString &logName);

private:
    bool collectFrameToStringData(QtCSV::StringData &strData, QList<XFrameData> *m_frameList);
    bool wirteToCsv(const QtCSV::StringData &strData);
    void parseFromDBC(QtCSV::StringData &strData, XFrameData &fd);
    const QString SUFFIX_CSV = ".csv";
    QString m_inputLogName;
    IProject *m_pro;
    LogParser *m_logParser;
    QtCSV::Notifier *m_notifier;
    ConvertState m_convertState = ConvertStopped;
    QList<XFrameData> m_frameList;

};
Q_DECLARE_METATYPE(ConvertFinishedState)

#endif // LOGTOCSVCONVERTOR_H
