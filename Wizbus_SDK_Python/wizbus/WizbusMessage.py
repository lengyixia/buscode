from ctypes import *
from enum import Enum
import ctypes
class Protocol(Enum):
    BusCAN = 0
    BusLIN = 1
    BusFLEXRAY = 2
    BusETHERNET = 3
    BusOTHER = 0xff

class MessageFilter(Structure):
    _fields_=[
        ("directionfilter",c_uint8),#0 : 只接收rx  1 : 只接收tx  2 : 都接收(tx+rx)
        ("filtertype",c_uint8),#0 : id段过滤work  1 : mask段过滤 2 : id列表过滤
        ("filtermode",c_uint8),#0 : white名单 1 : black名单
        ("protocol", c_uint8),#0: can/canfd都接收 1: 只接收can  2: 只接受canfd
        ("idList",POINTER(c_uint32)),
        ("idLeng",c_uint32),
        ("reserve",c_uint32 * 4)
    ]


class FLEXRAYID(Structure):
    _fields_ = [
        ("slotid", c_uint32,11),
        ("reserve", c_uint32,5),
        ("offset", c_uint32,8),
        ("repetition", c_uint32,8)
    ]

class LINID(Structure):
    _fields_ = [
        ("linid", c_uint32,8),
        ("reserved", c_uint32,24)
    ]

class CANID(Structure):
    _fields_ = [
        ("canid", c_uint32)
    ]

class Tsp(Structure):
    _fields_ = [
        ("time_t", c_uint32),
        ("millisecond", c_uint16),
        ("microsecond", c_uint16),
    ]

class TIMESTAMP(Union):
    _fields_ = [
        ("TSP",Tsp),
        ("alltime", c_uint64)
    ]

class CanMsgOption(Structure):
    _fields_ = [
        ("isCanFd", c_uint8), # bit7:0:std,1:canfd    bit6:是否使用brs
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
        ("LinOption",LinMsgOption ),
        ("FrOption",FlexrayMsgOption)

    ]


class RxMessageID(Union):
            _fields_ = [
                ("canid", CANID),
                ("flexrayid", FLEXRAYID),
                ("linid", LINID),
                ("msgid",c_uint32)
                    ]

class emModuleName(Enum):
        CAN_ERR_ID = 0,
        CANFD_ERR_ID = 1,
        ISO15765_ERR_ID = 2,
        LIN_ERR_ID = 3,
        ETH_ERR_ID = 4,
        FR_ERR_ID = 5,
        UPGRADE_ERR_ID = 6,
        CONFIG_ERR_ID = 7,
        HOST_RX_ERR_ID = 8,
        HOST_TX_ERR_ID = 9,
        APP_MEM_ERR_ID = 10

class emErrorCode(Enum):
        WB_SUCCESS = 0x00,
        WB_FAIL = 0x01,
        WB_FRAME_LEN_TOO_LONG = 0x02,
        WB_FRAME_LEN_TOO_SMALL = 0x03,
        WB_FRAME_WRONG_FORMAT = 0x05,
        WB_FRAME_WRONG_SEQ_NUM = 0x06,
        WB_FRAME_WRONG_PRO_VER = 0x07,
        WB_FRAME_WRONG_PRO_ID = 0x08,
        GET_MSG_128_NULL = 0x09,
        GET_MSG_512_NULL = 0x0A,
        GET_MSG_4096_NULL = 0x0B,
        GET_MSG_CFG_NULL = 0x0C,
        WB_QUEUE_FULL = 0x0D,
        HOST_TX_QUEUE_FULL = 0x0E,
        HOST_RX_QUEUE_FULL = 0x0F,
        WB_HOST_TX_SW_BUF_FULL = 0x10,
        MSG_WRONG_BUF_TYPE = 0x11,
        MSG_WRONG_OFFSET = 0x12,
        APP_MEM_PUT_PTR_NULL = 0x13,
        APP_MEM_PUT_WRONG_SIZE = 0x14,
        CHANNEL_USB_IS_DISABLE = 0x15,
        CHANNEL_LWIP_IS_DISABLE = 0x16,
        PARAM_PTR_NULL = 0x17,
        USER_CONFIG_SIZE_TOO_BIG = 0x18,
        CAN_TX_FIFO_NO_ROOM = 0x19,
        CAN_TX_AFTER_QUEUE_FULL = 0x1A,
        CAN_SEND_FIFO_FAIL = 0x1B,
        CAN_WRONG_LEN = 0x1C,
        CAN_WRONG_CAN_ID = 0x1D,
        CAN_TX_AFTER_QUEUE_GET_MSG_NULL = 0x1E,
        CAN_SEND_HOST_TX_DATA_QUEUE_ERR = 0x1F,
        CAN_WRONG_BAUDRATE_ERROR = 0x20,
        CAN_WRONG_SAMPLEPOINT_ERROR = 0x21,
        CAN_ACK_ERR = 0x22,
        CAN_BIT0_ERR = 0x23,
        CAN_STUFF_ERR = 0x24,
        CAN_FORM_ERR = 0x25,
        CAN_CRC_ERR = 0x26



class tagErrorCode(Structure):
    _fields_ = [
        ("errCode", c_uint8),
        ("moduleName", c_uint8)
    ]

# class errCode(Structure):
#     _fields_ = [
#         ("codeNumber", c_uint8),
#         ("moduleName", c_uint8)
#     ]

# class tagErrCode(Union):
#     _fields_ = [
#         ("errCode", errCode),
#         ("errCodeRaw", c_uint16)
#     ]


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
        ("pototcol", c_uint8)
    ]


#----------------------------------------------------

class TXMessageID(Union):
    _fields_ = [
        ("canid", CANID),
        ("flexrayid", FLEXRAYID),
        ("linid", LINID),
        ("msgid",c_uint32)
    ]


class TxDataMessage(Structure):
    _fields_ =[
        ("messageID", TXMessageID),
        ("dataLeng", c_uint16),
        ("data", c_char_p),
        ("option",OPTION)
    ]




class CanBaudrate(Enum):
    BAUDRATE_100000 = 100000 #100k
    BAUDRATE_125000 = 125000 #125k
    BAUDRATE_160000 = 160000 #160k
    BAUDRATE_200000 = 200000 #200k
    BAUDRATE_250000 = 250000 #250k
    BAUDRATE_400000 = 400000 #400k
    BAUDRATE_500000 = 500000 #500k
    BAUDRATE_800000 = 800000 #800k
    BAUDRATE_1000000 = 1000000 #1M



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


class SamplePoint(Structure):
    _fields_= [
        ("baudrate",c_uint64),
        ("sample",c_float),
        ("pro_seg",c_uint8), #0
        ("phase_seg1",c_uint8),
        ("phase_seg2",c_uint8),
        ("preDivider",c_uint8),#brp
        ("rJumpwidth",c_uint8)#sjw
    ]


class ChannelInfo(Structure):
    _fields_ = [
        ("portname",c_char * 20),
        ("protocol",c_uint8),
        ("index",c_uint8)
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