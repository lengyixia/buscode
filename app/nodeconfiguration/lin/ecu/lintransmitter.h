#ifndef LINTRANSMITTER_H
#define LINTRANSMITTER_H

#include "QObject"
class LinPeriodicMessage;
class QTimer;

class LinTransmitter : public QObject
{
    Q_OBJECT
public:
    static void appendMsgToTransmitter(LinPeriodicMessage *msg);
    static void removeMsgFromTransmitter(LinPeriodicMessage *msg);

    explicit LinTransmitter(const QString &chnName,QObject *parent = nullptr);
    int getMessageCount();
    void appendMessage(LinPeriodicMessage* msg);
    void removeMessage(LinPeriodicMessage* msg);

private slots:
    void onTimeOut();

private:
    QList<LinPeriodicMessage*> m_allMessages;
    QString m_chnName;
    QTimer *m_timer = nullptr;
    quint64 m_lastTime = 0;
    int m_curIdx;
};

#endif // LINTRANSMITTER_H
