#include "ienginecomm.h"
#include "icommunication.h"
#include <codecvt>
#include <locale>
#include <string>
#include <vector>
#include <cstring>
#include <cstdlib>
#include <thread>
#include <iostream>
#include "factoryglobal.h"

#if defined(__WIN32__)
#include <shlobj.h>
std::wstring IENGINE_SHARED_MEMERY_NAME(L"iengine_pro_shm");
#elif defined(__linux__)
#include <stdio.h>
#include <stdlib.h>
#include <sys/fcntl.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <unistd.h>
// 和iengine共享内存通信的key
std::string IENGINE_SHARED_MEMERY_NAME("/iengine_pro_shm");
#define SOCKET_ERROR -1
typedef struct sockaddr_in SOCKADDR_IN;
typedef struct sockaddr SOCKADDR;
#endif


using namespace DeBusDevice;
using namespace std;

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
{
    rxVector.resize(RXHEADERSIZE+RXBODYSIZE);
#if defined(__WIN32__)
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
#endif
    // connectEngineWhenStart();
    // 改为
    connthreadWhenStart=std::thread(&IEngineConnect::connectEngineWhenStart,this);
}

IEngineConnect::~IEngineConnect()
{
    if(connthreadWhenStart.joinable())
        connthreadWhenStart.join();
    disconnectToServer();
#if defined(__WIN32__)
    WSACleanup();
#endif
}


bool IEngineConnect::readPortFromShanm(uint16_t &port)
{
    #if defined(__WIN32__)
      HANDLE hMap = ::OpenFileMapping(FILE_MAP_READ, 0, IENGINE_SHARED_MEMERY_NAME.c_str());
      if(nullptr==hMap)
      {
          return false;
      }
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
#elif defined(__linux__)
    //使用共享内存读取
    int shmid=shm_open(IENGINE_SHARED_MEMERY_NAME.c_str(),O_RDONLY,0444);
    if(shmid<0)
        return false;
    char* shm_ptr=(char*)mmap(NULL,sizeof(IENGINE_SHARE_MEM),PROT_READ,MAP_SHARED,shmid,0);
    if (shm_ptr == MAP_FAILED)
    {
        ::close(shmid);
        return false;
    }
    IENGINE_SHARE_MEM *mem=(IENGINE_SHARE_MEM*)shm_ptr;
    if(mem->isValid)
    {
        port=mem->port;
        munmap(shm_ptr, sizeof(IENGINE_SHARE_MEM));
        ::close(shmid);
        return true;
    }
    //释放
    munmap(shm_ptr, sizeof(IENGINE_SHARE_MEM));
    ::close(shmid);
    // //删除
    // shmctl(shmid,IPC_RMID,NULL);
    return false;
#endif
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

int IEngineConnect::writeData(const uByteArray &data)
{
    if(ConnectSuccess!=connectState.load(std::memory_order_relaxed))
    {
        return -1;
    }
    int ret= send(m_socket, (const char*)data.data(),
                           data.size(), 0);
    if(ret == SOCKET_ERROR) {
        return -1;
    }
    return ret;
}

std::pair<uint16_t, bool> IEngineConnect::getPortAndState() const
{
    return std::make_pair(m_usedServerPort,connectState.load(std::memory_order_relaxed)==ConnectSuccess);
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
    /// @date: 2026.04.09 change by mahg
    /// @brief:select超时时间设置为永久等待
    // struct timeval tv = {0, 1000*1}; //监视时间1ms
    for(;;) {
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
        /// @date: 2025.02.14 change by mahg
        /// @brief:linux下必须为监控的最大fd+1
        // ret = select(m_socket+1, &fdread, nullptr, nullptr, &tv);
        /// @date: 2026.04.09 change by mahg
        /// @brief:见181行
        ret = select(m_socket+1, &fdread, nullptr, nullptr, nullptr);
        if (ret > 0) {
                if (FD_ISSET(m_socket, &fdread)) {
                    len = recv(m_socket, (char*)rxVector.data()+RXHEADERSIZE,RXBODYSIZE , 0);
                    if (len > 0)
                    {
                        //coutVectorData(uByteArray(rxVector.begin()+RXHEADERSIZE,rxVector.begin()+RXHEADERSIZE+len),"rx device data:");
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

        }
        /// @date: 2026.04.09 change by mahg
        /// @brief:select设置为永久等待，不需要了
        // else {
        //         //暂时没有数据
        //     /// @date: 2024.10.30 change by mahg
        //     /// @brief:测试，为提高数据实时性，由10ms改为100us
        //         std::this_thread::sleep_for(std::chrono::milliseconds(1));
        // }
    }
    return;
}

void IEngineConnect::closeIengineSocket()
{
    if(INVALID_SOCKET!=m_socket)
    {
#if defined(__WIN32__)
     closesocket(m_socket);
#elif defined(__linux__)
     close(m_socket);
#endif
        m_socket = INVALID_SOCKET;
    }
    connectState.store(ConnectNotStart,std::memory_order_relaxed);
    m_parent->noticefyCommStateChange(false);
}

void IEngineConnect::closeSocketWhenQuit()
{
    if(INVALID_SOCKET!=m_socket)
    {
#if defined(__WIN32__)
        closesocket(m_socket);
#elif defined(__linux__)
        close(m_socket);
#endif
        m_socket = INVALID_SOCKET;
    }
    connectState.store(ConnectNotStart,std::memory_order_relaxed);
}

void IEngineConnect::connectEngineWhenStart()
{
    SOCKADDR_IN serverAddr;
    int status;
    bool ret=false;

    if (m_socket == INVALID_SOCKET) {
        m_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (m_socket == INVALID_SOCKET) {
                std::this_thread::sleep_for(std::chrono::milliseconds(1000));
                connectState.store(ConnectFail,std::memory_order_relaxed);
                goto CERROR;
        }
    }

    serverAddr.sin_family = AF_INET;
    ret=readPortFromShanm(m_usedServerPort);
    if(!ret){
        std::cout << "readPortFromShanm fail" <<endl;
        connectState.store(ConnectFail,std::memory_order_relaxed);
        goto CERROR;
    }
    serverAddr.sin_port = htons(m_usedServerPort);
    serverAddr.sin_addr.s_addr = inet_addr(m_serverIp.c_str());
    status = connect(m_socket, reinterpret_cast<SOCKADDR *>(&serverAddr), sizeof(serverAddr));
    if (status != 0) {
        connectState.store(ConnectFail,std::memory_order_relaxed);
        goto CERROR;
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
    bool ret=readPortFromShanm(m_usedServerPort);
    if(!ret){
            return;
    }
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(m_usedServerPort);
    serverAddr.sin_addr.s_addr = inet_addr(m_serverIp.c_str());
    status = connect(m_socket, reinterpret_cast<SOCKADDR *>(&serverAddr), sizeof(serverAddr));
    if (status != 0) {
        connectState.store(ConnectFail,std::memory_order_relaxed);
        return ;
    }
    connectState.store(ConnectSuccess,std::memory_order_relaxed);
    m_parent->noticefyCommStateChange(connectState.load(memory_order_relaxed)==ConnectSuccess);
    m_parent->startReAddNowPort();
    return ;
}



