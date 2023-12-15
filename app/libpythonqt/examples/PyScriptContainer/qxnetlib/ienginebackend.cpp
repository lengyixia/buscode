#include "ienginebackend.h"
#include "ienginebackend_p.h"
#include "log.h"

#include <QTcpSocket>
#include <QHostInfo>
#include <QEventLoop>
#include <QTimer>
#include <QThread>

XNL_BEGIN_NAMESPACE

IEngineBackendPrivate::IEngineBackendPrivate(IEngineBackend *parent)
    : QObject(parent)
    , q_ptr(parent)
{
    m_wStatus.store(eIdle);
    connectToServer();

    m_keepAliveTimer = new QTimer(this);
    connect(m_keepAliveTimer, &QTimer::timeout, this, &IEngineBackendPrivate::keepAliveTimeout);
    m_keepAliveTimer->setInterval(500);
}

IEngineBackendPrivate::~IEngineBackendPrivate()
{

}

void IEngineBackendPrivate::sendCommand(COMMAND command, const void *pData, int len)
{
    if(!isSockConnected() && (command != CLIENT_CONNECT))
        return;

    int pktLen = len + static_cast<int>(sizeof(COMMAND_DATA_PACKET));
    QByteArray packet(pktLen, '\0');
    COMMAND_DATA_PACKET *pPacket = reinterpret_cast<COMMAND_DATA_PACKET *>(packet.data());
    pPacket->command = command;
    pPacket->size = static_cast<quint32>(pktLen);
    if(pData != nullptr) { /* some commands can have no data (CLIENT_DISCONNECT) */
        memcpy(pPacket->data, pData, static_cast<size_t>(len)); /* copy data to the packet */
    }

#ifndef F_NO_DEBUG
    {
        QLOG_INFO() << QObject::tr("txCmd: c=%1, s=%2, d=[%3]").\
                               arg(pPacket->command).\
                               arg(pPacket->size-5).\
                               arg(QByteArray(pPacket->data, pPacket->size-5).toHex(' ').constData());
    }
#endif

    m_socket->write(packet);
}

void IEngineBackendPrivate::sendData(COMMAND command, const void *pData, int len)
{
    Q_Q(IEngineBackend);

    if (!q->isConnected()) {
        return;
    }

    qint32 pktLen = len +
            static_cast<int>(sizeof(DEVICE_DATA_PACKET)) +
            static_cast<int>(sizeof(COMMAND_DATA_PACKET));
    QByteArray packet(pktLen, '\0');
    COMMAND_DATA_PACKET *pPacket = reinterpret_cast<COMMAND_DATA_PACKET *>(packet.data());
    DEVICE_DATA_PACKET *pDeviceData = reinterpret_cast<DEVICE_DATA_PACKET *>(pPacket->data);

    pDeviceData->devId = m_connectedDeviceId;
    pDeviceData->size = static_cast<quint32>(len);
    pPacket->command = command;
    pPacket->size = static_cast<quint32>(pktLen);

    if(pData != nullptr) {
        memcpy(pDeviceData->data, pData, static_cast<size_t>(len));
    }

#ifndef F_NO_DEBUG
    {
        QLOG_DEBUG() << tr("txData: s=%1, d=[%2]").\
                                arg(pDeviceData->size).\
                                arg(QByteArray(pDeviceData->data, pDeviceData->size).toHex(' ').constData());
    }
#endif
    m_socket->write(packet);
}

bool IEngineBackendPrivate::connectToServer()
{
    if(m_socket == nullptr) {
#ifndef F_NO_DEBUG
        QLOG_INFO() << QObject::tr("create a new socket");
#endif
        m_socket = new QTcpSocket(this);
        connect(m_socket, &QTcpSocket::readyRead, this, &IEngineBackendPrivate::handleReceivedData);
        connect(m_socket, &QTcpSocket::disconnected, this, &IEngineBackendPrivate::handleSockDisconnected);
    }
#ifndef F_NO_DEBUG
    QLOG_INFO() << QObject::tr("try connecting to %1:%2").arg(m_remoteIp).arg(m_remotePort);
#endif
    m_socket->connectToHost(/*QHostAddress::LocalHost*/m_remoteIp, m_remotePort);
    m_socket->waitForConnected(100);

    if (m_socket->state() != QAbstractSocket::ConnectedState) {
#ifndef F_NO_DEBUG
        QLOG_INFO() << QObject::tr("socket has not connected, return with failure");
#endif
        return false;
    }

    setWStatus(eSocketConnected);
    QString hn = QHostInfo::localHostName();
    sendCommand(CLIENT_CONNECT, hn.toLatin1().data(), hn.size());

    return true;
}

void IEngineBackendPrivate::clearConnectionResource()
{
    // The socket should not delete directly, because close need time to do
    // some work
    m_socket->deleteLater();
    m_socket = nullptr;

    m_receivedData.clear();
    m_connectedDeviceId = -1;
    setWStatus(eIdle);
}

void IEngineBackendPrivate::handleSockDisconnected()
{
#ifndef F_NO_DEBUG
    QLOG_INFO() << QObject::tr("socket disconnected");
#endif
    clearConnectionResource();

    m_keepAliveTimer->start();
}

void IEngineBackendPrivate::keepAliveTimeout()
{
    Q_Q(IEngineBackend);

    QLOG_DEBUG() << "keep alive timeout";
    if (!isDevConnected()) {
        QLOG_DEBUG() << "keep alive timeout, triggering connect to the device" << q->devName();
        connectDevice(q->devName());
    }
}

bool IEngineBackendPrivate::connectDevice(const QString &devName)
{
    Q_Q(IEngineBackend);

    q->m_devName = devName;

    if (!isSockConnected()) {
        bool ret = connectToServer();
        if (!ret) {
            QLOG_INFO() << "connect to iengine failed, will do retry later";
            m_keepAliveTimer->start();
            return false;
        }
    }
    sendCommand(CONNECT_TO_DEVICE, devName.toLatin1().data(), devName.size());

    QEventLoop loop;
    QTimer timer;
    timer.setSingleShot(true);
    connect(&timer, &QTimer::timeout, &loop, &QEventLoop::quit);
    QObject::connect(q, &IEngineBackend::devConnected, &loop, &QEventLoop::quit);
    timer.start(200);
    loop.exec();

    if (!timer.isActive() || (m_connectedDeviceId == -1)) {
        QLOG_INFO() << "connect to device failed, will do retry later";
        m_keepAliveTimer->start();
        return false;
    }

    return true;
}

bool IEngineBackendPrivate::disconnectDevice()
{
    Q_Q(IEngineBackend);

    if (m_connectedDeviceId >= 0 ) {
        sendCommand(DISCONNECT_FROM_DEVICE, &m_connectedDeviceId, sizeof(m_connectedDeviceId));
    }

#if 0 // iengine doesn't reponse the command, should we support later?
    QEventLoop loop;
    QTimer timer;
    timer.setSingleShot(true);
    connect(&timer, &QTimer::timeout, &loop, &QEventLoop::quit);
    QObject::connect(q, &IEngineBackend::devDisconnected, &loop, &QEventLoop::quit);
    timer.start(200);
    loop.exec();

    if (!timer.isActive() || (m_connectedDeviceId != -1)) {
        return false;
    }

    return true;
#else
    emit q->devDisconnected();
    return true;
#endif
}

void IEngineBackendPrivate::open()
{
    connectToServer();
}

void IEngineBackendPrivate::close()
{
    Q_Q(IEngineBackend);

    if (q->isDisconnected())
        return;

    if (m_socket != nullptr) {
        m_socket->flush();
        m_socket->close();
    }
}

void IEngineBackendPrivate::handleReceivedData()
{
    if(!isSockConnected())
        return;

    QByteArray data = m_socket->readAll();
    m_receivedData.append(data);

    const COMMAND_DATA_PACKET *pCmdData;
    quint32 len = static_cast<quint32>(m_receivedData.size());

    //QLOG_DEBUG() << QObject::tr("rxData[%1]: d = %2").arg(len).arg(m_receivedData.toHex().constData());

    while(len > 0) {
        pCmdData = reinterpret_cast<const COMMAND_DATA_PACKET *>(m_receivedData.constData());
        if ((len < sizeof(COMMAND_DATA_PACKET)) ||
                (len < pCmdData->size)) { //partially data
            break;
        }

        processResponse(pCmdData);
        len -= pCmdData->size;
        m_receivedData.remove(0, static_cast<int>(pCmdData->size));
    }
}

void IEngineBackendPrivate::processResponse(const COMMAND_DATA_PACKET *commandData)
{
#ifndef F_NO_DEBUG
    if (commandData->command != DEVICE_DATA) {
        QLOG_INFO() << QObject::tr("rxCmd: c=%1, s=%2, d=[%3]").\
                    arg(commandData->command).\
                    arg(commandData->size-5).\
                    arg(QByteArray(commandData->data, commandData->size-5).toHex(' ').constData());
    }
#endif

    switch(commandData->command) {

    case CLIENT_CONNECT:
        setWStatus(eClientConnected);
        break;

    case REQUEST_VERSION:
        break;

    case DEVICE_DATA:
    {
        const DEVICE_DATA_PACKET *pDeviceData = reinterpret_cast<const DEVICE_DATA_PACKET *>(commandData->data);
        processDeviceData(pDeviceData);
        break;
    }
    case REQUEST_DEVICES:
        processRequestDevices(commandData->data);
        break;

    case CONNECT_TO_DEVICE:
        processConnectToDevice(commandData->data);
        break;

    case DISCONNECT_FROM_DEVICE:
        /*
        m_connectedDeviceId = -1;
        emit q->devConnected();
        */
        break;

    case DEVICE_LIST_CHANGED:
        close();
        break;

    default:
        break;
    }
}

void IEngineBackendPrivate::processRequestDevices(QString s)
{
    Q_Q(IEngineBackend);

    QStringList ql;
    QStringList devList;

    ql = s.split(",");
    for(int i = 0; i < ql.size() - 1; i += 2) {
        devList << ql[i];
    }

    emit q->devListChanged(devList);
}

void IEngineBackendPrivate::processConnectToDevice(const char *data)
{
    Q_Q(IEngineBackend);
    qint32 devId = static_cast<qint32>(*data);
    if (devId == -1) {
        return;
    }

    m_connectedDeviceId = devId;

    // We should not modify m_receivedData, since function handleReceivedData
    // modifies it in a while loop. If we do, then a dead lock maybe happen with
    // connect command inside the data.
    //m_receivedData.clear();

    setWStatus(eDeviceConnected);

    m_keepAliveTimer->stop();

    emit q->devConnected();
}

void IEngineBackendPrivate::processDeviceData(const DEVICE_DATA_PACKET *pDeviceData)
{
    Q_Q(IEngineBackend);

    QByteArray block(pDeviceData->data, static_cast<int>(pDeviceData->size));
#ifndef F_NO_DEBUG
    QLOG_TRACE() << QObject::tr("rxData: s=%1, d=[%2]").\
                arg(block.size()).\
                arg(block.toHex(' ').constData());
#endif
    q->putFrameInRxQueue(block);

    emit q->frameReceived();
//    q->handleFullData(res);
}

IEngineBackend::IEngineBackend(QObject *parent)
    : HAL(parent)
    , d_ptr(new IEngineBackendPrivate(this))
{

}

IEngineBackend::~IEngineBackend()
{

}

bool IEngineBackend::isConnected()
{
    Q_D(IEngineBackend);

    return (d->isDevConnected());
}

bool IEngineBackend::isDisconnected()
{
    Q_D(IEngineBackend);

    return (d->m_wStatus.load() == IEngineBackendPrivate::eIdle);
}


void IEngineBackend::requestAvailableDevices()
{
    Q_D(IEngineBackend);
    if (!d->isSockConnected()) {
        d->connectToServer();
    }
    d->sendCommand(REQUEST_DEVICES, nullptr, 0);
}

void IEngineBackend::setServerAddress(const QString &ip, quint16 port)
{
    Q_D(IEngineBackend);

    d->m_remoteIp = ip;
    d->m_remotePort = port;

    d->close();
}

bool IEngineBackend::connectDevice(const QString &devName)
{
    Q_D(IEngineBackend);

    return d->connectDevice(devName);
}

bool IEngineBackend::disconnectDevice()
{
    Q_D(IEngineBackend);

    return d->disconnectDevice();
}

void IEngineBackend::halWrite(const QByteArray &data)
{
    Q_D(IEngineBackend);

    if (d->m_connectedDeviceId < 0)
        return;

    return d->sendData(DEVICE_DATA, data.constData(), data.size());
}


XNL_END_NAMESPACE
