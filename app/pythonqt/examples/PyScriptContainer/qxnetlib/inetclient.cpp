#include "inetclient.h"
#include "inetclient_p.h"
#include "ienginebackend.h"
#include "framedispatcher.h"
#include "log.h"

#include <QEventLoop>
#include <QTimer>

XNL_BEGIN_NAMESPACE

const QString APP_VERSION = "1.0.2";

INetClientPrivate::INetClientPrivate(INetClient *parent)
    : q_ptr(parent)
{
    Q_Q(INetClient);

    initHAL();
}

INetClientPrivate::~INetClientPrivate()
{
    if (m_workerThread) {
        m_workerThread->quit();
        m_workerThread->wait();
    }
    if (m_driverThread) {
        m_driverThread->quit();
        m_driverThread->wait();
    }
}

void INetClientPrivate::initHAL()
{
    Q_Q(INetClient);

    m_hal = new IEngineBackend();
    m_driverThread = new QThread();
    m_hal->moveToThread(m_driverThread);
    //connect(m_driverThread, &QThread::started, m_hal, &HAL::run);
    connect(m_driverThread, &QThread::finished, m_hal, &HAL::deleteLater);
    connect(m_driverThread, &QThread::finished, m_driverThread, &QThread::deleteLater);
    connect(m_hal, &HAL::frameReceived, q, &INetClient::frameReceived);
    connect(m_hal, &HAL::devConnected, q, [this]() {emit q_ptr->devConnStateChanged(true);});
    connect(m_hal, &HAL::devDisconnected, q, [this]() {emit q_ptr->devConnStateChanged(false);});
    m_driverThread->start();

    m_frameDispatcher = new FrameDispatcher(q, m_hal);
    m_workerThread = new QThread();
    m_frameDispatcher->moveToThread(m_workerThread);
    //connect(m_driverThread, &QThread::started, m_hal, &HAL::run);
    connect(m_workerThread, &QThread::finished, m_frameDispatcher, &FrameDispatcher::deleteLater);
    connect(m_workerThread, &QThread::finished, m_workerThread, &QThread::deleteLater);
    connect(m_hal, &HAL::frameReceived, m_frameDispatcher, &FrameDispatcher::handle_frameReceived);
    m_workerThread->start();
}

void INetClientPrivate::startRxWorker()
{
    Q_Q(INetClient);

//    m_receiverThread = new QThread;
//    m_receiver = new IFrameReceiver(q);
//    m_receiver->moveToThread(m_receiverThread);
//    connect(m_receiverThread, &QThread::started, m_receiver, &IFrameReceiver::doWork);
//    connect(m_receiver, &IFrameReceiver::finished, m_receiverThread, &QThread::quit);
//    connect(m_receiver, &IFrameReceiver::finished, m_receiver, &IFrameReceiver::deleteLater);
//    connect(m_receiverThread, &QThread::finished, m_receiverThread, &QThread::deleteLater);
//    connect(m_receiver, &IFrameReceiver::signalValueUpdate, q, &INetClient::signalValueUpdate);
//    m_receiverThread->start();

#ifndef F_NO_DEBUG
    QLOG_INFO() << "RxWorker thread is started";
#endif
}

void INetClientPrivate::stopRxWorker()
{
//    if(m_receiverThread && (!m_receiverThread->isFinished())) {
//        m_receiverThread->quit();
//        if(!m_receiverThread->wait()) {
//#ifndef F_NO_DEBUG
//            QLOG_WARNING() << "RxWorker thread can't be stopped.";
//#endif
//        }
//#ifndef F_NO_DEBUG
//        QLOG_INFO() << "RxWorker thread is finished";
//#endif
//    }
}

QString INetClientPrivate::getDevInfo()
{
    Q_Q(INetClient);

//    connect(m_hal, &HAL::commandReceived, this, &INetClientPrivate::onCommandReceived);

//    m_devInfo.clear();

//    QByteArray raw = ICmdFrame::buildCfgCmdGetVersion();
//    q->sendRawData(raw);

//    QEventLoop loop;
//    QTimer timer;
//    timer.setSingleShot(true);
//    connect(&timer, &QTimer::timeout, &loop, &QEventLoop::quit);
//    QObject::connect(this, &INetClientPrivate::cmdDevInfoResponsed, &loop, &QEventLoop::quit);
//    timer.start(200);
//    loop.exec();

//    if (!timer.isActive()) {
//        return QString();
//    }

//    disconnect(m_hal, &HAL::commandReceived, this, &INetClientPrivate::onCommandReceived);
//#ifndef F_NO_DEBUG
//    qCDebug(ican_client) << tr("devInfo = %1").arg(m_devInfo);
//#endif
    return m_devInfo;
}

INetClient::INetClient(QObject *parent)
    : QObject(parent)
    , d_ptr(new INetClientPrivate(this))
{
    Q_D(INetClient);

    qRegisterMetaType<NetFramePointer>("NetFramePointer");
}

INetClient::~INetClient()
{
    delete d_ptr;
}

void INetClient::setServerAddress(int port, const QString &ip)
{
    Q_D(INetClient);
    QMetaObject::invokeMethod(d->m_hal, "setServerAddress",
                              Qt::BlockingQueuedConnection,
                              Q_ARG(const QString &, ip),
                              Q_ARG(int, port));

}

bool INetClient::connectDevice(const QString &devName)
{
    Q_D(INetClient);
    bool isConnected = false;

    QMetaObject::invokeMethod(d->m_hal, "connectDevice",
                              Qt::BlockingQueuedConnection,
                              Q_RETURN_ARG(bool, isConnected),
                              Q_ARG(const QString &, devName));

    return isConnected;
}

bool INetClient::disconnectDevice()
{
    Q_D(INetClient);

    bool isDisonnected = false;
    QMetaObject::invokeMethod(d->m_hal, "disconnectDevice",
                              Qt::BlockingQueuedConnection,
                              Q_RETURN_ARG(bool, isDisonnected));
    return isDisonnected;
}

bool INetClient::isConnected() const
{
    Q_D(const INetClient);
    return d->m_hal->isConnected();
}

QStringList INetClient::availableDevices() const
{
    Q_D(const INetClient);

    QStringList sl;
    QMetaObject::invokeMethod(d->m_hal, "requestAvailableDevices",
                              Qt::BlockingQueuedConnection
                              );


    QEventLoop loop;
    QTimer timer;
    timer.setSingleShot(true);
    connect(&timer, &QTimer::timeout, &loop, &QEventLoop::quit);
    connect(d->m_hal, &HAL::devListChanged, this, [&](const QStringList devList){
        sl = devList;
        loop.quit();
    });
    timer.start(200);
    loop.exec();

    return sl;
}

QString INetClient::getDevInfo()
{
    Q_D(INetClient);
    return d->getDevInfo();
}

void INetClient::sendRawData(const QByteArray &raw)
{
    Q_D(INetClient);
    QMetaObject::invokeMethod(d->m_hal, "sendRawData",
                              Qt::QueuedConnection,
                              Q_ARG(const QByteArray &, raw));
}

void INetClient::startRxWorker()
{
    Q_D(INetClient);
    d->startRxWorker();
}

void INetClient::stopRxWorker()
{
    Q_D(INetClient);
    d->stopRxWorker();
}

void INetClient::rteSetEcuActive(bool isActived)
{
    Q_D(INetClient);
    QMetaObject::invokeMethod(d->m_frameDispatcher, "handle_setEcuActive",
                              Qt::QueuedConnection,
                              Q_ARG(bool, isActived));
}

QString INetClient::getLibVersion() const
{
    return APP_VERSION;
}

XNL_END_NAMESPACE
