#include "prot_iso13400.h"
#include <QNetworkDatagram>
#include "doipadu.h"
#include <QDataStream>

#include <QNetworkInterface>
#include <QObject>
#include <QTcpSocket>
#include <QUdpSocket>
#include <QTimer>
#include <QDebug>
#include <QApplication>

//#include "log.h"

/// @date: 2023.08.30 change by name
/// @brief:
///
DoIPClient::DoIPClient(IProject *p, int bus, QObject *parent)
    : UDSTPLayerBase(p, bus, parent),m_UseManuset(false)
{
    scanNetWorkInterfaces();
    m_loopTimer.setInterval(m_internals);
    connect(&m_loopTimer, &QTimer::timeout, this, &DoIPClient::sendVehicleIdentificationRequest);
}

DoIPClient::~DoIPClient()
{
    closeConnection();
}

void DoIPClient::destructUDPSocket()
{
    if (m_udpSocket) {
        disconnect(m_udpSocket, &QUdpSocket::readyRead, this, &DoIPClient::readPendingUDPDatagrams);
        m_udpSocket->close();
        delete m_udpSocket;
        m_udpSocket = nullptr;
    }
}


void DoIPClient::destructTCPSocket()
{
    if (m_tcpSocket) {
        m_tcpSocket->disconnectFromHost();
        disconnect(m_tcpSocket, &QTcpSocket::connected, this, &DoIPClient::tcpConnected);
        disconnect(m_tcpSocket, &QTcpSocket::readyRead, this, &DoIPClient::readPendingTCPDatagrams);

        m_tcpSocket->close();
        delete m_tcpSocket;
        m_tcpSocket = nullptr;
    }
}

void DoIPClient::constructUDPSocket()
{
    if (multcastsig)
    {
        m_udpSocket = new QUdpSocket(this);
        m_udpSocket->setSocketOption(QAbstractSocket::MulticastTtlOption,1);
        m_udpSocket->bind(m_remotePort,QUdpSocket::ShareAddress);
        m_udpSocket->joinMulticastGroup(QHostAddress(m_remoteIp));
        connect(m_udpSocket, &QUdpSocket::readyRead, this, &DoIPClient::readPendingUDPDatagrams);
    }
    else
    {
        if (!m_udpSocket) {
            m_udpSocket = new QUdpSocket(this);
            m_udpSocket->bind(m_bindAddress, DOIP_PORT_UDP_DISCOVERY);
            connect(m_udpSocket, &QUdpSocket::readyRead, this, &DoIPClient::readPendingUDPDatagrams);
        }
    }



}

void DoIPClient::constructTCPSocket()
{
    if (!m_tcpSocket) {
        m_tcpSocket = new QTcpSocket(this);
        connect(m_tcpSocket, &QTcpSocket::connected, this, &DoIPClient::tcpConnected);
        //connect(m_tcpSocket, &QTcpSocket::disconnected, this, &DoIPClient::tcpDisConnected);
        connect(m_tcpSocket, &QTcpSocket::readyRead, this, &DoIPClient::readPendingTCPDatagrams);
        m_tcpSocket->bind(m_bindAddress);
    }
}


void DoIPClient::bindUDPSocket()
{
    destructUDPSocket();
    constructUDPSocket();
}

void DoIPClient::bindTCPSocket()
{
    destructTCPSocket();
    constructTCPSocket();
}

void DoIPClient::scanNetWorkInterfaces()
{
    m_allIPv4Addresses.clear();
    auto addresses = QNetworkInterface::allAddresses();
    for (auto item : addresses) {
        if (item.protocol() == QAbstractSocket::IPv4Protocol) {
            m_allIPv4Addresses.append(item);
        }
    }
}

void DoIPClient::setSourceAddress(uint16_t sa)
{
    m_sourceAddress = sa;
}

quint16 DoIPClient::gotTargetAddress()
{
    return m_targetAddress;
}

void DoIPClient::sendRawData(const QByteArray &ba)
{
    checkConnection();
    m_tcpSocket->write(ba);
}

QByteArray DoIPClient::buildDoIPHeader(quint8 version, quint8 inverseVersion, quint16 msgType, quint32 msgLen)
{
    QByteArray header;
    QDataStream stream(&header, QIODevice::WriteOnly);
    stream << version << inverseVersion << msgType << msgLen;
    return header;
}

void DoIPClient::buildDoipAliveCheck(QByteArray &data)
{
    data.clear();
    QByteArray header = buildDoIPHeader(DOIP_GENERIC_HEADER_VERSION, DOIP_GENERIC_HEADER_VERSION^0xFF, DOIPAdu::DOIP_PT_ALIVE_CHECK_REQ, 2);
    data += header;

    QDataStream stream(&data, QIODevice::Append);
    stream << m_sourceAddress;
}

void DoIPClient::buildRoutingActivationRequest(QByteArray &data)
{
    data.clear();
    QByteArray header = buildDoIPHeader(DOIP_GENERIC_HEADER_VERSION, DOIP_GENERIC_HEADER_VERSION^0xFF, DOIPAdu::DOIP_PT_RA_REQ, 11);
    data += header;

    QDataStream stream(&data, QIODevice::Append);
    stream << m_sourceAddress;
    stream << (quint8)0; //Activation-Type
    stream << (quint32)0; //Reserved ISO(default)
    stream << (quint32)~0;//OEM reserved
}

void DoIPClient::sendRoutingActivationRequest()
{
    QByteArray data;
    buildRoutingActivationRequest(data);
    if (m_isTcpConnected) {
        m_tcpSocket->write(data);
    }
}


void DoIPClient::sendVehicleIdentificationRequest()
{
    if (m_rebuilConnection) {
        bindUDPSocket();
        bindTCPSocket();
        m_rebuilConnection = false;
    }

    if (m_udpSocket) {
        QByteArray header = buildDoIPHeader(DOIP_GENERIC_HEADER_VERSION, DOIP_GENERIC_HEADER_VERSION^0xFF, DOIPAdu::DOIP_PT_VID_REQ, 0);
        int udpwritten=-1;
        /// @date: 2023.09.15 change by ly
        /// @brief: UDP socket add multicast function
        if (multcastsig)
        {
            QHostAddress addr(m_remoteIp);
            udpwritten = m_udpSocket->writeDatagram(header, addr, m_remotePort);
        }
        else
        {
            if(!m_UseManuset)
                udpwritten = m_udpSocket->writeDatagram(header, QHostAddress::Broadcast, DOIP_PORT_UDP_DISCOVERY);
            else //we can't use broadcast and must give a target addr when use gateway
            {
                QHostAddress addr(m_remoteIp);
                udpwritten = m_udpSocket->writeDatagram(header, addr, m_remotePort);
            }
        }



        if (udpwritten) {
            qDebug() << "udp write successfull";
        } else {
            qDebug() << "udp write failed";
        }
    }

}

void DoIPClient::setInterfaceIndex(int index)
{
    m_loopTimer.stop();

    emit sigEntityIsReady(false);
    m_isDeviceActived = false;
    m_isTcpConnected = false;
    m_isAnnounceMentAlready = false;

    QHostAddress newAddress = m_allIPv4Addresses.at(index);
    m_interfaceIndex = index;
    m_rebuilConnection = true;
    m_bindAddress = newAddress;
}

/// @date: 2023.09.12 change by ly
/// @brief:used for tcp connect and receive data directly

void DoIPClient::passdata(m_reqandresID &mreqres)
{
    bool o = true;
    m_sourceAddress = mreqres.reqid.toUInt(&o,16);
    m_targetAddress = mreqres.resid.toUInt(&o,16);
}

void DoIPClient::tcpParseData()
{
//    m_tcpSocket->disconnectFromHost();
//    disconnect(m_tcpSocket, &QTcpSocket::connected, this, &DoIPClient::tcpConnected);
//    disconnect(m_tcpSocket, &QTcpSocket::readyRead, this, &DoIPClient::readPendingTCPDatagrams);

//    m_tcpSocket->close();
//    delete m_tcpSocket;
//    m_tcpSocket = nullptr;
    m_tcpSocket = new QTcpSocket(this);
    m_tcpSocket->connectToHost("192.168.0.124", DOIP_PORT_TCP_DATA);
    constructUDPSocket();
//    m_tcpSocket = new QTcpSocket(this);
    connect(m_tcpSocket, &QTcpSocket::connected, this, &DoIPClient::tcpConnected);
    //connect(m_tcpSocket, &QTcpSocket::disconnected, this, &DoIPClient::tcpDisConnected);
    connect(m_tcpSocket, &QTcpSocket::readyRead, this, &DoIPClient::readPendingTCPDatagrams);
//    m_tcpSocket->bind(m_bindAddress);
//    QByteArray data;
//    data.resize(5);
//    data[0] = 0x31;
//    data[1] = 0x32;
//    data[2] = 0x33;
//    data[3] = 0x34;
//    data[4] = 0x35;
////    buildRoutingActivationRequest(data);
//    m_tcpSocket->write(data);

}

void DoIPClient::parseReceivedData(const QByteArray &data)
{
//    QString data1 = QString::fromLatin1(data.toHex());
    quint8 doipVersion;
    quint8 doipInverseVersion;
    quint16 payLoadType;
    quint32 payLoadLength;
    QByteArray payloadData;
    int headLen = sizeof(doipVersion) + sizeof(doipInverseVersion) + sizeof(payLoadType) + sizeof(payLoadLength);

    if (data.size() < headLen) {
        return;
    }
    QDataStream stream(data);
    stream >> doipVersion >> doipInverseVersion >> payLoadType >> payLoadLength;
//    QByteArray alldata = data;
//    doipVersion = data1.at(0).toLatin1();
//    doipInverseVersion = data1.at(1).toLatin1();
//    bool ok = true;
//    payLoadType = data1.mid(2,2).toUInt(&ok,16);
//    payLoadLength = data.mid(4,4).toUInt(&ok,16);

    if (data.size() < (headLen + payLoadLength)) {
        return;
    }

    payloadData.resize(payLoadLength);

    char *ch = payloadData.data();
    stream.readRawData(ch, payLoadLength);

    switch (payLoadType) {
    case DOIPAdu::DOIP_PT_VID_ANNOUNCE:
    {
        //if (!m_isAnnounceMentAlready) {
        // parse vin
        // pasre logical address
        // EID
        // GID
        // further action required: No further action required 0x00
        // Length CHECK TODO
        if (payloadData.size() < VINLength) return;
        m_VIN = payloadData.mid(VINIndex, VINLength);

        if (payloadData.size() < LOGICAddressIndex + LOGICAddressLength) return;
        m_logicAddress = payloadData.mid(LOGICAddressIndex, LOGICAddressLength);

        m_targetAddress = 0;
        m_targetAddress |= m_logicAddress.at(1) << 0;
        m_targetAddress |= m_logicAddress.at(0) << 8;

        if (payloadData.size() < EIDIndex + EIDLength) return;
        m_EID = payloadData.mid(EIDIndex, EIDLength);

        if (payloadData.size() < GIDIndex + GIDLength) return;
        m_GID = payloadData.mid(GIDIndex, GIDLength);

        if (payloadData.size() < FutureActionIndex + FutureActionLength) return;
        QByteArray furthureAction = payloadData.mid(FutureActionIndex, FutureActionLength);

        m_isAnnounceMentAlready = true;
        m_loopTimer.stop();
        emit sigGotUdpAnnounceMents();
        if (!m_isTcpConnected) {
            if (connectTcp()) {
                m_isTcpConnected = true;
                sendRoutingActivationRequest();
            } else {
                qDebug() << "tcp connect failed";
            }
        }
    }
        break;
    /*
        DOIP_PT_DIAG_MESSAGE_PACK is a tcp ack, with not paylaod

        DOIP_PT_DIAG_MESSAGE is doip ack, with uds payload
    */
    case DOIPAdu::DOIP_PT_DIAG_MESSAGE_PACK:
    {
        break;
        QByteArray sourceAddress = payloadData.mid(0, 2);
        QByteArray targetAddress = payloadData.mid(2, 4);
        QByteArray udsData = payloadData.mid(4); // this is a one byte ack

        NetworkNotification_t notify;
        notify.id |= sourceAddress.at(0) << 8;
        notify.id |= sourceAddress.at(1) << 0;

        notify.NotificationType = CONFIRM;
        notify.N_Resut = N_OK;
        notify.MessageData = udsData;

       // emit indication(notify);
    }


    case DOIPAdu::DOIP_PT_DIAG_MESSAGE:
    {
        QByteArray sourceAddress = payloadData.mid(0, 2);
        QByteArray targetAddress = payloadData.mid(2, 4);
        QByteArray udsData = payloadData.mid(6,payLoadLength); // this is a uds response msg

        if ((udsData.at(0) == 0x50 && udsData.at(1) == 0x02) || udsData.at(0) == 0x51) {
            tcpDisConnected();
        }
        NetworkNotification_t notify;
        notify.id = 0;
        notify.id |= sourceAddress.at(0) << 8;
        notify.id |= sourceAddress.at(1) << 0;

        notify.NotificationType = INDICATION;
        notify.N_Resut = N_OK;
        notify.MessageData = udsData;

        emit indication(notify);
        break;
    }        
    case DOIPAdu::DOIP_PT_RA_RSP:
    {
        QByteArray teLogicAddress = payloadData.mid(0, 2);
        QByteArray entityLogicAddress = payloadData.mid(2, 2);
        QByteArray routingActionRespCode = payloadData.mid(4, 1);
        QByteArray reservedISObytes = payloadData.mid(5, 4);
        if (payloadData.size() > 9) {
            QByteArray reservedOEM = payloadData.mid(9);
        }
        m_isDeviceActived = true;
        emit sigEntityIsReady(true);
        emit sigDeviceIsReady();
         break;
    }
    case DOIPAdu::DOIP_PT_ALIVE_CHECK_RSP:
    {
        qInfo() << __func__ << "alive checke response:" << payloadData.toHex(' ');
        break;
    }
    default:
        break;
    }

    int parselen = headLen + payLoadLength;
    if (parselen < data.length()) {
        parseReceivedData(data.mid(parselen));
    }
}

void DoIPClient::startTcpConnection()
{    
    if (!m_isTcpConnected) {
       sendRoutingActivationRequest();
    }
}

quint16 DoIPClient::getTargetAddress() const
{
    return m_targetAddress;
}

void DoIPClient::startBroadCastRequestVehicleId()
{
    m_loopTimer.start();
}

void DoIPClient::setTargetAddress(const quint16 &targetAddress)
{
    m_targetAddress = targetAddress;
}

quint16 DoIPClient::getSourceAddress() const
{
    return m_sourceAddress;
}

int DoIPClient::getInterfaceIndex() const
{
    return m_interfaceIndex;
}

QList<QHostAddress> DoIPClient::getAllIPv4Addresses() const
{
    return m_allIPv4Addresses;
}

bool DoIPClient::connectTcp()
{
    m_tcpSocket->connectToHost(m_entityAddress, DOIP_PORT_TCP_DATA);
    return m_tcpSocket->waitForConnected(10000);
}

QByteArray DoIPClient::getGID() const
{
    return m_GID;
}

QByteArray DoIPClient::getEID() const
{
    return m_EID;
}

QByteArray DoIPClient::getLogicAddress() const
{
    return m_logicAddress;
}

QByteArray DoIPClient::getVIN() const
{
    return m_VIN;
}

void DoIPClient::readPendingUDPDatagrams()
{
    while (m_udpSocket->hasPendingDatagrams()) {
        QNetworkDatagram datagram = m_udpSocket->receiveDatagram();
        m_entityAddress = datagram.senderAddress();
        m_remotePort=datagram.senderPort();
        m_remoteIp=datagram.senderAddress().toString();
        parseReceivedData(datagram.data());
    }
}

void DoIPClient::readPendingTCPDatagrams()
{
    QByteArray data = m_tcpSocket->readAll();
    parseReceivedData(data);
}

void DoIPClient::tcpConnected()
{
    m_isTcpConnected = true;
}

void DoIPClient::tcpDisConnected()
{
    m_isAnnounceMentAlready = false;
    m_isTcpConnected = false;
    m_isDeviceActived = false;
    emit sigEntityIsReady(false);
}

bool DoIPClient::isDeviceActived() const
{
    return m_isDeviceActived;
}

void DoIPClient::checkConnection()
{
    if (!m_isAnnounceMentAlready) {
        m_rebuilConnection = true;
        m_loopTimer.start();
        while (!m_isDeviceActived || !m_isAnnounceMentAlready || !m_isTcpConnected) {
            QThread::msleep(100);
            QApplication::processEvents();
        }
    }
}

void DoIPClient::closeConnection()
{
    m_loopTimer.stop();
    destructUDPSocket();
    destructTCPSocket();

    m_isAnnounceMentAlready = false;
    m_isTcpConnected = false;
    m_isDeviceActived = false;
    emit sigEntityIsReady(false);
}

void DoIPClient::send(quint32 id, const QByteArray &data)
{
//    checkConnection();
    quint32 msgLen = sizeof(m_sourceAddress) + sizeof(m_targetAddress) + data.length();
    QByteArray header = buildDoIPHeader(DOIP_GENERIC_HEADER_VERSION, DOIP_GENERIC_HEADER_VERSION^0xFF, DOIPAdu::DOIP_PT_DIAG_MESSAGE, msgLen);
    //1. build with doip header
    //2. send from socket
    QDataStream stream(&header, QIODevice::Append);
    stream << m_sourceAddress;
    stream << m_targetAddress;
    header.append(data);
    qint64 writenBytes = 0;
    writenBytes = m_tcpSocket->write(header);
    if (writenBytes == header.size()) {
        qDebug() << __func__ << header.toHex(' ');
    } else {
        qDebug() << "write to tcp socket failed";
        qInfo()<< "write to tcp socket failed";
    }
}
