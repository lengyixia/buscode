#include "CommunicationEndPoint.h"
#include "someipsd.h"
#include "iostream"
#include "someipmanager.h"
#include <ws2tcpip.h>
namespace DySomeIp {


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

PComEndPiont makeTcpEndPointOfServer(SOCKET socket)
{
    TcpEndPoint* ptr=new TcpEndPoint(socket);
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
    cout<<"close socket!"<<endl;
    close();
    if(readingThread.joinable())
        readingThread.join();
}


void DySomeIp::CommunicationEndPointBase::close()
{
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

    if (connect(m_socket, (struct sockaddr*)&addr, sizeof(addr))<0)
    {
        cout << "tcp connect to server fail" <<WSAGetLastError()<< endl;
        closesocket(m_socket);
        m_socket=INVALID_SOCKET;
        return;
    }
    else {
        cout << "tcp connect to server success" << endl;
    }
    Ipv4EndPointOption* op(new Ipv4EndPointOption);
    int len=sizeof(sockaddr_in);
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

TcpEndPoint::TcpEndPoint(SOCKET socket)
{
    m_socket=socket;
    m_op=nullptr;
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
        cout<<"write tcp data fail!"<<endl;
    return ret;
}

void TcpEndPoint::analysisSomeIpDataMsgFromTcp(ByteArray &data)
{
    coutVectorData(data,"tcp recieve msg data:");
    SomeIpMessageHead msgHead;
    ByteArray e2e,msgData;
    while(makeSomeIpMessageFromRaw(data,msgHead,e2e,msgData))
    {
        if(msgHead.serviceId==0xffff&&msgHead.methodId==0x8100)//SD数据
        {
            continue;
        }

        if(msgHead.messageType==RESPONSE) //是服务器的回复
        {
            if(msgHead.returnCode!=E_OK)
                cerr<<"Rx someip error:"<<(int)msgHead.returnCode<<endl;
            continue;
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
                ByteArray data=SomeIpMng->getServiceEventData(msgHead);
                SomeIpMessageHead respHead=msgHead;;
                respHead.messageType=RESPONSE;
                if(data.empty())
                    respHead.returnCode=E_UNKNOWN_SERVICE;
                else
                    respHead.returnCode=E_OK;
                data=makeSomeIpMsgData(respHead,ByteArray(),data);
                writeTcpData(data);
            }
            else //setter
            {
                bool ret=SomeIpMng->clientSetServiceEventData(msgHead,msgData);
                if(msgHead.messageType==REQUEST)
                {
                    SomeIpMessageHead msg=msgHead;
                    msg.messageType=RESPONSE;
                    if(ret)
                        msg.returnCode=E_OK;
                    else
                        msg.returnCode=E_UNKNOWN_SERVICE;
                    auto arr=makeSomeIpMsgData(msg,ByteArray(),ByteArray());
                    writeTcpData(arr);
                }

            }
        }
    }
}

void TcpEndPoint::readingTcpData()
{
    while(true)
    {
        ByteArray buffer(2048,'\0');
        int ret=0;
            ret=recv(m_socket,buffer.data(),buffer.size(),0);
            if(ret>0)
            {
                buffer.resize(ret);
                analysisSomeIpDataMsgFromTcp(buffer);
                continue;
            }
        close();
        break;

    }
}

UdpEndPoint::UdpEndPoint(int port):m_port(port)
{
    if(buildUdpSocket())
        startRead();
}

UdpEndPoint::UdpEndPoint(int port, const string &serverAddr):m_port(port)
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
    }
    return ret;
}

void UdpEndPoint::analysisSomeIpDataMsgFromUdp(ByteArray &data, sockaddr_in *src)
{
    coutVectorData(data,"udp recieve msg data:");
    SomeIpMessageHead msgHead;
    ByteArray e2e,msgData;

    while(makeSomeIpMessageFromRaw(data,msgHead,e2e,msgData))
    {
        if(msgHead.serviceId==0xffff&&msgHead.methodId==0x8100)//SD数据
        {
            continue;
        }

        if(msgHead.messageType==RESPONSE) //是服务器的回复
        {
            if(msgHead.returnCode!=E_OK)
                cerr<<"Rx someip error:"<<(int)msgHead.returnCode<<endl;
            continue;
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
                ByteArray data=SomeIpMng->getServiceEventData(msgHead);
                SomeIpMessageHead respHead=msgHead;;
                respHead.messageType=RESPONSE;
                if(data.empty())
                    respHead.returnCode=E_UNKNOWN_SERVICE;
                else
                    respHead.returnCode=E_OK;
                data=makeSomeIpMsgData(respHead,ByteArray(),data);
                writeUdpData(data,src);
            }
            else //setter
            {
                bool ret=SomeIpMng->clientSetServiceEventData(msgHead,msgData);
                if(msgHead.messageType==REQUEST)
                {
                    SomeIpMessageHead msg=msgHead;
                    msg.messageType=RESPONSE;
                    if(ret)
                        msg.returnCode=E_OK;
                    else
                        msg.returnCode=E_UNKNOWN_SERVICE;
                    auto arr=makeSomeIpMsgData(msg,ByteArray(),ByteArray());
                    writeUdpData(arr,src);
                }

            }
        }
    }
}

void UdpEndPoint::readingUdpData()
{
    while(true)
    {
        ByteArray buffer(2048,'\0');
        int ret=0;
        sockaddr_in in;
        int socklen = sizeof(struct sockaddr_in);
        ret=recvfrom(m_socket,buffer.data(),buffer.size(),0,(sockaddr*)&in,&socklen);
        if(ret>0)
        {

            buffer.resize(ret);
            // coutVectorData(buffer,"recieve sd data:");
            analysisSomeIpDataMsgFromUdp(buffer,&in);
            continue;
        }
        cout<<"recv udp data error:"<<WSAGetLastError()<<endl;

        close();
        break;
    }
}

bool UdpEndPoint::buildUdpSocket()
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
        cout<<"bind udp error"<<WSAGetLastError()<<endl;
        m_port++;
        local_addr.sin_port = htons(m_port);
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
    readingThread=thread(&UdpEndPoint::readingUdpData,this);
    cout<<"creat udp success!"<<endl;
}

bool UdpEndPoint::udpJionMulticast(const string &addr)
{

    struct ip_mreq mreq;
    cout<<"sd addr:"<<addr<<endl;
    int ret;
    mreq.imr_multiaddr.s_addr = inet_addr(addr.c_str());
    mreq.imr_interface.s_addr = htonl(getIp4FromString(SomeIpMng->getInterfaceIp().c_str()));
    ret=setsockopt(m_socket,IPPROTO_IP,IP_ADD_MEMBERSHIP,(char*)&mreq,sizeof(mreq));
    if(ret<0)
    {
        cerr<<"sd join multi error!"<<WSAGetLastError()<<endl;
        return false;
    }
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
        cout<<"bind udp error"<<WSAGetLastError()<<endl;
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


UdpEndPiontForSd::UdpEndPiontForSd(int port):UdpEndPoint(port)
{

}

bool UdpEndPiontForSd::jionMulticast(const string &addr)
{
    if(std::find(SdAddrs.begin(),SdAddrs.end(),addr)!=SdAddrs.end()) //已经加入过组播组了
        return true;
    close();
    if(readingThread.joinable())
        readingThread.join();

    unique_lock<mutex> lock(sockMutex);
    if(buildUdpSocket())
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
    }
    return false;
}

bool UdpEndPiontForSd::leaveMulticast(const string &addr)
{
    struct ip_mreq mreq;
    cout<<"sd addr:"<<addr<<endl;
    int ret;
    mreq.imr_multiaddr.s_addr = inet_addr(addr.c_str());
    mreq.imr_interface.s_addr = htonl(getIp4FromString(SomeIpMng->getInterfaceIp().c_str()));
    ret=setsockopt(m_socket,IPPROTO_IP,IP_DROP_MEMBERSHIP,(char*)&mreq,sizeof(mreq));
    if(ret<0)
    {
        cerr<<"sd join multi error!"<<WSAGetLastError()<<endl;
        return false;
    }
    return true;
}

void UdpEndPiontForSd::analysisSomeIpDataMsgFromUdp(ByteArray &data, sockaddr_in *src)
{
    string addr(inet_ntoa(src->sin_addr));
    int port(htons(src->sin_port));
    SomeIpMng->analysisSomeIpSdData(data,addr,port);
}


}




