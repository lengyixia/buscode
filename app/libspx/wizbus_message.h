#ifndef MESSAGE_H
#define MESSAGE_H
#include "wizbus_types.h"
#include <cstddef>

namespace wizbus {
typedef wb_uint32_t CANID;
struct FLEXRAYID{
    wb_uint32_t slotId:8; //bit0-bit7 :slotid
    wb_uint32_t repetition:8; //bit8-bit15： repetition
    wb_uint32_t offset:8;     //bit16-bit23: offset
    wb_uint32_t reserved:8; //bit 24-bit31: reserved
};

struct LINID
{
    wb_uint32_t linId:8; //bit0-bit7 :linid
    wb_uint32_t reserved:24; //bit8-bit31: reserved
};

struct TSP{
    wb_uint32_t time_t;//Unix时间戳(s)
    wb_uint16_t millisecond; //毫秒(ms)
    wb_uint16_t microsecond; //微秒(us)
};

union TIMESTAMP
{
    TSP stamp;
    wb_uint64_t alltime;
};

struct CanMsgOption{
   wb_uint8_t option; //bit7:0:std,1:canfd    bit6:是否使用brs
   wb_uint8_t frameType; //0:数据帧，1：远程帧，2：错误帧，3：过载帧
};

struct LinMsgOption{
   wb_uint8_t needAddChecksum;  //需要添加校验码,bit0为1需要计算checksum
   wb_uint8_t reserved2;
};

struct FlexrayMsgOption{
   wb_uint8_t reserved1;
   wb_uint8_t reserved2;
};

union OPTION{
   CanMsgOption CanOption;
   LinMsgOption LinOption;
   FlexrayMsgOption FrOption;
};

enum emModuleName:wb_uint8_t{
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

enum emErrorCode:wb_uint8_t{
    WB_SUCCESS                     = 0x00,
    WB_FAIL                        = 0x01,
    WB_FRAME_LEN_TOO_LONG          = 0x02,
    WB_FRAME_LEN_TOO_SMALL         = 0x03,
    WB_FRAME_WRONG_FORMAT          = 0x05,
    WB_FRAME_WRONG_SEQ_NUM         = 0x06,
    WB_FRAME_WRONG_PRO_VER         = 0x07,
    WB_FRAME_WRONG_PRO_ID          = 0x08,
    GET_MSG_128_NULL               = 0x09,
    GET_MSG_512_NULL               = 0x0A,
    GET_MSG_4096_NULL              = 0x0B,
    GET_MSG_CFG_NULL               = 0x0C,
    WB_QUEUE_FULL                  = 0x0D,
    HOST_TX_QUEUE_FULL             = 0x0E,
    HOST_RX_QUEUE_FULL             = 0x0F,
    WB_HOST_TX_SW_BUF_FULL         = 0x10,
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
    CAN_CRC_ERR                    = 0x26

};

typedef struct ErrCode{
   emModuleName moduleName;
   emErrorCode  errCode;
}tagErrCode;

#define MAX_PORTNAME_LEN 20  //端口名最长长度
struct RxDataMessage{
    //CAN\LIN\FR 消息序列定义：0-3字节为仲裁区（CAN 为CANID,LIN为LinId，Fr为slotId，repetition，offset），靠右对齐，
    union MessageID{
        CANID canId;
        FLEXRAYID flexrayId;
        LINID     linId;
        wb_uint32_t msgid;
    }m_Id;
    //数据长度，指示data中有效字节长度
    wb_uint16_t dataLeng;
    wb_uint8_t data[256];  //实际传输消息内容,如果为 LIN协议数据，最后一字节为校验和
    tagErrCode m_errCode;  //消息错误码
    TIMESTAMP m_timestamp;
    OPTION option;
    //****************
    //是否是接收到的消息
    wb_uint8_t isTx; //0:rx,1:tx
    wb_int8_t PortName[MAX_PORTNAME_LEN]; //接收到这条消息的端口名
};

typedef void (*FUNCTIONCALLBACK)(RxDataMessage*);

struct TxDataMessage{
    union MessageID{
        CANID canId;
        FLEXRAYID flexrayId;
        LINID     linId;
        wb_uint32_t msgid;
    }m_Id;
    wb_uint16_t dataLeng;
    wb_uint8_t* data;
    OPTION option;
};

//消息过滤规则结构体
struct wbMessageFilter {
    //消息方向过滤，0：只接收rx，1：只接收tx,2:tx，rx都接收
    wb_uint8_t directionFilter;

    //过滤类型 0时为id段过滤，1时为mask过滤，2时为 按用户指定地址列表list过滤
    wb_uint8_t filterType;

    //过滤模式：0时为白名单（white），1时为black
    wb_uint8_t filterMode;

    //当为can总线时，0：can/canfd都接收，1：只接收can，2：只接收canfd，其他协议该字段无效
    wb_uint8_t  protocol;

    //当为id段过滤时，为起始id，当mask过滤时为 id模板，当为list过滤时，为用户定义的id列表首地址
    wb_uint32_t* filterPara1;

    //当为id段过滤时，为结束id，当mask过滤时为 mask，当为list过滤时，为用户定义的id列表数组的元素个数
    //注意：当list过滤模式时，该值必须指定，且不能大于用户定义的数组元素个数，否则内存访问错误
    wb_uint32_t filterPara2;

    wb_uint32_t reserved[4]; //保留字节,扩展用
};
}

typedef void* WB_HANDLE;

//CAN 波特率
enum CanBaudrate:wb_uint64_t{
    //仲裁段和数据段可设置的波特率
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


#endif // MESSAGE_H
