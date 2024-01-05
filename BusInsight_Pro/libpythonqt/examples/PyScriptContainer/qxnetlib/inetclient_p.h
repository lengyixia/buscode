#ifndef INETCLIENT_P_H
#define INETCLIENT_P_H

#include "inetclient.h"

#include <QThread>

XNL_BEGIN_NAMESPACE

class HAL;
class FrameDispatcher;

class INetClientPrivate : public QObject
{
    Q_OBJECT
    Q_DECLARE_PUBLIC(INetClient)
public:
    INetClientPrivate(INetClient *parent);
    virtual ~INetClientPrivate();

    void initHAL();
    void startRxWorker();
    void stopRxWorker();
    QString getDevInfo();

    INetClient * const q_ptr;
    HAL *m_hal = nullptr;
    QThread *m_driverThread = nullptr;
    FrameDispatcher *m_frameDispatcher = nullptr;
    QThread *m_workerThread = nullptr;
    QString m_devInfo;

public slots:

signals:

};

XNL_END_NAMESPACE

#endif // INETCLIENT_P_H
