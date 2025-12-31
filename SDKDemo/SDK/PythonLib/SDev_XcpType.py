from ctypes import *
from enum import Enum
from enum import IntEnum

c_int8_metaclass = type(c_int8)

class EnumMeta(c_int8_metaclass):
    def __new__(cls, name, bases, attrs):
        value_to_name = {}
        for attr_name, attr_value in attrs.items():
            if isinstance(attr_value, int):
                value_to_name[attr_value] = attr_name
        attrs['_value_to_name'] = value_to_name
        return super().__new__(cls, name, bases, attrs)
    def enumName(cls, value):
        return cls._value_to_name.get(value)

class XcpFrameLen(Structure):
    _fields_=[
        ("maxCtoLen", c_uint8),  # 0X8-0XFF
        ("maxDtoLen", c_uint16), # 0X8-0XFFFF
        ("maxStimLen", c_uint16) # 0X8-0XFFFF
    ]
    maxCtoLen: c_uint8
    maxDtoLen: c_uint16
    maxStimLen: c_uint16

class ConnectMode(Enum):
    Normal      = 0
    UserDeinfed = 1

class TransferType(c_int8):
    CAN     = 0
    USB     = 1
    TCPIP   = 2
    UDP     = 3
    FLEXRAY = 4
    UNKNOWN = 127

class SessionState(Structure):
    _fields_ = [
        ("storeCalReq", c_int8, 1),  
        ("reserve1", c_int8, 1),     
        ("storeDaqReq", c_int8, 1),  
        ("clearDaqReq", c_int8, 1),  
        ("reserve2", c_int8, 2),     
        ("daqRunning", c_int8, 1),  
        ("resume", c_int8, 1)       
    ]
    storeCalReq: c_int8
    reserve1: c_int8
    storeDaqReq: c_int8
    clearDaqReq: c_int8
    reserve2: c_int8
    daqRunning: c_int8
    resume: c_int8

class ProtectionState(Structure):
    _fields_ = [
        ("CalPage", c_int8, 1),  
        ("reserve1", c_int8, 1),     
        ("daq", c_int8, 1),  
        ("stim", c_int8, 1),  
        ("pgm", c_int8, 1),     
        ("reserve2", c_int8, 3) 
    ]
    CalPage: c_int8
    reserve1: c_int8
    daq: c_int8
    stim: c_int8
    pgm: c_int8
    reserve2: c_int8
    
class UnlockLevel(Enum):
    Unlock_Calibration = 0x1
    Unlock_Daq = 0x4
    Unlock_Stim = 0x8
    Unlock_Program = 0x10

class SlaveStatus(Structure):
    _fields_=[
        ("respNumber", c_uint8),
        ("sessState", SessionState),
        ("ptnStated", ProtectionState),
        ("stateNumber", c_uint8),
        ("sessionId", c_uint8 * 2)
    ]
    respNumber: c_uint8
    sessState: SessionState
    ptnStated: ProtectionState
    stateNumber: c_uint8
    sessionId: c_uint8 * 2

class MsgLevel(Enum):
    Info     = 0
    Warning  = 1
    Error    = 2

class XcpAg(Enum):
    XCP_BYTE        = 1
    XCP_WORD        = 2
    XCP_DWORD       = 4
    XCP_INVALID_AG  = 0xff

class ElementsType(c_int8, metaclass = EnumMeta):
    E_UNKOWN_TYPE  = 0
    E_CHAR         = 1
    E_UCHAR        = 2
    E_WORD         = 3
    E_SHORT        = E_WORD
    E_UWORD        = 4
    E_USHORT       = E_UWORD
    E_DWORD        = 5
    E_INT          = E_DWORD
    E_UDWORD       = 6
    E_UINT         = E_UDWORD
    E_FLOAT        = 7
    E_LONGLONG     = 8
    E_DOUBLE       = 9

class UnionData(Union):
    _fields_=[
        ("chData", c_int8),
        ("uchData", c_uint8),
        ("shData", c_int16),
        ("ushData", c_uint16),
        ("inData", c_int32),
        ("uinData", c_uint32),
        ("flData", c_float),
        ("llData", c_int64),
        ("ullData", c_uint64),
        ("dbData", c_double),
        ("rawData", c_uint8 * 8),
    ]
    chData: c_int8
    uchData: c_uint8
    shData: c_int16
    ushData: c_uint16
    inData: c_int32
    uinData: c_uint32
    flData: c_float
    llData: c_int64
    ullData: c_uint64
    dbData: c_double
    rawData: c_uint8 * 8

class XcpElements(Structure):
    _fields_=[
        ("elementType", ElementsType),
        ("Data", UnionData),
    ]
    elementType: ElementsType
    Data: UnionData

    def getTypeLen(self):
        return XcpElements.getsTypeLen(self.elementType.value)
    
    def fillTypeByLen(self, len: int):
        if len == 1:
            self.elementType = ElementsType.E_UCHAR
        elif len == 2:
            self.elementType = ElementsType.E_UWORD
        elif len == 4:
            self.elementType = ElementsType.E_UDWORD
        elif len == 8:
            self.elementType = ElementsType.E_LONGLONG
        else:
            self.elementType = ElementsType.E_UNKOWN_TYPE

    def Myvalue(self):
        if self.elementType.value == ElementsType.E_CHAR:
            return self.Data.chData
        elif self.elementType.value == ElementsType.E_UCHAR:
            return self.Data.uchData
        elif self.elementType.value == ElementsType.E_WORD:
            return self.Data.shData
        elif self.elementType.value == ElementsType.E_USHORT:
            return self.Data.ushData
        elif self.elementType.value == ElementsType.E_DWORD:
            return self.Data.inData
        elif self.elementType.value == ElementsType.E_UDWORD:
            return self.Data.uinData
        elif self.elementType.value == ElementsType.E_FLOAT:
            return self.Data.flData
        elif self.elementType.value == ElementsType.E_LONGLONG:
            return self.Data.llData
        elif self.elementType.value == ElementsType.E_DOUBLE:
            return self.Data.dbData
        else:
            return 0
        
    def setValuee(self, type: ElementsType, val: c_double):
        self.elementType = type
        print(type.value)
        if type.value == ElementsType.E_CHAR:
            self.Data.chData = c_int8(val)
        elif type.value == ElementsType.E_UCHAR:
            self.Data.uchData = c_uint8(val)
        elif type.value == ElementsType.E_WORD:
            self.Data.shData = c_int16(val)
        elif type.value == ElementsType.E_USHORT:
            self.Data.ushData = c_uint16(val)
        elif type.value == ElementsType.E_DWORD:
            self.Data.inData = c_int32(val)
        elif type.value == ElementsType.E_UDWORD:
            self.Data.uinData = c_uint32(val)
        elif type.value == ElementsType.E_FLOAT:
            self.Data.flData = c_float(val)
        elif type.value == ElementsType.E_LONGLONG:
            self.Data.llData = c_int64(val)
        elif type.value == ElementsType.E_DOUBLE:
            self.Data.dbData = c_double(val)
    
    def setValue(self, value: c_double):
        self.setValuee(self.elementType, value)
        
    @staticmethod
    def getsTypeLen(type: ElementsType):
        if type == ElementsType.E_CHAR or type == ElementsType.E_UCHAR:
            return 1
        elif type == ElementsType.E_WORD or type == ElementsType.E_USHORT:
            return 2
        elif type == ElementsType.E_DWORD or type == ElementsType.E_UDWORD or type == ElementsType.E_FLOAT:
            return 4
        elif type == ElementsType.E_LONGLONG or type == ElementsType.E_DOUBLE:
            return 8
        else:
            return 0
        
class DaqMeasuredValue(Structure):
    _fields_=[
        ("chnName", c_int8 * 64),
        ("time", c_uint64),
        ("value", XcpElements),
        ('daqChannel', c_int)
    ]
    chnName: c_int8 * 64
    time: c_uint64
    value: XcpElements
    daqChannel: c_int

class DaqConfigBit(Structure):
    _fields_=[
        ("DAQ_CONFIG_TYPE", c_uint8, 1),
        ("PRESCALER_SUPPORTED", c_uint8, 1),
        ("RESUME_SUPPORTED", c_uint8, 1),
        ("BIT_STIM_SUPPORTED", c_uint8, 1),
        ("TIMESTAMP_SUPPORTED", c_uint8, 1),
        ("PID_OFF_SUPPORTED", c_uint8, 1),
        ("OVERLOAD_MSB", c_uint8, 1),
        ("OVERLOAD_EVENT", c_uint8, 1)
    ]
    DAQ_CONFIG_TYPE: c_uint8
    PRESCALER_SUPPORTED: c_uint8
    RESUME_SUPPORTED: c_uint8
    BIT_STIM_SUPPORTED: c_uint8
    TIMESTAMP_SUPPORTED: c_uint8
    PID_OFF_SUPPORTED: c_uint8
    OVERLOAD_MSB: c_uint8
    OVERLOAD_EVENT: c_uint8

class DaqConfig(Union):
    _fields_=[
        ("daqConfigBit", DaqConfigBit),
        ("daqConfigChar", c_uint8)
    ]
    daqConfigBit: DaqConfigBit
    daqConfigChar: c_uint8

class DaqKeyByteBits(Structure):
    _fields_=[
        ("Optimisation_Type", c_uint8, 4),
        ("Address_Extension_ODT", c_uint8, 1),
        ("Address_Extension_DAQ", c_uint8, 1),
        ("Identification_Field_Type", c_uint8, 2)
    ]
    Optimisation_Type: c_uint8
    Address_Extension_ODT: c_uint8
    Address_Extension_DAQ: c_uint8
    Identification_Field_Type: c_uint8

class DaqKeyByte(Union):
    _fields_=[
        ("daqKeyByteBits", DaqKeyByteBits),
        ("daqKeyByteChar", c_uint8)
    ]
    daqKeyByteBits: DaqKeyByteBits
    daqKeyByteChar: c_uint8

class DaqProcessInfo(Structure):
    _fields_=[
        ("PacketId", c_uint8),
        ("daqConfig", DaqConfig),
        ("maxDaqNum", c_uint16),
        ("maxEventChn", c_uint16),
        ("minDaqNum", c_uint8),
        ("daqKeyByte", DaqKeyByte)
    ]
    PacketId: c_uint8
    daqConfig: DaqConfig
    maxDaqNum: c_uint16
    maxEventChn: c_uint16
    minDaqNum: c_uint8
    daqKeyByte: DaqKeyByte
    def __init__(self, packetId = 0x00):
        super().__init__()
        self.PacketId = packetId

class TimestampModeBit(Structure):
    _fields_=[
        ("timestampSize", c_uint8, 3),
        ("timestampFixed", c_uint8, 1),
        ("timestampUnit", c_uint8, 4)
    ]
    timestampSize: c_uint8
    timestampFixed: c_uint8
    timestampUnit: c_uint8

class TimeStampMode(Union):
    _fields_=[
        ("timestampModeBit", TimestampModeBit),
        ("timestampModeByte", c_uint8)
    ]
    timestampModeBit: TimestampModeBit
    timestampModeByte: c_uint8

class DaqResulutionInfo(Structure):
    _fields_=[
        ("PacketId", c_uint8),
        ("GRANULARITY_ODT_ENTRY_SIZE_DAQ", c_uint8),
        ("MAX_ODT_ENTRY_SIZE_DAQ", c_uint8),
        ("GRANULARITY_ODT_ENTRY_SIZE_STIM", c_uint8),
        ("MAX_ODT_ENTRY_SIZE_STIM", c_uint8),
        ("TIMESTAMP_MODE", TimeStampMode),
        ("TIMESTAMP_TICKS", c_uint16)
    ]
    PacketId: c_uint8
    GRANULARITY_ODT_ENTRY_SIZE_DAQ: c_uint8
    MAX_ODT_ENTRY_SIZE_DAQ: c_uint8
    GRANULARITY_ODT_ENTRY_SIZE_STIM: c_uint8
    MAX_ODT_ENTRY_SIZE_STIM: c_uint8
    TIMESTAMP_MODE: TimeStampMode
    TIMESTAMP_TICKS: c_uint16
    def __init__(self, packetId = 0x00):
        super().__init__()
        self.PacketId = packetId

class CurrentModeBit(Structure):
    _fields_=[
        ("SELECTED", c_uint8, 1),
        ("DIRECTION", c_uint8, 1),
        ("reserved", c_uint8, 1),
        ("DTO_CTR", c_uint8, 1),
        ("TIMESTAMP", c_uint8, 1),
        ("PID_OFF", c_uint8, 1),
        ("RUNNING", c_uint8, 1),
        ("RESUME", c_uint8, 1)
    ]
    SELECTED: c_uint8
    DIRECTION: c_uint8
    reserved: c_uint8
    DTO_CTR: c_uint8
    TIMESTAMP: c_uint8
    PID_OFF: c_uint8
    RUNNING: c_uint8
    RESUME: c_uint8

class CurrentMode(Union):
    _fields_=[
        ("currentModeBit", CurrentModeBit),
        ("currentModeByte", c_uint8)
    ]
    currentModeBit: CurrentModeBit
    currentModeByte: c_uint8
        
class DaqlistMode(Structure):
    _fields_=[
        ("PacketId", c_uint8),
        ("currentMode", CurrentMode),
        ("reserved", c_uint16 * 2),
        ("currentEventChnNumber", c_uint16),
        ("CurrentPrescaler", c_uint8),
        ("CurrentPriority", c_uint8)
    ]
    PacketId: c_uint8
    currentMode: CurrentMode
    reserved: c_uint16 * 2
    currentEventChnNumber: c_uint16
    CurrentPrescaler: c_uint8
    CurrentPriority: c_uint8

class DaqListPropertyBit(Structure):
    _fields_=[
        ("PREDEFINED", c_uint8, 1),
        ("EVENT_FIXED", c_uint8, 1),
        ("DAQ", c_uint8, 1),
        ("STIM", c_uint8, 1),
        ("RESERVED", c_uint8, 4)
    ]
    PREDEFINED: c_uint8
    EVENT_FIXED: c_uint8
    DAQ: c_uint8
    STIM: c_uint8
    RESERVED: c_uint8

class DaqListProperty(Union):
    _fields_=[
        ("daqListPropertyBit", DaqListPropertyBit),
        ("daqListPropertyByte", c_uint8)
    ]
    daqListPropertyBit: DaqListPropertyBit
    daqListPropertyByte: c_uint8

class DaqlistInfo(Structure):
    _fields_=[
        ("PacketId", c_uint8),
        ("daqListProperty", DaqListProperty),
        ("maxOdt", c_uint8),
        ("maxOdtEntries", c_uint8),
        ("FIXED_EVENT", c_uint16)
    ]
    PacketId: c_uint8
    daqListProperty: DaqListProperty
    maxOdt: c_uint8
    maxOdtEntries: c_uint8
    FIXED_EVENT: c_uint16

class CalibrationValueType(c_int8, metaclass = EnumMeta):
    ASCII      = 0 
    CURVE      = 1
    MAP        = 2
    CUBOID     = 3
    CUBE_4     = 4
    CUBE_5     = 5
    VAL_BLK    = 6
    VALUE      = 7
    OtherType  = 127

class MapAxis(Structure):
    _fields_=[
        ("row", c_uint8),
        ("colunm", c_uint8)
    ]
    row: c_uint8
    colunm: c_uint8

class VValueNumber(Union):
    _fields_=[
        ("CurveNumber", c_uint16),
        ("ValueBlkNumber", c_uint16),
        ("mapAxis", MapAxis)
    ]
    CurveNumber: c_uint16
    ValueBlkNumber: c_uint16
    mapAxis: MapAxis

class CalibrationValueDimention(Structure):
    _fields_=[
        ("type", CalibrationValueType),
        ("ValueNumber", VValueNumber)
    ]
    type: CalibrationValueType
    ValueNumber: VValueNumber

class Direction(c_int8):
    daq     = 0
    stim    = 1
    daqstim = 2

class DaqEventChannelInfo(Structure):
    _fields_=[
        ("name", POINTER(c_int8)),
        ("shortName", POINTER(c_int8)),
        ("channelNumber", c_uint8),
        ("direction", Direction),
        ("maxDaqList", c_uint8),
        ("cycle", c_uint32),
        ("cycleUnit", POINTER(c_int8)),
        ("m_priority", c_uint8)
    ]
    name: POINTER(c_int8)
    shortName: POINTER(c_int8)
    channelNumber: c_uint8
    direction: Direction
    maxDaqList: c_uint8
    cycle: c_uint32
    cycleUnit: POINTER(c_int8)
    m_priority: c_uint8

class CharactorInfo(Structure):
    _fields_=[
        ("name", c_char * 128),
        ("elementType", CalibrationValueType),
        ("address", c_uint32),
        ("extAddress", c_uint8),
        ("unit", c_char * 16),
        ("upLimit", c_double),
        ("lowLimit", c_double),
        ("byteOrder", c_bool),
        ("valueType", ElementsType)
    ]   
    name: c_char * 128
    elementType: CalibrationValueType
    address: c_uint32
    extAddress: c_uint8
    unit: c_char * 16
    upLimit: c_double
    lowLimit: c_double
    byteOrder: c_bool
    valueType: ElementsType
    
class MeasuredInfo(Structure):
    _fields_=[
        ("name", c_char * 128),
        ("address", c_uint32),
        ("extAddress", c_uint8),
        ("unit", c_char * 16),
        ("upLimit", c_double),
        ("lowLimit", c_double),
        ("byteOrder", c_bool),
        ("valueType", ElementsType),
        ("arraySize", c_uint32)
    ]   
    def __init__(self):
        self.arraySize = 1
    name: c_char * 128
    address: c_uint32
    extAddress: c_uint8
    unit: c_char * 16
    upLimit: c_double
    lowLimit: c_double
    byteOrder: c_bool
    valueType: ElementsType
    arraySize: c_uint32

class DaqId(Structure):
    _fields_=[
        ("channel", c_uint8),
        ("id", c_uint32)
    ]  
    channel: c_uint8
    id: c_uint32
    
class CanCommBaudrate(Structure):
    _fields_=[
        ("abitBaudrate", c_int),
        ("abitSamplePoint", c_float),
        ("dbitBaudrate", c_int),
        ("dbitSamplePoint", c_float)
    ]  
    abitBaudrate: c_int
    abitSamplePoint: c_float
    dbitBaudrate: c_int
    dbitSamplePoint: c_float

class EcuParamit(Structure):
    _fields_=[
        ("broadCastCanId", c_uint32),
        ("masterCanId", c_uint32),
        ("slaveCanId", c_uint32),
        ("maxDlc", c_uint8),
        ('maxDlcRequired', c_uint8),
        ('paddingData', c_uint8),
        ('reserved', c_uint8),
        ("daqIds", DaqId * 8),
        ("daqIdNum", c_uint8),
        ("canCommBaudrate", CanCommBaudrate),
        ("daqProcessInfo", DaqProcessInfo),
        ("daqResulutionInfo", DaqResulutionInfo)
    ]  
    broadCastCanId: c_uint32
    masterCanId: c_uint32
    slaveCanId: c_uint32
    maxDlc: c_uint8
    maxDlcRequired: c_uint8
    paddingData: c_uint8
    reserved: c_uint8
    daqIds: DaqId * 8
    daqIdNum: c_uint8
    canCommBaudrate: CanCommBaudrate
    daqProcessInfo: DaqProcessInfo
    daqResulutionInfo: DaqResulutionInfo

class CanOption(Structure):
    _fields_=[
        ("chnName", c_char * 64),
        ("isCanfd", c_bool),
        ("txUseBrs", c_bool),
        ("txId", c_uint32),
        ("rxId", c_uint32),
        ("daqId", DaqId * 8),
        ("daqIdNumber", c_uint8),
        ("maxDLC", c_uint8),
        ("requiredMaxDLC", c_bool),
        ('paddingData', c_char)
    ]  
    chnName: c_char * 64
    isCanfd: c_bool
    txUseBrs: c_bool
    txId: c_uint32
    rxId: c_uint32
    daqId: DaqId * 8
    daqIdNumber: c_uint8
    maxDLC: c_uint8
    requiredMaxDLC: c_bool
    paddingData: c_char
    
class EthOption(Structure):
    _fields_=[
        ("hostAddress", c_char),
        ("txId", c_int),
        ("rxId", c_int),
        ("daqId", c_int * 255),
        ("daqIdNumber", c_uint8)
    ]  
    hostAddress: c_char
    txId: c_int
    rxId: c_int
    daqId: c_int * 255
    daqIdNumber: c_uint8

class TTransferOption(Union):
    _fields_=[
        ("canOp", CanOption),
        ("ethOp", EthOption)
    ]  
    canOp: CanOption
    ethOp: EthOption
    
class TransferParamit(Structure):
    _fields_=[
        ("type", TransferType),
        ("TransferOption", TTransferOption)
    ] 
    type: TransferType
    TransferOption: TTransferOption
    def __init__(self, type = TransferType.UNKNOWN):
        super().__init__()
        self.type = type

class ECU_ACCESS_TYPE(c_int8, metaclass = EnumMeta):
    ECU_ACCESS_NOT_ALLOWED = 0
    ECU_ACCESS_WITHOUT_XCP_ONLY = 1
    ECU_ACCESS_WITH_XCP_ONLY = 2
    ECU_ACCESS_DONT_CARE = 3

class XCP_READ_ACCESS_TYPE(c_int8, metaclass = EnumMeta):
    XCP_READ_ACCESS_NOT_ALLOWED = 0
    XCP_READ_ACCESS_WITHOUT_ECU_ONLY = 1
    XCP_READ_ACCESS_WITH_ECU_ONLY = 2
    XCP_READ_ACCESS_DONT_CARE = 3

class XCP_WRITE_ACCESS_TYPE(c_int8, metaclass = EnumMeta):
    XCP_WRITE_ACCESS_NOT_ALLOWED = 0
    XCP_WRITE_ACCESS_WITHOUT_ECU_ONLY = 1
    XCP_WRITE_ACCESS_WITH_ECU_ONLY = 2
    XCP_WRITE_ACCESS_DONT_CARE = 3

class XcpPage(Structure):
    _fields_=[
        ("pageNumber", c_uint8),
        ("ecuAcessType", ECU_ACCESS_TYPE),
        ("xcpReadAccessType", XCP_READ_ACCESS_TYPE),
        ("xcpWriteAccessType", XCP_WRITE_ACCESS_TYPE),
    ]
    pageNumber: c_uint8
    ecuAcessType: ECU_ACCESS_TYPE
    xcpReadAccessType: XCP_READ_ACCESS_TYPE
    xcpWriteAccessType: XCP_WRITE_ACCESS_TYPE

MaxPageInOneSeg = 255

class XcpSegment(Structure):
    _fields_=[
        ("segmentNumber", c_uint8),
        ("pages", XcpPage * MaxPageInOneSeg),
        ("realPageNum", c_uint8)
    ]
    segmentNumber: c_uint8
    pages: XcpPage * MaxPageInOneSeg
    realPageNum: c_uint8
    
class DaqMeasureState(c_int8, metaclass = EnumMeta):
    DaqMeasuredNotStart = 0
    DaqMeasuredRuning = 1
    DaqMeasuredRecvOverTime = 2

dbOpFunctionType = CFUNCTYPE(None, c_int, c_char_p)
CanPortInfoFunction = CFUNCTYPE(None, c_char_p)


class RESULT(Enum):
    XCP_SUCCESS                            = 0
    XCP_OpenPortFail                       = -1
    XCP_SendCmdFail                        = -2
    XCP_RespOverTime                       = -3
    XCP_DevErrorOccored                    = -4
    XCP_ConnectFail                        = -5
    XCP_DevExeFail                         = -6
    XCP_SeedKeyDLLNotLoaded                = -7
    XCP_CalKeyFail                         = -8
    XCP_UNLOCK_FAIL                        = -9
    XCP_RESP_DATA_ANALYSIS_FAIL            = -10
    XCP_BLOCK_DOWNLOAD_FAIL                = -11
    XCP_VALUE_TYPE_NOT_SUPPORT             = -12
    XCP_PARAMIT_ERROR                      = -13
    XCP_DEVICE_NOT_SUPPORT                 = -14
    XCP_NEED_MORE_SPACE                    = -15
    XCP_TRANSFER_NOT_SUPPORT               = -16
    XCP_GET_VALUE_SIZE_ERROR               = -17
    XCP_ARRAY_INDEX_OVER_RANGE             = -18
    XCP_INVALID_HANDLE                     = -19
    XCP_SINGLE_BUFFER_NOT_ENABLED          = -20
    XCP_READ_OVERTIME                      = -21
    XCP_WIZBUS_NOT_SUPPORT                 = -22
    XCP_BUS_NOT_SUPPORT                    = -23
    XCP_UNLOCK_DAQ_FAIL                    = -24
    XCP_UNLOCK_CAL_FAIL                    = -24
    XCP_GET_SEED_FAIL                      = -25
    CHANNEL_HAS_CONFIGED_STIM              = -26
    CHANNEL_HAS_CONFIGED_DAQ               = -27
    CHANNEL_NOT_CONFIGED_STIM              = -28
    STIM_ELEMENT_NOT_CONFIGURED            = -29
    XCP_ERROR_UNKNOWN                      = -127
    
    # A2L相关
    Failed                                 = 1
    InvalidInput                           = 2
    NullPtr                                = 3
    NotExist                               = 4
    OpenFileFailed                         = 5
    HasMultiEcu                            = 6