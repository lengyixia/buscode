#include "staserver.h"
#include <QDebug>
#include <ws2tcpip.h>

#define INIT_LISTEN_PORT      53214
StaServer::StaServer(QObject *parent):QObject(parent)
{

}

StaServer::~StaServer()
{


}

bool StaServer::startListen(int &realPort)
{
    if(TcpServerSocket!=INVALID_SOCKET)
        return true;
    TcpServerSocket=socket(AF_INET,SOCK_STREAM,0);//确定用什么协议，用tcp ip 小于0代表失败
    if(TcpServerSocket==INVALID_SOCKET)
    {
        return false;
    }
    //设置独占模式
#ifdef __WIN32__
    BOOL Ownaddr = FALSE;
    setsockopt(TcpServerSocket, SOL_SOCKET, SO_REUSEADDR, (const char*)&Ownaddr, sizeof(BOOL));
#elif __linux__
    BOOL Ownaddr = FALSE;
    setsockopt(TcpServerSocket, SOL_SOCKET, SO_REUSEADDR, (const char*)&Ownaddr, sizeof(BOOL));

#endif

    sockaddr_in saddr; //存取ip地址，port
    saddr.sin_family=AF_INET; //tcp/ip协议
    int port=INIT_LISTEN_PORT;
    saddr.sin_port=htons(port); // 统一转化为大端存储（网络默认）
    saddr.sin_addr.s_addr=inet_addr("127.0.0.1");//一个机器可能有多个ip,这里默认任意ip都可以接受

    // socket 和 端口ip等信息绑定
    int num=0;
    while(bind(TcpServerSocket,(sockaddr*)&saddr,sizeof(saddr))!=0)
    {
        if(num++<10)
        {
          saddr.sin_port=htons(++port);
        }
        else
            return false;
    }

    realPort=port;

    //开始监听
    int ret =listen(TcpServerSocket,128);
    if(ret<0)
    {
        qDebug()<<" Tcp Server listen fail!";
        return false;
    }

    // int client_sock=accept(sock,0,0); //0代表不想知道对方的连接信息
    // // 会返回一个新的socket，与这个用户单独进行通信的，每一个连接都会生成一个socket
    // cout<<"client sock"<<client_sock<<endl;

    // 获取 连接客户端的ip和端口号
    auto func=[this](){
        while(true)
        {
            sockaddr_storage  caddr;//使用sockaddr_storage 可以存储Ipv4
            socklen_t len=sizeof(caddr);
            int client_sock=accept(TcpServerSocket,(sockaddr*)&caddr,&len);
            if(client_sock==-1)
            {
                break;
            }
            unsigned short cport;
            if(caddr.ss_family==AF_INET)
            {
                sockaddr_in* ipv4addr=reinterpret_cast<sockaddr_in*>(&caddr);
                cport=ntohs(ipv4addr->sin_port);
               }
            else
            {
                sockaddr_in6* ipv6addr=reinterpret_cast<sockaddr_in6*>(&caddr);
                cport=ntohs(ipv6addr->sin6_port);
               }
           emit newComingConnection(client_sock,cport);
        }
    };
    listenThread=std::thread(func);
    status=true;
    listenPort=port;
    return true;
}

void StaServer::close()
{
    if(TcpServerSocket!=INVALID_SOCKET)
        closesocket(TcpServerSocket);

    if(listenThread.joinable())
        listenThread.join();
    TcpServerSocket=INVALID_SOCKET;
    status=false;
    listenPort=-1;
}


