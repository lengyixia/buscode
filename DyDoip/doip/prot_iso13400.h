#ifndef PROT_ISO13400_H
#define PROT_ISO13400_H
/// @date: 2023.08.30 change by name
/// @brief:

#include "doipadu.h"
#include "DyDoip_global.h"
#include <cstdint>
#include <memory>
#include <vector>
#include <string>
#include <thread>
#include <mutex>
#ifdef _WIN32_WINNT
#undef _WIN32_WINNT
#endif
#define _WIN32_WINNT 0x0600
#include <winsock2.h> //IPV4
#include <ws2tcpip.h>  //ipv6
#include <condition_variable>

using namespace std;
#define GIDIndex 25
#define GIDLength 6
#define EIDIndex 19
#define EIDLength 6

#define VINIndex 0
#define VINLength 17

#define LOGICAddressIndex 17
#define LOGICAddressLength 2
#define FutureActionIndex 31
#define FutureActionLength 1

typedef enum {
  Broadcast=0,
  SingleCast,
  MultiCast
}UdpCastType;

typedef std::vector<char> ByteArray;

typedef enum{
  SendReqWaitResp =0,
  RespRecvieved=1
}UdsState;

typedef struct {
    AckCode ackCode;
    N_ACK_Code N_Code;
    ByteArray ackData;
} AckNolegeType;

typedef struct
{
  ByteArray data;
}RepsonseData;

struct VehicleParamiter
{
    string vehicleName;
    ByteArray m_VIN;
    ByteArray m_EID;
    ByteArray m_GID;
    ByteArray m_logicAddress;
    ByteArray furtherInfo;
    string udpdetectedAddr;
    int udpDetectedPort=13400;
    UINT16 m_sourceAddress = 0x0e80;
    UINT16 m_targetAddress = 0x104f;
    ByteArray ecuAddress;
    int ecuPort=13400;
};


class DoIPClient
{
public:
    explicit DoIPClient(bool isIpv6=false);
    ~DoIPClient();

    void setSourceAddress(UINT16 sa);
    UINT16 getSourceAddress() const;
    void setTargetAddress(UINT16 targetAddress);
    UINT16 getTargetAddress() const;

    void setUserConnectInfo(bool enable,char* ip,int port);
    void setIpVersionV6(bool b);
    void setConnectTcpType(bool isBlock){isBlockConnect=isBlock;}
    void setSrcIpUsed(bool enable, const char *ip, int port);
    int sendTcpData(const ByteArray &data);
    int sendUdpData(const ByteArray &data);

    ByteArray getLogicAddress() const;

    void closeConnection();
    void setUdpWorkMode(int mode,const std::string& addr,int port);
    int getVehicleInfo(VehicleInfo* info,int number,int* realNumber);
    int sendDoipdataWaitResp(const ByteArray& req, int& ackType, int& ackCode, ByteArray& response);

    int RoutingActivationRequest();
    void sendVehicleIdentificationRequest();
    void setMaxWaitTime(uint32_t ms);

private:
    void destructUDPSocket();
    void destructTCPSocket();
    void buildUdpSocket();
    bool buildTcpSocket();
    void recvData();
    void buildRoutingActivationRequest(ByteArray &data);
    void buildDoipAliveCheck(ByteArray &data);
    ByteArray buildDoIPHeader(UINT8 version, UINT8 inverseVersion, UINT16 msgType, UINT32 payLoadLen);
    void parseReceivedData(const ByteArray &data,const ByteArray &addr,int port);
    int tryReadyForDiagnose();
    int writeTcpData(const ByteArray& data);
    int writeUdpData(const ByteArray& data);

    SOCKET m_udpSocket = INVALID_SOCKET;
    SOCKET m_tcpSocket = INVALID_SOCKET;

    std::vector<VehicleParamiter> vihecleInfos;
    std::thread ReadDataThread;
    UINT16 m_sourceAddress = 0x0e80;
    UINT16 m_targetAddress = 0x104f;
    UINT16 m_payLoadType = 0;
    UINT32 m_payLoadLen = 0;

    /// @date: 2022.11.30 change by mahg
    /// @brief:add manuset Remote Ip addr
    bool m_UseUserIp=false;
    string m_remoteIp;
    UINT16 m_remotePort=DOIP_PORT_TCP_DATA;

    string detectRemoteIp; //自动监测到的ip
    UINT16 detectRemotePort;//自动监测到的port

    bool isTcpConnect=false;
    bool isDiagnosticReady=false; //当建立tcp连接并进行路由激活后为真

    UdpCastType udpMode=Broadcast;
    string udpdetectAddr;
    int udpDetectPort=13400;

    ByteArray udpRecvBuffer;
    ByteArray tcpRecvBuffer;
    bool m_isIpv6=false;

    string ipv6broadecastip="ff02::1";
    condition_variable waitResponseCv;

    UdsState state;
    AckNolegeType acknowledgeType; //响应类型
    RepsonseData responseData;  //诊断回复数据

    bool recvEnable=true;
    chrono::milliseconds maxWaitTimeMs{1000};
    bool isBlockConnect=true;

    //是否指定源地址和端口
    bool ifUseUserSrcAddress=true;
    string userSrcAddress="FD53:7CB8:383:4::107";
    int userPort=0xECA7;

    bool connectToDevice(SOCKADDR *serverAddr, size_t addrSize, bool blockConnect);
    mutex diagnoseMutex;
    mutex writeMutex;

};

typedef std::shared_ptr<DoIPClient> PCliet;
#endif // PROT_ISO13400_H
