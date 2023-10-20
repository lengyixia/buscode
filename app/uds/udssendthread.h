#ifndef UDSSENDTHREAD_H
#define UDSSENDTHREAD_H

/// @date: 2023.08.30 change by name
/// @brief:
#include "udsserviceobject.h"
#include "servicetreeitem.h"
#include <QImage>
#include <QMutex>
#include <QQueue>
#include <QThread>
#include <QWaitCondition>
#include "xcommtype.h"


class UdsSendThread : public QThread
{
    Q_OBJECT

public:
    explicit UdsSendThread(UDSClient *udsClient);
    ~UdsSendThread();

    void addUdsService(ServiceTreeItem *service);
    void sendStart();
    void sendStop();
    UdsSendThreadState threadState();

public slots:
    void stopWorkThread();
    void changeInterval(int delay);

signals:
    void udsSendStarted(const QString &message);
    void allServiceSent();

protected:
    void run();

private:    
    void sendTestPresent();
    QQueue<ServiceTreeItem *> m_serviceQueue;
    QWaitCondition m_servicesAdded;
    QMutex m_mutex;
    UdsSendThreadState m_state;
    bool m_isRunning = true;
    UDSClient *m_udsClient = NULL;
    ServiceTreeItem *m_curService;
    int m_delay = 0;

    void serviceStateIndicationBeforeSendCmd(UdsServiceObject *service);
    void serviceStateIndicationAfterSendCmd(UdsServiceObject *service, QByteArray &ret, int state);
};

#endif
