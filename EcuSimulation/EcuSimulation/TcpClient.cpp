#include "TcpClient.h"
#include <iostream>

TcpClient::TcpClient()
    : m_socket(INVALID_SOCKET),
      m_running(false)
{
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        std::cerr << "WSAStartup failed!" << std::endl;
    }
}

TcpClient::~TcpClient()
{
    disconnect();
    WSACleanup();
}

bool TcpClient::bindToLocal(const std::string &ip, const uint16_t &port)
{
    m_localIp=ip;
    m_localPort=port;
    return true;
}

bool TcpClient::connectToServer(const std::string& host, unsigned short port)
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
    localAddr.sin_port = htons(m_localPort);
    InetPton(AF_INET, m_localIp.c_str(), &localAddr.sin_addr);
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
    m_receiveThread = std::thread(&TcpClient::receiveThreadFunc, this);

    return true;
}

void TcpClient::disconnect()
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

bool TcpClient::sendData(const std::string& data)
{
    std::lock_guard<std::mutex> lock(m_mutex);

    if (m_socket == INVALID_SOCKET)
    {
        return false;
    }

    int bytesSent = send(m_socket, data.c_str(), static_cast<int>(data.size()), 0);
    return (bytesSent != SOCKET_ERROR);
}

bool TcpClient::isConnected() const
{
    return (m_socket != INVALID_SOCKET) && m_running;
}

void TcpClient::setOnDataReceivedCallback(std::function<void(const std::string&)> callback)
{
    m_dataCallback = callback;
}

void TcpClient::receiveThreadFunc()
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

        std::string receivedData(buffer, bytesRead);
        if (m_dataCallback)
        {
            m_dataCallback(receivedData);
        }
    }
}
