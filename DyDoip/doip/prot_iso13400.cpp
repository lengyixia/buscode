#include "prot_iso13400.h"
#include <Windows.h>
#include <algorithm>
#include <chrono>
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>

#include "log.h"
void coutVectorData(const std::vector<char>& data,const std::string& head )
{
    std::stringstream ss;
    for(size_t i=0;i<data.size();i++)
          ss<<' '<<std::hex<<std::setfill('0')<<std::setw(2)<<(unsigned int)(unsigned char)data.at(i);
    std::cout<<head<<ss.str()<<std::endl;
}
template <typename T>
T changeEndian(T& t){
    T t1(t);
    std::reverse((char*)&t1,(char*)&t1+sizeof(T));
    return t1;
}

template<typename T>
void streamArrayBigEndian(ByteArray& arr,T t)
{
   T t1= changeEndian(t);
   arr.insert(arr.end(),(char*)&t1,(char*)&t1+sizeof(T));
}

template<typename T>
void streamArrayLittleEndian(ByteArray& arr,T t)
{
    arr.insert(arr.end(),(char*)&t,(char*)&t+sizeof(T));
}

template <typename T>
void print_vec(const vector<T> &vec)
{
    cout << "打印vector:" << endl;
    typename vector<T>::const_iterator iter = vec.cbegin();
    while (iter != vec.cend()) {
        cout << *iter++ << "\x20";
    }
    cout << endl;
}

DoIPClient::DoIPClient(bool isIpv6):m_isIpv6(isIpv6)

{
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    buildUdpSocket();
    udpRecvBuffer.resize(4096);
    tcpRecvBuffer.resize(4096);
    ReadDataThread=std::thread(&DoIPClient::recvData,this);
}

DoIPClient::~DoIPClient()
{
    recvEnable=false;
    if(ReadDataThread.joinable())
        ReadDataThread.join();
    closeConnection();
    WSACleanup();
}


void DoIPClient::destructUDPSocket()
{
    if(m_udpSocket!=INVALID_SOCKET)
    {
        closesocket(m_udpSocket);
        m_udpSocket=INVALID_SOCKET;
    }
}


void DoIPClient::destructTCPSocket()
{
    if(m_tcpSocket!=INVALID_SOCKET)
    {
        closesocket(m_tcpSocket);
        m_tcpSocket=INVALID_SOCKET;

    }
    isTcpConnect=false;
    isDiagnosticReady=false;
}

void DoIPClient::buildUdpSocket()
{
    if(m_isIpv6)
    {
        m_udpSocket = socket(AF_INET6, SOCK_DGRAM, IPPROTO_UDP);
        if (m_udpSocket ==INVALID_SOCKET) {
            fprintf(stderr, "create ipv6 udp socket failed: %s\n", strerror(errno));
            return;
        }
        SOCKADDR_IN6 addrIn6;
        memset(&addrIn6,0,sizeof(SOCKADDR_IN6));
        addrIn6.sin6_family=AF_INET6;
        addrIn6.sin6_addr=in6addr_any;
        addrIn6.sin6_port=htons(udpDetectPort);
        if(bind(m_udpSocket,(SOCKADDR*)&addrIn6,sizeof(addrIn6))==0)
        {
            printf("open ipv6 udp socket success! \n");
            return;
        }
    }
    else
    {
        m_udpSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

        if (m_udpSocket == INVALID_SOCKET)
        {
            fprintf(stderr, "create ipv4 socket failed: %s\n", strerror(errno));
            return ;
        }
        switch (udpMode) {
        case Broadcast:{
            bool bOpt = true;
            //设置该套接字为广播类型
            setsockopt(m_udpSocket, SOL_SOCKET, SO_BROADCAST, (char*)&bOpt, sizeof(bOpt));
        }
            break;
        default:
            break;
        }

        //    //设置超时
        //    int timeout=1;
        //    setsockopt(sockServer, SOL_SOCKET, SO_RCVTIMEO, (char*)&timeout, sizeof(timeout));
        SOCKADDR_IN addr_Server;
        memset(&addr_Server,0,sizeof(SOCKADDR_IN));
        addr_Server.sin_family = AF_INET;
        addr_Server.sin_port = htons(udpDetectPort);
        addr_Server.sin_addr.S_un.S_addr = INADDR_ANY;

        if (bind(m_udpSocket, (SOCKADDR*)&addr_Server, sizeof(addr_Server)) == 0)
        {//服务器与本地地址绑定
            printf("open udp socket success! \n\r");
            return;
        }
    }
}

bool DoIPClient::buildTcpSocket()
{
    if(m_isIpv6)
    {
        if (m_tcpSocket == INVALID_SOCKET) {
            m_tcpSocket = socket(AF_INET6, SOCK_STREAM, IPPROTO_TCP);
            if (m_tcpSocket == INVALID_SOCKET) {
                return false;
            }
        }
        SOCKADDR_IN6  serverAddr;
        ZeroMemory(&serverAddr,sizeof(SOCKADDR_IN6));
        serverAddr.sin6_family=AF_INET6;
        if(m_UseUserIp)
        {
            inet_pton(AF_INET6, m_remoteIp.c_str(), &serverAddr.sin6_addr);//绑定指定地址， ipv6
            serverAddr.sin6_port = htons(m_remotePort);
        }
        else
        {
            serverAddr.sin6_port = htons(detectRemotePort);
            inet_pton(AF_INET6, detectRemoteIp.c_str(), &serverAddr.sin6_addr);//绑定指定地址， ipv6
        }

        //绑定源地止和端口
        if(ifUseUserSrcAddress)
        {
            SOCKADDR_IN6  srcAddr;
            ZeroMemory(&srcAddr,sizeof(SOCKADDR_IN6));
            srcAddr.sin6_family=AF_INET6;
            inet_pton(AF_INET6, userSrcAddress.c_str(), &srcAddr.sin6_addr);//绑定指定地址， ipv6
            srcAddr.sin6_port = htons(userPort);
            bind(m_tcpSocket,reinterpret_cast<SOCKADDR *>(&srcAddr),sizeof(srcAddr));
        }
        //设置keepavlie

        int keepalive = 1; // 开启keepalive属性
        setsockopt(m_tcpSocket, SOL_SOCKET, SO_KEEPALIVE, (char *)&keepalive , sizeof(keepalive ));

        //linux
//        int keepidle = 3; // 如该连接在60秒内没有任何数据往来,则进行探测
//        int keepinterval = 1; // 探测时发包的时间间隔为5 秒
//        int keepcount = 3; // 探测尝试的次数。如果第1次探测包就收到响应了,则后2次的不再发。
//        setsockopt(m_tcpSocket, SOL_TCP, TCP_KEEPIDLE, (void*)&keepidle , sizeof(keepidle ));
//        setsockopt(m_tcpSocket, SOL_TCP, TCP_KEEPINTVL, (void *)&keepinterval , sizeof(keepinterval ));
//        setsockopt(m_tcpSocket, SOL_TCP, TCP_KEEPCNT, (void *)&keepcount , sizeof(keepcount ));
        return connectToDevice(reinterpret_cast<SOCKADDR *>(&serverAddr),sizeof(serverAddr),isBlockConnect);
    }
    else
    {
        std::cout<<"build v4 socket"<<endl;

        if (m_tcpSocket == INVALID_SOCKET) {
            m_tcpSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
            if (m_tcpSocket == INVALID_SOCKET) {
                return false;
            }
        }

        SOCKADDR_IN serverAddr;
        ZeroMemory(&serverAddr,sizeof(SOCKADDR_IN));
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
        //绑定源地止和端口
        if(ifUseUserSrcAddress)
        {
            SOCKADDR_IN  srcAddr;
            ZeroMemory(&srcAddr,sizeof(SOCKADDR_IN));
            srcAddr.sin_family=AF_INET;
            srcAddr.sin_port = htons(userPort);
            srcAddr.sin_addr.s_addr = inet_addr(userSrcAddress.c_str());
            bind(m_tcpSocket,reinterpret_cast<SOCKADDR *>(&srcAddr),sizeof(srcAddr));
        }

        //设置keepavlie

        int keepalive = 1; // 开启keepalive属性
        setsockopt(m_tcpSocket, SOL_SOCKET, SO_KEEPALIVE, (char *)&keepalive , sizeof(keepalive ));

        //linux
//        int keepidle = 3; // 如该连接在60秒内没有任何数据往来,则进行探测
//        int keepinterval = 1; // 探测时发包的时间间隔为5 秒
//        int keepcount = 3; // 探测尝试的次数。如果第1次探测包就收到响应了,则后2次的不再发。
//        setsockopt(m_tcpSocket, SOL_TCP, TCP_KEEPIDLE, (void*)&keepidle , sizeof(keepidle ));
//        setsockopt(m_tcpSocket, SOL_TCP, TCP_KEEPINTVL, (void *)&keepinterval , sizeof(keepinterval ));
//        setsockopt(m_tcpSocket, SOL_TCP, TCP_KEEPCNT, (void *)&keepcount , sizeof(keepcount ));
        return connectToDevice(reinterpret_cast<SOCKADDR *>(&serverAddr),sizeof(serverAddr),isBlockConnect);
    }
}

void DoIPClient::recvData()
{
    timeval timeout;	// 定时变量
    timeout.tv_sec=0;
    timeout.tv_usec=1000*10;
    while(recvEnable){
        if(isTcpConnect)
        {
            fd_set rxfd;
            FD_ZERO(&rxfd);
            if(m_udpSocket!=INVALID_SOCKET)
                FD_SET(m_udpSocket,&rxfd);
            if(m_tcpSocket!=INVALID_SOCKET)
                FD_SET(m_tcpSocket,&rxfd);
            int nRet = select(0, &rxfd, NULL, NULL, &timeout);// 检测是否有套接口是否可读
            if(nRet<0)
            {
                if(errno!=EINTR)
                {
                    cout<<errno<<endl;
                    break;
                }
            }
            else
                if(nRet==0)
                {
                    //没有数据到来
                }
                else
                {
                    if (FD_ISSET(m_udpSocket, &rxfd))	// udp可读
                    {
                        int bytesRecved=recvfrom(m_udpSocket,udpRecvBuffer.data(),udpRecvBuffer.size(),0,nullptr,nullptr);
                        if(bytesRecved>0)
                        {
                            cout<<"recv UDP data:";
                            print_vec(ByteArray(udpRecvBuffer.begin(),udpRecvBuffer.begin()+bytesRecved));
                            parseReceivedData(ByteArray(udpRecvBuffer.begin(),udpRecvBuffer.begin()+bytesRecved),ByteArray(),0);
                        }
                        else  //读取数据出错
                        {
                            closesocket(m_udpSocket);
                            m_udpSocket=INVALID_SOCKET;
                        }
                    }
                    if(FD_ISSET(m_tcpSocket, &rxfd))
                    {
                        int bytesRecved=recv(m_tcpSocket,tcpRecvBuffer.data(),tcpRecvBuffer.size(),0);
                        if(bytesRecved>0)
                        {
                            parseReceivedData(ByteArray(tcpRecvBuffer.begin(),tcpRecvBuffer.begin()+bytesRecved),ByteArray(),0);

                        }
                        else
                            if(bytesRecved==0) //对方关闭了连接
                            {
                                closesocket(m_tcpSocket);
                                m_tcpSocket=INVALID_SOCKET;
                                isTcpConnect=false;
                                isDiagnosticReady=false;
                            }
                        else
                        {
                            cout<<"read fail err:"<<WSAGetLastError()<<endl;
                            if(errno!=EINTR)
                            {
                                closesocket(m_tcpSocket);
                                m_tcpSocket=INVALID_SOCKET;
                                isTcpConnect=false;
                                isDiagnosticReady=false;
                            }
                        }
                    }
                }
        }
        else{
            fd_set rxfd;
            FD_ZERO(&rxfd);
            if(m_udpSocket!=INVALID_SOCKET)
                FD_SET(m_udpSocket,&rxfd);
            int nRet = select(0, &rxfd, NULL, NULL, &timeout);// 检测是否有套接口是否可读
            if(nRet<0)
            {
                if(errno!=EINTR)
                {
                    cout<<errno<<endl;
                    break;
                }
            }
            else
                if(nRet==0)
                {
                    //没有数据到来
                }
                else
                {
                    if (FD_ISSET(m_udpSocket, &rxfd))	// udp可读
                    {
                        sockaddr_in senderAddr;
                        memset(&senderAddr, 0, sizeof(senderAddr));
                        int sendIpLen=sizeof(senderAddr),port;
                        int bytesRecved=recvfrom(m_udpSocket,udpRecvBuffer.data(),udpRecvBuffer.size(),0,(struct sockaddr*)&senderAddr,&sendIpLen);
                        ByteArray sender_ip;
                        sender_ip.resize(INET_ADDRSTRLEN);
                        inet_ntop(AF_INET, &senderAddr.sin_addr, sender_ip.data(), INET_ADDRSTRLEN);
                        port=senderAddr.sin_port;
                        if(bytesRecved>0)
                        {
//                            cout<<"recv UDP data:";
//                            print_vec(ByteArray(udpRecvBuffer.begin(),udpRecvBuffer.begin()+bytesRecved));
                            coutVectorData(ByteArray(udpRecvBuffer.begin(),udpRecvBuffer.begin()+bytesRecved),"recv UDP data:");
                            parseReceivedData(ByteArray(udpRecvBuffer.begin(),udpRecvBuffer.begin()+bytesRecved),sender_ip,port);
                        }
                        else  //读取数据出错
                        {
                            closesocket(m_udpSocket);
                            m_udpSocket=INVALID_SOCKET;
                        }
                    }
                }
        }
    }
}



void DoIPClient::setUserConnectInfo(bool enable, char *ip, int port)
{
    m_UseUserIp=enable;
    m_remoteIp=string(ip);
    m_remotePort=port;

    SPDLOG_DEBUG("enable = {},ip={},port={}", enable,m_remoteIp,port);
}

void DoIPClient::setIpVersionV6(bool b)
{
    m_isIpv6=b;
}

void DoIPClient::setSrcIpUsed(bool enable, const char *ip, int port)
{
    ifUseUserSrcAddress=enable;
    userSrcAddress=string(ip);
    userPort=port;
}

void DoIPClient::setSourceAddress(UINT16 sa)
{
    m_sourceAddress = sa;
}

ByteArray DoIPClient::buildDoIPHeader(UINT8 version, UINT8 inverseVersion, UINT16 msgType, UINT32 msgLen)
{
    ByteArray header;
    streamArrayBigEndian(header,version);
    streamArrayBigEndian(header,inverseVersion);
    streamArrayBigEndian(header,msgType);
    streamArrayBigEndian(header,msgLen);
    return header;
}

void DoIPClient::buildDoipAliveCheck(ByteArray &data)
{
    data = buildDoIPHeader(DOIP_GENERIC_HEADER_VERSION, DOIP_GENERIC_HEADER_VERSION^0xFF, DOIPAdu::DOIP_PT_ALIVE_CHECK_REQ, 2);
    streamArrayBigEndian(data,m_sourceAddress);
}

void DoIPClient::buildRoutingActivationRequest(ByteArray &data)
{
    data = buildDoIPHeader(DOIP_GENERIC_HEADER_VERSION, DOIP_GENERIC_HEADER_VERSION^0xFF, DOIPAdu::DOIP_PT_RA_REQ, 11);
    streamArrayBigEndian(data,m_sourceAddress);
    streamArrayBigEndian(data,(UINT8)0);
    streamArrayBigEndian(data,(UINT32)0);
    streamArrayBigEndian(data,(UINT32)~0);
}


void DoIPClient::sendVehicleIdentificationRequest()
{
    if (m_udpSocket!=INVALID_SOCKET) {
        ByteArray header = buildDoIPHeader(DOIP_GENERIC_HEADER_VERSION, DOIP_GENERIC_HEADER_VERSION^0xFF, DOIPAdu::DOIP_PT_VID_REQ, 0);
        sendUdpData(header);
    }
}

void DoIPClient::setMaxWaitTime(uint32_t ms)
{
    maxWaitTimeMs=chrono::milliseconds(ms);
}

void DoIPClient::parseReceivedData(const ByteArray &data,const ByteArray &addr,int port)
{
    coutVectorData(data,"recv data:");
    coutVectorData(addr,"recv addr:");
    UINT8 doipVersion;
    UINT8 doipInverseVersion;
    UINT16 payLoadType;
    UINT32 payLoadLength;
    ByteArray payloadData;
    int headLen = sizeof(doipVersion) + sizeof(doipInverseVersion) + sizeof(payLoadType) + sizeof(payLoadLength);

    if (data.size() < headLen) {
        return;
    }
    doipVersion=data.at(0);
    doipInverseVersion=data.at(1);
    payLoadType=*(UINT16*)(data.data()+2);
    payLoadLength=*(UINT32*)(data.data()+4);
    payLoadType=changeEndian(payLoadType);
    payLoadLength=changeEndian(payLoadLength);
    if (data.size() < (headLen + payLoadLength)) {
        return;
    }
    payloadData.resize(payLoadLength);
    memcpy(payloadData.data(),data.data()+headLen,payLoadLength);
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
        VehicleParamiter vihecle;
        vihecle.m_VIN = ByteArray(payloadData.begin()+VINIndex, payloadData.begin()+VINIndex+VINLength);

        if (payloadData.size() < LOGICAddressIndex + LOGICAddressLength) return;
        vihecle.m_logicAddress = ByteArray(payloadData.begin()+LOGICAddressIndex, payloadData.begin()+LOGICAddressIndex+LOGICAddressLength);

        m_targetAddress = 0;
        vihecle.m_targetAddress |= vihecle.m_logicAddress.at(1) << 0;
        vihecle.m_targetAddress |= vihecle.m_logicAddress.at(0) << 8;

        if (payloadData.size() < EIDIndex + EIDLength) return;
        vihecle.m_EID = ByteArray(payloadData.begin()+EIDIndex, payloadData.begin()+EIDIndex+EIDLength);

        if (payloadData.size() < GIDIndex + GIDLength) return;
        vihecle.m_GID = ByteArray(payloadData.begin()+GIDIndex, payloadData.begin()+GIDIndex+GIDLength);

        if (payloadData.size() < FutureActionIndex + FutureActionLength) return;
        vihecle.furtherInfo = ByteArray(payloadData.begin()+FutureActionIndex, payloadData.begin()+FutureActionIndex+FutureActionLength);

        vihecle.ecuAddress = addr;

        vihecle.ecuPort = port;

        vihecleInfos.push_back(vihecle);
    }
        break;
    /*
        DOIP_PT_DIAG_MESSAGE_PACK is a tcp ack, with not paylaod

        DOIP_PT_DIAG_MESSAGE is doip ack, with uds payload
    */
    case DOIPAdu::DOIP_PT_DIAG_MESSAGE_PACK: //肯定响应 8002
    {
        ByteArray sourceAddress = ByteArray(payloadData.begin(), payloadData.begin()+2);
        ByteArray targetAddress = ByteArray(payloadData.begin()+2, payloadData.begin()+4);
        ByteArray udsData = ByteArray(payloadData.begin()+4, payloadData.end()); // this is a one byte ack

        acknowledgeType.ackCode = CONFIRM;
        acknowledgeType.N_Code = N_ACK_Code(udsData.at(0));
        acknowledgeType.ackData = udsData;
        break;
    }

    case DOIPAdu::DOIP_PT_DIAG_MESSAGE_NACK: //否定响应
    {
        ByteArray sourceAddress = ByteArray(payloadData.begin(), payloadData.begin()+2);
        ByteArray targetAddress = ByteArray(payloadData.begin()+2, payloadData.begin()+4);
        ByteArray udsData = ByteArray(payloadData.begin()+4, payloadData.end()); // this is a one byte ack

        acknowledgeType.ackCode = NCONFIRM;
        acknowledgeType.N_Code = N_ACK_Code(udsData.at(0));
        acknowledgeType.ackData = udsData;

    }
    break;


    case DOIPAdu::DOIP_PT_DIAG_MESSAGE: //诊断数据响应 8001
    {
        ByteArray sourceAddress = ByteArray(payloadData.begin(), payloadData.begin()+2);
        ByteArray targetAddress = ByteArray(payloadData.begin()+2, payloadData.begin()+4);
        ByteArray udsData = ByteArray(payloadData.begin()+4, payloadData.end()); // this is a uds response msg

        if ((udsData.at(0) == 0x50 && udsData.at(1) == 0x02) || udsData.at(0) == 0x51) {
            destructTCPSocket();
        }
        responseData.data = udsData;
        state=RespRecvieved;
        waitResponseCv.notify_all();
        break;
    }        
    case DOIPAdu::DOIP_PT_RA_RSP:
    {
        ByteArray sourceAddress = ByteArray(payloadData.begin(), payloadData.begin()+2);
        ByteArray targetAddress = ByteArray(payloadData.begin()+2, payloadData.begin()+4);
        ByteArray rspCode = ByteArray(payloadData.begin()+4, payloadData.end());
        if(rspCode.at(0)==0x10)
        {
            isDiagnosticReady=true;
            waitResponseCv.notify_all();
        }
         break;
    }
    case DOIPAdu::DOIP_PT_ALIVE_CHECK_RSP:
    {
        break;
    }
    default:
        break;
    }

    size_t parselen = headLen + payLoadLength;
    if (parselen < data.size()) {
        parseReceivedData(ByteArray(data.begin()+parselen,data.end()),addr,port);
    }
}

int DoIPClient::tryReadyForDiagnose()
{
    if(isDiagnosticReady)
        return DOIP_SUCCESS;
    if(!isTcpConnect)
    {
        if(!buildTcpSocket())
            return ConnectFail;
    }
   return RoutingActivationRequest();
}

int DoIPClient::writeTcpData(const ByteArray &data)
{
    int ret=send(m_tcpSocket,data.data(),data.size(),0);
    if(ret==SOCKET_ERROR)
        return WriteDataFail;
    coutVectorData(data,"write data success:");
    return DOIP_SUCCESS;
}

int DoIPClient::writeUdpData(const ByteArray &data)
{
    if(m_isIpv6)
    {
        SOCKADDR_IN6 addrIn6;
        memset(&addrIn6,0,sizeof(SOCKADDR_IN6));
        addrIn6.sin6_family=AF_INET6;
        inet_pton(AF_INET6,ipv6broadecastip.data(),&addrIn6.sin6_addr);
        addrIn6.sin6_port=htons(udpDetectPort);
        int ret=sendto(m_udpSocket,data.data(),data.size(),0,(SOCKADDR*)&addrIn6,sizeof(addrIn6));
        return ret;
    }
    else
    {
     SOCKADDR_IN addr;
     addr.sin_family=AF_INET;
     addr.sin_port=htons(udpDetectPort);
     addr.sin_addr.S_un.S_addr=inet_addr("255.255.255.255");
     int ret=sendto(m_udpSocket,data.data(),data.size(),0,(SOCKADDR*)&addr,sizeof(addr));
     return ret;
    }
}

bool DoIPClient::connectToDevice(SOCKADDR* serverAddr, size_t addrSize, bool blockConnect)
{
    bool ret = false;
    if(blockConnect)
    {
        if (connect(m_tcpSocket, serverAddr, addrSize) == SOCKET_ERROR)
        {
            SPDLOG_DEBUG("connect device fail!");
            closesocket(m_tcpSocket);
            m_tcpSocket=INVALID_SOCKET;
            isTcpConnect=false;
            return false;
        }
        else
        {
            SPDLOG_DEBUG("connect device success!");
            isTcpConnect=true;
            return true;
        }
    }
    unsigned long ul = 1;
    int op=ioctlsocket(m_tcpSocket, FIONBIO, &ul); //设置为非阻塞模式
    if(SOCKET_ERROR==op)
    {
        SPDLOG_ERROR("set unblocked fail!");
        return false;
    }
    timeval tm;
    fd_set set;
    int error = -1;
    int len = sizeof(error);
    WSASetLastError(0);
    if (connect(m_tcpSocket, serverAddr, addrSize) == SOCKET_ERROR)
    {
        std::cout<<"isconnecting:"<<WSAGetLastError()<<","<<errno<<endl;;
        if(errno==EINPROGRESS||errno==0)//正在连接
        {
            tm.tv_sec  = 1;
            tm.tv_usec = 0;
            FD_ZERO(&set);
            FD_SET(m_tcpSocket, &set);
            int rt=select(0, NULL, &set, NULL, &tm);
            if( rt > 0)
            {
                cout<<"select success!"<<endl;
                SPDLOG_DEBUG("select success!");
                getsockopt(m_tcpSocket, SOL_SOCKET, SO_ERROR, (char *)&error, /*(socklen_t *)*/&len);
                SPDLOG_DEBUG("get socketopt result:{}",error);
                if(error == 0)
                {
                    cout<<"opt no error!"<<endl;
                    ret = true;
                }
                else
                    ret = false;
            }
            else
            {
                SPDLOG_DEBUG("select fail!");
                ret = false;
            }
        }
        else
        {
            SPDLOG_DEBUG("connect error!");
            ret=false;
        }
    }
    else
    {
        SPDLOG_DEBUG("connect success!");
        ret=true;
    }
    ul=0;
    op=ioctlsocket(m_tcpSocket, FIONBIO, &ul); //设置为阻塞模式
    if(SOCKET_ERROR==op)
    {
        SPDLOG_ERROR("set socket blocked fail!");
        return false;
    }

    if(!ret)
    {
        SPDLOG_DEBUG("connect device fail!");
        closesocket(m_tcpSocket);
        m_tcpSocket=INVALID_SOCKET;
        return false;
    }
    else
    {
        SPDLOG_DEBUG("connect device success!");
        isTcpConnect=true;
        return true;
    }
}

UINT16 DoIPClient::getTargetAddress() const
{
    return m_targetAddress;
}

void DoIPClient::setTargetAddress(UINT16 targetAddress)
{
    m_targetAddress = targetAddress;
}

UINT16 DoIPClient::getSourceAddress() const
{
    return m_sourceAddress;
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
}

int DoIPClient::getVehicleInfo(VehicleInfo *info,int number,int* realNumber)
{
    if(vihecleInfos.empty())
    {
        printf("vihecleInfos.empty()");
        *realNumber=0;
        return -111;
    }
    if(vihecleInfos.size()>number)
    {
      *realNumber= vihecleInfos.size();
      for(int i=0;i<number;i++)
      {
          strcpy(info[i].VIN,vihecleInfos.at(i).m_VIN.data());
          strcpy(info[i].EID,vihecleInfos.at(i).m_EID.data());
          strcpy(info[i].GID,vihecleInfos.at(i).m_GID.data());
          strcpy(info[i].ecuIpAddr,vihecleInfos.at(i).udpdetectedAddr.c_str());
          info[i].ecuPort=vihecleInfos.at(i).udpDetectedPort;
      }
      return NeedMoreSpace;
    }else
    {
        *realNumber= vihecleInfos.size();
        for(int i=0;i<vihecleInfos.size();i++)
        {
            strcpy(info[i].VIN,vihecleInfos.at(i).m_VIN.data());
            strcpy(info[i].EID,vihecleInfos.at(i).m_EID.data());
            strcpy(info[i].GID,vihecleInfos.at(i).m_GID.data());
            strcpy(info[i].ecuIpAddr,vihecleInfos.at(i).udpdetectedAddr.c_str());
            info[i].ecuPort=vihecleInfos.at(i).udpDetectedPort;
        }

        return DOIP_SUCCESS;
    }
}

int DoIPClient::sendDoipdataWaitResp(const ByteArray &req, int &ackType, int &ackCode, ByteArray &response)
{
    if(!isDiagnosticReady)
    {
        auto ret=tryReadyForDiagnose();
        if(ret!=DOIP_SUCCESS)
            return ret;
    }
    SPDLOG_DEBUG("Routing active success!");
    unique_lock<mutex> writelock(writeMutex);

    state=SendReqWaitResp;
    int ret=sendTcpData(req);
    if(ret!=DOIP_SUCCESS)
        return ret;
    SPDLOG_DEBUG("Send request {:n} success!",spdlog::to_hex(req.begin(),req.end()));
    unique_lock<mutex> lock(diagnoseMutex);
    auto waitret=waitResponseCv.wait_for(lock,maxWaitTimeMs);
    if(state==SendReqWaitResp)
        return ResonseTimeout;

    ackType=acknowledgeType.ackCode;
    ackCode=acknowledgeType.N_Code;
    response=std::move(responseData.data);
    SPDLOG_DEBUG("Recv response {:n} success!",spdlog::to_hex(response.begin(),response.end()));
    return DOIP_SUCCESS;
}

int DoIPClient::RoutingActivationRequest()
{
    ByteArray data;
    buildRoutingActivationRequest(data);
    unique_lock<mutex> lock(diagnoseMutex);
    bool ret=writeTcpData(data);
    if(ret==DOIP_SUCCESS)
    {

        waitResponseCv.wait_for(lock,maxWaitTimeMs);
        return isDiagnosticReady?DOIP_SUCCESS:RoutingActiveFail;
    }
    else
        return ret;
}


int DoIPClient::sendTcpData(const ByteArray &data)
{
    if(m_tcpSocket==INVALID_SOCKET)
        return -3;
    UINT32 msgLen = sizeof(m_sourceAddress) + sizeof(m_targetAddress) + data.size();
    ByteArray header = buildDoIPHeader(DOIP_GENERIC_HEADER_VERSION, DOIP_GENERIC_HEADER_VERSION^0xFF, DOIPAdu::DOIP_PT_DIAG_MESSAGE, msgLen);
    //1. build with doip header
    //2. send from socket
    streamArrayBigEndian(header,m_sourceAddress);
    streamArrayBigEndian(header,m_targetAddress);
    header.insert(header.end(),data.begin(),data.end());

    return writeTcpData(header);
}

int DoIPClient::sendUdpData(const ByteArray &data)
{
    int ret=-1;
    switch ((UdpCastType)udpMode) {
    case Broadcast:
    {
        sockaddr_in sendAddr;
        sendAddr.sin_family = AF_INET;
        sendAddr.sin_port = htons(udpDetectPort);
        sendAddr.sin_addr.S_un.S_addr = INADDR_BROADCAST;
        ret=sendto(m_udpSocket, data.data(), data.size(), 0, (sockaddr*)&sendAddr, sizeof(sendAddr));

    }
        break;
    case SingleCast://单播
    {
        sockaddr_in sendAddr;
        sendAddr.sin_family = AF_INET;
        sendAddr.sin_port = htons(udpDetectPort);
        sendAddr.sin_addr.S_un.S_addr = inet_addr(udpdetectAddr.c_str());
        ret=sendto(m_udpSocket, data.data(), data.size(), 0, (sockaddr*)&sendAddr, sizeof(sendAddr));
    }
        break;
    case MultiCast:
    {
        sockaddr_in sendAddr;
        sendAddr.sin_family = AF_INET;
        sendAddr.sin_port = htons(udpDetectPort);
        sendAddr.sin_addr.S_un.S_addr = inet_addr(udpdetectAddr.c_str());
        ret=sendto(m_udpSocket, data.data(), data.size(), 0, (sockaddr*)&sendAddr, sizeof(sendAddr));
    }
    default:
        break;
    }
    return ret;
}

