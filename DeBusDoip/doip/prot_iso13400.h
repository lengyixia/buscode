#ifndef PROT_ISO13400_H
#define PROT_ISO13400_H
/// @date: 2023.08.30 change by name
/// @brief:

#include "doipadu.h"
#include "Debus_Doip_global.h"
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
    explicit DoIPClient();
    ~DoIPClient();

    void setSourceAddress(UINT16 sa);
    UINT16 getSourceAddress() const;
    void setTargetAddress(UINT16 targetAddress);
    UINT16 getTargetAddress() const;

    void setUserConnectInfo(bool enable, const char *ip, int port);
    void setTargetECUAddr(const string& addr,int port);
    void setConnectTcpType(bool isBlock){isBlockConnect=isBlock;}
    void setSrcIpUsed(bool enable, const char *ip, int port);
    int sendTcpData(const ByteArray &data);


    ByteArray getLogicAddress() const;

    void closeConnection();

    int sendDoipdataWaitResp(const ByteArray& req, int& ackType, int& ackCode, ByteArray& response);

    int RoutingActivationRequest();
    void sendVehicleIdentificationRequest();
    void setMaxWaitTime(uint32_t ms);
    void setRoatingActiveType(UINT8 tp);
    void setDisableRoatingActive(bool disable);
    int sendKeepCheckResponse();
    //设置客户端的socket，用于ECU主动发起TCP连接的情形
    void setClientTcpSocket(int socket);
    const ByteArray& readResponseData()const { return responseData.data;}

private: //funcitons
    void destructTCPSocket();
    bool buildTcpSocket();

    void recvData();
    void buildRoutingActivationRequest(ByteArray &data);
    void buildDoipAliveCheck(ByteArray &data);
    void buildDoipAliveResponse(ByteArray &data);

    void parseReceivedData(const ByteArray &data);
    int tryReadyForDiagnose();
    int writeTcpData(const ByteArray& data);

    bool connectToDevice(SOCKADDR *serverAddr, size_t addrSize, bool blockConnect);
private:

    SOCKET m_tcpSocket = INVALID_SOCKET;
    std::thread ReadDataThread;
    UINT8 roatingActiveType=0;
    bool disableRoatingActive=false;
    bool isTcpConnect=false;
    bool isDiagnosticReady=false; //当建立tcp连接并进行路由激活后为真
    bool recvEnable=true;
    bool isBlockConnect=true;
    //是否指定源地址和端口
    bool ifUseUserSrcAddress=false;
    UINT16 m_sourceAddress = 0x0e80;
    UINT16 m_targetAddress = 0x104f;
    UINT16 m_payLoadType = 0;
    UINT16 m_remotePort=DOIP_PORT_TCP_DATA;
    UINT32 m_payLoadLen = 0;
    int userPort=0xECA7;
    /// @date: 2022.11.30 change by mahg
    /// @brief:add manuset Remote Ip addr

    string m_remoteIp;
    ByteArray tcpRecvBuffer;

    IpAddressType ipType=Neither;
    condition_variable waitResponseCv;

    UdsState state;
    AckNolegeType acknowledgeType; //响应类型
    RepsonseData responseData;  //诊断回复数据
    chrono::milliseconds maxWaitTimeMs{1000};
    string userSrcAddress="FD53:7CB8:383:4::107";
    mutex diagnoseMutex;
    mutex writeMutex;

    void startRecvTcpData();
    void stopRecvTcpData();
};

typedef std::shared_ptr<DoIPClient> PCliet;
#endif // PROT_ISO13400_H
