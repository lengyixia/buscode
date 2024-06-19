#include "prot_iso13400.h"
#include <QNetworkDatagram>

#include <QDataStream>
#include <QNetworkInterface>
#include <QObject>
#include <QTcpSocket>
#include <QUdpSocket>
#include <QTimer>
#include <QDebug>
#include <QThread>
#include <qabstractsocket.h>

PCliet client=nullptr;

DoIPClient::DoIPClient(QObject *parent)
    :QObject(parent)
{
    //建立的一个UDP,用来收听车辆广播发送的数据
    m_udpSocket = new QUdpSocket(this);
    m_udpSocket->bind(m_remotePort,QUdpSocket::ShareAddress);
    connect(m_udpSocket, &QUdpSocket::readyRead, this, &DoIPClient::readPendingUDPDatagrams);

    m_tcpSocket = new QTcpSocket(this);
    connect(m_tcpSocket, &QTcpSocket::connected, this, &DoIPClient::tcpConnected);
    connect(m_tcpSocket, &QTcpSocket::disconnected, this, &DoIPClient::tcpDisConnected);
    connect(m_tcpSocket, &QTcpSocket::readyRead, this, &DoIPClient::readPendingTCPDatagrams);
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

void DoIPClient::scanNetWorkInterfaces(QList<QHostAddress>& addr)
{
    addr = QNetworkInterface::allAddresses();
}

void DoIPClient::setUserConnectInfo(bool enable, char *ip, int port)
{
    m_UseUserIp=enable;
    m_remoteIp=QString(ip);
    m_remotePort=port;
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
    if (m_tcpSocket->state()==QTcpSocket::ConnectedState) {
        m_tcpSocket->write(data);
    }
}

void refreshAvailableInterfaces(QList<QNetworkAddressEntry>& m_interface)
{
    QList<QNetworkInterface> allInterfaces = QNetworkInterface::allInterfaces();
    for(auto& interface : allInterfaces) {
        if ((interface.flags() & QNetworkInterface::IsUp) \
            && (interface.flags() & QNetworkInterface::IsRunning)) {

            QList<QNetworkAddressEntry> entries = interface.addressEntries();
            //There are two ip s in one entry, one is ipv4, the other one is ipv6
            for (auto entry : entries) {
                if (!entry.broadcast().isNull()) {
                    m_interface.append(std::move(entry));
                }
            }
        }
    }
}

void DoIPClient::sendVehicleIdentificationRequest()
{

    if (m_udpSocket) {
        QByteArray header = buildDoIPHeader(DOIP_GENERIC_HEADER_VERSION, DOIP_GENERIC_HEADER_VERSION^0xFF, DOIPAdu::DOIP_PT_VID_REQ, 0);
        int udpwritten=-1;
        switch ((UdpCastType)udpMode) {
        case Broadcast:
        {
            QList<QNetworkAddressEntry> m_interface;
            refreshAvailableInterfaces(m_interface);
            for (auto& entry : m_interface) {
                QHostAddress hostAddr = entry.broadcast();
                udpwritten = m_udpSocket->writeDatagram(header,hostAddr, udpDetectPort);
            }
        }
            break;
        case SingleCast://单播
        {
            udpwritten = m_udpSocket->writeDatagram(header,QHostAddress(udpdetectAddr) , udpDetectPort);
        }
            break;
        case MultiCast:
        {
           udpwritten=m_udpSocket->writeDatagram(header,QHostAddress(groupAddr) ,udpDetectPort);
        }
        default:
            break;
        }
        if (udpwritten==header.size()) {
            qDebug() << "udp write successfull";
        } else {
            qDebug() << "udp write failed";
        }
    }

}

void DoIPClient::tcpConnected()
{
    isTcpConnect=true;
}

void DoIPClient::parseReceivedData(const QByteArray &data)
{
    quint8 doipVersion;
    quint8 doipInverseVersion;
    quint16 payLoadType;
    qint32 payLoadLength;
    QByteArray payloadData;
    int headLen = sizeof(doipVersion) + sizeof(doipInverseVersion) + sizeof(payLoadType) + sizeof(payLoadLength);

    if (data.size() < headLen) {
        return;
    }
    QDataStream stream(data);
    stream >> doipVersion >> doipInverseVersion >> payLoadType >> payLoadLength;

    if (data.size() < (headLen + payLoadLength)) {
        return;
    }

    payloadData.resize(payLoadLength);

    char *ch = payloadData.data();
    stream.readRawData(ch, payLoadLength);

    switch (payLoadType) {
    case DOIPAdu::DOIP_PT_VID_ANNOUNCE:
    {
        qDebug()<<"DOIP_PT_VID_ANNOUNCE";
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

    }
        break;
    /*
        DOIP_PT_DIAG_MESSAGE_PACK is a tcp ack, with not paylaod

        DOIP_PT_DIAG_MESSAGE is doip ack, with uds payload
    */
    case DOIPAdu::DOIP_PT_DIAG_MESSAGE_PACK:
    {
        qDebug()<<"DOIP_PT_DIAG_MESSAGE_PACK";
        //break;
        QByteArray sourceAddress = payloadData.mid(0, 2);
        // QByteArray targetAddress = payloadData.mid(2, 4);
        QByteArray udsData = payloadData.mid(4); // this is a one byte ack

        NetworkNotification_t notify;
        notify.id |= sourceAddress.at(0) << 8;
        notify.id |= sourceAddress.at(1) << 0;

        notify.NotificationType = CONFIRM;
        notify.N_Resut = N_OK;
        notify.MessageData = udsData;
        break;
    }



    case DOIPAdu::DOIP_PT_DIAG_MESSAGE:
    {
        qDebug()<<"DOIP_PT_DIAG_MESSAGE";
        QByteArray sourceAddress = payloadData.mid(0, 2);
        // QByteArray targetAddress = payloadData.mid(2, 4);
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

        break;
    }        
    case DOIPAdu::DOIP_PT_RA_RSP:
    {
        qDebug()<<"DOIP_PT_RA_RSP";
         break;
    }
    case DOIPAdu::DOIP_PT_ALIVE_CHECK_RSP:
    {
        qDebug()<<"DOIP_PT_ALIVE_CHECK_RSP";
        qInfo() << __func__ << "alive checke response:" << payloadData.toHex(' ');
        break;
    }
    default:
        qDebug()<<"default";
        break;
    }

    int parselen = headLen + payLoadLength;
    if (parselen < data.length()) {
        parseReceivedData(data.mid(parselen));
    }
}

quint16 DoIPClient::getTargetAddress() const
{
    return m_targetAddress;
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
    if(m_tcpSocket->state()==QTcpSocket::ConnectedState)
        return true;
    if(m_UseUserIp)
        m_tcpSocket->connectToHost(QHostAddress(m_remoteIp), m_remotePort);
    else
        m_tcpSocket->connectToHost(QHostAddress(detectRemoteIp), detectRemotePort);
    return m_tcpSocket->waitForConnected(3000);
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
        detectRemotePort=datagram.senderPort();
        detectRemoteIp=datagram.senderAddress().toString();
        parseReceivedData(datagram.data());
    }
}

void DoIPClient::readPendingTCPDatagrams()
{
    QByteArray data = m_tcpSocket->readAll();
    parseReceivedData(data);
}


void DoIPClient::tcpDisConnected()
{
    isTcpConnect=false;
    isDiagnosticReady=false;
}

void DoIPClient::closeConnection()
{
    destructUDPSocket();
    destructTCPSocket();

    isDiagnosticReady = false;
}

void DoIPClient::setUdpWorkMode(int mode, const QString &addr, int port)
{
    udpMode=UdpCastType(mode);
    udpdetectAddr=addr;
    udpDetectPort=port;
   m_udpSocket->bind(port,QUdpSocket::ShareAddress);
    switch (udpMode) {
    case Broadcast:
        if(!groupAddr.isEmpty())
        {
            m_udpSocket->leaveMulticastGroup(QHostAddress(groupAddr));
            groupAddr.clear();
        }
        break;
    case SingleCast:
        if(!groupAddr.isEmpty())
        {
            m_udpSocket->leaveMulticastGroup(QHostAddress(groupAddr));
            groupAddr.clear();
        }
        break;
    case MultiCast:
    {
        m_udpSocket->joinMulticastGroup(QHostAddress(addr));
        groupAddr=addr;
    }
        break;
    default:
        break;
    }
}


int DoIPClient::send(const QByteArray &data)
{
    if(!m_tcpSocket)
        return -1;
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
        return 0;
    }
    return -2;
}
