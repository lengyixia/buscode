#include "prot_iso13400.h"
#include <Windows.h>
#include <algorithm>
#include <chrono>
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include "log.h"
#include <iostream>
#include "doipmanager.h"



DoIPClient::DoIPClient()
{
    tcpRecvBuffer.resize(4096);
    startRecvTcpData();
}

DoIPClient::~DoIPClient()
{
    stopRecvTcpData();
    closeConnection();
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

bool DoIPClient::buildTcpSocket()
{
    if(ipType==IpIsV6)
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
        inet_pton(AF_INET6, m_remoteIp.c_str(), &serverAddr.sin6_addr);//绑定指定地址， ipv6
        serverAddr.sin6_port = htons(m_remotePort);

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
    else if(ipType==IpIsV4)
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
        serverAddr.sin_port = htons(m_remotePort);
        serverAddr.sin_addr.s_addr = inet_addr(m_remoteIp.c_str());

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

    return false;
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
                    if(FD_ISSET(m_tcpSocket, &rxfd))
                    {
                        int bytesRecved=recv(m_tcpSocket,tcpRecvBuffer.data(),tcpRecvBuffer.size(),0);
                        if(bytesRecved>0)
                        {
                            auto f=doipManager->getRawDataCbObj();
                            if(f)
                            {
                                tagDoIpRawData raw;
                                std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
                                raw.time=std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch()).count();
                                raw.srcIp=m_remoteIp.c_str();
                                raw.destIp="";
                                raw.isTx=false;
                                raw.isTcp=true;
                                raw.port=m_remotePort;
                                raw.rawData=tcpRecvBuffer.data();
                                raw.rawDataLen=bytesRecved;
                                f(&raw);
                            }
                            parseReceivedData(ByteArray(tcpRecvBuffer.begin(),tcpRecvBuffer.begin()+bytesRecved));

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
        else
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}



void DoIPClient::setUserConnectInfo(bool enable, const char *ip, int port)
{
    m_remoteIp=string(ip);
    m_remotePort=port;
    ipType=DOIPAdu::validIPAddress(m_remoteIp);

    SPDLOG_DEBUG("enable = {},ip={},port={}", enable,m_remoteIp,port);
}

void DoIPClient::setTargetECUAddr(const string &addr, int port)
{
    m_remoteIp=addr;
    m_remotePort=port;
    ipType=DOIPAdu::validIPAddress(m_remoteIp);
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



void DoIPClient::buildDoipAliveCheck(ByteArray &data)
{
    data = DOIPAdu::buildDoIPHeader(DOIP_GENERIC_HEADER_VERSION, DOIP_GENERIC_HEADER_VERSION^0xFF, DOIPAdu::DOIP_PT_ALIVE_CHECK_REQ, 2);
    streamArrayBigEndian(data,m_sourceAddress);
}

void DoIPClient::buildDoipAliveResponse(ByteArray &data)
{
    data = DOIPAdu::buildDoIPHeader(DOIP_GENERIC_HEADER_VERSION, DOIP_GENERIC_HEADER_VERSION^0xFF, DOIPAdu::DOIP_PT_ALIVE_CHECK_RSP, 2);
    streamArrayBigEndian(data,m_sourceAddress);
}

void DoIPClient::buildRoutingActivationRequest(ByteArray &data)
{
    data = DOIPAdu::buildDoIPHeader(DOIP_GENERIC_HEADER_VERSION, DOIP_GENERIC_HEADER_VERSION^0xFF, DOIPAdu::DOIP_PT_RA_REQ, 11);
    streamArrayBigEndian(data,m_sourceAddress);
    streamArrayBigEndian(data,(UINT8)0);
    streamArrayBigEndian(data,(UINT32)0);
    streamArrayBigEndian(data,(UINT32)~0);
}


void DoIPClient::setMaxWaitTime(uint32_t ms)
{
    maxWaitTimeMs=chrono::milliseconds(ms);
}

void DoIPClient::setRoatingActiveType(UINT8 tp)
{
    roatingActiveType=tp;
}

void DoIPClient::setDisableRoatingActive(bool disable)
{
    disableRoatingActive=disable;
}

int DoIPClient::sendKeepCheckResponse()
{
    ByteArray data;
    buildDoipAliveResponse(data);
    int ret=writeTcpData(data);
    return ret;
}

void DoIPClient::setClientTcpSocket(int socket)
{
    if(m_tcpSocket)
    {
        stopRecvTcpData();
        closesocket(m_tcpSocket); //关闭已有的sockt
    }
    m_tcpSocket=socket;
    isTcpConnect=true;
    startRecvTcpData();
}


void DoIPClient::parseReceivedData(const ByteArray &data)
{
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
        {
        unique_lock<mutex> lock(diagnoseMutex);
        responseData.data = udsData;
        state=RespRecvieved;
        }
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
        parseReceivedData(ByteArray(data.begin()+parselen,data.end()));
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
    auto f=doipManager->getRawDataCbObj();
    if(f)
    {
        tagDoIpRawData raw;
        std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
        raw.time=std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch()).count();
        raw.srcIp="";
        raw.destIp=m_remoteIp.c_str();
        raw.isTx=true;
        raw.isTcp=true;
        raw.port=m_remotePort;
        raw.rawData=data.data();
        raw.rawDataLen=data.size();
        f(&raw);
    }
    return DOIP_SUCCESS;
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

void DoIPClient::startRecvTcpData()
{
    recvEnable=true;
    ReadDataThread=std::thread(&DoIPClient::recvData,this);
}

void DoIPClient::stopRecvTcpData()
{
    recvEnable=false;
    if(ReadDataThread.joinable())
        ReadDataThread.join();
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
    destructTCPSocket();
    isDiagnosticReady = false;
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
    waitResponseCv.wait_for(lock,maxWaitTimeMs);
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
    if(disableRoatingActive) //禁用路由激活功能
    {
        isDiagnosticReady=true;
        return DOIP_SUCCESS;
    }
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
    ByteArray header = DOIPAdu::buildDoIPHeader(DOIP_GENERIC_HEADER_VERSION, DOIP_GENERIC_HEADER_VERSION^0xFF, DOIPAdu::DOIP_PT_DIAG_MESSAGE, msgLen);
    //1. build with doip header
    //2. send from socket
    streamArrayBigEndian(header,m_sourceAddress);
    streamArrayBigEndian(header,m_targetAddress);
    header.insert(header.end(),data.begin(),data.end());

    return writeTcpData(header);
}


