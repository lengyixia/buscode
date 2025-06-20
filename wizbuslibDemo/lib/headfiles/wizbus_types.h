#ifndef WIZBUS_TYPES_H
#define WIZBUS_TYPES_H
#include <vector>
#define Q_DECL_EXPORT __declspec(dllexport)
#ifndef Q_DECL_EXPORT
#if defined(__WIN32__)
#  define Q_DECL_EXPORT     __declspec(dllexport)
#  define Q_DECL_IMPORT     __declspec(dllimport)
#elif defined(__linux__)
#    define Q_DECL_EXPORT     __attribute__((visibility("default")))
#    define Q_DECL_IMPORT     __attribute__((visibility("default")))
#endif
#endif

#if defined(WIZBUS_LIBRARY)
#  define WB_SHARED_EXPORT Q_DECL_EXPORT
#else
#  define WB_SHARED_EXPORT Q_DECL_IMPORT
#endif

#define IS_BIT_SET(data, bit)           (((data)>>(bit))&0x1)
#define SET_BIT(data, bit)              (data) = (data)|(1<<(bit))
#define CLEAR_BIT(data, bit)            (data) = (data)&(~(1<<(bit)))

#define EXTENTED_ID_BIT                 31
#define EXTENTED_ID_MASK                0x7FFFFFFFUL
#define IS_EXTENDED(id)                 ((id & 0x1FFFF800U)?1:0)  //((id > 0x7FF)?1:0)

#define ARRAY_SIZE(x)                   sizeof((x))/sizeof((x)[0])

//协议类型定义
typedef enum PROTOCOL:unsigned char
{
    BusCAN=0 ,
    BusLIN=1 ,
    BusFLEXRAY=2 ,
    BusETHERNET=3,
    BusOTHER=0xff
}PROTOCOL_T;

typedef enum DevType:unsigned char{
    Wizbus=0,  //Wizbus模块
    EthGateWay,//以太网网关
    UNKNOWNTYPE=0xff
}TagDeviceType;

//数据类型定义
typedef char wb_int8_t;
typedef unsigned char wb_uint8_t;
typedef short wb_int16_t;
typedef unsigned short wb_uint16_t;
typedef int wb_int32_t;                 ///< 32-bit integer
typedef unsigned int wb_uint32_t;       ///< 32-bit unsigned integer
typedef long long wb_int64_t;
typedef unsigned long long wb_uint64_t;
typedef float wb_float32_t;
typedef void* WB_HANDLE;

typedef std::vector<wb_uint8_t> wbByteArray;
//CAN 波特率定义
enum CanBaudrate:wb_uint64_t{
    //仲裁段和数据段可设置的波特率
    BAUDRATE_50000 =50000,   //50k
    BAUDRATE_100000 =100000,   //100k
    BAUDRATE_125000 =125000,   //125k
    BAUDRATE_160000 =160000,   //160k
    BAUDRATE_200000 =200000,   //200k
    BAUDRATE_250000 =250000,   //250k
    BAUDRATE_400000 =400000,   //400k
    BAUDRATE_500000 =500000,   //500k
    BAUDRATE_800000 =800000,   //800k
    BAUDRATE_1000000 =1000000,   //1M

    //以下为CANFD数据段可设置的波特率
    BAUDRATE_1250000 =1250000,   //1.25M
    BAUDRATE_1600000 =1600000,   //1.6M
    BAUDRATE_2000000 =2000000,   //2.0M
    BAUDRATE_2500000 =2500000,   //2.5M
    BAUDRATE_4000000 =4000000,   //4.0M
    BAUDRATE_5000000 =5000000,   //5.0M
};

typedef struct {
    wb_uint8_t  gColdstartAttempts;
    wb_uint8_t  gdActionPointOffset;
    wb_uint8_t  gdCASRxLowMax;
    wb_uint8_t  gdDynamicSlotIdlePhase;
    wb_uint8_t  gdMinislot;
    wb_uint8_t  gdMinislotActionPointOffset;
    wb_uint16_t gdStaticSlot;
    wb_uint8_t  gdSymbolWindow;
    wb_uint8_t  gdTSSTransmitter;
    wb_uint8_t  gdWakeupSymbolRxIdle;
    wb_uint8_t  gdWakeupSymbolRxLow;
    wb_uint16_t gdWakeupSymbolRxWindow;
    wb_uint8_t  gdWakeupSymbolTxIdle;
    wb_uint8_t  gdWakeupSymbolTxLow;
    wb_uint8_t  gListenNoise;
    wb_uint8_t  gMaxWithoutClockCorrectionFatal;
    wb_uint8_t  gMaxWithoutClockCorrectionPassive;
    wb_uint8_t  gPayloadLengthStatic;
    wb_uint8_t  gSyncNodeMax;
    wb_uint8_t  gNetworkManagementVectorLength;
    wb_uint16_t gMacroPerCycle;
    wb_uint16_t gNumberOfMinislots;
    wb_uint16_t gNumberOfStaticSlots;
    wb_uint16_t gOffsetCorrectionStart;
    wb_uint8_t  _Reserved[2];
} fr_ClusterParameters;

typedef struct {
    wb_uint8_t  pAllowHaltDueToClock;
    wb_uint8_t  pAllowPassiveToActive;
    wb_uint16_t pdAcceptedStartupRange;
    wb_uint8_t  pClusterDriftDamping;
    wb_uint8_t  pDecodingCorrection;
    wb_uint8_t  pDelayCompensation_A;
    wb_uint8_t  pDelayCompensation_B;
    wb_uint32_t pdListenTimeout;
    wb_uint8_t  pExternOffsetCorrection;
    wb_uint8_t  pExternRateCorrection;
    wb_uint16_t pKeySlotId;
    wb_uint8_t  pKeySlotUsedForStartup;
    wb_uint8_t  pKeySlotUsedForSync;
    wb_uint16_t pLatestTx;
    wb_uint8_t  pMacroInitialOffset_A;
    wb_uint8_t  pMacroInitialOffset_B;
    wb_uint8_t  pMicroInitialOffset_A;
    wb_uint8_t  pMicroInitialOffset_B;
    wb_uint32_t pMicroPerCycle;
    wb_uint16_t pOffsetCorrectionOut;
    wb_uint16_t pRateCorrectionOut;
    wb_uint8_t  pSingleSlotEnabled;
    wb_uint8_t  pWakeupChannel;
    wb_uint8_t  pWakeupPattern;
    wb_uint8_t  pPayloadLengthDynMax;
    wb_uint16_t _HeaderCrcForKeySlot;
    wb_uint8_t  _Reserved[2];
} fr_NodeParameters;

typedef struct{
    fr_ClusterParameters frClusterPara;
    fr_NodeParameters    frNodePara;
}Fr_ControllerParamit;



#endif // WIZBUS_TYPES_H
