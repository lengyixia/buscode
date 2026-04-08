#ifndef DEBUS_DOIP_GLOBAL_H
#define DEBUS_DOIP_GLOBAL_H

#ifndef Q_DECL_EXPORT
#  define Q_DECL_EXPORT     __declspec(dllexport)
#  define Q_DECL_IMPORT     __declspec(dllimport)
#endif

#ifdef DEBUS_DOIP_LIBRARY
#  define DEBUS_DOIP_EXPORT Q_DECL_EXPORT
#else
#  define DEBUS_DOIP_EXPORT Q_DECL_IMPORT
#endif

enum DoipReturnCode{
    DOIP_SUCCESS = 0,
    ConnectFail=-1,
    ResonseTimeout = -2,
    NeedMoreSpace =-3,
    WriteDataFail = -4,
    RoutingActiveFail=-5,
    BuildSocketError=-6,
    VehicleNotFounde=-7,
    TCP_SERVER_ALREADY_EXSIST = -8,
    BUILD_TCP_SERVER_SOCKET_FAIL = -9,
    BIND_TCP_SERVER_PORT_FAIL = -10,
    NO_TCP_CLIENT_FOUND = -11,
    InstanceInvalid = -100

};

//肯定响应/否定响应
typedef enum {
    CONFIRM, //肯定响应
    NCONFIRM  //否定响应
}AckCode;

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
} N_ACK_Code;

typedef struct tagVehicleInfo{
    char VIN[128];
    char EID[128];
    char GID[128];
    char ecuIpAddr[128];
    short logicAddress;
    int ecuPort;   
    int targetAddress;
    int srcAddress;

}VehicleInfo;

typedef struct tagDoIpRawData{
    unsigned long long time;//us
    const char* srcIp;
    const char* destIp;
    const char* rawData;
    int rawDataLen;
    short port;
    bool isTx;
    bool isTcp;

}DoIpRawData;

typedef void (*foundVehicleCallback)(const VehicleInfo*);
typedef void (*DoIpRawDataCb)(const DoIpRawData*);

#include <functional>

typedef std::function<void(const tagVehicleInfo* info)> VehicleInfoCallbakObj;
typedef std::function<void(const DoIpRawData* rawData)> DoIpRawDataCbObj;

typedef unsigned char UINT8;
typedef unsigned int UINT32;
typedef unsigned short UINT16;

typedef long long Instance;

#endif // DEBUS_DOIP_GLOBAL_H
