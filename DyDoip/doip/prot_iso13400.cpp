#include "prot_iso13400.h"


PCliet client=nullptr;

DoIPClient::DoIPClient()

{
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
    buildDefaultUdpSocket();
    FD_ZERO(&rxfd);
}

DoIPClient::~DoIPClient()
{
    closeConnection();
}

void DoIPClient::destructUDPSocket()
{

}


void DoIPClient::destructTCPSocket()
{

}

void DoIPClient::buildDefaultUdpSocket()
{
    m_udpSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (m_udpSocket == INVALID_SOCKET)
    {
        printf("Failed socket() \n");
        return ;
    }
    //设置UDP接收缓冲区大小
    int bufferSize = 1024 * 1024*10; // 设置为1MB
    setsockopt(m_udpSocket, SOL_SOCKET, SO_RCVBUF, (char*)&bufferSize, sizeof(bufferSize));

//    //设置超时
//    int timeout=1;
//    setsockopt(sockServer, SOL_SOCKET, SO_RCVTIMEO, (char*)&timeout, sizeof(timeout));
     SOCKADDR_IN addr_Server; //服务器的地址等信息
     memset(&addr_Server,0,sizeof(SOCKADDR_IN));
     addr_Server.sin_family = AF_INET;
     addr_Server.sin_port = htons(DOIP_PORT_UDP_DISCOVERY);
     addr_Server.sin_addr.S_un.S_addr = INADDR_ANY;
     if (bind(m_udpSocket, (SOCKADDR*)&addr_Server, sizeof(addr_Server)) == 0)
        {//服务器与本地地址绑定
            printf("open udp socket success! \n");
            FD_SET(m_udpSocket,&rxfd);
            return;
     }
}

bool DoIPClient::buildTcpSocket()
{
    SOCKADDR_IN serverAddr;
    int status;

    if (m_tcpSocket == INVALID_SOCKET) {
        m_tcpSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (m_tcpSocket == INVALID_SOCKET) {
                goto CERROR;
        }
    }

    serverAddr.sin_family = AF_INET;
    if(m_UseUserIp)
    {
        serverAddr.sin_port = htons(m_remotePort);
        serverAddr.sin_addr.s_addr = inet_addr(m_remoteIp.c_str());
    }
    else
    {
        serverAddr.sin_port = htons(detectRemotePort);
        serverAddr.sin_addr.s_addr = inet_addr(detectRemoteIp.c_str());
    }
    status = connect(m_tcpSocket, reinterpret_cast<SOCKADDR *>(&serverAddr), sizeof(serverAddr));
    if (status != 0) {
        goto CERROR;
    }
    isTcpConnect=true;
    return true;
CERROR:
    return false;
}

void DoIPClient::recvUdpData()
{
    int bytesRecved=recvfrom(m_udpSocket,udpRecvBuffer.data(),udpRecvBuffer.size(),0,nullptr,nullptr);
}



void DoIPClient::setUserConnectInfo(bool enable, char *ip, int port)
{
    m_UseUserIp=enable;
    m_remoteIp=string(ip);
    m_remotePort=port;
}

void DoIPClient::setSourceAddress(UINT16 sa)
{
    m_sourceAddress = sa;
}

UINT16 DoIPClient::getTargetAddress()
{
    return m_targetAddress;
}

ByteArray DoIPClient::buildDoIPHeader(UINT8 version, UINT8 inverseVersion, UINT16 msgType, UINT32 msgLen)
{
    ByteArray header;
    header.emplace_back(version);
    header.emplace_back(inverseVersion);
    header.insert(header.end(),(char*)&msgType,(char*)&msgType+2);
    header.insert(header.end(),(char*)&msgLen,(char*)&msgLen+4);
    return header;
}

void DoIPClient::buildDoipAliveCheck(ByteArray &data)
{
    data.clear();
    ByteArray header = buildDoIPHeader(DOIP_GENERIC_HEADER_VERSION, DOIP_GENERIC_HEADER_VERSION^0xFF, DOIPAdu::DOIP_PT_ALIVE_CHECK_REQ, 2);
    data.insert(data.end(),header.begin(),header.end());
    data.insert(data.end(),(char*)&m_sourceAddress,(char*)&m_sourceAddress+sizeof(m_sourceAddress));
}

void DoIPClient::buildRoutingActivationRequest(ByteArray &data)
{
    data.clear();
    ByteArray header = buildDoIPHeader(DOIP_GENERIC_HEADER_VERSION, DOIP_GENERIC_HEADER_VERSION^0xFF, DOIPAdu::DOIP_PT_RA_REQ, 11);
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

void DoIPClient::parseReceivedData(const ByteArray &data)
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

int DoIPClient::tryReadyForDiagnose()
{
  if(!connectTcp())
      return -2;
  sendRoutingActivationRequest();//路由激活


}

UINT16 DoIPClient::getTargetAddress() const
{
    return m_targetAddress;
}


void DoIPClient::setTargetAddress(const UINT16 &targetAddress)
{
    m_targetAddress = targetAddress;
}

UINT16 DoIPClient::getSourceAddress() const
{
    return m_sourceAddress;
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

ByteArray DoIPClient::getGID() const
{
    return m_GID;
}

ByteArray DoIPClient::getEID() const
{
    return m_EID;
}

ByteArray DoIPClient::getLogicAddress() const
{
    return m_logicAddress;
}

ByteArray DoIPClient::getVIN() const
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

void DoIPClient::setUdpWorkMode(int mode, const std::string &addr, int port)
{
    udpMode=UdpCastType(mode);
    udpdetectAddr=addr;
    udpDetectPort=port;
    switch (udpMode) {
    case Broadcast:
        if(!groupAddr.isEmpty())
        {
            m_udpSocket;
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

int DoIPClient::getVehicleInfo(VehicleInfo *info)
{
    if(!isVehicleDetectd)
        return -1;
    strcpy(info->VIN,m_VIN.data());
    strcpy(info->EID,m_EID.data());
    strcpy(info->GID,m_GID.data());
    info->logicAddr=m_logicAddress;
    strcpy(info->ecuIpAddr,udpdetectAddr.toLatin1().data());
    info->ecuPort=udpDetectPort;
}

int DoIPClient::sendDoipdataWaitResp(const ByteArray &req, int &ackType, ByteArray &response)
{
    if(isDiagnosticReady)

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
