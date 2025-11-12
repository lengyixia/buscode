#ifndef MESSAGE_H
#define MESSAGE_H
#include "wizbus_error.h"

namespace wizbus {

typedef wb_uint32_t  CANID;

struct FLEXRAYID{
    wb_uint32_t slotId:11; //bit0-bit110 :slotid
    wb_uint32_t reserve:5; //bit11-bit15 :reserve
    wb_uint32_t offset:8;     //bit16-bit23: offset
    wb_uint32_t repetition:8; //bit24-31： repetition
};

struct LINID
{
    wb_uint32_t linId:8; //bit0-bit7 :linid
    wb_uint32_t reserved1:24; //bit8-bit31: reserved
};

struct TSP{
    wb_uint32_t time_t;//Unix时间戳(s)
    wb_uint16_t millisecond; //毫秒(ms)
    wb_uint16_t microsecond; //微秒(us)
};

union MessageID{
    CANID canId;
    LINID     linId;
    FLEXRAYID flexrayId;
    wb_uint32_t msgid;
};

union TIMESTAMP
{
    TSP stamp;
    wb_uint64_t alltime;
};

inline TIMESTAMP fromMicrosec(wb_uint64_t us){
    TIMESTAMP stamp;
    stamp.stamp.time_t=us/1000000;
    stamp.stamp.millisecond=us%1000000/1000;
    stamp.stamp.microsecond=us%1000;
    return stamp;
}

struct CanMsgOption{
   wb_uint8_t option; //bit7:0:std,1:canfd    bit6:是否使用brs
   wb_uint8_t frameType; //0:数据帧，1：远程帧，2：错误帧，3：过载帧
};

struct LinMsgOption{
   wb_uint8_t needAddChecksum;  //需要添加校验码,bit0为1需要计算checksum
   wb_uint8_t reserved2;
};

struct FlexrayMsgOption{
   wb_uint8_t frOption;
   wb_uint8_t cycleCount;  //在接收flexray数据时用来存储 cyclecount
};

union OPTION{
   CanMsgOption CanOption;
   LinMsgOption LinOption;
   FlexrayMsgOption FrOption;
};

typedef union ErrCode{
    struct
    {
        emErrorCode  codeNumber;
        emModuleName moduleName;
    }errCode;
    wb_uint16_t errCodeRaw;
}tagErrCode;

#define MAX_PORTNAME_LEN 20  //端口名最长长度
//整个结构体为8字节对齐方式
struct RxDataMessage{
    //CAN\LIN\FR 消息序列定义：0-3字节为仲裁区（CAN 为CANID,LIN为LinId，Fr为slotId，repetition，offset），靠右对齐，
    MessageID m_Id;   //8byte
    //数据长度，指示data中有效字节长度
    wb_uint16_t dataLeng;
    wb_uint8_t data[256];  //实际传输消息内容,如果为 LIN协议数据，最后一字节为校验和
    tagErrCode m_errCode;  //消息错误码
    TIMESTAMP m_timestamp;
    OPTION option;
    //****************
    //是否是接收到的消息
    wb_uint8_t isTx; //bit6:1:发送的消息，0：接收的消息
    wb_int8_t chnName[MAX_PORTNAME_LEN]; //接收到这条消息的端口名
    wb_int8_t frameName[120];  //消息名称
    PROTOCOL protocol;    //这条消息的协议
};

typedef void (*FUNCTIONCALLBACK)(RxDataMessage*);

struct TxDataMessage{
    MessageID m_Id;
    wb_uint16_t dataLen;
    const wb_uint8_t* data;
    OPTION option;
};

enum FilterDirection:wb_uint8_t{
    /// @date: 2025.11.12 change by mahg
    /// @brief:调整下方向过滤的值，使得更符合逻辑
    BothRxAndTx,
    OnlyTx,
    OnlyRx
};
enum FilterType:wb_uint8_t{
    IdSegment,
    IdMask,
    IdList
};
enum FilterMode:wb_uint8_t{
    White,
    Black
};
enum FilterProtocol:wb_uint8_t{
    CanAndCanfd,
    OnlyCan,
    OnlyCanfd
};

//消息过滤规则结构体
struct wbMessageFilter {
    //消息方向过滤，0：只接收rx，1：只接收tx,2:tx，rx都接收
    FilterDirection directionFilter;

    //过滤类型 0时为id段过滤，1时为mask过滤，2时为 按用户指定地址列表list过滤
    FilterType filterType;

    //过滤模式：0时为白名单（white），1时为black
    FilterMode filterMode;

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
    wb_uint32_t idLeng;

    wb_uint32_t reserved[4]; //保留字节,扩展用
};


//CAN采样点定义
typedef struct SamplePoint{
    wb_uint64_t baudrate;
    float sample;
    wb_uint8_t pro_seg;
    wb_uint8_t phase_seg1;
    wb_uint8_t phase_seg2;
    wb_uint8_t preDivider;
    wb_uint8_t rJumpwidth;
}SamplePoint_T;

typedef void (*PortInfoCallBack)(const wb_int8_t*);
typedef void (*DevRawDataCallBack)(const wb_uint8_t*,wb_int16_t len);
typedef PortInfoCallBack DevInfoCallBack;
//接收负载率的回调函数
typedef void (*BusLoadCallBack)(float rate,TIMESTAMP time,char* portname);
//读取错误帧的回调函数
typedef void (*BusErrorCallBack)(wb_uint8_t rxnum,wb_uint8_t txnum,wb_uint32_t lostNum,TIMESTAMP time,char* portname);
//接收连接状态的回调函数
typedef void (*CommStateCallBack)(bool);
//接收DI状态的回调函数
typedef void (*DIInputCallBack)(int);
//计算e2e,并把CRC和 counter 填充到数据的回调函数
typedef void (*updateE2eCallbackFunc)(const char* frameName,wb_uint32_t canID,int rollingCounter,wb_uint8_t* data,wb_uint32_t dataLen);


typedef struct{
    wb_int8_t name[MAX_PORTNAME_LEN];
    PROTOCOL_T protocol;
    wb_uint8_t index;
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
    wb_int8_t startValue;
    wb_int8_t reserved;
    wb_int8_t endXorValue;
    wb_int8_t reserved2;
    wb_int8_t high4bit_xor_low4bit;//为1时执行: 把计算得到的checksum右移4bit和低4bit异或，此种情形checksum为4bit
    wb_int8_t reserved3;
};
struct E2eSum_Option{ //6字节
    wb_int8_t startValue;
    wb_int8_t reserved;
    wb_int8_t endXorValue;
    wb_int8_t reserved2[3];
};
struct E2eCrc8_Option{ //6字节
    wb_int8_t startValue;
    wb_int8_t reserved;
    wb_int8_t poly;
    wb_int8_t reserved2;
    wb_int8_t endXorValue;
    wb_int8_t reserved3;
};
typedef struct{ //6字节
    wb_int16_t startValue;
    wb_int16_t poly;
    wb_int16_t endXorValue;
}E2eCrc16_Option;

typedef struct{ //一共占20字节
    union{
        E2eCrc8_Option profileCrc8_Option;
        E2eCrc16_Option profileCrc16_option;
    }ProfileCrcOption;
    wb_int8_t dataIdLow;
    wb_int8_t dataIdHigh;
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
    wb_uint32_t reserved;
};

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
    wb_uint8_t* data;
    wb_uint8_t  dataLen;
    wb_uint8_t  useUserCheckSum; //是否使用用户自定义的checksum
    wb_uint8_t  UserCheckSum; //使用用户自定义的checksum时指定checmsum
    wb_uint16_t delay;        //delay时间：单位毫秒
};
struct LinDiagScheduleRespData{
    const wb_int8_t*  diagName;
    ErrCode  errorcode; //诊断请求执行结果
    wb_uint8_t  recvNRC78Times;//收到NRC78回复的次数，最大5次
    wb_uint8_t  respNad;
    const wb_uint8_t*  respData;
    wb_uint16_t respDataLen;
    TIMESTAMP time;
};
using LinDiagScheduleRespCb= void (*)( LinDiagScheduleRespData* respTag);

struct LinDiagScheduleTableMsg{
    wb_uint8_t* reqData;
    wb_uint8_t  reqDataLen;
    wb_uint8_t  useNad7f; //是否使用0x7f作为NAD发送request
    wb_uint32_t  maxSendReqTime; //ms，发送3C和数据最长等待时间
    wb_uint8_t   needResp;      //是否需要接收回复
    wb_uint16_t  recvRespDelay; //ms，发送万3C数据到发送3D等待的时间
    wb_uint32_t  maxRecvRespTime; //ms，第一次接收到回复最长等待时间
    wb_uint32_t  maxTimeIfNRC78;//ms，回复78时继续等待的时间
    wb_uint16_t delay;         //诊断完等待的时间，单位：ms
    LinDiagScheduleRespCb respCallBack=nullptr;

};



}//namespace
#endif // MESSAGE_H
