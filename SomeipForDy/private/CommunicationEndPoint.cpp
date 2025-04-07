#include "CommunicationEndPoint.h"
#include "someipsd.h"
#include "iostream"
#include "someipmanager.h"
#include <ws2tcpip.h>
namespace DySomeIp {


PComEndPiont CommunicationEndPoint::makeTcpClientEndPoint(const string &serverAddr, int port)
{
    CommunicationEndPoint* ptr=new CommunicationEndPoint(serverAddr,port);
    if(!ptr->isValid())
    {
        delete ptr;
        return nullptr;
    }
    return PComEndPiont(ptr);
}

PComEndPiont CommunicationEndPoint::makeTcpEndPointOfServer(SOCKET socket)
{
    CommunicationEndPoint* ptr=new CommunicationEndPoint(socket);
    if(!ptr->isValid())
    {
        delete ptr;
        return nullptr;
    }
    return PComEndPiont(ptr);
}

PComEndPiont CommunicationEndPoint::makeUdpSelfEndPoint(int addr, int port)
{
    CommunicationEndPoint* ptr=new CommunicationEndPoint(addr, port);
    if(!ptr->isValid())
    {
        delete ptr;
        return nullptr;
    }
    return PComEndPiont(ptr);
}

PComEndPiont CommunicationEndPoint::makeUdpMultEndPoint(string serverAddr, int port)
{
    CommunicationEndPoint* ptr=new CommunicationEndPoint(port,serverAddr);
    if(!ptr->isValid())
    {
        delete ptr;
        return nullptr;
    }
    return PComEndPiont(ptr);
}

const POption &CommunicationEndPoint::comOption() const
{
    return m_op;
}

POption CommunicationEndPoint::copyComOption() const
{
    if(m_op)
    return m_op->copyNew();
    else
        return nullptr;
}

CommunicationEndPoint::~CommunicationEndPoint()
{
    close();
    if(readingThread.joinable())
        readingThread.join();
}

int CommunicationEndPoint::writeTcpData(const ByteArray &data)
{
    if(!m_isTcp)
        return 0;
    if(m_socket==INVALID_SOCKET)
        return 0;
    int ret= send(m_socket,data.data(),data.size(),0);
    if(ret<0)
        cout<<"write tcp data fail!"<<endl;
    else
        coutVectorData(data,"tcp send msg:");
    return ret;
}

int CommunicationEndPoint::writeUdpData(const ByteArray &data, const string &ip, int port)
{
    if(m_isTcp)
        return 0;
    if(m_socket==INVALID_SOCKET)
        return 0;
    struct sockaddr_in addr;   // sockaddr_in, sockaddr  老版本和新版的区别
    addr.sin_family = AF_INET;  // 和创建socket时必须一样
    addr.sin_port = htons(port);       // 端口号  大端（高位）存储(本地)和小端（低位）存储(网络），两个存储顺序是反着的  htons 将本地字节序转为网络字节序
    addr.sin_addr.S_un.S_addr = inet_addr(ip.c_str()); //inet_addr将点分十进制的ip地址转为二进制
    return sendto(m_socket,data.data(),data.size(),0,(sockaddr*)&addr,sizeof(sockaddr_in));
}


CommunicationEndPoint::CommunicationEndPoint(const string &serverAddr, int port)
{
    m_isTcp=true;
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
    readingThread=thread(&CommunicationEndPoint::readingData,this);
    return ;
}

CommunicationEndPoint::CommunicationEndPoint(SOCKET socket)
{
    m_isTcp=true;
    m_socket=socket;
    m_op=nullptr;
    readingThread=thread(&CommunicationEndPoint::readingData,this);
}

CommunicationEndPoint::CommunicationEndPoint(int address, int port)
{
    m_isTcp=false;
    m_socket=socket(AF_INET,SOCK_DGRAM,0);

    struct sockaddr_in local_addr;
    memset(&local_addr,0,sizeof(local_addr));
    local_addr.sin_family = AF_INET;
    auto interFaceIp=SomeIpMng->getInterfaceIp();
    if(interFaceIp.empty())
        local_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    else
        local_addr.sin_addr.s_addr = inet_addr(interFaceIp.c_str());
    local_addr.sin_port = htons(port);
    while(bind(m_socket,(sockaddr*)&local_addr,sizeof(sockaddr_in))<0)
    {
        cerr<<"bind udp error"<<WSAGetLastError()<<endl;
        port++;
        local_addr.sin_port = htons(port);
    }
    Ipv4EndPointOption* op(new Ipv4EndPointOption);
    m_op.reset(op);
    op->ipV4Addr=address;
    op->L4Protocol=0x11;
    op->portNumber=port;
    op->type=Ipv4EndPointOption_Tp;
    op->reserved=0;
    op->reserved2=0;
    readingThread=thread(&CommunicationEndPoint::readingData,this);
}

CommunicationEndPoint::CommunicationEndPoint(int port, string serverAddr)
{
    //创建用于多播的UDP
    m_isTcp=false;
    m_socket = socket(AF_INET,SOCK_DGRAM,0);
    struct sockaddr_in local_addr;
    memset(&local_addr,0,sizeof(local_addr));
    local_addr.sin_family = AF_INET;
    auto interFaceIp=SomeIpMng->getInterfaceIp();
    if(interFaceIp.empty())
        local_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    else
        local_addr.sin_addr.s_addr = inet_addr(interFaceIp.c_str());

    local_addr.sin_port = htons(port);
    int ret = bind(m_socket, (struct sockaddr*)&local_addr, sizeof(local_addr));
    if(ret == -1)
    {
        perror("creat udp multi bind failed !");
        return;
    }
    int ttl = 10;//如果转发的次数等于10,则不再转发
    int loop=0;
    //设置多播的TTL值
    if(setsockopt(m_socket, IPPROTO_IP, IP_MULTICAST_TTL, (char*)&ttl, sizeof(ttl))<0){
        perror("IP_MULTICAST_TTL");
        closesocket(m_socket);
        m_socket=INVALID_SOCKET;
        return;
    }
    //设置数据是否发送到本地回环接口
    if(setsockopt(m_socket, IPPROTO_IP, IP_MULTICAST_LOOP, (char*)&loop, sizeof(loop))<0){
        perror("IP_MULTICAST_LOOP");
        closesocket(m_socket);
        m_socket=INVALID_SOCKET;
        return;
    }
    struct ip_mreq mreq;
    mreq.imr_multiaddr.s_addr = inet_addr(serverAddr.c_str());
    mreq.imr_interface.s_addr = htonl(INADDR_ANY);
    ret=setsockopt(m_socket,IPPROTO_IP,IP_ADD_MEMBERSHIP,(char*)&mreq,sizeof(mreq));
    if(ret<0)
    {
        perror("join multi error!");
        closesocket(m_socket);
        m_socket=INVALID_SOCKET;
        return ;
    }

    m_op=nullptr;
    readingThread=thread(&CommunicationEndPoint::readingData,this);
}

void CommunicationEndPoint::readingData()
{
    while(true)
    {
        ByteArray buffer(2048,'\0');
        int ret=0;
        if(m_isTcp)
        {
            ret=recv(m_socket,buffer.data(),buffer.size(),0);
            if(ret>0)
            {
                buffer.resize(ret);
                analysisSomeIpDataMsgFromTcp(buffer);
                continue;
            }
        }
        else
        {
            sockaddr_in in;
            int socklen = sizeof(struct sockaddr_in);
            ret=recvfrom(m_socket,buffer.data(),buffer.size(),0,(sockaddr*)&in,&socklen);
            if(ret>0)
            {
                buffer.resize(ret);
                analysisSomeIpDataMsgFromUdp(buffer,&in);
                continue;
            }
        }
            close();
            break;

    }
}

void CommunicationEndPoint::analysisSomeIpDataMsgFromTcp(ByteArray &data)
{
    coutVectorData(data,"tcp recieve msg data:");
    SomeIpMessageHead msgHead;
    ByteArray e2e,msgData;

    while(makeSomeIpMessageFromRaw(data,msgHead,e2e,msgData))
    {
        if(msgHead.methodId==0xffff&&msgHead.serviceId==0x8100)//SD数据
        {
            continue;
        }

        if(msgData.empty())//getter 或者 setter的回复
        {
            if(msgHead.messageType==REQUEST)
            {
                ByteArray data=SomeIpMng->getServiceEventData(msgHead);
                SomeIpMessageHead respHead;
                respHead.messageType=RESPONSE;
                if(data.empty())
                    respHead.returnCode=E_UNKNOWN_SERVICE;
                else
                    respHead.returnCode=E_OK;
                data=makeSomeIpMsgData(respHead,ByteArray(),data);
                writeTcpData(data);
            }
            else
            {
                if(msgHead.messageType==RESPONSE) //setter的回复
                {

                }
            }
        }
        else
        {
            //区分notifier和setter
            if(msgHead.methodId&0x8000) //notifier的最高bit位为1
            {
                SomeIpMng->ServerNotifierEventData(msgHead,msgData);
            }
            else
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

void CommunicationEndPoint::analysisSomeIpDataMsgFromUdp(ByteArray &data, sockaddr_in *src)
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
                cerr<<"Rx someip error:"<<msgHead.returnCode<<endl;
            continue;
        }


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
        else
        {
            //区分notifier和setter
            if(msgHead.methodId&0x8000) //notifier的最高bit位为1
            {
                SomeIpMng->ServerNotifierEventData(msgHead,msgData);
            }
            else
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

int CommunicationEndPoint::writeUdpData(const ByteArray &data, sockaddr_in *addr)
{
    if(m_isTcp)
        return 0;
    if(m_socket==INVALID_SOCKET)
        return 0;
    int ret= sendto(m_socket,data.data(),data.size(),0,(sockaddr*)addr,sizeof(sockaddr_in));
    if(ret<0){
        cerr<<"write udp data fail!"<<WSAGetLastError()<<endl;
    }
    return ret;
}

void DySomeIp::CommunicationEndPoint::close()
{
    unique_lock<mutex> lock(sockMutex);
    if(m_socket!=INVALID_SOCKET)
    {
        closesocket(m_socket);
        m_socket=INVALID_SOCKET;
    }
}

}
