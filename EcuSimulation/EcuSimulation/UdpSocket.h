#pragma once
#include "EcuSimulation.h"
#define _WIN32_WINNT 0x0A00
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <thread>
#include <atomic>
#include <functional>
#include <mutex>
#include <condition_variable>
#include <vector>

/**
 * @brief The UdpSocket class：封装了WINDOWS UDP通信接口的类
 */
class UdpSocket
{
public:
    UdpSocket();
    ~UdpSocket();
    bool bind(const std::string& ip,const uint16_t &port);
    bool setHost(const std::string& ip, const uint16_t &port);
    bool sendTo(const char *data,const int32_t &dataLen);
    void setDataReceivedCallback(udpRequestCallBack callback);
    void close();
    bool isBound() const { return m_isBound; }
    unsigned short boundPort() const { return m_boundPort; }
    std::string boundIp() const { return m_boundIp; }

private:
    void receiveThreadFunc();

private:
    SOCKET m_socket;
    std::atomic<bool> m_isBound;
    std::atomic<bool> m_stopThread;
    std::string m_boundIp{"0.0.0.0"};
    uint16_t m_boundPort{13400};
    std::string m_hostIp{"255.255.255.255"};
    uint16_t m_hostPort{13400};
    std::thread m_receiveThread;
    udpRequestCallBack m_callback;
    std::mutex m_callbackMutex;
    std::condition_variable m_threadExitCondition;
};
