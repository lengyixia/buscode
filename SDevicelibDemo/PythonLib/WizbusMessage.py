from ctypes import *
from enum import Enum
    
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
    IdSegment = 0    # ID 段过滤
    IdMask = 1       # ID 掩码过滤
    IdList = 2       # ID 列表过滤


class FilterMode(c_uint8):
    White = 0        # 白名单模式（允许匹配项通过）
    Black = 1        # 黑名单模式（禁止匹配项通过）


class FilterProtocol(c_uint8):
    CanAndCanfd = 0  # CAN 和 CAN FD 都过滤
    OnlyCan = 1      # 仅过滤 CAN
    OnlyCanfd = 2    # 仅过滤 CAN FD

class FLEXRAYID(Structure):
    _fields_ = [
        ("slotid", c_uint32, 11),   # bit0-bit110 :slotid
        ("reserve", c_uint32, 5),   # bit11-bit15 :reserve
        ("offset", c_uint32, 8),    # bit16-bit23: offset
        ("repetition", c_uint32, 8) # bit24-31： repetition
    ]

class LINID(Structure):
    _fields_ = [
        ("linid", c_uint32, 8),     # bit0-bit7 :linid
        ("reserved", c_uint32, 24)  # bit8-bit31: reserved
    ]

class CANID(Structure):
    _fields_ = [
        ("canid", c_uint32)
    ]

class Tsp(Structure):
    _fields_ = [
        ("time_t", c_uint32),      # Unix时间戳(s)
        ("millisecond", c_uint16), # 毫秒(ms)
        ("microsecond", c_uint16), # 微秒(us)
    ]

class TIMESTAMP(Union):
    _fields_ = [
        ("TSP", Tsp),
        ("alltime", c_uint64)
    ]

class CanMsgOption(Structure):
    _fields_ = [
        ("option", c_uint8),   # bit7:0:std,1:canfd    bit6:是否使用brs
        ("frameType", c_uint8), # 0:数据帧，1：远程帧，2：错误帧，3：过载帧
    ]

class LinMsgOption(Structure):
    _fields_ = [
        ("needAddChecksum", c_uint8), # 需要添加校验码,bit0为1需要计算checksum
        ("reserved2", c_uint8),
    ]

class FlexrayMsgOption(Structure):
    _fields_ = [
        ("frOption", c_uint8),
        ("cycleCount", c_uint8), # 在接收flexray数据时用来存储 cyclecount
    ]

class OPTION(Union):
    _fields_ = [
        ("CanOption", CanMsgOption),
        ("LinOption", LinMsgOption),
        ("FrOption", FlexrayMsgOption)
    ]


class RxMessageID(Union):
    _fields_ = [
        ("canid", CANID),
        ("flexrayid", FLEXRAYID),
        ("linid", LINID),
        ("msgid", c_uint32)
    ]
            
class MessageFilter(Structure):
    _fields_= [
        ("directionfilter", FilterDirection), # 0 : 只接收rx  1 : 只接收tx  2 : 都接收(tx+rx)
        ("filtertype", FilterType),           # 0 : id段过滤work  1 : mask段过滤 2 : id列表过滤
        ("filtermode", FilterMode),           # 0 : white名单 1 : black名单
        
        # 当为can总线时，0：can/canfd都接收，1：只接收can，2：只接收canfd
        # 当为LIN总线时，该字段无效
        # 当为Flexray总线时，只校验slot id字段，该字段无效
        
        ("protocol", FilterProtocol),         # 0: can/canfd都接收 1: 只接收can  2: 只接受canfd
        
        # 用户定义的id数组的首地址，必须至少有2个元素
        # 当为id段过滤时,id[0]为起始地址，id[1]为结束地址
        # 当为mask过滤时,id[0]为id模板，id[1]为mask
        # 当为 id列表过滤时，为id列表
        
        ("idList", POINTER(RxMessageID)),
        ("idLeng", c_uint32),                 # id列表的长度，当为id段或mask过滤时，无用，当list过滤模式时，该值必须指定，且不能大于用户定义的数组元素个数，否则内存访问错误
        ("reserve", c_uint32 * 4)             # 保留字节,扩展用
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
    WB_SUCCESS = 0x00
    WB_FAIL = 0x01
    WB_FRAME_LEN_TOO_LONG = 0x02
    WB_FRAME_LEN_TOO_SMALL = 0x03
    WB_FRAME_WRONG_FORMAT = 0x05
    WB_FRAME_WRONG_SEQ_NUM = 0x06
    WB_FRAME_WRONG_PRO_VER = 0x07
    WB_FRAME_WRONG_PRO_ID = 0x08
    GET_MSG_128_NULL = 0x09
    GET_MSG_512_NULL = 0x0A
    GET_MSG_4096_NULL = 0x0B
    GET_MSG_CFG_NULL = 0x0C
    WB_QUEUE_FULL = 0x0D
    HOST_TX_QUEUE_FULL = 0x0E
    HOST_RX_QUEUE_FULL = 0x0F
    WB_HOST_TX_SW_BUF_FULL = 0x10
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
    WB_ERROR_UNEXPECT              = 0x50
    PERIOD_MSG_INDEX_ERROR         = 0x51
    LIN_WORONG_VERSION             = 0x52
    LIN_WRONG_ID                   = 0x53
    HOST_RX_PARAM_WRONG            = 0x54
    LWIP_CLIENT_FROM_ERR           = 0x55
    WB_FRAME_LEN_IS_ZERO           = 0x56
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
    _fields_ = [
        ("errCode", c_uint8),
        ("moduleName", c_uint8)
    ]

class RxDataMessage(Structure):
    _fields_ = [
        ("messageID", RxMessageID),
        ("dataLeng", c_uint16),
        ("data", c_uint8 * 256),
        ("m_errCode", tagErrorCode),
        ("m_timestamp", TIMESTAMP),
        ("option", OPTION),
        ("isTx", c_uint8), # bit7:1:发送的消息，0：接收的消息
        ("chnname", c_int8 * 20), # 接收到这条消息的端口名
        ("frameName", c_int8 * 120),
        ("pototcol", Protocol)
    ]


#----------------------------------------------------

class TXMessageID(Union):
    _fields_ = [
        ("canid", CANID),
        ("flexrayid", FLEXRAYID),
        ("linid", LINID),
        ("msgid", c_uint32)
    ]


class TxDataMessage(Structure):
    _fields_ =[
        ("messageID", TXMessageID),
        ("dataLeng", c_uint16),
        ("data", c_char_p),
        ("option", OPTION)
    ]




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



class CanFdBaudrate(Enum):
    BAUDRATE_100000 = 100000 #100k
    BAUDRATE_125000 = 125000 #125k
    BAUDRATE_160000 = 160000 #160k
    BAUDRATE_200000 = 200000 #200k
    BAUDRATE_250000 = 250000 #250k
    BAUDRATE_400000 = 400000 #400k
    BAUDRATE_500000 = 500000 #500k
    BAUDRATE_800000 = 800000 #800k
    BAUDRATE_1000000 = 1000000 #1M
    BAUDRATE_1250000=1250000 #1.25M
    BAUDRATE_1600000=1600000 #1.6M
    BAUDRATE_2000000=2000000 #2M
    BAUDRATE_2500000=2500000 #2.5M
    BAUDRATE_4000000=4000000 #4M
    BAUDRATE_5000000=5000000 #5M





#  frsignal start  ****************************************************************
class spxl_fr_signal_Info(object):
    def __init__(self, name, description, defaultValue, valueRange, minPhyValue,
                 maxPhyValue, unit, factor, offset, transmitter, receivers):
        self.name = name
        self.description = description
        self.defaultValue = defaultValue
        self.valueRange = valueRange
        self.minPhyValue = minPhyValue
        self.maxPhyValue = maxPhyValue
        self.unit = unit
        self.factor = factor
        self.offset = offset
        self.transmitter = transmitter
        self.receivers = receivers


class spxl_fr_signal_Info_Struct(Structure):
    _fields_ = [
        ("name", c_char * 120),
        ("description", c_char * 500),
        ("defaultValue", c_double),
        ("valueRange", (c_char * 100) * 200),
        ("valueRangeNum", c_uint8),
        ("minPhyValue", c_double),
        ("maxPhyValue", c_double),
        ("unit", c_char * 80),
        ("factor", c_double),
        ("offset", c_double),
        ("transmitter", c_char * 80),
        ("receivers", (c_char * 30) * 80),
        ("receiversNum", c_uint8)
    ]


#  frmessage start ****************************************************
class spxl_fr_msg_Info(object):
    def __init__(self, slotId, baseCycle, cycleRepetition, cycleCounter, cycleTime,
                 isTimeTriggered, name, transmitter, receivers, signalsList):
        self.slotId = slotId
        self.baseCycle = baseCycle
        self.cycleRepetition = cycleRepetition
        self.cycleCounter = cycleCounter
        self.cycleTime = cycleTime
        self.isTimeTriggered = isTimeTriggered
        self.name = name
        self.transmitter = transmitter
        self.receivers = receivers
        self.signalsList = signalsList

class spxl_fr_msg_Info_Struct(Structure):
    _fields_ = [
        ("slotId", c_uint32),
        ("baseCycle", c_uint16),
        ("cycleRepetition", c_uint16),
        ("cycleCounter", c_uint16),
        ("cycleTime", c_uint32),
        ("isTimeTriggered", c_bool),
        ("name", c_char * 120),
        ("transmitter", c_char * 80),
        ("receivers", (c_char * 30) * 80),
        ("receiversNum", c_uint8),
        ("signalsList", spxl_fr_signal_Info_Struct * 500),
        ("signalsNum", c_uint8)
    ]

# CAN采样点定义
class SamplePoint(Structure):
    _fields_= [
        ("baudrate", c_uint64),
        ("sample", c_float),
        ("pro_seg", c_uint8), #0
        ("phase_seg1", c_uint8),
        ("phase_seg2", c_uint8),
        ("preDivider", c_uint8),#brp
        ("rJumpwidth", c_uint8)#sjw
    ]

class ChannelInfo(Structure):
    _fields_ = [
        ("portname", c_char * 20),
        ("protocol", Protocol),
        ("index", c_uint8)
    ]

class fr_ClusterParameters(Structure):
    _fields_ = [
        ("gColdstartAttempts",c_uint8),
        ("gdActionPointOffset",c_uint8),
        ("gdCASRxLowMax",c_uint8),
        ("gdDynamicSlotIdlePhase",c_uint8),
        ("gdMinislot",c_uint8),
        ("gdMinislotActionPointOffset",c_uint8),
        ("gdStaticSlot",c_uint16),
        ("gdSymbolWindow",c_uint8),
        ("gdTSSTransmitter",c_uint8),
        ("gdWakeupSymbolRxIdle",c_uint8),
        ("gdWakeupSymbolRxLow",c_uint8),
        ("gdWakeupSymbolRxWindow",c_uint16),
        ("gdWakeupSymbolTxIdle",c_uint8),
        ("gdWakeupSymbolTxLow",c_uint8),
        ("gListenNoise",c_uint8),
        ("gMaxWithoutClockCorrectionFatal",c_uint8),
        ("gMaxWithoutClockCorrectionPassive",c_uint8),
        ("gPayloadLengthStatic",c_uint8),
        ("gSyncNodeMax",c_uint8),
        ("gNetworkManagementVectorLength",c_uint8),
        ("gMacroPerCycle",c_uint16),
        ("gNumberOfMinislots",c_uint16),
        ("gNumberOfStaticSlots",c_uint16),
        ("gOffsetCorrectionStart",c_uint16),
        ("_Reserved", c_ubyte * 2),
    ]


class fr_NodeParameters(Structure):
    _fields_ = [
        ("pAllowHaltDueToClock",c_uint8),
        ("pAllowPassiveToActive",c_uint8),
        ("pdAcceptedStartupRange",c_uint16),
        ("pClusterDriftDamping",c_uint8),
        ("pDecodingCorrection",c_uint8),
        ("pDelayCompensation_A",c_uint8),
        ("pDelayCompensation_B",c_uint8),
        ("pdListenTimeout",c_uint32),
        ("pExternOffsetCorrection",c_uint8),
        ("pExternRateCorrection",c_uint8),
        ("pKeySlotId",c_uint16),
        ("pKeySlotUsedForStartup",c_uint8),
        ("pKeySlotUsedForSync",c_uint8),
        ("pLatestTx",c_uint16),
        ("pMacroInitialOffset_A",c_uint8),
        ("pMacroInitialOffset_B",c_uint8),
        ("pMicroInitialOffset_A",c_uint8),
        ("pMicroInitialOffset_B",c_uint8),
        ("pMicroPerCycle",c_uint32),
        ("pOffsetCorrectionOut",c_uint16),
        ("pRateCorrectionOut",c_uint16),
        ("pSingleSlotEnabled",c_uint8),
        ("pWakeupChannel",c_uint8),
        ("pWakeupPattern",c_uint8),
        ("pPayloadLengthDynMax",c_uint8),
        ("_HeaderCrcForKeySlot",c_uint16),
        ("_Reserved", c_ubyte * 2),
    ]


class Fr_ControllerParamit(Structure):
    _fields_ = [
        ("frClusterPara",fr_ClusterParameters),
        ("frNodePara",fr_NodeParameters)
    ]
    
class LinScheduleTableMsg(Structure):
    _fields_ = [
        ('id', LINID),
        ('data', c_char_p),
        ('dataLen', c_uint8),
        ('useUserCheckSum', c_uint8),
        ('UserCheckSum', c_uint8),
        ('delay', c_uint16),
    ]
    
class LinDiagScheduleRespData(Structure):
    _fields_ = [
        ('diagName', c_char_p),
        ('errorcode', emErrorCode),
        ('recvNRC78Times', c_uint8),
        ('respNad', c_uint8),
        ('respData', POINTER(c_uint8)),
        ('respDataLen', c_uint16),
        ('time', TIMESTAMP)
    ]
    
LinDiagScheduleRespCb = CFUNCTYPE(
    None,                                   # 无返回值（void）
    POINTER(LinDiagScheduleRespData) # 参数：LinDiagScheduleRespData*
)
    
class LinDiagScheduleTableMsg(Structure):
    _fields_ = [
        ("reqData", c_char_p),
        ("reqDataLen", c_uint8),
        ("useNad7f", c_uint8), # 是否使用0x7f作为NAD发送request
        ("maxSendReqTime", c_uint32), # ms，发送3C和数据最长等待时间
        ("needResp", c_uint8), # 是否需要接收回复
        ("recvRespDelay", c_uint16), # 是否需要接收回复
        ("maxRecvRespTime", c_uint32), # 是否需要接收回复
        ("maxTimeIfNRC78", c_uint32), # 是否需要接收回复
        ("delay", c_uint16), # 是否需要接收回复
        ("respCallBack", LinDiagScheduleRespCb), # 是否需要接收回复
    ]