#include "ienginecomm.h"
#include "icommunication.h"
#include <fstream>
#include <codecvt>
#include <locale>
#include <regex>
#include <shlobj.h>
#include <string>
#include <vector>
#include <cstring>
#include <cstdlib>
#include <thread>

using namespace wizbus;
#define IENGINE_LISTEN_PORT 52226

using namespace std;

// 和iengine共享内存通信的key
std::string IENGINE_SHARED_MEMERY_NAME("iengine_shm");
//和iengine共享内存的结构体，需和iengine中定义保持一致,其他程序通过共享内存发现 iengine的监听端口
struct IENGINE_SHARE_MEM{
    uint16_t port;
    uint8_t reserved[128];
    bool  isValid;
};

std::string WString2String(const std::wstring& ws)
{
   std::wstring_convert<std::codecvt_utf8<wchar_t>> convert;
   return convert.to_bytes(ws);
}

std::wstring String2Wstring(const std::string& src)
{
   std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
   return converter.from_bytes(src);
}

#define IENGINE_SHARED_MEMERY "iengine_shm"
IEngineConnect::IEngineConnect(ICommunication *parent):m_parent(parent),m_serverIp("127.0.0.1")
    ,m_serverPort(IENGINE_LISTEN_PORT)
{
    rxVector.resize(RXHEADERSIZE+RXBODYSIZE);

    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
    // connectEngineWhenStart();
    // 改为
    connthreadWhenStart=std::thread(&IEngineConnect::connectEngineWhenStart,this);
}

IEngineConnect::~IEngineConnect()
{
    if(connthreadWhenStart.joinable())
        connthreadWhenStart.join();
    disconnectToServer();
    WSACleanup();
}

//不用了，现使用共享内存来传递端口
bool IEngineConnect::readPortFromFile(uint16_t &port)
{
        wchar_t buffer[MAX_PATH];
        SHGetSpecialFolderPath(0, buffer, CSIDL_LOCAL_APPDATA, false);
        std::wstring path(buffer);
        path.append(L"/SapaProject");
        std::string name=WString2String(path);
        name.append("/config_ie");
        std::ifstream stream;
        stream.open(name);
        if(stream.is_open())
        {
            std::string str;
            while(std::getline(stream,str))
            {
                if(str.find("serverPort")!=std::string::npos)
                {
                    std::regex reg("\\d+");
                    std::smatch sm;
                    if(std::regex_search(str,sm,reg))
                    {
                        port=std::atoi(sm.str().c_str()) ;
                        break;
                    }
                }
            }
            stream.close();
            return true;
        }
        return false;
}

bool IEngineConnect::readPortFromShanm(uint16_t &port)
{
      HANDLE hMap = ::OpenFileMapping(FILE_MAP_READ, 0, (LPCWSTR)IENGINE_SHARED_MEMERY_NAME.c_str());
      if(nullptr==hMap)
          return false;
      void* pMemBuffer = ::MapViewOfFile(hMap, FILE_MAP_READ, 0, 0, 0);
      if(pMemBuffer)
      {
          //从共享内存中读数据
          IENGINE_SHARE_MEM *mem=(IENGINE_SHARE_MEM*)pMemBuffer;
          if(mem->isValid)
          {
              port=mem->port;
              UnmapViewOfFile(pMemBuffer);
              CloseHandle(hMap);
              return true;
          }
        UnmapViewOfFile(pMemBuffer);
      }
      CloseHandle(hMap);
      return false;
}



void IEngineConnect::disconnectToServer()
{
    if(ConnectSuccess!=connectState.load(std::memory_order_acquire)&&m_socket == INVALID_SOCKET)
       return;
    closeSocketWhenQuit();   //关闭 socket
}

IEngineConnect::ConnectState IEngineConnect::getConnectState() const
{
    return connectState.load(std::memory_order_relaxed);
}

void IEngineConnect::startRead()
{
    readThread=std::thread(&IEngineConnect::readTask,this);
}

int IEngineConnect::writeData(const wbByteArray &data)
{
    if(ConnectSuccess!=connectState.load(std::memory_order_relaxed))
    {
        return 0;
    }
    int ret= send(m_socket, (const char*)data.data(),
                           data.size(), 0);
    if(ret == SOCKET_ERROR) {
        return 0;
    }
    return ret;
}

std::pair<uint16_t, bool> IEngineConnect::getPortAndState() const
{
    return std::make_pair(m_serverPort,connectState.load(std::memory_order_relaxed)==ConnectSuccess);
}

void IEngineConnect::stopRead()
{
    readEnable=false;
    if(readThread.joinable())
    {
        readThread.join();   //等待读线程关闭
    }
}

void IEngineConnect::readTask()
{
    int	len, ret;
    fd_set fdread;
    struct timeval tv = {0, 1000*1}; //监视时间5ms
    while(true) {
        if(!readEnable)
        {
           break;
        }
        if(ConnectSuccess!=connectState.load(std::memory_order_relaxed))
        {
            reconnectIengine();//尝试建立连接
            if(ConnectSuccess!=connectState.load(std::memory_order_relaxed))
                {
                    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
                    continue;
                }
        }
        FD_ZERO(&fdread);
        FD_SET(m_socket, &fdread);
        ret = select(0, &fdread, nullptr, nullptr, &tv);
        if (ret > 0) {
                if (FD_ISSET(m_socket, &fdread)) {
                    len = recv(m_socket, (char*)rxVector.data()+RXHEADERSIZE,RXBODYSIZE , 0);
                    if (len > 0)
                    {
                        // coutVectorData(wbByteArray(rxVector.begin()+RXHEADERSIZE,rxVector.begin()+RXHEADERSIZE+len),"rx device data:");
                        int leftsize=lastTimeLeft.size();
                        int coeff=RXHEADERSIZE;
                        if(!lastTimeLeft.empty()&&leftsize<=RXHEADERSIZE)
                        {
                            coeff-=leftsize;
                            memcpy(rxVector.data()+coeff,lastTimeLeft.data(),leftsize);
                        }
                        CommInstance->dealRecievedData(rxVector,coeff,len+leftsize,lastTimeLeft);
                    } else {
                        closeIengineSocket();//关闭连接，等待重连
                    }
                }
        } else if (ret == SOCKET_ERROR) {
            closeIengineSocket();//关闭连接，等待重连

        } else {
                //暂时没有数据
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }
    return;
}

void IEngineConnect::closeIengineSocket()
{
    if(INVALID_SOCKET!=m_socket)
    {
        closesocket(m_socket);
        m_socket = INVALID_SOCKET;
    }
    connectState.store(ConnectNotStart,std::memory_order_relaxed);
    m_parent->noticefyCommStateChange(false);
}

void IEngineConnect::closeSocketWhenQuit()
{
    if(INVALID_SOCKET!=m_socket)
    {
        closesocket(m_socket);
        m_socket = INVALID_SOCKET;
    }
    connectState.store(ConnectNotStart,std::memory_order_relaxed);
}

void IEngineConnect::connectEngineWhenStart()
{
    SOCKADDR_IN serverAddr;
    int status;

    if (m_socket == INVALID_SOCKET) {
        m_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (m_socket == INVALID_SOCKET) {
                std::this_thread::sleep_for(std::chrono::milliseconds(1000));
                connectState.store(ConnectFail,std::memory_order_relaxed);
                goto CERROR;
        }
    }

    serverAddr.sin_family = AF_INET;
    m_serverPort = IENGINE_LISTEN_PORT;
    serverAddr.sin_port = htons(m_serverPort);
    serverAddr.sin_addr.s_addr = inet_addr(m_serverIp.c_str());
    status = connect(m_socket, reinterpret_cast<SOCKADDR *>(&serverAddr), sizeof(serverAddr));
    if (status != 0) {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        bool ret=readPortFromShanm(m_serverPort);
        if(!ret){
            connectState.store(ConnectFail,std::memory_order_relaxed);
                goto CERROR;
        }
        serverAddr.sin_port = htons(m_serverPort);
        status = connect(m_socket, reinterpret_cast<SOCKADDR *>(&serverAddr), sizeof(serverAddr));
        if(status != 0)
        {
            connectState.store(ConnectFail,std::memory_order_relaxed);
                goto CERROR;
        }
    }
    connectState.store(ConnectSuccess,std::memory_order_relaxed);
CERROR:
    m_parent->doSomethingWhendFirstConn();
    return;
}

void IEngineConnect::reconnectIengine()
{
    SOCKADDR_IN serverAddr;
    int status;

    if (m_socket == INVALID_SOCKET) {
        m_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (m_socket == INVALID_SOCKET) {
                std::this_thread::sleep_for(std::chrono::milliseconds(1000));
                return;
        }
    }

    serverAddr.sin_family = AF_INET;
    m_serverPort = IENGINE_LISTEN_PORT;
    serverAddr.sin_port = htons(m_serverPort);
    serverAddr.sin_addr.s_addr = inet_addr(m_serverIp.c_str());
    status = connect(m_socket, reinterpret_cast<SOCKADDR *>(&serverAddr), sizeof(serverAddr));
    if (status != 0) {
        std::this_thread::sleep_for(std::chrono::milliseconds(2000));
        bool ret=readPortFromShanm(m_serverPort);
        if(!ret){
                return;
        }
        serverAddr.sin_port = htons(m_serverPort);
        status = connect(m_socket, reinterpret_cast<SOCKADDR *>(&serverAddr), sizeof(serverAddr));
        if(status != 0)
        {
            connectState.store(ConnectFail,std::memory_order_relaxed);
            return ;
        }
    }
    connectState.store(ConnectSuccess,std::memory_order_relaxed);
    m_parent->noticefyCommStateChange(connectState.load(memory_order_relaxed)==ConnectSuccess);
    m_parent->startReAddNowPort();
    return ;
}



