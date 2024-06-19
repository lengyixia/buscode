#ifndef PROT_ISO13400_H
#define PROT_ISO13400_H
/// @date: 2023.08.30 change by name
/// @brief:

#include "doipadu.h"
#include "DyDoip_global.h"
#include <memory>
#include <WinSock2.h>
#include <Windows.h>
#include <vector>
#include <string>
#include <thread>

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
    CONFIRM,
    FF_INDICATION,
    INDICATION,
} NetworkNotificationType_t;

typedef enum {
    N_OK,                   // sender and receiver
    N_TIMEOUT_A,            // sender and receiver
    N_TIMEOUT_Bs,           // sender only
    N_TIMEOUT_Cr,           // receiver only
    N_WRONG_SN,             // receiver only
    N_INVALID_FS,           // sneder only
    N_UNEXP_PDU,            // receiver only
    N_WFT_OVRN,             //
    N_BUFFER_OVFLW,         // sender only
    N_ERROR,                // sender and receiver
} N_Result_t;

typedef enum {
  Broadcast=0,
  SingleCast,
  MultiCast
}UdpCastType;

typedef std::vector<char> ByteArray;
typedef struct {
    UINT32 id;
    NetworkNotificationType_t NotificationType;
    N_Result_t N_Resut;
    ByteArray MessageData;
} NetworkNotification_t;



class DoIPClient
{
public:
    explicit DoIPClient();
    ~DoIPClient();
    void setSourceAddress(UINT16 sa);
    UINT16 getTargetAddress();
    void setUserConnectInfo(bool enable,char* ip,int port);

    int sendTcpData(const ByteArray &data);
    int sendUdpData(const ByteArray &data);

    ByteArray getVIN() const;
    ByteArray getLogicAddress() const;
    ByteArray getEID() const;
    ByteArray getGID() const;

    UINT16 getSourceAddress() const;
    void setTargetAddress(const UINT16 &targetAddress);
    UINT16 getTargetAddress() const;
    void closeConnection();
    void setUdpWorkMode(int mode,const std::string& addr,int port);
    int getVehicleInfo(VehicleInfo* info);
    int sendDoipdataWaitResp(const ByteArray& req,int& ackType,ByteArray& response);

    void sendRoutingActivationRequest();
    void sendVehicleIdentificationRequest();

private:
    void destructUDPSocket();
    void destructTCPSocket();
    void buildDefaultUdpSocket();
    void rebuildUdpSocket();
    bool buildTcpSocket();
    void recvUdpData();
    void recvTcpData();
    bool connectTcp();
    void buildRoutingActivationRequest(ByteArray &data);
    void buildDoipAliveCheck(ByteArray &data);
    ByteArray buildDoIPHeader(UINT8 version, UINT8 inverseVersion, UINT16 msgType, UINT32 payLoadLen);
    void parseReceivedData(const ByteArray &data);
    int tryReadyForDiagnose();

    SOCKET m_udpSocket = INVALID_SOCKET;
    SOCKET m_tcpSocket = INVALID_SOCKET;
    fd_set rxfd;

    std::thread ReadDataThread;

    int m_interfaceIndex = -1;

    UINT16 m_sourceAddress = 0x0e80;
    UINT16 m_targetAddress = 0;
    UINT16 m_payLoadType = 0;
    UINT32 m_payLoadLen = 0;

    ByteArray m_VIN;
    ByteArray m_logicAddress;
    ByteArray m_EID;
    ByteArray m_GID;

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
    string groupAddr="";//组播地址

    bool isVehicleDetectd=false;

    ByteArray udpRecvBuffer;
    ByteArray tcpRecvBuffer;

};

typedef std::shared_ptr<DoIPClient> PCliet;

extern PCliet client;

#endif // PROT_ISO13400_H
