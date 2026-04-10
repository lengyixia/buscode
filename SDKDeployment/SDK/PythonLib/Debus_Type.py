from ctypes import *
from enum import Enum

class RESULT(Enum):
    SUCCESS                                  =   0              #没有错误，返回值成功
    NO_PORT_FOUND                            =  -1              #打开（或操作）端口时，端口和协议不匹配
    PORT_NOT_OPEN                            =  -2              #端口未打开
    NO_DEVICE_FOUND                          =  -3              #未找到设备
    IENGINE_CONNECT_FAIL                     =  -4              #连接IENGINE失败
    NO_MESSAGE_RECIEVED                      =  -5              #在读取消息时，在waittime时间内未收到任何消息
    DEVICE_NOT_SUPORT                        =  -6              #下位机不支持此功能
    LAUCH_IENGINE_FAIL                       =  -7              #下位机不支持此功能
    INIT_SPDLOG_FAIL                         =  -8
    NOT_ENOUGH_MSG_RECV_IN_TIME              =  -9              #在等待时间内没收取到足够的消息
    ERR_OPERATE_NOT_MATCH_PROTOCOL           =  -100            #打开（或操作）端口时，端口和协议不匹配
    ERR_FUNCTION_WRONG_PARAMIT               =  -101            #函数参数输入错误,如数据超范围，野指针等
    ERR_NO_ENOUGH_SPACE                      =  -102            #函数需要传出数据时，用户预分配空间不足
    ERR_NO_ENOUGH_MEMORY                     =  -103            #内存不足（系统内存不足，申请内存失败）
    ERR_DEVICE_RESPONSE_TIMEOUT              =  -104            #发送命令给下位机时，命令应答超时
    ERR_DEVICE_EXEC_COMMAND_FAIL             =  -105            #下位机执行命令出错
    ERR_DEVICE_RESPONSE_INVALID              =  -106            #下位机回复的数据格式错误
    ERR_PARA_NOT_CONFIGURED                  =  -107            #参数未配置
    ERR_INVALID_HANDLE                       =  -108            #无效的HANDEL
    ERR_TOO_MANY_HANDLE_CREATED              =  -109            #HANDLE 数量过多,最多允许同时创建16个handle
    ERR_TOO_MANY_FR_MSG                      =  -110            #当一个Flexray端口fr消息数量超过最大时，返回此错误
    ERR_BLF_CREATE_FAIL                      =  -111            #创建blf handle失败
    ERR_BLF_FRAME_TYPE                       =  -112            #传入错误的帧类型
    ERR_BLF_WRITE_FRAME                      =  -113            #写入blf文件失败
    ERR_COMPRESSION_FAILED                   =  -114            #压缩ipv6地址失败
    ERR_DATA_DETRYPT_ERROR                   =  -115            #数据加密校验失败
    ERR_INDEX_NOT_SUPPORT                    =  -116            #下位机不支持该index
    NAME_NOT_FOUND_IN_DATABASE               =  -120            #在数据库中没找帧/节点名
    LOAD_DLL_ERROR                           =  -121            #加载DLL动态库错误
    GET_DLL_FUNC_ERROR                       =  -122            #查找DLL中函数错误
    OPEN_DATABASE_FILE_FAIL                  =  -123            #打开数据库失败
    DATABASE_NOT_LOADED                      =  -124            #未加载数据库
    WRITE_FILE_FAIL                          =  -125            #写入文件错误
    DATABASE_PARSE_FAIL                      =  -126            #文件解析失败
    VALUE_OVER_RANGE                         =  -127            #值超出范围
    DATABASE_ALREADY_LOADED                  =  -128            #端口已经加载数据库
    SIGNAL_NAME_NOT_FOUND                    =  -129            #信号名没找到
    UNKNOWN_DATABASE_TYPE                    =  -130            #信号名没找到
    PDU_OF_SIGNAL_PARSE_FAIL                 =  -131            #信号所属的PDU解析失败
    OTHER_UNKNOWN_ERROR                      =  -132            #信号所属的PDU解析失败
    SCHEDULE_NOT_FOUND                       =  -201             
    SCHEDULE_IS_EMPTY                        =  -202
    SCHEDULE_IS_RUNNING                      =  -203
    SCHEDULE_IS_EXIST                        =  -204
    SCHEDULE_ITEM_NOT_FOUND                  =  -205
    FRAME_E2E_OPTION_NOT_CONFIG              =  -301            #E2E参数没配置
    FRAME_E2ESIG_NAME_NOT_FOUND              =  -302            #E2E参数没配置
    FIND_SIGS_TO_CAL_FAIL                    =  -303
    FRAME_ROLLSIG_NAME_NOT_FOUND             =  -304
    DATABASE_DO_NOT_SUPPORT                  =  -305
    RECV_NRC78_OVER_TIMES                    =  -400            #UDS诊断接收NRC78超次数
    RECV_Diag_RESP_OVERTIME                  =  -401
    CAL_UDSKey_FAIL                          =  -402
    CAL_UDSKey_Exe32_FAIL                    =  -403
    OPEN_UDSKey_Exe32_FAIL                   =  -404
    
# 协议类型定义
class Protocol(c_uint8):
    BusCAN = 0
    BusLIN = 1
    BusFLEXRAY = 2
    BusETHERNET = 3
    BusOTHER = 0xff

class FilterDirection(c_uint8):
    BothRxAndTx = 0  # 接收和发送都过滤
    OnlyTx = 1       # 仅过滤发送
    OnlyRx = 2       # 仅过滤接收

class FilterType(c_uint8):
    NoIdFilter = 0
    IdSegment = 1    # ID 段过滤
    IdMask = 2       # ID 掩码过滤
    IdList = 3       # ID 列表过滤

class FilterMode(c_uint8):
    White = 0        # 白名单模式（允许匹配项通过）
    Black = 1        # 黑名单模式（禁止匹配项通过）

class FilterProtocol(c_uint8):
    CanAndCanfd = 0  # CAN 和 CAN FD 都过滤
    OnlyCan = 1      # 仅过滤 CAN
    OnlyCanfd = 2    # 仅过滤 CAN FD

class FLEXRAYID(Structure):
    _fields_ = [
        ("slotid",      c_uint32, 11),  # bit0-bit10: slotid
        ("reserve",     c_uint32, 5),   # bit11-bit15: reserve
        ("offset",      c_uint32, 8),   # bit16-bit23: offset
        ("repetition",  c_uint32, 8)    # bit24-bit31: repetition
    ]
    # 字段类型注解与结构体定义合并，通过_fields_统一声明
    slotid: c_uint32
    reserve: c_uint32
    offset: c_uint32
    repetition: c_uint32

class LINID(Structure):
    """LIN 标识符结构体，用于定义LIN总线通信中的标识符及保留位"""
    _fields_ = [
        ("linid",      c_uint32, 8),     # bit0-bit7：LIN标识符（8位有效位）
        ("reserved",   c_uint32, 24)     # bit8-bit31：保留位（24位，暂未使用）
    ]
    # 类型注解：明确各字段的数据类型
    linid: c_uint32        # LIN总线标识符，占用低8位
    reserved: c_uint32     # 保留位字段，占用高24位

class CANID(Structure):
    _fields_ = [
        ("canid", c_uint32)
    ]
    canid: c_uint32

class Tsp(Structure):
    """时间戳结构体，用于精确表示时间（包含秒、毫秒、微秒）"""
    _fields_ = [
        ("time_t",       c_uint32),  # Unix时间戳（单位：秒，从1970-01-01 00:00:00 UTC开始计算）
        ("millisecond",  c_uint16),  # 毫秒部分（0-999，精确到毫秒级）
        ("microsecond",  c_uint16)   # 微秒部分（0-999，精确到微秒级）
    ]
    
    # 类型注解：明确各时间字段的类型与范围
    time_t: c_uint32       # 秒级时间戳，32位无符号整数
    millisecond: c_uint16  # 毫秒补充，16位无符号整数（有效范围0-999）
    microsecond: c_uint16  # 微秒补充，16位无符号整数（有效范围0-999）

class TIMESTAMP(Union):
    """时间戳联合体，支持两种方式访问时间数据：结构化时间戳或完整64位数值"""
    _fields_ = [
        ("tsp", Tsp),          # 结构化时间戳（包含秒、毫秒、微秒）
        ("alltime", c_uint64)  # 64位完整时间值（与tsp共享同一块内存）
    ]
    
    # 类型注解：明确联合体成员的类型与含义
    tsp: Tsp               # 结构化时间表示，可按秒/毫秒/微秒拆分访问
    alltime: c_uint64      # 整体64位无符号整数，可直接操作完整时间数值

class CanMsgOption(Structure):
    """CAN消息选项结构体，用于描述CAN/CAN FD消息的传输特性与帧类型"""
    _fields_ = [
        ("option",     c_uint8),  # 选项标志位：bit7(0=标准CAN,1=CAN FD)；bit6(是否使用BRS(波特率切换))
        ("frame_type", c_uint8)   # 帧类型：0=数据帧，1=远程帧，2=错误帧，3=过载帧
    ]
    
    # 类型注解：明确各字段的含义与取值范围
    option: c_uint8        # 8位选项标志，用于区分CAN/CAN FD及BRS使用状态
    frame_type: c_uint8    # 8位帧类型标识，取值范围0-3对应不同CAN帧类型

class LinMsgOption(Structure):
    """LIN消息选项结构体，用于配置LIN消息的传输特性"""
    _fields_ = [
        ("need_add_checksum", c_uint8),  # 校验码控制位：bit0=1时需要自动计算并添加校验码
        ("reserved2",         c_uint8)   # 保留字段，暂未使用
    ]
    
    # 类型注解：明确字段功能与类型
    need_add_checksum: c_uint8  # 8位标志位，仅bit0有效，控制校验码生成
    reserved2: c_uint8          # 8位保留字段，用于未来扩展，建议置0

class FlexrayMsgOption(Structure):
    """FLEXRAY消息选项结构体，用于配置FLEXRAY消息特性及存储接收周期计数"""
    _fields_ = [
        ("fr_option",   c_uint8),
        ("cycle_count", c_uint8)   # 接收FLEXRAY数据时记录的周期计数（Cycle Count）
    ]
    
    # 类型注解：明确字段功能与类型
    fr_option: c_uint8    # 8位FLEXRAY消息配置选项，用于控制消息传输特性
    cycle_count: c_uint8  # 8位周期计数器，存储接收时的周期编号，辅助时序分析

class OPTION(Union):
    """通信消息选项联合体，用于存储不同总线类型（CAN/LIN/FLEXRAY）的消息配置选项
    
    联合体特性：所有成员共享同一块内存（2字节），根据总线类型选择对应成员访问
    """
    _fields_ = [
        ("can_option",  CanMsgOption),        # CAN总线消息选项（含帧类型、CAN FD标志等）
        ("lin_option",  LinMsgOption),        # LIN总线消息选项（含校验码控制等）
        ("fr_option",   FlexrayMsgOption)     # FLEXRAY总线消息选项（含周期计数等）
    ]
    
    # 类型注解：明确各总线类型的选项字段
    can_option: CanMsgOption    # 访问CAN消息配置时使用
    lin_option: LinMsgOption    # 访问LIN消息配置时使用
    fr_option: FlexrayMsgOption # 访问FLEXRAY消息配置时使用

class RxMessageID(Union):
    """接收消息标识符联合体，用于存储不同总线类型的消息ID，共享32位内存空间
    
    说明：根据实际总线类型（CAN/FLEXRAY/LIN）选择对应成员访问，或通过msgid直接操作原始32位值
    """
    _fields_ = [
        ("canid",       CANID),        # CAN总线消息ID（含标准/扩展帧标识等结构化信息）
        ("flexrayid",   FLEXRAYID),    # FLEXRAY总线消息ID（含slotid、offset等结构化信息）
        ("linid",       LINID),        # LIN总线消息ID（含8位标识符及保留位）
        ("msgid",       c_uint32)      # 原始32位消息ID值（直接访问底层二进制数据）
    ]
    
    # 类型注解：明确各成员对应的总线类型及数据类型
    canid: CANID             # 访问CAN消息ID时使用
    flexrayid: FLEXRAYID     # 访问FLEXRAY消息ID时使用
    linid: LINID             # 访问LIN消息ID时使用
    msgid: c_uint32          # 直接访问32位原始ID值（适用于快速读写或通用处理）

class MessageFilter(Structure):
    """消息过滤器结构体，用于配置多总线（CAN/LIN/FLEXRAY）的消息过滤规则
    
    功能：通过方向、类型、模式等参数筛选特定消息，支持ID段/掩码/列表三种过滤方式
    """
    
    # 类型注解：明确字段类型与业务含义
    directionfilter: FilterDirection          # 消息方向过滤（收/发/双向）
    idFilterType: FilterType             # 过滤类型（ID段/掩码/列表）
    idFilterMode: FilterMode             # 过滤模式（白名单/黑名单）
    protocol: c_uint8                 # 协议类型过滤（CAN/CAN FD等）
    idList: POINTER(RxMessageID)         # 过滤规则ID数组指针
    idLeng: c_uint32                  # ID列表长度（仅列表过滤有效）
    reserve: c_uint32 * 4             # 保留字段（4个uint32_t，用于扩展）

    _fields_ = [
        # 消息方向过滤：0=仅接收(Rx)，1=仅发送(Tx)，2=接收+发送(Rx+Tx)
        ("directionfilter", c_uint8),
        # 过滤类型：0=ID段过滤（范围内匹配），1=掩码过滤（按模板+掩码匹配），2=ID列表过滤（精确匹配）
        ("idFilterType", c_uint8),
        # 过滤模式：0=白名单（保留匹配消息），1=黑名单（过滤匹配消息）
        ("idFilterMode", c_uint8),
        # 协议过滤（主要用于CAN总线）：0=CAN+CAN FD，1=仅CAN，2=仅CAN FD（LIN/FLEXRAY可忽略）
        ("protocol", c_uint8),
        # ID过滤规则数组（根据过滤类型定义不同结构）：
        # - 段过滤：[起始ID, 结束ID]（闭区间内匹配）
        # - 掩码过滤：[ID模板, 掩码]（(消息ID & 掩码) == (模板 & 掩码)时匹配）
        # - 列表过滤：[ID1, ID2, ..., IDn]（与列表中任一ID完全相等时匹配）
        ("idList", POINTER(RxMessageID)),
        # ID列表长度：列表过滤时需指定实际元素数量（≤数组容量），其他过滤方式可设为0
        ("idLeng", c_uint32),
        # 保留字段：4个32位无符号整数（共16字节），用于未来功能扩展，建议初始化为0
        ("reserve", c_uint32 * 4)
    ]
    
class emModuleName(c_uint8):
    CAN_ERR_ID = 0
    CANFD_ERR_ID = 1
    ISO15765_ERR_ID = 2
    LIN_ERR_ID = 3
    ETH_ERR_ID = 4
    FR_ERR_ID = 5
    UPGRADE_ERR_ID = 6
    CONFIG_ERR_ID = 7
    HOST_RX_ERR_ID = 8
    HOST_TX_ERR_ID = 9
    APP_MEM_ERR_ID = 10

class emErrorCode(c_uint8):
    EXEC_SUCCESS = 0x00
    EXEC_FAIL = 0x01
    FRAME_LEN_TOO_LONG = 0x02
    FRAME_LEN_TOO_SMALL = 0x03
    FRAME_WRONG_FORMAT = 0x05
    FRAME_WRONG_SEQ_NUM = 0x06
    FRAME_WRONG_PRO_VER = 0x07
    FRAME_WRONG_PRO_ID = 0x08
    GET_MSG_128_NULL = 0x09
    GET_MSG_512_NULL = 0x0A
    GET_MSG_4096_NULL = 0x0B
    GET_MSG_CFG_NULL = 0x0C
    QUEUE_FULL = 0x0D
    HOST_TX_QUEUE_FULL = 0x0E
    HOST_RX_QUEUE_FULL = 0x0F
    HOST_TX_SW_BUF_FULL = 0x10
    MSG_WRONG_BUF_TYPE = 0x11
    MSG_WRONG_OFFSET = 0x12
    APP_MEM_PUT_PTR_NULL = 0x13
    APP_MEM_PUT_WRONG_SIZE = 0x14
    CHANNEL_USB_IS_DISABLE = 0x15
    CHANNEL_LWIP_IS_DISABLE = 0x16
    PARAM_PTR_NULL = 0x17
    USER_CONFIG_SIZE_TOO_BIG = 0x18
    CAN_TX_FIFO_NO_ROOM = 0x19
    CAN_TX_AFTER_QUEUE_FULL = 0x1A
    CAN_SEND_FIFO_FAIL = 0x1B
    CAN_WRONG_LEN = 0x1C
    CAN_WRONG_CAN_ID = 0x1D
    CAN_TX_AFTER_QUEUE_GET_MSG_NULL = 0x1E
    CAN_SEND_HOST_TX_DATA_QUEUE_ERR = 0x1F
    CAN_WRONG_BAUDRATE_ERROR = 0x20
    CAN_WRONG_SAMPLEPOINT_ERROR = 0x21
    CAN_ACK_ERR = 0x22
    CAN_BIT0_ERR = 0x23
    CAN_STUFF_ERR = 0x24
    CAN_FORM_ERR = 0x25
    CAN_CRC_ERR = 0x26
    CAN_FD_IS_NOT_ENABLE = 0x27
    ISO_QUEUE_FULL = 0x28
    DOCAN_RECV_NOT_MATCH = 0x29
    DOCAN_RECV_ERR = 0x2a
    DOCAN_RECV_WRONG_LEN = 0x2b
    DOCAN_RECV_OVERFLOW = 0x2c
    DOCAN_RECV_WRONG_SN = 0x2d
    DOCAN_RECV_PARA = 0x2e
    DOCAN_RECV_TIMEOUT = 0x2f
    DOCAN_RC_NO_FC = 0x30
    DOCAN_RC_NOT_SEND = 0x31
    DOCAN_RC_NOT_CONFIG = 0x32
    DOCAN_RC_FUN_BUSY = 0x33
    DOCAN_RC_TIMEOUT_BS = 0x34
    DOCAN_RC_TIMEOUT_AR = 0x35
    DOCAN_RC_UNKNOW_PDU = 0x36
    DOCAN_RC_OVERFLOW = 0x37
    CAN_SW_FIFO_IS_FULL = 0x3a
    CAN_WRONG_TX_BUF_NUMBER = 0x3b
    CAN_LOST_MSG = 0x3c
    CAN_TX_SW_FIFO_FULL = 0x3d
    CAN_OTHER_ERR = 0x3e
    USB_IS_NOT_INIT = 0x3f
    CAN_LOST_INTERRUPT = 0x40
    CAN_DATA_BIT0_ERR              = 0x41
    CAN_DATA_STUFF_ERR             = 0x42
    CAN_DATA_FORM_ERR              = 0x43
    CAN_DATA_CRC_ERR               = 0x44
    CAN_RX_FIFO_IS_NULL            = 0x45
    CAN_BUS_OFF_ERR                = 0x46
    HOST_IS_NOT_CONNECT            = 0x47
    UPGRADE_MODEL_CHECK_ERR        = 0x48
    UPGRADE_CUSTOMER_CHECK_ERR     = 0x49
    UPGRADE_DATE_ERR               = 0x4a
    UPGRADE_HANDSHAKE_ERR          = 0x4b
    HOST_TX_BUF_IS_FULL            = 0x4C
    HOST_TX_TIMEOUT                = 0x4D
    HOST_TX_SEND_FAIL              = 0x4E
    LWIP_IS_NOT_INIT               = 0x4F
    ERROR_UNEXPECT              = 0x50
    PERIOD_MSG_INDEX_ERROR         = 0x51
    LIN_WORONG_VERSION             = 0x52
    LIN_WRONG_ID                   = 0x53
    HOST_RX_PARAM_WRONG            = 0x54
    LWIP_CLIENT_FROM_ERR           = 0x55
    FRAME_LEN_IS_ZERO           = 0x56
    LIN_WRONG_BAUDRATE             = 0x57
    LIN_WRONG_SYNC                 = 0x58
    LIN_GET_HEADER_TIMEOUT         = 0x59
    LIN_GET_WRONG_PID              = 0x5a
    LIN_WRONG_FRAME_FORMAT         = 0x5b
    LIN_WRONG_CHECKSUM             = 0x5c
    LIN_NO_RESPONSE                = 0x5d
    LIN_ID_MSG_NOT_CONFIG          = 0x5e
    CAN_QUEUE_FULL                 = 0x5F
    LIN_QUEUE_FULL                 = 0x60
    CAN_SEND_TIMEOUT               = 0x61
    CAN_TXE_FL_ERR                 = 0x62
    CAN_RECV_ERR                   = 0x63
    LIN_SEND_RESPONSE_ERROR        = 0x64
    DOLIN_TX_TIMEOUT_AS            = 0x65
    DOLIN_TX_TIMEOUT_CS            = 0x66
    DOLIN_RX_UNKNOW_FRAME_TYPE     = 0x67
    DOLIN_RX_WRONG_LEN             = 0x68
    DOLIN_RX_UNEXPECT_PDU          = 0x69
    DOLIN_RX_WRONG_SN              = 0x6A
    DOLIN_RX_TIMEOUT_CR            = 0x6B
    CAN_BUSLOAD_ERR                = 0x6C
    LIN_STATIC_TABLE_FULL          = 0x6D
    GET_MSG_1500_NULL              = 0x6E

class tagErrorCode(Structure):
    """错误代码结构体，用于表示具体模块的错误信息（模块标识+错误码）"""
    _fields_ = [
        ("errCode",    c_uint8),  # 错误代码（具体模块内的错误标识，取值范围由模块定义）
        ("moduleName", c_uint8)   # 模块名称（对应emModuleName枚举，标识错误所属模块）
    ]
    
    # 类型注解：明确字段含义与关联类型
    errCode: emErrorCode      # 8位错误码，代表模块内的具体错误类型
    moduleName: emModuleName  # 8位模块标识，关联emModuleName枚举值   

class RxDataMessage(Structure):
    """接收数据消息结构体，用于存储多总线（CAN/LIN/FLEXRAY等）的完整消息数据及元信息"""
    _fields_ = [
        ("messageID",   RxMessageID),       # 消息标识符（联合体，支持多总线ID类型）
        ("dataLeng",    c_uint16),          # 数据长度（单位：字节，实际有效数据的长度）
        ("data",        c_uint8 * 256),     # 消息数据缓冲区（最大256字节，由dataLeng指定有效长度）
        ("m_errCode",   tagErrorCode),      # 错误代码（包含模块标识和具体错误信息）
        ("m_timestamp", TIMESTAMP),         # 时间戳（联合体，支持结构化时间或64位整数值）
        ("option",      OPTION),            # 消息选项（联合体，对应不同总线的配置选项）
        ("isTx",        c_uint8),           # 收发标识：bit7=1表示发送的消息，bit7=0表示接收的消息
        ("chnname",     c_int8 * 20),       # 端口名称（接收/发送消息的通道名，最大19字节+终止符）
        ("frameName",   c_int8 * 120),      # 帧名称（消息帧的逻辑名称，最大119字节+终止符）
        ("protocol",    c_uint8)           # 协议类型（标识消息所属的总线协议）
    ]
    
    # 类型注解：明确各字段的类型与功能定位
    messageID: RxMessageID    # 多总线兼容的消息ID
    dataLeng: c_uint16        # 数据长度标识
    data: c_uint8 * 256      # 原始数据存储缓冲区
    m_errCode: tagErrorCode   # 错误信息封装
    m_timestamp: TIMESTAMP    # 消息时间戳
    option: OPTION            # 总线特定选项配置
    isTx: c_uint8             # 收发方向标识
    chnname: c_int8 * 20      # 端口名称字符串
    frameName: c_int8 * 120  # 帧逻辑名称字符串
    protocol: Protocol        # 协议类型枚举

    # 补充说明：结构体总大小 = 4(RxMessageID) + 2(dataLeng) + 256(data) + 2(tagErrorCode) + 8(TIMESTAMP) +
    #                       2(OPTION) + 1(isTx) + 20(chnname) + 120(frameName) + 1(Protocol,假设) = 416字节
    # 注：Protocol类型大小需根据实际定义调整，此处按1字节估算

#----------------------------------------------------
class TXMessageID(Union):
    """发送消息标识符联合体，用于存储不同总线类型的发送消息ID，共享32位内存空间
    
    说明：根据实际发送的总线类型（CAN/FLEXRAY/LIN）选择对应成员访问，或通过msgid直接
    直接操作原始32位值
    """
    _fields_ = [
        ("canid",       CANID),        # CAN总线发送消息ID（含标准/扩展帧标识等结构化信息）
        ("flexrayid",   FLEXRAYID),    # FLEXRAY总线发送消息ID（含slotid、offset等结构化信息）
        ("linid",       LINID),        # LIN总线发送消息ID（含8位标识符及保留位）
        ("msgid",       c_uint32)      # 原始32位发送消息ID值（直接访问底层二进制数据）
    ]
    
    # 类型注解：明确各成员对应的总线类型及数据类型
    canid: CANID             # 访问CAN发送消息ID时使用（结构化解析）
    flexrayid: FLEXRAYID     # 访问FLEXRAY发送消息ID时使用（结构化解析）
    linid: LINID             # 访问LIN发送消息ID时使用（结构化解析）
    msgid: c_uint32          # 直接访问32位原始发送ID值（适用于快速读写或通用处理）

class TxDataMessage(Structure):
    """发送数据消息结构体，用于封装多总线（CAN/LIN/FLEXRAY等）的发送消息数据及配置"""
    _fields_ = [
        ("messageID",   TXMessageID),  # 发送消息标识符（联合体，支持多总线ID类型）
        ("dataLeng",    c_uint16),     # 发送数据长度（单位：字节，需≤数据缓冲区实际长度）
        ("data",        c_char_p),     # 发送数据缓冲区指针（指向待发送的原始字节数据）
        ("option",      OPTION)        # 发送选项（联合体，对应不同总线的发送配置参数）
    ]
    
    # 类型注解：明确各字段的类型与功能
    messageID: TXMessageID  # 多总线兼容的发送消息ID
    dataLeng: c_uint16      # 发送数据的有效长度
    data: c_char_p          # 指向发送数据缓冲区的指针
    option: OPTION          # 总线特定的发送选项（如校验码控制、帧类型等）

class CanBaudrate(c_uint8):
    # 仲裁段和数据段可设置的波特率
    BAUDRATE_50000  = 50000  #50k
    BAUDRATE_100000 = 100000 #100k
    BAUDRATE_125000 = 125000 #125k
    BAUDRATE_160000 = 160000 #160k
    BAUDRATE_200000 = 200000 #200k
    BAUDRATE_250000 = 250000 #250k
    BAUDRATE_400000 = 400000 #400k
    BAUDRATE_500000 = 500000 #500k
    BAUDRATE_800000 = 800000 #800k
    BAUDRATE_1000000 = 1000000 #1M
    
    # 以下为CANFD数据段可设置的波特率
    BAUDRATE_1250000 =1250000  # 1.25M
    BAUDRATE_1600000 =1600000 # 1.6M
    BAUDRATE_2000000 =2000000 # 2.0M
    BAUDRATE_2500000 =2500000 # 2.5M
    BAUDRATE_4000000 =4000000 # 4.0M
    BAUDRATE_5000000 =5000000 # 5.0M

# CAN采样点定义
class SamplePoint(Structure):
    """CAN总线采样点配置结构体，用于定义CAN通信的时序参数（波特率、采样点及位时序分段）"""
    _fields_ = [
        ("baudrate",     c_uint64),   # 波特率（单位：bps，如500000表示500kbps）
        ("sample",       c_float),    # 采样点位置（占位时间的百分比，如0.8表示80%）
        ("pro_seg",      c_uint8),    # 同步段长度（Propagation Segment，通常固定为0）
        ("phase_seg1",   c_uint8),    # 相位段1长度（Phase Segment 1，用于补偿延迟）
        ("phase_seg2",   c_uint8),    # 相位段2长度（Phase Segment 2，通常与phase_seg1相等或为其一半）
        ("preDivider",   c_uint8),    # 预分频系数（Baud Rate Prescaler，BRP，用于计算位时间）
        ("rJumpwidth",   c_uint8)     # 重同步跳转宽度（SJW，用于时钟同步补偿，≤phase_seg1）
    ]
    
    # 类型注解：明确各时序参数的类型与含义
    baudrate: c_uint64    # 通信波特率设置
    sample: c_float       # 采样点百分比（0.0-1.0范围）
    pro_seg: c_uint8      # 同步段时长（TQ单位）
    phase_seg1: c_uint8   # 相位段1时长（TQ单位）
    phase_seg2: c_uint8   # 相位段2时长（TQ单位）
    preDivider: c_uint8   # 波特率预分频值
    rJumpwidth: c_uint8   # 重同步跳转宽度（TQ单位）

class ChannelInfo(Structure):
    """通道信息结构体，用于描述总线通信通道的基本属性（名称、协议类型及索引）"""
    _fields_ = [
        ("portname",  c_char * 20),  # 端口名称（通道物理标识，最大19字节+终止符）
        ("protocol",  Protocol),     # 协议类型（标识通道支持的总线协议，如CAN/LIN等）
        ("index",     c_uint8)       # 通道索引（同类型协议内的通道编号，用于区分多个通道）
    ]
    
    # 类型注解：明确各字段的类型与功能
    portname: c_char * 20  # 通道端口名字符串（以空字符结尾）
    protocol: Protocol       # 通道支持的总线协议枚举
    index: c_uint8           # 通道序号（非负整数，从0或1开始编号）
    
class LinScheduleTableMsg(Structure):
    """LIN调度表消息结构体，用于定义LIN总线调度表中的具体消息参数"""
    _fields_ = [
        ('id',               LINID),        # LIN消息标识符（包含8位LIN ID及保留位）
        ('data',             c_char_p),     # 消息数据缓冲区指针（指向待发送的LIN数据）
        ('dataLen',          c_uint8),      # 数据长度（单位：字节，取值范围0-8，符合LIN协议规范）
        ('useUserCheckSum',  c_uint8),      # 校验码使用标志：0=自动计算，1=使用用户指定的UserCheckSum
        ('UserCheckSum',     c_uint8),      # 用户指定的校验码（仅当useUserCheckSum=1时有效）
        ('delay',            c_uint16)      # 消息发送延迟（单位：毫秒，相对于调度表起始时间的偏移）
    ]
    
    # 类型注解：明确各字段的类型与功能约束
    id: LINID             # LIN消息的结构化标识符
    data: c_char_p        # 指向消息数据的指针
    dataLen: c_uint8      # 数据长度（LIN协议限制为0-8字节）
    useUserCheckSum: c_uint8  # 校验码控制标志（0/1二值）
    UserCheckSum: c_uint8     # 用户自定义校验码值
    delay: c_uint16       # 发送延迟时间（毫秒级）
    
class LinDiagScheduleRespData(Structure):
    """LIN诊断调度响应数据结构体，用于存储LIN总线诊断调度过程中的响应信息及状态"""
    _fields_ = [
        ('diagName',          c_char_p),        # 诊断名称（指向诊断服务的标识字符串，如"DiagnosticSessionControl"）
        ('errorcode',         emErrorCode),     # 错误代码（诊断过程中的错误标识，对应emErrorCode枚举）
        ('recvNRC78Times',    c_uint8),         # NRC78接收次数（接收"请求正确接收但未处理"响应的累计次数）
        ('respNad',           c_uint8),         # 响应节点地址（发送该诊断响应的LIN节点NAD（Node Address））
        ('respData',          POINTER(c_uint8)),# 响应数据指针（指向诊断响应的原始字节数据缓冲区）
        ('respDataLen',       c_uint16),        # 响应数据长度（单位：字节，respData指向的有效数据长度）
        ('time',              TIMESTAMP)        # 响应时间戳（诊断响应接收的时间，支持结构化或64位整数值）
    ]
    
    # 类型注解：明确各字段的类型与诊断场景关联
    diagName: c_char_p             # 诊断服务名称字符串指针
    errorcode: emErrorCode         # 诊断错误码枚举值
    recvNRC78Times: c_uint8        # NRC78响应计数器
    respNad: c_uint8               # 响应节点地址（LIN协议中的NAD）
    respData: POINTER(c_uint8)     # 诊断响应原始数据指针
    respDataLen: c_uint16          # 响应数据有效长度
    time: TIMESTAMP                # 响应接收时间戳
    
LinDiagScheduleRespCb = CFUNCTYPE(
    None,                                   # 无返回值（void）
    POINTER(LinDiagScheduleRespData) # 参数：LinDiagScheduleRespData*
)
    
class LinDiagScheduleTableMsg(Structure):
    """LIN诊断调度调度表消息结构体，用于配置LIN总线诊断调度中的请求参数及响应处理规则"""
    _fields_ = [
        ("reqData",           c_char_p),               # 诊断请求数据指针（指向待发送的诊断请求报文数据）
        ("reqDataLen",        c_uint8),                # 请求数据长度（单位：字节，reqData指向的有效数据长度）
        ("useNad7f",          c_uint8),                # NAD使用标志：0=使用正常节点地址，1=使用0x7F作为NAD发送请求
        ("maxSendReqTime",    c_uint32),               # 最大发送请求超时时间（单位：ms，发送3C命令及数据的最长等待时间）
        ("needResp",          c_uint8),                # 响应需求标志：0=无需接收回复，1=需要接收诊断响应
        ("recvRespDelay",     c_uint16),               # 接收响应延迟（单位：ms，发送请求后等待响应的起始延迟时间）
        ("maxRecvRespTime",   c_uint32),               # 最大接收响应超时时间（单位：ms，等待响应的最长时间）
        ("maxTimeIfNRC78",    c_uint32),               # NRC78响应处理时间（单位：ms，收到NRC78后重试或等待的最长时间）
        ("delay",             c_uint16),               # 调度延迟（单位：ms，相对于调度表起始时间的发送偏移）
        ("respCallBack",      LinDiagScheduleRespCb),  # 响应回调函数（接收响应后触发的处理函数，需符合LinDiagScheduleRespCb类型）
    ]
    
    # 类型注解：明确各字段的功能约束与类型关联
    reqData: c_char_p                  # 诊断请求数据缓冲区指针
    reqDataLen: c_uint8                # 请求数据长度（LIN诊断帧通常≤8字节）
    useNad7f: c_uint8                  # NAD选择标志（0/1二值）
    maxSendReqTime: c_uint32           # 发送超时时间（毫秒级）
    needResp: c_uint8                  # 响应开关标志（0/1二值）
    recvRespDelay: c_uint16            # 响应等待延迟（毫秒级）
    maxRecvRespTime: c_uint32          # 响应接收超时（毫秒级）
    maxTimeIfNRC78: c_uint32           # NRC78专用超时（毫秒级）
    delay: c_uint16                    # 调度发送偏移（毫秒级）
    respCallBack: LinDiagScheduleRespCb  # 响应处理回调函数
    
class EthDevWorkMode(c_uint8):
    GateWay = 0
    Switch = 1
    Router = 2
    
class fr_ClusterParameters(Structure):
    _fields_ = [
        ('gColdstartAttempts', c_uint8),
        ('gdActionPointOffset', c_uint8),
        ('gdCASRxLowMax', c_uint8),
        ('gdDynamicSlotIdlePhase', c_uint8),
        ('gdMinislot', c_uint8),
        ('gdMinislotActionPointOffset', c_uint8),
        ('gdStaticSlot', c_uint16),
        ('gdSymbolWindow', c_uint8),
        ('gdTSSTransmitter', c_uint8),
        ('gdWakeupSymbolRxIdle', c_uint8),
        ('gdWakeupSymbolRxLow', c_uint8),
        ('gdWakeupSymbolRxWindow', c_uint16),
        ('gdWakeupSymbolTxIdle', c_uint8),
        ('gdWakeupSymbolTxLow', c_uint8),
        ('gListenNoise', c_uint8),
        ('gMaxWithoutClockCorrectionFatal', c_uint8),
        ('gMaxWithoutClockCorrectionPassive', c_uint8),
        ('gPayloadLengthStatic', c_uint8),
        ('gSyncNodeMax', c_uint8),
        ('gNetworkManagementVectorLength', c_uint8),
        ('gMacroPerCycle', c_uint16),
        ('gNumberOfMinislots', c_uint16),
        ('gNumberOfStaticSlots', c_uint16),
        ('gOffsetCorrectionStart', c_uint16),
        ('_Reserved', c_uint8 * 2)
    ]
    
    gColdstartAttempts: c_uint8
    gdActionPointOffset: c_uint8
    gdCASRxLowMax: c_uint8
    gdDynamicSlotIdlePhase: c_uint8
    gdMinislot: c_uint8
    gdMinislotActionPointOffset: c_uint8
    gdStaticSlot: c_uint16
    gdSymbolWindow: c_uint8
    gdTSSTransmitter: c_uint8
    gdWakeupSymbolRxIdle: c_uint8
    gdWakeupSymbolRxLow: c_uint8
    gdWakeupSymbolRxWindow: c_uint16
    gdWakeupSymbolTxIdle: c_uint8
    gdWakeupSymbolTxLow: c_uint8
    gListenNoise: c_uint8
    gMaxWithoutClockCorrectionFatal: c_uint8
    gMaxWithoutClockCorrectionPassive: c_uint8
    gPayloadLengthStatic: c_uint8
    gSyncNodeMax: c_uint8
    gNetworkManagementVectorLength: c_uint8
    gMacroPerCycle: c_uint16
    gNumberOfMinislots: c_uint16
    gNumberOfStaticSlots: c_uint16
    gOffsetCorrectionStart: c_uint16
    _Reserved: c_uint8 * 2
    
class fr_NodeParameters(Structure):
    _fields_ = [
        ('pAllowHaltDueToClock', c_uint8),
        ('pAllowPassiveToActive', c_uint8),
        ('pdAcceptedStartupRange', c_uint16),
        ('pClusterDriftDamping', c_uint8),
        ('pDecodingCorrection', c_uint8),
        ('pDelayCompensation_A', c_uint8),
        ('pDelayCompensation_B', c_uint8),
        ('pdListenTimeout', c_uint32),
        ('pExternOffsetCorrection', c_uint8),
        ('pExternRateCorrection', c_uint8),
        ('pKeySlotId', c_uint16),
        ('pKeySlotUsedForStartup', c_uint8),
        ('pKeySlotUsedForSync', c_uint8),
        ('pLatestTx', c_uint16),
        ('pMacroInitialOffset_A', c_uint8),
        ('pMacroInitialOffset_B', c_uint8),
        ('pMicroInitialOffset_A', c_uint8),
        ('pMicroInitialOffset_B', c_uint8),
        ('pMicroPerCycle', c_uint32),
        ('pOffsetCorrectionOut', c_uint16),
        ('pRateCorrectionOut', c_uint16),
        ('pSingleSlotEnabled', c_uint8),
        ('pWakeupChannel', c_uint8),
        ('pWakeupPattern', c_uint8),
        ('pPayloadLengthDynMax', c_uint8),
        ('_HeaderCrcForKeySlot', c_uint16),
        ('_Reserved', c_uint8 * 2),
    ]
    pAllowHaltDueToClock: c_uint8
    pAllowPassiveToActive: c_uint8
    pdAcceptedStartupRange: c_uint16
    pClusterDriftDamping: c_uint8
    pDecodingCorrection: c_uint8
    pDelayCompensation_A: c_uint8
    pDelayCompensation_B: c_uint8
    pdListenTimeout: c_uint32
    pExternOffsetCorrection: c_uint8
    pExternRateCorrection: c_uint8
    pKeySlotId: c_uint16
    pKeySlotUsedForStartup: c_uint8
    pKeySlotUsedForSync: c_uint8
    pLatestTx: c_uint8
    pMacroInitialOffset_A: c_uint8
    pMacroInitialOffset_B: c_uint8
    pMicroInitialOffset_A: c_uint8
    pMicroInitialOffset_B: c_uint8
    pMicroPerCycle: c_uint32
    pOffsetCorrectionOut: c_uint16
    pRateCorrectionOut: c_uint16
    pSingleSlotEnabled: c_uint8
    pWakeupChannel: c_uint8
    pWakeupPattern: c_uint8
    pPayloadLengthDynMax: c_uint8
    _HeaderCrcForKeySlot: c_uint16
    _Reserved: c_uint8 * 2
    
class Fr_ControllerParamit(Structure):
    _fields_ = [
        ('frClusterPara', fr_ClusterParameters),
        ('frNodePara', fr_NodeParameters)
    ]
    frClusterPara: fr_ClusterParameters
    frNodePara: fr_NodeParameters

class LinScheduleTableMsg(Structure):
    _fields_ = [
        ('id', LINID),
        ('data', POINTER(c_uint8)),
        ('dataLen', c_uint8),
        ('useUserCheckSum', c_uint8), # 是否使用用户自定义的checksum
        ('UserCheckSum', c_uint8), # 使用用户自定义的checksum时指定checmsum
        ('delay', c_uint16) # delay时间：单位毫秒
    ]
    # 类型注解：明确各字段的功能约束与类型关联
    id: LINID
    data: POINTER(c_uint8)
    dataLen: c_uint8
    userUserCheckSum: c_uint8
    UserCheckSum: c_uint8
    delay: c_uint16
    
class LinDiagScheduleRespData(Structure):
    _fields_ = [
        ('diagName', c_char_p),
        ('errorcode', tagErrorCode), # 诊断请求执行结果
        ('recvNRC78Times', c_uint8), # 收到NRC78回复的次数，最大5次
        ('respNad', c_uint8),
        ('respData', POINTER(c_uint8)),
        ('respDataLen', c_uint16),
        ('time', TIMESTAMP)
    ]
    # 类型注解：明确各字段的功能约束与类型关联
    diagName: c_char_p
    errorcode: tagErrorCode
    recvNRC78Times: c_uint8
    respNad: c_uint8
    respData: POINTER(c_uint8)
    respDataLen: c_uint16
    time: TIMESTAMP
    
LinDiagScheduleRespCb = CFUNCTYPE(
    None,                # 返回值：void（对应 C++ void）
    POINTER(LinDiagScheduleRespData)  # 参数：LinDiagScheduleRespData*（指针）
)
class LinDiagScheduleTableMsg(Structure):
    _fields_ = [
        ('reqData', POINTER(c_uint8)),
        ('reqDataLen', c_uint8), # 诊断请求执行结果
        ('useNad7f', c_uint8), # 是否使用0x7f作为NAD发送request
        ('maxSendReqTime', c_uint32), # ms，发送3C和数据最长等待时间
        ('needResp', c_uint8), # 是否需要接收回复
        ('recvRespDelay', c_uint16), # ms，发送万3C数据到发送3D等待的时间
        ('maxRecvRespTime', c_uint32), # ms，第一次接收到回复最长等待时间
        ('maxTimeIfNRC78', c_uint32), # ms，回复78时继续等待的时间
        ('delay', c_uint16), # 诊断完等待的时间，单位：ms
        ('respCallBack', c_void_p)
    ]
    # 类型注解：明确各字段的功能约束与类型关联
    reqData: POINTER(c_uint8)
    reqDataLen: c_uint8
    useNad7f: c_uint8
    maxSendReqTime: c_uint32
    needResp: c_uint8
    recvRespDelay: c_uint16
    maxRecvRespTime: c_uint32
    maxTimeIfNRC78: c_uint32
    delay: c_uint16
    respCallBack: c_void_p

class Type(c_char):
    DIO  = 0
    AI   = 1
    AO   = 2
    Sig  = 3
    MsgType = 4

class tagDIOMode(Structure):
    _fields_ = [
        ('index', c_uint16),
        ('mode', c_uint8),
    ]
    # 类型注解
    index: c_uint16
    mode: c_uint8

class DoDrivePara(Structure):
    _fields_ = [
        ('frequency', c_uint16),  # 频率 0-10K
        ('duty', c_uint16),       # 占空比 duty/1000
    ]
    # 类型注解（与你统一风格）
    frequency: c_uint16
    duty: c_uint16

class tagSDoDrivePara(Structure):
    _fields_ = [
        ('index', c_uint16),
        ('para', DoDrivePara),
    ]
    index: c_uint16
    para: DoDrivePara

class tagOutputState(Structure):
    _fields_ = [
        ('index', c_uint16),
        ('state', c_uint8),
    ]
    # 类型注解（统一风格）
    index: c_uint16
    state: c_uint8

class AIVolRange(c_char):
    Range_N10_TO_P10 = 0
    Range_N5_TO_P5   = 1
    Range_N2P5_TO_P2P5 = 2
    Range_ZERO_TO_P10  = 3
    Range_ZERO_TO_P5   = 4

class tagSAIVolRange(Structure):
    _fields_ = [
        ('index', c_uint16),
        ('range', AIVolRange),
    ]
    # 类型注解（统一风格）
    index: c_uint16
    range: AIVolRange

class tagAIEnable(Structure):
    _fields_ = [
        ('index', c_uint16),
        ('enable', c_uint8),
    ]
    # 类型注解（统一风格）
    index: c_uint16
    range: c_uint8

tagAOEnable = tagAIEnable

class AOOutputMode(c_char):
    LINE  = 0
    SINE  = 1
    SQUARE = 2

class AOOutputPara(Structure):
    _fields_ = [
        ('mode', c_int),             # AOOutputMode 枚举
        ('baseVoltage', c_uint16),   # 基准电压
        ('rangeVoltage', c_uint16),  # 范围电压
        ('frequency', c_uint16),     # 频率
        ('duty', c_uint16),          # 占空比 duty/1000
    ]
    # 类型注解（统一风格）
    mode: c_int
    baseVoltage: c_uint16
    rangeVoltage: c_uint16
    frequency: c_uint16
    duty: c_uint16

class tagSAOOutputPara(Structure):
    _fields_ = [
        ('index', c_uint8),
        ('para', AOOutputPara),
    ]
    # 类型注解（统一风格）
    index: c_uint8
    para: AOOutputPara

class IOSignalInfo(Structure):
    _fields_ = [
        ("byteOrder", c_uint8),            # 字节序
        ("valueType", c_uint8),            # 值类型
        ("factor", c_double),              # 比例因子
        ("offset", c_double),              # 偏移量
        ("sigLen", c_uint16),              # 信号长度
        ("startBit", c_uint16),            # 起始位
        ("initValue", c_uint32),           # 初始值
        ("signalName", c_int8 * 64),       # 信号名 长度64的int8数组
    ]
    # 类型注解（统一风格）
    byteOrder: c_uint8
    valueType: c_uint8
    factor: c_double
    offset: c_double
    sigLen: c_uint16
    startBit: c_uint16
    initValue: c_uint32
    signalName: c_int8 * 64

class IOSigConfig(Structure):
    _fields_ = [
        ("index", c_uint8),
        ("sigInfo", IOSignalInfo),
    ]
    # 类型注解（统一风格）
    index: c_uint8
    sigInfo: IOSignalInfo

class IOSignalConnector(Structure):
    _fields_ = [
        ("sigIndex", c_uint8),
        ("ioType", c_uint8),
        ("startIoIndex", c_uint8),
        ("endIoIndex", c_uint8)
    ]
    # 类型注解（统一风格）
    sigIndex: c_uint8
    ioType: c_uint8
    startIoIndex: c_uint8
    endIoIndex: c_uint8

class IOMsgInfo(Structure):
    _fields_ = [
        ("busType", c_uint8),            # 总线类型
        ("msgIndex", c_uint8),           # 消息索引
        ("option", c_uint8),             # 选项
        ("msgId", c_uint32),             # 消息ID
        ("dataLen", c_uint32),           # 数据长度
        ("msgName", c_int8 * 64),        # 消息名 长度64数组
    ]
    # 类型注解（统一风格）
    busType: c_uint8
    msgIndex: c_uint8
    option: c_uint8
    msgId: c_uint32
    dataLen: c_uint32
    msgName: c_int8 * 64

class MsgCycleConfig(Structure):
    _fields_ = [
        ("index", c_uint8),
        ("delay", c_uint16),
        ("cycle", c_uint16),
    ]
    # 类型注解（统一风格）
    index: c_uint8
    delay: c_uint16
    cycle: c_uint16

class IOMsgConfig(Structure):
    _fields_ = [
        ("index", c_uint8),
        ("msgInfo", IOMsgInfo),
    ]
    # 类型注解（统一风格）
    index: c_uint8
    msgInfo: IOMsgInfo

class SigInfoItem(Structure):
    _fields_ = [
        ("sigindex", c_uint8),    # 信号索引
        ("startBit", c_uint16),   # 起始位
    ]
    sigindex: c_uint8
    startBit: c_uint16

class IOSignalInMsg(Structure):
    _fields_ = [
        ("msgIndex", c_uint8),                        # 消息索引
        ("SigInfo", SigInfoItem * 255),               # 长度255的结构体数组
        ("sigNum", c_uint8),                          # 信号数量
    ]
    # 类型注解（统一风格）
    msgIndex: c_uint8
    SigInfo: SigInfoItem * 255
    sigNum: c_uint8

class tagAOValue(Structure):
    _fields_ = [
        ("index", c_uint8),
        ("Value", c_uint16),
    ]
    # 类型注解（统一风格）
    index: c_uint8
    Value: c_uint16

class tagAIValue(Structure):
    _fields_ = [
        ("index", c_uint8),              # 通道索引
        ("value", POINTER(c_uint16)),    # 数值指针 c_uint16_t*
        ("valueNumber", c_uint16),       # 数值数量
    ]
    # 类型注解（统一风格）
    index: c_uint8
    value: POINTER(c_uint16)
    valueNumber: c_uint16

class tagDIOValue(Structure):
    _fields_ = [
        ("index", c_uint8),       # 通道索引
        ("state", c_uint8),       # 状态
        ("frequency", c_uint16),  # 频率
        ("duty", c_uint16),       # 占空比
    ]
    # 类型注解（统一风格）
    index: c_uint8
    state: c_uint8
    frequency: c_uint16
    duty: c_uint16

class SigValue(Structure):
    _fields_ = [
        ("index", c_uint8),    # 信号索引
        ("value", c_float),    # 浮点数值
    ]
    # 类型注解（统一风格）
    index: c_uint8
    value: c_float

class DIOValueStruct(Structure):
    _fields_ = [
        ("value", POINTER(tagDIOValue)),  # const tagDIOValue*
        ("number", c_int),                # int
    ]
    value: POINTER(tagDIOValue)
    number: c_int

class AIValueStruct(Structure):
    _fields_ = [
        ("value", POINTER(tagAIValue)),
        ("number", c_int),
    ]
    value: POINTER(tagAIValue)
    number: c_int

class AOValueStruct(Structure):
    _fields_ = [
        ("value", POINTER(tagAOValue)),
        ("number", c_int),
    ]
    value: POINTER(tagAOValue)
    number: c_int

class SignalValueStruct(Structure):
    _fields_ = [
        ("value", POINTER(SigValue)),
        ("number", c_int),
    ]
    value: POINTER(SigValue)
    number: c_int

# ------------------------------
# 主结构体 IOValue（最终版）
# ------------------------------
class IOValue(Structure):
    _fields_ = [
        ("DIOValue", DIOValueStruct),
        ("AIValue", AIValueStruct),
        ("AOValue", AOValueStruct),
        ("SignalValue", SignalValueStruct),
        ("timeStmp", c_uint64),  # 时间戳
    ]
    # 类型注解（统一风格）
    DIOValue: DIOValueStruct
    AIValue: AIValueStruct
    AOValue: AOValueStruct
    SignalValue: SignalValueStruct
    timeStmp: c_uint64

IOValueCallbaker = CFUNCTYPE(
    None,                # 返回值 void
    POINTER(c_char),     # const char* ioname
    POINTER(IOValue),    # const IOValue* value
    c_int                # int number
)

# ==============================================
# 2. A2B 从节点参数 A2BSlaveNodePara
# ==============================================
class A2BSlaveNodePara(Structure):
    _fields_ = [
        ("slaveIndex", c_uint8),
        ("dnSlots", c_uint8),
        ("upSlots", c_uint8),
        ("i2sgCfg", c_uint8),
        ("i2sCfg", c_uint8),
        ("idnSlots", c_uint8),
        ("iupSlots", c_uint8),
        ("i2cCfg", c_uint8),
        ("upMask0", c_uint8),
        ("upMask1", c_uint8),
        ("upMask2", c_uint8),
        ("upMask3", c_uint8),
        ("upOffset", c_uint8),
        ("dnMask0", c_uint8),
        ("dnMask1", c_uint8),
        ("dnMask2", c_uint8),
        ("dnMask3", c_uint8),
        ("dnOffset", c_uint8),
        ("fmtSlot", c_uint8),
    ]
    # 类型注解
    slaveIndex: c_uint8
    dnSlots: c_uint8
    upSlots: c_uint8
    i2sgCfg: c_uint8
    i2sCfg: c_uint8
    idnSlots: c_uint8
    iupSlots: c_uint8
    i2cCfg: c_uint8
    upMask0: c_uint8
    upMask1: c_uint8
    upMask2: c_uint8
    upMask3: c_uint8
    upOffset: c_uint8
    dnMask0: c_uint8
    dnMask1: c_uint8
    dnMask2: c_uint8
    dnMask3: c_uint8
    dnOffset: c_uint8
    fmtSlot: c_uint8

# ==============================================
# 3. A2B 本地节点参数 A2BLocalNodePara
# ==============================================
class A2BLocalNodePara(Structure):
    _fields_ = [
        ("dnSlots", c_uint8),
        ("upSlots", c_uint8),
        ("i2sgCfg", c_uint8),
        ("i2sCfg", c_uint8),
        ("idnSlots", c_uint8),
        ("iupSlots", c_uint8),
        ("i2cCfg", c_uint8),
        ("upMask0", c_uint8),
        ("upMask1", c_uint8),
        ("upMask2", c_uint8),
        ("upMask3", c_uint8),
        ("upOffset", c_uint8),
        ("dnMask0", c_uint8),
        ("dnMask1", c_uint8),
        ("dnMask2", c_uint8),
        ("dnMask3", c_uint8),
        ("dnOffset", c_uint8),
        ("fmtSlot", c_uint8),
    ]
    # 类型注解
    dnSlots: c_uint8
    upSlots: c_uint8
    i2sgCfg: c_uint8
    i2sCfg: c_uint8
    idnSlots: c_uint8
    iupSlots: c_uint8
    i2cCfg: c_uint8
    upMask0: c_uint8
    upMask1: c_uint8
    upMask2: c_uint8
    upMask3: c_uint8
    upOffset: c_uint8
    dnMask0: c_uint8
    dnMask1: c_uint8
    dnMask2: c_uint8
    dnMask3: c_uint8
    dnOffset: c_uint8
    fmtSlot: c_uint8