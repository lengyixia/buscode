#ifndef WIZBUS_ERROR_H
#define WIZBUS_ERROR_H
#include "wizbus_types.h"

enum FunctionReturnCode{
 SUCCESS            =                  0,
 NO_PORT_FOUND      =                 -1,             //未找到端口（或因端口名输入错误导致查不到端口）
 PORT_NOT_OPEN      =                 -2,             //端口未打开
 NO_DEVICE_FOUND    =                 -3,             //未找到设备
 IENGINE_CONNECT_FAIL=                -4,             //连接IENGINE失败
 NO_MESSAGE_RECIEVED=                 -5,             //在读取消息时，在waittime时间内未收到任何消息
 DEVICE_NOT_SUPORT  =                 -6,             //下位机不支持此功能
 LAUCH_IENGINE_FAIL =                 -7,             //下位机不支持此功能
 INIT_SPDLOG_FAIL   =                 -8,             //
 NOT_ENOUGH_MSG_RECV_IN_TIME =        -9,             //在等待时间内没收取到足够的消息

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
 ERR_FR_MSG_NOT_CONFIG        =         -111,            //当一个Flexray端口fr消息数量超过最大时，返回此错误

 ERR_BLF_CREATE_FAIL        =         -111,            //创建blf handle失败
 ERR_BLF_FRAME_TYPE         =         -112,            //传入错误的帧类型
 ERR_BLF_WRITE_FRAME        =         -113,            //写入blf文件失败
 ERR_COMPRESSION_FAILED     =         -114,            //压缩ipv6地址失败
 ERR_DATA_DETRYPT_ERROR     =         -115,            //数据加密校验失败
 ERR_INDEX_NOT_SUPPORT      =         -116,            //下位机不支持该index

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
 PDU_OF_SIGNAL_PARSE_FAIL      =         -131,          //信号所属的PDU解析失败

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
 FRAME_ROLLSIG_NAME_NOT_FOUND  =       -304,              //

//UDS
 RECV_NRC78_OVER_TIMES          =      -400,              //UDS诊断接收NRC78超次数
 RECV_Diag_RESP_OVERTIME        =      -401,
 CAL_UDSKey_FAIL                =      -402,
 CAL_UDSKey_Exe32_FAIL          =      -403,
 OPEN_UDSKey_Exe32_FAIL         =      -404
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
    WB_ERROR_UNEXPECT              = 0x50,
    PERIOD_MSG_INDEX_ERROR,
    LIN_WORONG_VERSION,
    LIN_WRONG_ID,
    HOST_RX_PARAM_WRONG            = 0x54,
    LWIP_CLIENT_FROM_ERR           = 0x55,
    WB_FRAME_LEN_IS_ZERO           = 0x56,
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

#endif // WIZBUS_ERROR_H
