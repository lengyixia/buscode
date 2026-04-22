#ifndef DEBUS_TYPES_H
#define DEBUS_TYPES_H
#include <vector>
#include <cstring>
#include <functional>
#include <memory>
#include <cstdlib>

#ifndef Q_DECL_EXPORT
#if defined(_WIN32)
#  define Q_DECL_EXPORT     __declspec(dllexport)
#  define Q_DECL_IMPORT     __declspec(dllimport)
#elif defined(__linux__)
#    define Q_DECL_EXPORT     __attribute__((visibility("default")))
#    define Q_DECL_IMPORT     __attribute__((visibility("default")))
#endif
#endif

#if defined(DEBUS_LIBRARY)
#  define DEBUS_EXPORT Q_DECL_EXPORT
#else
#  define DEBUS_EXPORT Q_DECL_IMPORT
#endif

#define IS_BIT_SET(data, bit)           (((data)>>(bit))&0x1)
#define SET_BIT(data, bit)              (data) = (data)|(1<<(bit))
#define CLEAR_BIT(data, bit)            (data) = (data)&(~(1<<(bit)))

#define EXTENTED_ID_BIT                 31
#define EXTENTED_ID_MASK                0x7FFFFFFFUL
#define IS_EXTENDED(id)                 ((id & 0x1FFFF800U)?1:0)  //((id > 0x7FF)?1:0)

#define ARRAY_SIZE(x)                   sizeof((x))/sizeof((x)[0])



//数据类型定义
typedef char c_int8_t;
typedef unsigned char c_uint8_t;
typedef short c_int16_t;
typedef unsigned short c_uint16_t;
typedef int c_int32_t;                 ///< 32-bit integer
typedef unsigned int c_uint32_t;       ///< 32-bit unsigned integer
typedef long long c_int64_t;
typedef unsigned long long c_uint64_t;
typedef float c_float32_t;
typedef void* C_HANDLE;
typedef c_int8_t* CString;

typedef std::vector<c_uint8_t> uByteArray;
//CAN 波特率定义
typedef void* PDatabase;
typedef void* DatabaseFileHandle;

enum ReturnCode{
    SUCCESS            =                  0,
    NO_PORT_FOUND      =                 -1,             //未找到端口（或因端口名输入错误导致查不到端口）
    PORT_NOT_OPEN      =                 -2,             //端口未打开
    NO_DEVICE_FOUND    =                 -3,             //未找到设备
    DRIVER_CONNECT_FAIL=                 -4,             //连接IENGINE失败
    NO_MESSAGE_RECIEVED=                 -5,             //在读取消息时，在waittime时间内未收到任何消息
    DEVICE_NOT_SUPORT  =                 -6,             //下位机不支持此功能
    LAUCH_DEBUSMANAGER_FAIL =            -7,             //下位机不支持此功能
    INIT_SPDLOG_FAIL   =                 -8,             //
    NOT_ENOUGH_MSG_RECV_IN_TIME =        -9,             //在等待时间内没收取到足够的消息
    DATALEN_OVER_BUFFER_LEN =            -11,            //数据长度超过RxDataMsg的data长度：256字节

    //ERROR
    ERR_OPERATE_NOT_MATCH_PROTOCOL=      -100,              //打开（或操作）端口时，端口和协议不匹配
    ERR_FUNCTION_WRONG_PARAMIT  =        -101,             //函数参数输入错误,如数据超范围，野指针等
    ERR_NO_ENOUGH_SPACE         =        -102,             //函数需要传出数据时，用户预分配空间不足
    ERR_NO_ENOUGH_MEMORY        =        -103,             //内存不足（系统内存不足，申请内存失败）
    ERR_DEVICE_RESPONSE_TIMEOUT =        -104,             //发送命令给下位机时，命令应答超时
    ERR_DEVICE_EXEC_COMMAND_FAIL =       -105,             //下位机执行命令出错
    ERR_DEVICE_RESPONSE_INVALID =        -106,             //下位机回复的数据格式错误
    ERR_PARA_NOT_CONFIGURED    =         -107,             //参数未配置
    ERR_INVALID_HANDLE         =         -108,           //无效的HANDEL
    ERR_TOO_MANY_HANDLE_CREATED =        -109,            //HANDLE 数量过多,最多允许同时创建16个handle
    ERR_TOO_MANY_FR_MSG        =         -110,            //当一个Flexray端口fr消息数量超过最大时，返回此错误
    ERR_FR_MSG_NOT_CONFIG        =       -111,            //当一个Flexray端口fr消息数量超过最大时，返回此错误
    ERR_COMPRESSION_FAILED     =         -112,            //压缩ipv6地址失败
    ERR_DATA_DETRYPT_ERROR     =         -113,            //数据加密校验失败
    ERR_INDEX_NOT_SUPPORT      =         -114,            //下位机不支持该index

    //FR_FIBEX
    NAME_NOT_FOUND_IN_DATABASE =         -120,          //在数据库中没找帧/节点名
    LOAD_DLL_ERROR             =         -121,             //加载DLL动态库错误
    GET_DLL_FUNC_ERROR         =         -122,             //查找DLL中函数错误
    OPEN_DATABASE_FILE_FAIL    =         -123,         //打开数据库失败
    DATABASE_NOT_LOADED        =         -124,          //未加载数据库
    WRITE_FILE_FAIL            =         -125,             //写入文件错误
    DATABASE_PARSE_FAIL        =         -126,          //文件解析失败
    VALUE_OVER_RANGE           =         -127,             //值超出范围
    DATABASE_ALREADY_LOADED    =         -128,             //端口已经加载数据库
    SIGNAL_NAME_NOT_FOUND      =         -129,             //信号名没找到
    UNKNOWN_DATABASE_TYPE      =         -130,             //信号名没找到
    PDU_OF_SIGNAL_PARSE_FAIL   =         -131,          //信号所属的PDU解析失败
    OTHER_UNKNOWN_ERROR        =         -132,          //信号所属的PDU解析失败
    TYPE_NOT_SUPPORT           =         -133,          //信号所属的PDU解析失败

    //LIN  Schedule
    SCHEDULE_TABLE_IS_EMPTY    =          -201,
    SCHEDULE_NOT_FOUND         =          -202,
    SCHEDULE_IS_RUNNING        =          -203,
    SCHEDULE_IS_EXIST          =          -204,
    SCHEDULE_ITEM_NOT_FOUND    =          -205,

    //E2E
    FRAME_E2E_OPTION_NOT_CONFIG   =       -301,             //E2E参数没配置
    FRAME_E2ESIG_NAME_NOT_FOUND   =       -302,             //E2E参数没配置
    FIND_SIGS_TO_CAL_FAIL         =       -303,             //
    FRAME_ROLLSIG_NAME_NOT_FOUND  =       -304,             //
    DATABASE_DO_NOT_SUPPORT       =       -305,             //

    //UDS
    RECV_NRC78_OVER_TIMES          =      -400,              //UDS诊断接收NRC78超次数
    RECV_Diag_RESP_OVERTIME        =      -401,
    CAL_UDSKey_FAIL                =      -402,
    CAL_UDSKey_Exe32_FAIL          =      -403,
    OPEN_UDSKey_Exe32_FAIL         =      -404,

    //IO模块
    INDEX_OVER_RANGE               =      -500,

    //BLF LOG
    ERR_BLF_CREATE_FAIL        =         -700,            //创建blf handle失败
    ERR_BLF_FRAME_TYPE         =         -701,            //传入错误的帧类型
    ERR_BLF_WRITE_FRAME        =         -702,            //写入blf文件失败
};

enum ErrModuleName:c_uint8_t{
    CAN_ERR_ID =0,
    CANFD_ERR_ID =1,
    ISO15765_ERR_ID =2,
    LIN_ERR_ID =3,
    ETH_ERR_ID =4,
    FR_ERR_ID  =5,
    UPGRADE_ERR_ID =6,
    CONFIG_ERR_ID =7,
    HOST_RX_ERR_ID =8,
    HOST_TX_ERR_ID =9,
    APP_MEM_ERR_ID =10
};

enum ErrorCode:c_uint8_t{
    EXEC_SUCCESS                     = 0x00,
    EXEC_FAIL                        = 0x01,
    FRAME_LEN_TOO_LONG          = 0x02,
    FRAME_LEN_TOO_SMALL         = 0x03,
    FRAME_WRONG_FORMAT          = 0x05,
    FRAME_WRONG_SEQ_NUM         = 0x06,
    FRAME_WRONG_PRO_VER         = 0x07,
    FRAME_WRONG_PRO_ID          = 0x08,
    GET_MSG_128_NULL               = 0x09,
    GET_MSG_512_NULL               = 0x0A,
    GET_MSG_4096_NULL              = 0x0B,
    GET_MSG_CFG_NULL               = 0x0C,
    QUEUE_FULL                  = 0x0D,
    HOST_TX_QUEUE_FULL             = 0x0E,
    HOST_RX_QUEUE_FULL             = 0x0F,
    HOST_TX_SW_BUF_FULL         = 0x10,
    MSG_WRONG_BUF_TYPE             = 0x11,
    MSG_WRONG_OFFSET               = 0x12,
    APP_MEM_PUT_PTR_NULL           = 0x13,
    APP_MEM_PUT_WRONG_SIZE         = 0x14,
    CHANNEL_USB_IS_DISABLE         = 0x15,
    CHANNEL_LWIP_IS_DISABLE        = 0x16,
    PARAM_PTR_NULL                 = 0x17,
    USER_CONFIG_SIZE_TOO_BIG       = 0x18,
    CAN_TX_FIFO_NO_ROOM            = 0x19,
    CAN_TX_AFTER_QUEUE_FULL        = 0x1A,
    CAN_SEND_FIFO_FAIL             = 0x1B,
    CAN_WRONG_LEN                  = 0x1C,
    CAN_WRONG_CAN_ID               = 0x1D,
    CAN_TX_AFTER_QUEUE_GET_MSG_NULL= 0x1E,
    CAN_SEND_HOST_TX_DATA_QUEUE_ERR= 0x1F,
    CAN_WRONG_BAUDRATE_ERROR       = 0x20,
    CAN_WRONG_SAMPLEPOINT_ERROR    = 0x21,
    CAN_ACK_ERR                    = 0x22,
    CAN_BIT0_ERR                   = 0x23,
    CAN_STUFF_ERR                  = 0x24,
    CAN_FORM_ERR                   = 0x25,
    CAN_CRC_ERR                    = 0x26,
    CAN_FD_IS_NOT_ENABLE           = 0x27,
    ISO_QUEUE_FULL,
    DOCAN_RECV_NOT_MATCH,
    DOCAN_RECV_ERR,
    DOCAN_RECV_WRONG_LEN,
    DOCAN_RECV_OVERFLOW,
    DOCAN_RECV_WRONG_SN,
    DOCAN_RECV_PARA,
    DOCAN_RECV_TIMEOUT,
    DOCAN_RC_NO_FC,
    DOCAN_RC_NOT_SEND,
    DOCAN_RC_NOT_CONFIG,
    DOCAN_RC_FUN_BUSY,
    DOCAN_RC_TIMEOUT_BS,
    DOCAN_RC_TIMEOUT_AR,
    DOCAN_RC_UNKNOW_PDU,
    DOCAN_RC_OVERFLOW,
    CAN_SW_FIFO_IS_FULL            = 0x3A,
    CAN_WRONG_TX_BUF_NUMBER        = 0x3B,
    CAN_LOST_MSG                   = 0x3C,
    CAN_TX_SW_FIFO_FULL            = 0x3D,
    CAN_OTHER_ERR                  = 0x3E,
    USB_IS_NOT_INIT                = 0x3F,
    CAN_LOST_INTERRUPT             = 0x40,
    CAN_DATA_BIT0_ERR              = 0x41,
    CAN_DATA_STUFF_ERR             = 0x42,
    CAN_DATA_FORM_ERR              = 0x43,
    CAN_DATA_CRC_ERR               = 0x44,
    CAN_RX_FIFO_IS_NULL            = 0x45,
    CAN_BUS_OFF_ERR                = 0x46,
    HOST_IS_NOT_CONNECT            = 0x47,
    UPGRADE_MODEL_CHECK_ERR,
    UPGRADE_CUSTOMER_CHECK_ERR     = 0x49,
    UPGRADE_DATE_ERR,
    UPGRADE_HANDSHAKE_ERR,
    HOST_TX_BUF_IS_FULL            = 0x4C,
    HOST_TX_TIMEOUT                = 0x4D,
    HOST_TX_SEND_FAIL              = 0x4E,
    LWIP_IS_NOT_INIT               = 0x4F,
    ERROR_UNEXPECT              = 0x50,
    PERIOD_MSG_INDEX_ERROR,
    LIN_WORONG_VERSION,
    LIN_WRONG_ID,
    HOST_RX_PARAM_WRONG            = 0x54,
    LWIP_CLIENT_FROM_ERR           = 0x55,
    FRAME_LEN_IS_ZERO           = 0x56,
    LIN_WRONG_BAUDRATE,
    LIN_WRONG_SYNC,
    LIN_GET_HEADER_TIMEOUT,
    LIN_GET_WRONG_PID,
    LIN_WRONG_FRAME_FORMAT,
    LIN_WRONG_CHECKSUM,
    LIN_NO_RESPONSE,
    LIN_ID_MSG_NOT_CONFIG,
    CAN_QUEUE_FULL                 = 0x5F,
    LIN_QUEUE_FULL                 = 0x60,
    CAN_SEND_TIMEOUT               = 0x61,
    CAN_TXE_FL_ERR                 = 0x62,
    CAN_RECV_ERR                   = 0x63,
    LIN_SEND_RESPONSE_ERROR        = 0x64,
    DOLIN_TX_TIMEOUT_AS            = 0x65,
    DOLIN_TX_TIMEOUT_CS            = 0x66,
    DOLIN_RX_UNKNOW_FRAME_TYPE     = 0x67,
    DOLIN_RX_WRONG_LEN             = 0x68,
    DOLIN_RX_UNEXPECT_PDU          = 0x69,
    DOLIN_RX_WRONG_SN              = 0x6A,
    DOLIN_RX_TIMEOUT_CR            = 0x6B,
    CAN_BUSLOAD_ERR                = 0x6C,
    LIN_STATIC_TABLE_FULL          = 0x6D,
    GET_MSG_1500_NULL              = 0x6E
};



namespace DeBusDevice {

enum DevDriverWorkMode:char{
     immediateSendMode = 0,
     cyclelySendMode = 1
};

//协议类型定义
typedef enum BUSPROTOCOL:unsigned char
{
    BusCAN=0 ,
    BusLIN=1 ,
    BusFLEXRAY=2 ,
    BusETHERNET=3,
    BusIOMODULE=4,
    BusA2B=5,
    BusOTHER=0xff
}PROTOCOL_T;

typedef enum DeviceType:unsigned char{
    BusSimulator=0,  //
    EthGateWay,//以太网网关
    UNKNOWNTYPE=0xff
}TagDeviceType;

enum CAN_Baudrate:c_uint64_t{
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

typedef c_uint32_t  CANID;

struct FLEXRAYID{
    c_uint32_t slotId:11; //bit0-bit110 :slotid
    c_uint32_t reserve:5; //bit11-bit15 :reserve
    c_uint32_t offset:8;     //bit16-bit23: offset
    c_uint32_t repetition:8; //bit24-31： repetition
};

struct LINID
{
    c_uint32_t linId:8; //bit0-bit7 :linid
    c_uint32_t reserved1:24; //bit8-bit31: reserved
};

struct TSP{
    c_uint32_t time_t;//Unix时间戳(s)
    c_uint16_t millisecond; //毫秒(ms)
    c_uint16_t microsecond; //微秒(us)
};

union MessageID{
    CANID canId;
    LINID     linId;
    FLEXRAYID flexrayId;
    c_uint32_t msgid;
};

union TIMESTAMP
{
    TSP stamp;
    c_uint64_t alltime;
};

inline TIMESTAMP fromMicrosec(c_uint64_t us){
    TIMESTAMP stamp;
    stamp.stamp.time_t=us/1000000;
    stamp.stamp.millisecond=us%1000000/1000;
    stamp.stamp.microsecond=us%1000;
    return stamp;
}

struct CanMsgOption{
    c_uint8_t option; //bit7:0:std,1:canfd    bit6:是否使用brs
    c_uint8_t frameType; //0:数据帧，1：远程帧，2：错误帧，3：过载帧
};

struct LinMsgOption{
    c_uint8_t needAddChecksum;  //需要添加校验码,bit0为1需要计算checksum
    c_uint8_t reserved2;
};

struct FlexrayMsgOption{
    c_uint8_t frOption;//bit0：Startup Frame Indicator
                       //bit1：Sync Frame Indicator
                       //bit2：Null Frame Indicator: 0: Null Frame; 1: Data Frame
                       //bit3：Payload Preamble Indicator
                       //bit4：reseved
                       //bit5：reseved
                       //bit6：CHANNEL B
                       //bit7：CHANNEL A
    c_uint8_t cycleCount;  //在接收flexray数据时用来存储 cyclecount
};

struct IOMsgOption{
    c_uint8_t ioOption;  //bit7:0:读，1：写
                         //bit0-6:0:DIO,1:AI,2:AO,3:信号，4：消息
    c_uint8_t reserved;
};

union OPTION{
    CanMsgOption CanOption;
    LinMsgOption LinOption;
    FlexrayMsgOption FrOption;
    IOMsgOption IoOption;
};

typedef union ErrCode{
    struct
    {
        ErrorCode  codeNumber;
        ErrModuleName moduleName;
    }errCode;
    c_uint16_t errCodeRaw;
}tagErrCode;

#define MAX_PORTNAME_LEN 20  //端口名最长长度

struct tagOverLenData{
    const c_uint8_t* dataptr;
    c_uint8_t unused[256-sizeof(char*)-sizeof(c_uint32_t)];
    c_uint32_t realDataLen;
}__attribute__((packed)); // 本结构体设置为1字节对齐;

//整个结构体为8字节对齐方式
struct RxDataMessage{
    //CAN\LIN\FR 消息序列定义：0-3字节为仲裁区（CAN 为CANID,LIN为LinId，Fr为slotId，repetition，offset），靠右对齐，
    MessageID m_Id;   //8byte
    /// @date: 2026.03.12 change by
    /// @brief:修改此结构体(总大小不变，以支持更长数据功能)，
    //数据长度，指示data中有效字节长度
    /// @date: 2026.03.12 change by mahg
    /// @brief:dataLeng由c_uint16_t改为c_int16_t，当值为-1时，表示使用OverLenData中的参数
    c_int16_t dataLeng;
    union{
        c_uint8_t normalLenData[256];  //实际传输消息内容,如果为 LIN协议数据，最后一字节为校验和
        /// @date: 2026.03.12 change by mahg
        /// @brief:添加：为了解决接收的数据长度超过254字节的问题
        tagOverLenData overLenData;
    }data;
    tagErrCode m_errCode;  //消息错误码
    TIMESTAMP m_timestamp;
    OPTION option;
    //****************
    //是否是接收到的消息
    c_uint8_t isTx; //bit6:1:发送的消息，0：接收的消息
    c_int8_t chnName[MAX_PORTNAME_LEN]; //接收到这条消息的端口名
    c_int8_t frameName[120];  //消息名称
    BUSPROTOCOL protocol;    //这条消息的协议
};

typedef void (*FUNCTIONCALLBACK)(RxDataMessage*);

struct TxDataMessage{
    MessageID m_Id;
    c_uint16_t dataLen;
    const c_uint8_t* data;
    OPTION option;
};

enum FilterDirection:c_uint8_t{
    /// @date: 2025.11.12 change by mahg
    /// @brief:调整下方向过滤的值，使得更符合逻辑
    BothRxAndTx,
    OnlyTx,
    OnlyRx
};
enum IdFilterType:c_uint8_t{
    NoIdFilter,
    IdSegment,
    IdMask,
    IdList
};
enum IdFilterMode:c_uint8_t{
    White,
    Black
};
enum FilterProtocol:c_uint8_t{
    CanAndCanfd,
    OnlyCan,
    OnlyCanfd
};

//消息过滤规则结构体
struct tagMessageFilter {
    //消息方向过滤，0：只接收rx，1：只接收tx,2:tx，rx都接收
    FilterDirection directionFilter;

    //过滤类型 0时为id段过滤，1时为mask过滤，2时为 按用户指定地址列表list过滤
    IdFilterType idFilterType;

    //过滤模式：0时为白名单（white），1时为black
    IdFilterMode idFilterMode;

    //当为can总线时，0：can/canfd都接收，1：只接收can，2：只接收canfd
    //当为LIN总线时，该字段无效
    //当为Flexray总线时，只校验slot id字段，该字段无效
    FilterProtocol  protocol;

    //用户定义的id数组的首地址，必须至少有2个元素
    //当为id段过滤时,id[0]为起始地址，id[1]为结束地址
    //当为mask过滤时,id[0]为id模板，id[1]为mask
    //当为 id列表过滤时，为id列表
    MessageID* idList;

    //id列表的长度，当为id段或mask过滤时，无用，当list过滤模式时，该值必须指定，且不能大于用户定义的数组元素个数，否则内存访问错误
    c_uint32_t idLeng;

    c_uint32_t reserved[4]; //保留字节,扩展用
};


//CAN采样点定义
typedef struct SamplePoint{
    c_uint64_t baudrate;
    float sample;
    c_uint8_t pro_seg;
    c_uint8_t phase_seg1;
    c_uint8_t phase_seg2;
    c_uint8_t preDivider;
    c_uint8_t rJumpwidth;
}SamplePoint_T;

typedef void (*PortInfoCallBack)(const c_int8_t*);
typedef void (*DevRawDataCallBack)(const c_uint8_t*,c_int16_t len);
typedef PortInfoCallBack DevInfoCallBack;
//接收负载率的回调函数
typedef void (*BusLoadCallBack)(float rate,TIMESTAMP time,char* portname);
//读取错误帧的回调函数
typedef void (*BusErrorCallBack)(c_uint8_t rxnum,c_uint8_t txnum,c_uint32_t lostNum,TIMESTAMP time,char* portname);
//接收连接状态的回调函数
typedef void (*CommStateCallBack)(bool);
//接收DI状态的回调函数
typedef void (*DIInputCallBack)(int);
//计算e2e,并把CRC和 counter 填充到数据的回调函数
typedef void (*updateE2eCallbackFunc)(const char* frameName,c_uint32_t canID,int rollingCounter,c_uint8_t* data,c_uint32_t dataLen);

//诊断接收回复回调函数
typedef void (*DIAGRESPCALLBack)(const c_uint8_t* data,c_uint16_t datalen,int error);

typedef struct{
    c_int8_t name[MAX_PORTNAME_LEN];
    PROTOCOL_T protocol;
    c_uint8_t index;
}ChannelInfo;

enum LinVersion{
    VERSION1_3 = 0,
    VERSION2_0 =1
};

enum EthDevWorkMode{
    GateWay = 0,
    Switch =1,
    Router =2
};

enum EthDevSpeed{
    RAPID_100M = 0,
    RAPID_1000M = 1,
    // RAPID_10000M = 2,
};


//E2E相关
enum E2EType{ //4字节
    E2E_SUM, //求和
    E2E_CRC8,
    E2E_CRC16,
    E2E_PROFILE,
    E2E_XOR, //异或
};

enum E2E_PROFILE_CRC_TYPE{ //4字节
    PROFILE_CRC8,
    PROFILE_CRC16,
    };

enum DataIdUsedType{ //4字节
    UseAll,
    DependOnRollCounterLow, //rollCounter%2==0,用低字节
    DependOnRollCounterHigh,//rollCounter%2==0,用高字节
    UseLow, //只使用低字节
    UseHigh //只使用高字节
};
enum DataIdPosition{ //计算校验码时DataID在数据中的位置    //4字节
    AtHead, //放在数据头部
    AtTail  //放在数据尾部
};
struct E2eXor_Option{ //6字节
    c_int8_t startValue;
    c_int8_t reserved;
    c_int8_t endXorValue;
    c_int8_t reserved2;
    c_int8_t high4bit_xor_low4bit;//为1时执行: 把计算得到的checksum右移4bit和低4bit异或，此种情形checksum为4bit
    c_int8_t reserved3;
};
struct E2eSum_Option{ //6字节
    c_int8_t startValue;
    c_int8_t reserved;
    c_int8_t endXorValue;
    c_int8_t reserved2[3];
};
struct E2eCrc8_Option{ //6字节
    c_int8_t startValue;
    c_int8_t reserved;
    c_int8_t poly;
    c_int8_t reserved2;
    c_int8_t endXorValue;
    c_int8_t reserved3;
};
typedef struct{ //6字节
    c_int16_t startValue;
    c_int16_t poly;
    c_int16_t endXorValue;
}E2eCrc16_Option;

typedef struct{ //一共占20字节
    union{
        E2eCrc8_Option profileCrc8_Option;
        E2eCrc16_Option profileCrc16_option;
    }ProfileCrcOption;
    c_int8_t dataIdLow;
    c_int8_t dataIdHigh;
    DataIdUsedType dataIdUsedType;
    DataIdPosition dataIdPosittion;
    E2E_PROFILE_CRC_TYPE crcType;


}E2eProfile_Option;

typedef union{
    E2eSum_Option e2eSumOption;
    E2eCrc8_Option e2eCrc8Option;
    E2eCrc16_Option e2eCrc16Option;
    E2eProfile_Option e2eProfileOption;
    E2eXor_Option    e2eXorOption;
}E2eOption;

struct CanE2EOption{ //X86:40字节 ,X64:52字节
    const char* e2eSignalName;  //E2E信号的名字或部分+"/"+Counter信号的名字部分，如E2E信号为C_LDC_StChecksum,可以只传递Checksum
    const char* calE2eSignalsKey; //标识参与计算Profile E2E信号的关键字,当为Profile时需要设定
    const char* e2eSignalKeyPosition="Comment"; //标识Profile E2E信号的关键字从哪里找，当为Profile时需要设定
    E2EType e2eType;
    E2eOption e2eOption;
    c_uint32_t reserved;
};

typedef struct FrUserDefinedRollCounter{
    uint8_t globalCtrl; //bit7:开启,bit6:清除所有，bit5：1：保存配置，bit4：清除所有保存配置
    uint8_t singalCtrl; //bit7:开启,bit6:清除单个
    uint8_t mode;//0:递增
    uint8_t bitSize; //位个数
    uint16_t startBit; //起始位
    uint16_t minValue; //最小值
    uint16_t maxValue; //最大值
}tagFrCycleCountCtrl;

struct EthStaticsticData{
    struct{
        int totalRecievePacket;
        struct{
            int totalArpPacket;
            int totalArpReqThisIp;
            int totalArpReqOtherIp;
            int totalArpReply;
        }ArpPackets;
        struct{
            int totalIpv4Packet;
            int totalIpv4UnicastPacket;
            int totalIpv4MulticastPacket;
            int totalIpv4BroadcastPacket;
        }Ipv4Packets;
        struct{
            int totalIpv6Packet;
            int totalNeighborAdvertisment;
            int totalNeighborSolisitation;
            int totalIpv6UnicastPacket;
            int totalIpv6MulticastPacket;
        }Ipv6Packets;
    }Recieved;

    struct{
        int totalSendPacket;
        struct
        {
            int totalSendArpPacket;
            int totalSendArpReqPacket;
            int totalSendArpReplyPacket;
        }ArpPackets;

        struct{
            int totalIpv4Packet;
            int totalIpv4UnicastPacket;
            int totalIpv4MulticastPacket;
            int totalIpv4BroadcastPacket;
        }Ipv4Packets;

        struct{
            int totalIpv6Packet;
            int totalNeighborAdvertisment;
            int totalNeighborSolisitation;
            int totalIpv6UnicastPacket;
            int totalIpv6MulticastPacket;
        }Ipv6Packets;
    }Sended;
    struct{
        int totalUnknownProtocolPacket;
        int registerValue;
        int registerCode;
        int ethErrorPacket;
        int ethErrorCode;
        int arpErrorPacket;
        int arpErrorCode;
        int ipv4ErrorPacket;
        int ipv4ErrorCode;
        int ipv6ErrorPacket;
        int ipv6ErrorCode;
    }Other;
};

struct LinScheduleTableMsg{
    LINID id;
    c_uint8_t* data;
    c_uint8_t  dataLen;
    c_uint8_t  useUserCheckSum; //是否使用用户自定义的checksum
    c_uint8_t  UserCheckSum; //使用用户自定义的checksum时指定checmsum
    c_uint16_t delay;        //delay时间：单位毫秒
};
struct LinDiagScheduleRespData{
    const c_int8_t*  diagName;
    ErrCode  errorcode; //诊断请求执行结果
    c_uint8_t  recvNRC78Times;//收到NRC78回复的次数，最大5次
    c_uint8_t  respNad;
    const c_uint8_t*  respData;
    c_uint16_t respDataLen;
    TIMESTAMP time;
};
using LinDiagScheduleRespCb= void (*)( LinDiagScheduleRespData* respTag);

struct LinDiagScheduleTableMsg{
    c_uint8_t* reqData;
    c_uint8_t  reqDataLen;
    c_uint8_t  useNad7f; //是否使用0x7f作为NAD发送request
    c_uint32_t  maxSendReqTime; //ms，发送3C和数据最长等待时间
    c_uint8_t   needResp;      //是否需要接收回复
    c_uint16_t  recvRespDelay; //ms，发送万3C数据到发送3D等待的时间
    c_uint32_t  maxRecvRespTime; //ms，第一次接收到回复最长等待时间
    c_uint32_t  maxTimeIfNRC78;//ms，回复78时继续等待的时间
    c_uint16_t delay;         //诊断完等待的时间，单位：ms
    LinDiagScheduleRespCb respCallBack=nullptr;

};

#define SIGNAME_LEN      120
#define SIGDESP_LEN      500
#define SIGVALUE_LEN     200
#define SIGVALRANGE_NUM  100
#define SIGUNIT_LEN      80
#define SIGNNODE_LEN     80

#define FRAMENAME_LEN    120
#define FRAMENODE_LEN    80
#define FRAMESIG_NUM     500
#define FRAMERCV_NUM     30

typedef struct {
    c_uint8_t  gColdstartAttempts;
    c_uint8_t  gdActionPointOffset;
    c_uint8_t  gdCASRxLowMax;
    c_uint8_t  gdDynamicSlotIdlePhase;
    c_uint8_t  gdMinislot;
    c_uint8_t  gdMinislotActionPointOffset;
    c_uint16_t gdStaticSlot;
    c_uint8_t  gdSymbolWindow;
    c_uint8_t  gdTSSTransmitter;
    c_uint8_t  gdWakeupSymbolRxIdle;
    c_uint8_t  gdWakeupSymbolRxLow;
    c_uint16_t gdWakeupSymbolRxWindow;
    c_uint8_t  gdWakeupSymbolTxIdle;
    c_uint8_t  gdWakeupSymbolTxLow;
    c_uint8_t  gListenNoise;
    c_uint8_t  gMaxWithoutClockCorrectionFatal;
    c_uint8_t  gMaxWithoutClockCorrectionPassive;
    c_uint8_t  gPayloadLengthStatic;
    c_uint8_t  gSyncNodeMax;
    c_uint8_t  gNetworkManagementVectorLength;
    c_uint16_t gMacroPerCycle;
    c_uint16_t gNumberOfMinislots;
    c_uint16_t gNumberOfStaticSlots;
    c_uint16_t gOffsetCorrectionStart;
    c_uint8_t  _Reserved[2];
} fr_ClusterParameters;

typedef struct {
    c_uint8_t  pAllowHaltDueToClock;
    c_uint8_t  pAllowPassiveToActive;
    c_uint16_t pdAcceptedStartupRange;
    c_uint8_t  pClusterDriftDamping;
    c_uint8_t  pDecodingCorrection;
    c_uint8_t  pDelayCompensation_A;
    c_uint8_t  pDelayCompensation_B;
    c_uint32_t pdListenTimeout;
    c_uint8_t  pExternOffsetCorrection;
    c_uint8_t  pExternRateCorrection;
    c_uint16_t pKeySlotId;
    c_uint8_t  pKeySlotUsedForStartup;
    c_uint8_t  pKeySlotUsedForSync;
    c_uint16_t pLatestTx;
    c_uint8_t  pMacroInitialOffset_A;
    c_uint8_t  pMacroInitialOffset_B;
    c_uint8_t  pMicroInitialOffset_A;
    c_uint8_t  pMicroInitialOffset_B;
    c_uint32_t pMicroPerCycle;
    c_uint16_t pOffsetCorrectionOut;
    c_uint16_t pRateCorrectionOut;
    c_uint8_t  pSingleSlotEnabled;
    c_uint8_t  pWakeupChannel;
    c_uint8_t  pWakeupPattern;
    c_uint8_t  pPayloadLengthDynMax;
    c_uint16_t _HeaderCrcForKeySlot;
    c_uint8_t  _Reserved[2];
} fr_NodeParameters;

typedef struct{
    fr_ClusterParameters frClusterPara;
    fr_NodeParameters    frNodePara;
}Fr_ControllerParamit;

struct FibexSignalInfo
{
    char name[SIGNAME_LEN];
    char description[SIGDESP_LEN];
    double defaultValue;
    char valueRange[SIGVALRANGE_NUM][SIGVALUE_LEN];
    c_uint8_t valueRangeNum;
    double minPhyValue;
    double maxPhyValue;
    char unit[SIGUNIT_LEN];
    double factor;
    double offset;
    char transmitter[SIGNNODE_LEN];
    char receivers[FRAMERCV_NUM][SIGNNODE_LEN];
    c_uint8_t receiversNum;
};

struct FibexFrameInfo
{
    c_uint32_t slotId;
    c_uint16_t baseCycle;
    c_uint16_t cycleRepetition;
    c_uint16_t cycleCounter;
    c_uint32_t cycleTime;
    bool isTimeTriggered;
    char name[FRAMENAME_LEN];
    char transmitter[FRAMENODE_LEN];
    char receivers[FRAMERCV_NUM][FRAMENODE_LEN];
    c_uint8_t receiverNum;
    FibexSignalInfo signalsList[FRAMESIG_NUM];
    c_uint8_t signalsNum;
};


//以太网原始数据,和Someip库中的结构体EthRawData对应
class EthRawDataFromSomeip{
public:
    static EthRawDataFromSomeip* create(uint64_t datalen){
        return new(datalen)EthRawDataFromSomeip;
    }

    EthRawDataFromSomeip* makeCopy()const{
        EthRawDataFromSomeip* copy=static_cast<EthRawDataFromSomeip*>(std::malloc(sizeof(EthRawDataFromSomeip)+dataLeng));
        memcpy(copy,this,sizeof(EthRawDataFromSomeip)+dataLeng);
        return copy;
    }

    static void* operator new(size_t size,uint64_t datalen) {
        EthRawDataFromSomeip* p=static_cast<EthRawDataFromSomeip*>(std::malloc(size+datalen));
        if(!p)
            throw(std::bad_alloc());
        p->dataLeng=datalen;
        // 内存屏障
        std::atomic_thread_fence(std::memory_order_seq_cst);
        // 或者可以添加一个空的asm语句防止优化
        // asm volatile("" : : : "memory");
        return p;
    }

    // 类特定的 delete 运算符
    static void operator delete(void* p) noexcept {
        std::free(p);
    }

private:

    void operator =(const EthRawDataFromSomeip& other)=delete;

    //禁用数组形式
    static void* operator new[](size_t size) = delete;
    static void operator delete[](void* p) = delete;
    //禁用placement new
    static void* operator new(size_t size, void* ptr) =delete;
    EthRawDataFromSomeip(){};
    //柔性数组无法字节拷贝,拷贝构造函数禁用
    EthRawDataFromSomeip(const EthRawDataFromSomeip& other)=delete;

public:
    uint8_t isTcp;
    uint8_t isTx;
    uint8_t isSomeIpSd;
    uint8_t ipLen;
    uint8_t remoteIp[16];//远端的地址，对于发送来说是目标地址，对于接收来说，是发送方的地址
    uint16_t remotePort;
    uint16_t reseved1;//填充字节，保留
    uint32_t reseved2[2];//保留
    uint64_t timeStamp;//us
    //数据长度，指示data中有效字节长度
    uint32_t dataLeng;
    uint8_t reserved3[3];
    //柔性数组，实际长度可能超过1
    uint8_t data[1];
};

enum FR_CONTROLLER_STATE{
    HALT =0x0 ,  //停止
    RUN,
    WUP,
    ALLOW_COLDSTART,
    STARTUP
};

typedef std::shared_ptr<EthRawDataFromSomeip> PEthRawDataFromSomeIp;
typedef std::function<void(const PEthRawDataFromSomeIp&&)> EthRawDataFromSomeipCallbackObj;
typedef void (*EthRawDataFromSomeipCallback)(const EthRawDataFromSomeip*);

/*!
 *  Prototype of callback function for receiving detailed information of CAN messages,
 *  used in situations where RxDataMessage structure is not suitable for receiving
 * \param  see the paramitor notes
 * \return none
 * */
/*!
 *  Prototype of callback function for receiving detailed information of CAN messages,
 *  used in situations where RxDataMessage structure is not suitable for receiving
 * \param  see the paramitor notes
 * \return none
 * */
typedef void (*CanRecvCallBack)(
    c_uint8_t ,        /*flag：bit7：canfd indicator，
                                                        bit6: brs indicator
                                                        bit5：remote frame indicator ，
                                                        bit0：tx/rx indicator
                                                        */

    c_uint32_t ,       /*id*/
    c_uint8_t ,        /*data len*/
    c_uint8_t* ,       /*data ptr*/
    c_uint64_t,        /*time stamp*/
    c_uint16_t,         /*error code */
    c_int8_t* ,         /*msg name*/
    c_int8_t*         /*channel name */
    );

/*!
 *  Prototype of callback function for receiving detailed information of Fr messages,
 *  used in situations where RxDataMessage structure is not suitable for receiving
 * \param  see in the paramitor notes
 * \return none
 * */
typedef void (*LinRecvCallBack)(
    c_uint8_t /*option: bit0:tx/rx指示*/,
    c_uint8_t /*id*/,
    c_uint8_t /*dataLen*/,
    c_uint8_t* /*data*/,
    c_uint8_t /*checksum*/,
    c_uint64_t,/*timestamp*/
    c_uint16_t,/*errorcode*/
    c_int8_t* ,/*msg name*/
    c_int8_t*/*channel name*/
    );

/*!
 *  Prototype of callback function for receiving detailed information of Fr messages,
 *  used in situations where RxDataMessage structure is not suitable for receiving
 * \param  see in the paramitor notes
 * \return none
 * */
typedef void (*FrRecvCallBack)(
    c_uint8_t,    /*option: bit0:tx/rx指示，bit6:CHNNEL B指示，bit7 CHNNEL A指示*/
    c_uint16_t,     /*slotid*/
    c_uint8_t,     /*offset*/
    c_uint8_t,     /*repetition*/
    c_uint8_t,     /*cyclecount*/
    c_uint8_t,     /*dataLen*/
    c_uint8_t*,    /*data*/
    c_uint64_t,    /*timeStamp*/
    c_uint16_t,     /*error code*/
    c_int8_t* ,    /*msg name*/
    c_int8_t*     /*chn name*/
    );

struct IpString{
    char ip[128]={};
};

struct StaticARP{
    char ip[255]={};
    char mac[255]={};
};


//IOController 相关参数
enum Type:char{
    DIO = 0,
    AI,
    AO,
    Sig,
    MsgType
};

struct tagDIOMode{
    c_uint16_t index;
    c_uint8_t mode;
};

struct DoDrivePara{
    c_uint16_t frequency; //频率 0-10K
    c_uint16_t duty;    //占空比 duty/1000
};

struct tagSDoDrivePara{
    c_uint16_t index;
    DoDrivePara para;
};

struct tagOutputState{
    c_uint16_t index;
    c_uint8_t state;
};

enum AIVolRange:char
{
    Range_N10_TO_P10=0, //-10到10
    Range_N5_TO_P5, //-5到5
    Range_N2P5_TO_P2P5, //-2.5到2.5
    Range_ZERO_TO_P10, //0-10
    Range_ZERO_TO_P5 //0-5
};
struct tagSAIVolRange{
    c_uint16_t index;
    AIVolRange range;
};

struct tagAIEnable{
    c_uint16_t index;
    c_uint8_t enable;
};
typedef tagAIEnable tagAOEnable;

enum AOOutputMode:char{
    LINE = 0,
    SINE,
    SQUARE
};

struct AOOutputPara{
    AOOutputMode mode;
    c_uint16_t baseVoltage;
    c_uint16_t rangeVoltage;
    c_uint16_t frequency;
    c_uint16_t duty;
};

struct tagSAOOutputPara{
    c_uint8_t index;
    AOOutputPara para;
};



struct IOSignalInfo{
    c_uint8_t byteOrder;
    c_uint8_t valueType;
    double factor;
    double offset;
    c_uint16_t sigLen;
    c_uint16_t startBit;
    c_uint32_t initValue;
    c_int8_t signalName[64];
    };

struct IOSigConfig{
    c_uint8_t index;
    IOSignalInfo sigInfo;
};

struct IOSignalConnector
{
    c_uint8_t sigIndex;
    c_uint8_t ioType;
    c_uint8_t startIoIndex;
    c_uint8_t endIoIndex;
};

struct IOMsgInfo{
    c_uint8_t busType;
    c_uint8_t msgIndex;
    c_uint8_t option;
    c_uint32_t msgId;
    c_uint32_t dataLen;
    c_int8_t msgName[64];
};

struct MsgCycleConfig{
   c_uint8_t index;
   c_uint16_t delay;
   c_uint16_t cycle;
};

struct IOMsgConfig{
   c_uint8_t index;
   IOMsgInfo msgInfo;
};



struct IOSignalInMsg{
    c_uint8_t msgIndex;
    struct{ c_uint8_t sigindex;
        c_uint16_t startBit;
    }SigInfo[255];
    c_uint8_t sigNum;
};

struct tagAOValue{
    c_uint8_t index;
    c_uint16_t Value;
};


struct tagAIValue{
   c_uint8_t index;
   c_uint16_t* value;
   c_uint16_t valueNumber;
};

struct tagDIOValue{
    c_uint8_t index;
    c_uint8_t state;
    c_uint16_t frequency;
    c_uint16_t duty;
};

struct SigValue{
    c_uint8_t index;
    float value;
};

struct IOValue{
    struct{
        const tagDIOValue* value;
        int number;
    }DIOValue;
    struct{
        const tagAIValue* value;
        int number;
    }AIValue;
    struct{
        const tagAOValue* value;
        int number;
    }AOValue;
    struct{
        const SigValue* value;
        int number;
    }SignalValue;
    c_uint64_t timeStmp;

};

typedef void (*IOValueCallbaker)(const char* ioname,const IOValue* value,int number);


//A2B相关结构体参数
struct A2BSlaveNodePara{
    c_uint8_t slaveIndex;
    c_uint8_t dnSlots;
    c_uint8_t upSlots;
    c_uint8_t i2sgCfg;
    c_uint8_t i2sCfg;
    c_uint8_t idnSlots;
    c_uint8_t iupSlots;
    c_uint8_t i2cCfg;
    c_uint8_t upMask0;
    c_uint8_t upMask1;
    c_uint8_t upMask2;
    c_uint8_t upMask3;
    c_uint8_t upOffset;
    c_uint8_t dnMask0;
    c_uint8_t dnMask1;
    c_uint8_t dnMask2;
    c_uint8_t dnMask3;
    c_uint8_t dnOffset;
    c_uint8_t fmtSlot;
};

struct A2BLocalNodePara{
    c_uint8_t dnSlots;
    c_uint8_t upSlots;
    c_uint8_t i2sgCfg;
    c_uint8_t i2sCfg;
    c_uint8_t idnSlots;
    c_uint8_t iupSlots;
    c_uint8_t i2cCfg;
    c_uint8_t upMask0;
    c_uint8_t upMask1;
    c_uint8_t upMask2;
    c_uint8_t upMask3;
    c_uint8_t upOffset;
    c_uint8_t dnMask0;
    c_uint8_t dnMask1;
    c_uint8_t dnMask2;
    c_uint8_t dnMask3;
    c_uint8_t dnOffset;
    c_uint8_t fmtSlot;
};

}//namespace

#endif // DEBUS_TYPES_H
