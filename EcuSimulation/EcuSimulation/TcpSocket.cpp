#include "TcpSocket.h"
#include <iostream>
#include <iomanip>

TcpSocket::TcpSocket()
    : m_socket(INVALID_SOCKET),
      m_running(false)
{
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        std::cerr << "WSAStartup failed!" << std::endl;
    }
}

TcpSocket::~TcpSocket()
{
    std::cout<<"~TcpSocket()"<<std::endl;
    disconnect();
    WSACleanup();
}

bool TcpSocket::bindToLocal(const std::string &ip, const uint16_t &port)
{
    m_bindIp=ip;
    m_bindPort=port;
    return true;
}

bool TcpSocket::connectToServer(const std::string& host, unsigned short port)
{
    if (m_running)
    {
        return false;
    }

    m_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (m_socket == INVALID_SOCKET)
    {
        std::cerr << "Failed to create socket!" << std::endl;
        return false;
    }

    // 设置本地地址和端口
    sockaddr_in localAddr;
    localAddr.sin_family = AF_INET;
    localAddr.sin_port = htons(m_bindPort);
    InetPton(AF_INET, m_bindIp.c_str(), &localAddr.sin_addr);
    // 绑定本地地址
    auto result = bind(m_socket, (sockaddr*)&localAddr, sizeof(localAddr));
    if (result == SOCKET_ERROR)
    {
        int error = WSAGetLastError();
        std::cerr << "bind failed with error: " << error << std::endl;
    }
    std::cout<<"bind result:"<<result<<std::endl;

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    InetPton(AF_INET, host.c_str(), &serverAddr.sin_addr);

    if (connect(m_socket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR)
    {
        int error = WSAGetLastError();
        std::cerr << "Failed to connect to server!" << error<<std::endl;
        closesocket(m_socket);
        m_socket = INVALID_SOCKET;
        return false;
    }

    m_running = true;
    m_receiveThread = std::thread(&TcpSocket::receiveThreadFunc, this);

    return true;
}

void TcpSocket::disconnect()
{
    if (!m_running)
    {
        return;
    }

    m_running = false;
    closesocket(m_socket);
    m_socket = INVALID_SOCKET;

    if (m_receiveThread.joinable())
    {
        m_receiveThread.join();
    }
}

bool TcpSocket::sendData(const char* data,const int32_t &dataLen)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_socket == INVALID_SOCKET)
    {
        return false;
    }

    auto bytesSent = send(m_socket, data, dataLen, 0);
    return (bytesSent != SOCKET_ERROR);
}

bool TcpSocket::isConnected() const
{
    return (m_socket != INVALID_SOCKET) && m_running;
}

void TcpSocket::setOnDataReceivedCallback(doipRequestCallBack callback)
{
    m_dataCallback = callback;
}

void TcpSocket::receiveThreadFunc()
{
    char buffer[4096];

    while (m_running)
    {
        int bytesRead = recv(m_socket, buffer, sizeof(buffer), 0);

        if (bytesRead <= 0)
        {
            std::cerr << "Connection closed or error occurred!" << std::endl;
            m_running = false;
            break;
        }

//        for(int i{0};i!=bytesRead;++i)
//        {
//            std::cout << "data[" << i << "] = 0x"<< std::hex << std::setw(2) << std::setfill('0')
//                              << (int)(unsigned char)buffer[i] << std::endl;
//        }
        if (m_dataCallback)
        {
            m_dataCallback(buffer,bytesRead);
        }
    }
}
