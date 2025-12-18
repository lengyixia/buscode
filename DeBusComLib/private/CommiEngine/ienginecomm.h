#ifndef IENGINECOMM_H
#define IENGINECOMM_H

#include <vector>
#include <string>
#include <thread>
#include <atomic>
#include <GlobalDefine.h>

#if defined(__WIN32__)
#include <WinSock2.h>
#include <Windows.h>
#elif defined(__linux__)
#include <sys/socket.h>
#include <arpa/inet.h>
typedef int SOCKET;
#define INVALID_SOCKET -1

#endif

#define  RXHEADERSIZE 1024*256
#define  RXBODYSIZE   1024*32

//和engine建立连接并通信
namespace DeBusDevice {
class ICommunication;

class IEngineConnect
{
public:
    enum ConnectState{
        //0:未开始链接；1：连接失败；2：连接成功
        ConnectNotStart =0,
        ConnectFail,
        ConnectSuccess
    };
    IEngineConnect(ICommunication* parent);
    ~IEngineConnect();

    void disconnectToServer();
    ConnectState getConnectState()const;
    void startRead();
    int  writeData(const uByteArray& data);
    std::pair<uint16_t,bool> getPortAndState()const;

    void stopRead();

private:
    ICommunication* m_parent;
    void readTask();
    void closeIengineSocket();
    void closeSocketWhenQuit();
    void connectEngineWhenStart();
    void reconnectIengine();
    SOCKET m_socket = INVALID_SOCKET;
    std::string m_serverIp;
    uint16_t m_usedServerPort;
    std::atomic<ConnectState> connectState=ConnectNotStart;
    std::thread readThread;
    bool readEnable=true;
    std::vector<uint8_t> rxVector;
    std::vector<uint8_t> lastTimeLeft; //上次处理剩下的数据
    bool readPortFromShanm(uint16_t& port);//从共享内存读取
    std::thread connthreadWhenStart;
};

}

#endif // IENGINECOMM_H
