#pragma once
#include "EcuSimulation.h"
#include <string>
#include <thread>
#include <mutex>
#include <functional>
#define _WIN32_WINNT 0x0A00
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")

/**
 * @brief The TcpSocket class：封装了WINDOWS TCP通信接口的类
 */
class TcpSocket
{
public:
    TcpSocket();
    ~TcpSocket();
    bool bindToLocal(const std::string& ip, const uint16_t &port);
    bool connectToServer(const std::string& host, unsigned short port);
    void disconnect();
    bool sendData(const char* data,const int32_t &dataLen);
    bool isConnected() const;
    void setOnDataReceivedCallback(doipRequestCallBack callback);

private:
    void receiveThreadFunc();

private:
    SOCKET m_socket;
    std::thread m_receiveThread;
    std::mutex m_mutex;
    bool m_running;
    doipRequestCallBack m_dataCallback{nullptr};
    std::string m_bindIp{"127.0.0.1"};
    uint16_t m_bindPort{8888};
};

