#ifndef TCPCLIENT_H
#define TCPCLIENT_H

#include <string>
#include <thread>
#include <mutex>
#include <functional>
#define _WIN32_WINNT 0x0A00
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

class TcpClient
{
public:
    TcpClient();
    ~TcpClient();

    bool bindToLocal(const std::string& ip, const uint16_t &port);
    bool connectToServer(const std::string& host, unsigned short port);
    void disconnect();
    bool sendData(const std::string& data);
    bool isConnected() const;
    void setOnDataReceivedCallback(std::function<void(const std::string&)> callback);

private:
    void receiveThreadFunc();

private:
    SOCKET m_socket;
    std::thread m_receiveThread;
    std::mutex m_mutex;
    bool m_running;
    std::function<void(const std::string&)> m_dataCallback;
    std::string m_localIp{"127.0.0.1"};
    uint16_t m_localPort{8888};
};

#endif // TCPCLIENT_H
