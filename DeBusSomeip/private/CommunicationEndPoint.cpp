#include "CommunicationEndPoint.h"
#include "someipsd.h"
#include "iostream"
#include "someipmanager.h"
#include <ws2tcpip.h>
#include <ctime>   // 用于转换为本地时间
#include <iomanip> // 用于格式化输出
namespace DySomeIp {

typedef std::map<uint64_t,ByteArray> SomeIpTpData_V4;
PComEndPiont makeTcpClientEndPoint(const string &serverAddr, int port)
{
    TcpEndPoint* ptr=new TcpEndPoint(serverAddr,port);
    if(!ptr->isValid())
    {
        delete ptr;
        return nullptr;
    }
    return PComEndPiont(ptr);
}

PComEndPiont makeTcpEndPointOfServer(SOCKET socket,sockaddr_storage* addr)
{
    TcpEndPoint* ptr=new TcpEndPoint(socket,addr);
    if(!ptr->isValid())
    {
        delete ptr;
        return nullptr;
    }
    return PComEndPiont(ptr);
}

PComEndPiont makeUdpSelfEndPoint(int port)
{
    UdpEndPoint* ptr=new UdpEndPoint(port);
    if(!ptr->isValid())
    {
        delete ptr;
        return nullptr;
    }
    return PComEndPiont(ptr);
}

PComEndPiont makeUdpMultEndPoint(string serverAddr, int port)
{
    UdpEndPoint* ptr=new UdpEndPoint(port,serverAddr);
    if(!ptr->isValid())
    {
        delete ptr;
        return nullptr;
    }
    return PComEndPiont(ptr);
}

CommunicationEndPointBase::CommunicationEndPointBase()
{

}

const POption &CommunicationEndPointBase::comOption() const
{
    return m_op;
}

POption CommunicationEndPointBase::copyComOption() const
{
    if(m_op)
    return m_op->copyNew();
    else
        return nullptr;
}

CommunicationEndPointBase::~CommunicationEndPointBase()
{
    close();
    if(readingThread.joinable())
        readingThread.join();
}


void DySomeIp::CommunicationEndPointBase::close()
{
    willCloseRxThread.store(true);
    unique_lock<mutex> lock(sockMutex);
    if(m_socket!=INVALID_SOCKET)
    {
        closesocket(m_socket);
        m_socket=INVALID_SOCKET;
    }
}

TcpEndPoint::TcpEndPoint(const string &serverAddr, int port):CommunicationEndPointBase()
{
    m_socket=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
    //设置socket使用的接口
    struct sockaddr_in local_addr;
    memset(&local_addr,0,sizeof(local_addr));
    local_addr.sin_family = AF_INET;
    auto interFaceIp=SomeIpMng->getInterfaceIp();
    if(interFaceIp.empty())
        local_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    else
        local_addr.sin_addr.s_addr = inet_addr(interFaceIp.c_str());
    local_addr.sin_port = htons(0);
    if(bind(m_socket,(sockaddr*)&local_addr,sizeof(sockaddr_in))<0)
    {
        cerr<<"bind tcp socket error"<<WSAGetLastError()<<endl;
        closesocket(m_socket);
        m_socket=INVALID_SOCKET;
        return;
    }

    //2.连接服务器
    struct sockaddr_in addr;   // sockaddr_in, sockaddr  老版本和新版的区别
    addr.sin_family = AF_INET;  // 和创建socket时必须一样
    addr.sin_port = htons(port);       // 端口号  大端（高位）存储(本地)和小端（低位）存储(网络），两个存储顺序是反着的  htons 将本地字节序转为网络字节序
    addr.sin_addr.s_addr = inet_addr(serverAddr.c_str()); //inet_addr将点分十进制的ip地址转为二进制

    ip.resize(sizeof(addr.sin_addr.s_addr));
    /// @date: 2025.07.15 change by mahg
    /// @brief:存下对方的ip和port
    memcpy(ip.data(),&addr.sin_addr.s_addr,ip.size());
    destPort=port;

    if (connect(m_socket, (struct sockaddr*)&addr, sizeof(addr))<0)
    {
//        cout << "tcp connect to server fail" <<WSAGetLastError()<< endl;
        closesocket(m_socket);
        m_socket=INVALID_SOCKET;
        return;
    }
    else {
//        cout << "tcp connect to server success" << endl;
    }
    Ipv4EndPointOption* op(new Ipv4EndPointOption);
    int len=sizeof(sockaddr_in);

    //获取自己绑定的ip和端口
    getsockname(m_socket,(sockaddr*)&addr,&len);
    op->ipV4Addr=addr.sin_addr.S_un.S_addr;
    changeEndianSelf(op->ipV4Addr);
    op->L4Protocol=0x06;
    op->portNumber=addr.sin_port;
    changeEndianSelf(op->portNumber);
    op->type=Ipv4EndPointOption_Tp;
    op->reserved=0;
    op->reserved2=0;
    m_op.reset(op);
    readingThread=thread(&TcpEndPoint::readingTcpData,this);
    return ;
}

TcpEndPoint::TcpEndPoint(SOCKET socket, sockaddr_storage *addr)
{
    m_socket=socket;
    m_op=nullptr;
    if(addr->ss_family==AF_INET)
    {
        sockaddr_in* ipv4addr=reinterpret_cast<sockaddr_in*>(addr);
        destPort=ntohs(ipv4addr->sin_port);
        ip.resize(sizeof(ipv4addr->sin_addr.S_un.S_addr));
        memcpy(ip.data(),&ipv4addr->sin_addr.S_un.S_addr,ip.size());
    }
    else
    {
        //ipv6
        sockaddr_in6* ipv6addr=reinterpret_cast<sockaddr_in6*>(addr);
        destPort=ntohs(ipv6addr->sin6_port);
        ip=ByteArray(ipv6addr->sin6_addr.u.Byte,ipv6addr->sin6_addr.u.Byte+16);
    }
    readingThread=thread(&TcpEndPoint::readingTcpData,this);
}

TcpEndPoint::~TcpEndPoint()
{

}

int TcpEndPoint::writeTcpData(const ByteArray &data)
{
    if(m_socket==INVALID_SOCKET)
        return 0;
    int ret= send(m_socket,data.data(),data.size(),0);
    if(ret<0)
    {
//        cout<<"write tcp data fail!"<<endl;
        return ret;
    }
    if(SomeIpMng->getSomeipRawDataRecvCb()){
        PEthRawData raw(EthRawData::create(ret));
        raw->ipLen=ip.size();
        memcpy(raw->remoteIp,ip.data(),ip.size());
        raw->remotePort=destPort;
        raw->isTx=true;
        raw->isTx=true;
        raw->isSomeIpSd=false;
        auto now = std::chrono::system_clock::now();
        // 转换为毫秒
        auto us = std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch());
        raw->timeStamp=us.count();
        memcpy(raw->data,data.data(),ret);
        SomeIpMng->getSomeipRawDataRecvCb()(std::move(raw));
    }
    return ret;
}

void TcpEndPoint::analysisSomeIpDataMsgFromTcp(ByteArray &data)
{
    coutVectorData(data,"tcp recieve msg data:");
    SomeIpMessageHead msgHead;
    ByteArray e2e,msgData;
    while(decodeSomeIpMessageFromRaw(data,msgHead,e2e,msgData))
    {
        if(msgHead.serviceId==0xffff&&msgHead.methodId==0x8100)//SD数据
        {
            continue;
        }

        if(msgHead.messageType==RESPONSE) //是服务器的回复
        {
            /// @date: 2025.12.04 change by mahg
            /// @brief:方法的回复出错也要处理
            // if(msgHead.returnCode!=E_OK)
            // {
            //     cerr<<"Rx someip error:"<<(int)msgHead.returnCode<<endl;
            //     continue;
            // }
            //方法的回复
            SomeIpMng->ServerRespForMethodCall(msgHead,msgData);
        }

        if(msgHead.messageType==NOTIFYCATION)
        {
            if(msgHead.methodId&0x8000) //notifier的最高bit位为1
            {
                SomeIpMng->ServerNotifierEventData(msgHead,msgData);
            }
        }

        if(msgHead.messageType==REQUEST)
        {
            if(msgData.empty())//getter
            {
                SomeIpReturnCode reCode(E_OK);
                ByteArray outdata=SomeIpMng->clientCallMethodNoParamit(msgHead,reCode);
                SomeIpMessageHead respHead=msgHead;;
                respHead.messageType=RESPONSE;
                respHead.returnCode=reCode;
                auto&& dataarr=encodeSomeIpMsgData(respHead,outdata,true);
                for(auto& d:dataarr)
                    writeTcpData(d);
            }
            else //setter
            {
                SomeIpReturnCode reCode(E_OK);
                auto outdata=SomeIpMng->clientCallMethodWithParamit(msgHead,msgData,reCode);
                if(msgHead.messageType==REQUEST)
                {
                    SomeIpMessageHead msg=msgHead;
                    msg.messageType=RESPONSE;
                    msg.returnCode=reCode;
                    auto&& arr=encodeSomeIpMsgData(msg,outdata,true);
                    for(auto& a:arr)
                    writeTcpData(a);
                }
            }
        }
    }
}

void TcpEndPoint::readingTcpData()
{
    while(true)
    {
        ByteArray buffer(1024*16,'\0');
        int ret=0;
            ret=recv(m_socket,buffer.data(),buffer.size(),0);
            if(ret>0)
            {
                buffer.resize(ret);
                if(SomeIpMng->getSomeipRawDataRecvCb()){
                    PEthRawData raw(EthRawData::create(ret));
                    raw->ipLen=ip.size();
                    memcpy(raw->remoteIp,ip.data(),ip.size());
                    raw->remotePort=destPort;
                    raw->isTcp=true;
                    raw->isTx=false;
                    raw->isSomeIpSd=false;
                    auto now = std::chrono::system_clock::now();
                    // 转换为毫秒
                    auto us = std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch());
                    raw->timeStamp=us.count();
                    memcpy(raw->data,buffer.data(),ret);
                    SomeIpMng->getSomeipRawDataRecvCb()(std::move(raw));
                }
                analysisSomeIpDataMsgFromTcp(buffer);
                continue;
            }
        close();
        break;
    }
}

UdpEndPoint::UdpEndPoint(int port):m_port(port),isForSd(false)
{
    auto loclIp=SomeIpMng->getInterfaceIp();
    if(buildUdpSocket(loclIp))
        startRead();
}

UdpEndPoint::UdpEndPoint(const string &localip, int port, int &result):m_port(port),isForSd(false)
{
    if(buildUdpSocket(localip,false))
    {
        result=SOMEIP_SUCCESS;
        startRead();
    }
    else
        result=BIND_SD_PORT_FAIL;
}

UdpEndPoint::UdpEndPoint(int port, const string &serverAddr):m_port(port),isForSd(false)
{
    //创建用于多播的UDP
    if(buildMultiSocket(serverAddr))
        startRead();
}

int UdpEndPoint::writeUdpData(const ByteArray &data, const string &ip, int port)
{
    unique_lock<mutex> lock(sockMutex);
    if(m_socket==INVALID_SOCKET)
        return -1;
    struct sockaddr_in addr;   // sockaddr_in, sockaddr  老版本和新版的区别
    memset(&addr,0,sizeof(sockaddr_in));
    addr.sin_family = AF_INET;  // 和创建socket时必须一样
    addr.sin_port = htons(port);       // 端口号  大端（高位）存储(本地)和小端（低位）存储(网络），两个存储顺序是反着的  htons 将本地字节序转为网络字节序
    addr.sin_addr.S_un.S_addr = inet_addr(ip.c_str()); //inet_addr将点分十进制的ip地址转为二进制
    int ret= sendto(m_socket,data.data(),data.size(),0,(sockaddr*)&addr,sizeof(sockaddr_in));
    if(ret<0){
        cerr<<"write udp data fail!"<<WSAGetLastError()<<endl;
        return ret;
    }
    if(SomeIpMng->getSomeipRawDataRecvCb()){
        PEthRawData raw(EthRawData::create(ret));
        raw->ipLen=sizeof(addr.sin_addr.S_un.S_addr);
        memcpy(raw->remoteIp,&addr.sin_addr.S_un.S_addr,sizeof(addr.sin_addr.S_un.S_addr));
        raw->remotePort=port;
        raw->isTcp=false;
        raw->isTx=true;
        raw->isSomeIpSd=isForSd;
        auto now = std::chrono::system_clock::now();
        // 转换为毫秒
        auto us = std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch());
        raw->timeStamp=us.count();

        memcpy(raw->data,data.data(),ret);
        SomeIpMng->getSomeipRawDataRecvCb()(std::move(raw));
    }
    return ret;
}

int UdpEndPoint::writeUdpData(const ByteArray &data, sockaddr_in *addr)
{
    if(m_socket==INVALID_SOCKET)
        return -1;
    int ret= sendto(m_socket,data.data(),data.size(),0,(sockaddr*)addr,sizeof(sockaddr_in));
    if(ret<0){
        cerr<<"write udp data fail!"<<WSAGetLastError()<<endl;
        return ret;
    }
    if(SomeIpMng->getSomeipRawDataRecvCb()){
        PEthRawData raw(EthRawData::create(ret));
        raw->ipLen=sizeof(addr->sin_addr.S_un.S_addr);
        memcpy(raw->remoteIp,&addr->sin_addr.S_un.S_addr,sizeof(addr->sin_addr.S_un.S_addr));
        raw->remotePort=htons(addr->sin_port);
        raw->isTcp=false;
        raw->isTx=true;
        raw->isSomeIpSd=isForSd;
        auto now = std::chrono::system_clock::now();
        // 转换为毫秒
        auto us = std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch());
        raw->timeStamp=us.count();       
        memcpy(raw->data,data.data(),ret);
        SomeIpMng->getSomeipRawDataRecvCb()(std::move(raw));
    }
    return ret;
}

void UdpEndPoint::analysisSomeIpDataMsgFromUdp(ByteArray &data, sockaddr_in *src)
{
    // coutVectorData(data,"udp recieve msg data:");
    SomeIpMessageHead msgHead;
    ByteArray e2e,msgData;
    static SomeIpTpData_V4 someIpTpDataBuffer;
    while(decodeSomeIpMessageFromRaw(data,msgHead,e2e,msgData))
    {
        if(msgHead.serviceId==0xffff&&msgHead.methodId==0x8100)//SD数据
        {
            continue;
        }

        if(msgHead.messageType&0x20)//someip tp 分片包
        {
            uint64_t key=(src->sin_addr.S_un.S_addr<<16)+src->sin_port;
            if(msgHead.SomeIpTpInfo.someIpTpBit.bytesHasTx==someIpTpDataBuffer[key].size())//长度无误
            {
                someIpTpDataBuffer[key].insert(someIpTpDataBuffer[key].end(),msgData.begin(),msgData.end());
            }
            else//长度错误
            {
                someIpTpDataBuffer[key].clear();
                continue;
            }
            if(msgHead.SomeIpTpInfo.someIpTpBit.moreSegFlag) //还有分片数据,把当前的数据暂存
                continue;
            else
            {
                msgHead.messageType=SomeIpMsgType(uint8_t(msgHead.messageType)&(~0x20));
                msgData=std::move(someIpTpDataBuffer[key]);
            }
        }

        if(msgHead.messageType==RESPONSE) //是服务器的回复
        {
            /// @date: 2025.12.04 change by mahg
            /// @brief:方法的回复出错也要处理
            // if(msgHead.returnCode!=E_OK)
            // {
            //     cerr<<"Rx someip error:"<<(int)msgHead.returnCode<<endl;
            //     continue;
            // }
            //方法的回复
            SomeIpMng->ServerRespForMethodCall(msgHead,msgData);
        }

        if(msgHead.messageType==NOTIFYCATION)
        {
            if(msgHead.methodId&0x8000) //notifier的最高bit位为1
            {
                SomeIpMng->ServerNotifierEventData(msgHead,msgData);
            }
        }

        if(msgHead.messageType==REQUEST)
        {
            if(msgData.empty())
            {
                SomeIpReturnCode rcode(E_OK);
                ByteArray outdata=SomeIpMng->clientCallMethodNoParamit(msgHead,rcode);
                SomeIpMessageHead respHead=msgHead;;
                respHead.messageType=RESPONSE;
                respHead.returnCode=rcode;
                auto &&dataArr=encodeSomeIpMsgData(respHead,outdata,false);
                for(auto& vec:dataArr)
                    writeUdpData(vec,src);
            }
            else
            {
                SomeIpReturnCode rcode(E_OK);
                auto outdata=SomeIpMng->clientCallMethodWithParamit(msgHead,msgData,rcode);
                if(msgHead.messageType==REQUEST)
                {
                    SomeIpMessageHead msg=msgHead;
                    msg.messageType=RESPONSE;
                    msg.returnCode=rcode;
                    auto &&dataArr=encodeSomeIpMsgData(msg,outdata,false);
                    for(auto& vec:dataArr)
                        writeUdpData(vec,src);
                }
            }
        }
    }
}

void UdpEndPoint::readingUdpData()
{
    while(true)
    {
        if(willCloseRxThread.load())
            break;
        auto now = std::chrono::system_clock::now();
        std::time_t now_time_t = std::chrono::system_clock::to_time_t(now);
        std::tm* local_time = std::localtime(&now_time_t); // 本地时间（时区相关）
        std::cout << "recv before"
                      << std::put_time(local_time, "%Y-%m-%d %H:%M:%S") << std::endl;
        ByteArray buffer(1024*16,'\0');
        int ret=0;
        sockaddr_in addr;
        int socklen = sizeof(struct sockaddr_in);
        ret=recvfrom(m_socket,buffer.data(),buffer.size(),0,(sockaddr*)&addr,&socklen);
        now = std::chrono::system_clock::now();
        now_time_t = std::chrono::system_clock::to_time_t(now);
        local_time = std::localtime(&now_time_t); // 本地时间（时区相关）
        std::cout << "recv after"
                      << std::put_time(local_time, "%Y-%m-%d %H:%M:%S") << std::endl;
        if(ret>0)
        {
            buffer.resize(ret);
            if(SomeIpMng->getSomeipRawDataRecvCb()){
                PEthRawData raw(EthRawData::create(ret));
                raw->ipLen=sizeof(addr.sin_addr.S_un.S_addr);
                memcpy(raw->remoteIp,&addr.sin_addr.S_un.S_addr,sizeof(addr.sin_addr.S_un.S_addr));
                raw->remotePort=htons(addr.sin_port);
                raw->isTcp=false;
                raw->isTx=false;
                raw->isSomeIpSd=isForSd;
                auto now = std::chrono::system_clock::now();
                // 转换为毫秒
                auto us = std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch());
                raw->timeStamp=us.count();
                memcpy(raw->data,buffer.data(),ret);
                SomeIpMng->getSomeipRawDataRecvCb()(std::move(raw));
            }
            analysisSomeIpDataMsgFromUdp(buffer,&addr);
        }
    }
}

bool UdpEndPoint::buildUdpSocket(const string &localIp, bool canChangePort)
{
    m_socket=socket(AF_INET,SOCK_DGRAM,0);
    struct sockaddr_in local_addr;
    memset(&local_addr,0,sizeof(local_addr));
    local_addr.sin_family = AF_INET;
    if(localIp.empty())
        local_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    else
        local_addr.sin_addr.s_addr = inet_addr(localIp.c_str());
    local_addr.sin_port = htons(m_port);
    int changeNum=0;
    while(bind(m_socket,(sockaddr*)&local_addr,sizeof(sockaddr_in))<0)
    {
        if(canChangePort)
        {
            if(changeNum>10)
                return false;
            m_port++;
            local_addr.sin_port = htons(m_port);
        }else
            return false;
    }
    Ipv4EndPointOption* op(new Ipv4EndPointOption);
    m_op.reset(op);
    op->ipV4Addr=local_addr.sin_addr.s_addr;
    changeEndianSelf(op->ipV4Addr);
    op->L4Protocol=0x11;
    op->portNumber=m_port;
    op->type=Ipv4EndPointOption_Tp;
    op->reserved=0;
    op->reserved2=0;
    return true;
}

void UdpEndPoint::startRead()
{
    willCloseRxThread.store(false);
    readingThread=thread(&UdpEndPoint::readingUdpData,this);
}

bool UdpEndPoint::udpJionMulticast(const string &addr)
{
    struct ip_mreq mreq;
    int ret;
    mreq.imr_multiaddr.s_addr = inet_addr(addr.c_str());
    mreq.imr_interface.s_addr = htonl(getIp4FromString(SomeIpMng->getInterfaceIp().c_str()));
    ret=setsockopt(m_socket,IPPROTO_IP,IP_ADD_MEMBERSHIP,(char*)&mreq,sizeof(mreq));
    if(ret<0)
    {
        cerr<<"sd jion multi "<<addr<<"error!"<<WSAGetLastError()<<endl;
        return false;
    }
    cerr<<"sd jion multi "<<addr<<"success!"<<endl;
    return true;
}

bool UdpEndPoint::setSocketMultiOpt()
{
    int ttl = 10;//如果转发的次数等于10,则不再转发
    int loop=0;
    //设置多播的TTL值
    if(setsockopt(m_socket, IPPROTO_IP, IP_MULTICAST_TTL, (char*)&ttl, sizeof(ttl))<0){
        perror("IP_MULTICAST_TTL");
        closesocket(m_socket);
        m_socket=INVALID_SOCKET;
        return false;
    }
    //设置数据是否发送到本地回环接口
    if(setsockopt(m_socket, IPPROTO_IP, IP_MULTICAST_LOOP, (char*)&loop, sizeof(loop))<0){
        perror("IP_MULTICAST_LOOP");
        closesocket(m_socket);
        m_socket=INVALID_SOCKET;
        return false;
    }
    return true;
}

bool UdpEndPoint::buildMultiSocket(const string &serverAddr)
{
    m_socket=socket(AF_INET,SOCK_DGRAM,0);
    struct sockaddr_in local_addr;
    memset(&local_addr,0,sizeof(local_addr));
    local_addr.sin_family = AF_INET;
    auto interFaceIp=SomeIpMng->getInterfaceIp();
    if(interFaceIp.empty())
        local_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    else
        local_addr.sin_addr.s_addr = inet_addr(interFaceIp.c_str());
    local_addr.sin_port = htons(m_port);
    while(bind(m_socket,(sockaddr*)&local_addr,sizeof(sockaddr_in))<0)
    {
//        cout<<"bind udp error"<<WSAGetLastError()<<endl;
        m_port++;
        local_addr.sin_port = htons(m_port);
    }
    setSocketMultiOpt();
    udpJionMulticast(serverAddr);

    MulticastIpv4Option* op(new MulticastIpv4Option);
    m_op.reset(op);
    op->multiAddr=getIp4FromString(serverAddr);
    op->L4Protocol=0x11;
    op->portNumber=m_port;
    op->type=Ipv4MultiEndPointOption_Tp;
    op->reserved=0;
    op->reserved2=0;
    return true;
}


UdpEndPiontForSd::UdpEndPiontForSd(const string &localIp, int port, int &creatResult):UdpEndPoint(localIp,port,creatResult)
{
    isForSd=true;
}

UdpEndPiontForSd::~UdpEndPiontForSd()
{
    for(auto& str:SdAddrs)
        leaveMulticast(str);
}

bool UdpEndPiontForSd::jionMulticast(const string &addr)
{
    if(std::find(SdAddrs.begin(),SdAddrs.end(),addr)!=SdAddrs.end()) //已经加入过组播组了
        return true;
    for(auto& str:SdAddrs)
        leaveMulticast(str);
    close();
    if(readingThread.joinable())
        readingThread.join();
    auto ip=SomeIpMng->getInterfaceIp();
    unique_lock<mutex> lock(sockMutex);
    if(buildUdpSocket(ip))
    {
        if(!setSocketMultiOpt())
            return false;
        for(auto& addr:SdAddrs)
            if(!udpJionMulticast(addr))
                return false;
        if(udpJionMulticast(addr))
        {
            startRead();
            SdAddrs.emplace_back(addr);
            return true;
        }
        else //加入失败也开始读任务
        {
          startRead();
          return false;
        }
    }
    return false;
}

bool UdpEndPiontForSd::leaveMulticast(const string &addr)
{
    struct ip_mreq mreq;
    int ret;
    mreq.imr_multiaddr.s_addr = inet_addr(addr.c_str());
    mreq.imr_interface.s_addr = htonl(getIp4FromString(SomeIpMng->getInterfaceIp().c_str()));
    ret=setsockopt(m_socket,IPPROTO_IP,IP_DROP_MEMBERSHIP,(char*)&mreq,sizeof(mreq));
    if(ret<0)
    {
        cerr<<"sd leave multi "<<addr<<"error!"<<WSAGetLastError()<<endl;
        return false;
    }
    cerr<<"sd leave multi "<<addr<<"success!"<<endl;
    return true;
}

void UdpEndPiontForSd::analysisSomeIpDataMsgFromUdp(ByteArray &data, sockaddr_in *src)
{
    // coutVectorData(data,"rx sd data:");
    auto now = std::chrono::system_clock::now();
    std::time_t now_time_t = std::chrono::system_clock::to_time_t(now);
    std::tm* local_time = std::localtime(&now_time_t); // 本地时间（时区相关）
    std::cout << "before"
                  << std::put_time(local_time, "%Y-%m-%d %H:%M:%S") << std::endl;
    string addr(inet_ntoa(src->sin_addr));
    int port(htons(src->sin_port));
    SomeIpMng->analysisSomeIpSdData(data,addr,port);
    now = std::chrono::system_clock::now();
    now_time_t = std::chrono::system_clock::to_time_t(now);
    local_time = std::localtime(&now_time_t); // 本地时间（时区相关）
    std::cout << "after"
                  << std::put_time(local_time, "%Y-%m-%d %H:%M:%S") << std::endl;
}


}




