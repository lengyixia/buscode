//#ifndef CANTRANSMITTER_H
//#define CANTRANSMITTER_H

//#include <QObject>
//class CanPeriodicMessage;
//class QTimer;

//class CanTransmitter : public QObject
//{
//    Q_OBJECT
//public:
//    static void appendMsgToTransmitter(CanPeriodicMessage *msg);
//    static void removeMsgFromTransmitter(CanPeriodicMessage *msg);

//    CanTransmitter(const QString &chnName,QObject *parent = nullptr);
//    int getMessageCount() const { return m_allMessages.size(); }
//    void appendMessage(CanPeriodicMessage *msg) { m_allMessages.append(msg); }
//    void removeMessage(CanPeriodicMessage *msg) { m_allMessages.removeOne(msg); }

//private slots:
//    void onTimeOut();

//private:
//    QList<CanPeriodicMessage*> m_allMessages;
//    QString m_chnName;
//    QTimer *m_timer;
//    quint64 m_lastTime;
//};

//#endif // CANTRANSMITTER_H
