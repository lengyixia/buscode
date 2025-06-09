#include "UdpSocket.h"
#include <iostream>
#include <stdexcept>


UdpSocket::UdpSocket()
    : m_socket(INVALID_SOCKET)
    , m_isBound(false)
    , m_stopThread(false)
    , m_boundPort(0)
{
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        throw std::runtime_error("WSAStartup failed: " + std::to_string(WSAGetLastError()));
    }

    m_socket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (m_socket == INVALID_SOCKET)
    {
        throw std::runtime_error("Socket creation failed: " + std::to_string(WSAGetLastError()));
    }
}

UdpSocket::~UdpSocket()
{
    close();
    WSACleanup();
}

bool UdpSocket::bind(const std::string& ip,const uint16_t &port)
{
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);

    if (ip == "0.0.0.0")
    {
        addr.sin_addr.s_addr = INADDR_ANY;
    }
    else
    {
        inet_pton(AF_INET, ip.c_str(), &addr.sin_addr);
    }

    if (::bind(m_socket, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == SOCKET_ERROR)
    {
        std::cerr << "Bind failed: " << WSAGetLastError() << std::endl;
        return false;
    }

    m_isBound = true;
    m_boundPort = port;
    m_boundIp = ip;
    m_stopThread = false;
    m_receiveThread = std::thread(&UdpSocket::receiveThreadFunc, this);
    return true;
}

bool UdpSocket::setHost(const std::string &ip, const uint16_t &port)
{
    m_hostIp=ip;
    m_hostPort=port;
    return true;
}

bool UdpSocket::sendTo(const char *data,const int32_t &dataLen)
{
    if (!m_isBound)
    {
        std::cerr << "Socket is not bound" << std::endl;
        return false;
    }

    sockaddr_in destAddr;
    destAddr.sin_family = AF_INET;
    destAddr.sin_port = htons(m_hostPort);
    inet_pton(AF_INET, m_hostIp.c_str(), &destAddr.sin_addr);

    int sentBytes = sendto(m_socket,data,dataLen,0,reinterpret_cast<sockaddr*>(&destAddr),sizeof(destAddr));
    //std::cout<<"sentBytes:"<<sentBytes<<std::endl;
    if (sentBytes == SOCKET_ERROR)
    {
        std::cerr << "Send failed: " << WSAGetLastError() << std::endl;
        return false;
    }
    return true;
}

void UdpSocket::setDataReceivedCallback(udpRequestCallBack callback)
{
    std::lock_guard<std::mutex> lock(m_callbackMutex);
    m_callback = callback;
}

void UdpSocket::receiveThreadFunc()
{
    char buffer[65535];
    sockaddr_in senderAddr;
    int senderAddrSize = sizeof(senderAddr);

    while (!m_stopThread)
    {
        fd_set readSet;
        FD_ZERO(&readSet);
        FD_SET(m_socket, &readSet);

        timeval timeout;
        timeout.tv_sec = 1;
        timeout.tv_usec = 0;

        int selectResult = select(0, &readSet, nullptr, nullptr, &timeout);
        if (selectResult == SOCKET_ERROR)
        {
            std::cerr << "Select error: " << WSAGetLastError() << std::endl;
            continue;
        }

        if (selectResult > 0 && FD_ISSET(m_socket, &readSet))
        {
            int receivedBytes = recvfrom(
                m_socket,
                buffer,
                sizeof(buffer),
                0,
                reinterpret_cast<sockaddr*>(&senderAddr),
                &senderAddrSize
            );

            if (receivedBytes == SOCKET_ERROR)
            {
                std::cerr << "Receive error: " << WSAGetLastError() << std::endl;
                continue;
            }

            char ipStr[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &senderAddr.sin_addr, ipStr, INET_ADDRSTRLEN);
            std::string senderIp(ipStr);
            unsigned short senderPort = ntohs(senderAddr.sin_port);
            std::vector<uint8_t> vec{buffer,buffer+receivedBytes};
            std::lock_guard<std::mutex> lock(m_callbackMutex);
            if (m_callback)
            {
                m_callback(senderIp.c_str(), senderIp.size(), senderPort,buffer,receivedBytes);
            }
        }
    }

    m_threadExitCondition.notify_one();
}

void UdpSocket::close()
{
    if (m_isBound)
        {
            m_stopThread = true;
            if (m_receiveThread.joinable())
            {
                // 修复：先创建 unique_lock 对象
                std::unique_lock<std::mutex> lock(m_callbackMutex);
                m_threadExitCondition.wait_for(lock, std::chrono::seconds(1));
                m_receiveThread.join();
            }

            closesocket(m_socket);
            m_socket = INVALID_SOCKET;
            m_isBound = false;
            m_boundPort = 0;
            m_boundIp.clear();
        }
}
