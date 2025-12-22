#ifndef LINTRANSMITTER_H
#define LINTRANSMITTER_H

#include <QObject>
class LinPeriodicMessage;
class QTimer;

class LinTransmitter : public QObject
{
    Q_OBJECT
public:
    static void appendMsgToTransmitter(LinPeriodicMessage *msg);
    static void removeMsgFromTransmitter(LinPeriodicMessage *msg,bool needdelete);

    LinTransmitter(const QString &chnName,QObject *parent = nullptr);
    int getMessageCount() const { return m_allMessages.size(); }
    void appendMessage(LinPeriodicMessage *msg) { m_allMessages.append(msg); }
    void removeMessage(LinPeriodicMessage *msg) { m_allMessages.removeOne(msg); }

private slots:
    void onTimeOut();

private:
    QList<LinPeriodicMessage*> m_allMessages;
    QString m_chnName;
    QTimer *m_timer;
    quint64 m_lastTime;
    int m_curIdx;
};

#endif // LINTRANSMITTER_H
