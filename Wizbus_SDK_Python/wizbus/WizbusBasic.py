import ctypes
import enum
import time


class CANID(ctypes.Structure):
    _fields_ = [
        ("canid", ctypes.c_uint32)
    ]

class BusType(enum.Enum):
    BusCAN = 0
    BusLIN = 1
    BusFLEXRAY = 2
    BusETHERNET = 3
    BusOTHER = 0xff

class LINID(ctypes.Structure):
    _fields_ = [
        ("linid", ctypes.c_uint32,8),
        ("reserved", ctypes.c_uint32,24)
    ]

class FLEXRAYID(ctypes.Structure):
    _fields_ = [
        ("reserved", ctypes.c_uint32,11),
        ("slotid", ctypes.c_uint32,5),
        ("repetition", ctypes.c_uint32,8),
        ("offset", ctypes.c_uint32,8)
    ]

class MsgID(ctypes.Union):
    _fields_ = [
        ("canid", CANID),
        ("flexrayid", FLEXRAYID),
        ("linid", LINID),
        ("msgid",ctypes.c_uint32)
    ]

class TimeStamp(ctypes.Structure):
    _fields_ = [
        ("utcTime", ctypes.c_uint32),
        ("ms", ctypes.c_uint16),
        ("us", ctypes.c_uint16),
    ]

class TSP(ctypes.Union):
    _fields_ = [
        ("timeStamp",TimeStamp),
        ("time", ctypes.c_uint64)
    ]

class CanMsgOption(ctypes.Structure):
    _fields_ = [
        # bit7=0：canstd;=1:CANFD,bit6=1:brs;=0:no brs
        ("option", ctypes.c_uint8),
        # keep 0, not used
        ("frameType", ctypes.c_uint8)
    ]

class LinMsgOption(ctypes.Structure):
    _fields_ = [
        # bit0: 1:auto cal checksum
        ("option", ctypes.c_uint8),
        ("reserved", ctypes.c_uint8)
    ]

class FlexrayMsgOption(ctypes.Structure):
    _fields_ = [
        ("frOption", ctypes.c_uint8),
        ("cycleCount", ctypes.c_uint8)
    ]

class MsgOption(ctypes.Union):
    _fields_ = [
        ("CanOption", CanMsgOption),
        ("LinOption",LinMsgOption ),
        ("FrOption",FlexrayMsgOption)
    ]

class emModuleName(enum.Enum):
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

class emErrorCode(enum.Enum):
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

class ErrorCode(ctypes.Structure):
    _fields_ = [
        ("moduleName",ctypes.c_uint8),
        ("errCode",ctypes.c_uint8)
    ]

class tagErrorCode(ctypes.Union):
    _fields_ = [
        ("code",ErrorCode),
        ("codeRaw",ctypes.c_uint16)
    ]

class RxMsg(ctypes.Structure):
    _fields_ = [
        ("msgId",MsgID),
        ("dataLen",ctypes.c_uint16),
        ("data",ctypes.c_uint8 * 256),
        ("errCode",ErrorCode),
        ("timeStamp",TSP),
        ("msgOption",MsgOption),
        ("isTx",ctypes.c_uint8),
        ("chnName",ctypes.c_uint8 * 20),
        ("frameName",ctypes.c_uint8 * 120),
        ("protocol",ctypes.c_uint8)
    ]

class TxMsg(ctypes.Structure):
    _fields_ = [
        ("msgId",MsgID),
        ("dataLen",ctypes.c_uint16),
        ("data",ctypes.c_char_p),
        ("msgOption",MsgOption)
    ]

class CanBaudrate(enum.Enum):
    BAUDRATE_100000 = 100000 #100k
    BAUDRATE_125000 = 125000 #125k
    BAUDRATE_160000 = 160000 #160k
    BAUDRATE_200000 = 200000#200k
    BAUDRATE_250000 = 250000#250k
    BAUDRATE_400000 = 400000 #400k
    BAUDRATE_500000 = 500000 #500k
    BAUDRATE_800000 = 800000#800k
    BAUDRATE_1000000 = 1000000 #1M



class CanFdBaudrate(enum.Enum):
    BAUDRATE_1250000=1250000#1.25M
    BAUDRATE_1600000=1600000#1.6M
    BAUDRATE_2000000=2000000#2M
    BAUDRATE_2500000=2500000#2.5M
    BAUDRATE_4000000=4000000#4M
    BAUDRATE_5000000=5000000#5M

class SamplePoint(ctypes.Structure):
    _fields_ = [
        ("baudrate",ctypes.c_uint64),
        ("sample",ctypes.c_float),
        ("pro_seg",ctypes.c_uint8),
        ("phase_seg1",ctypes.c_uint8),
        ("phase_seg2",ctypes.c_uint8),
        ("preDivider",ctypes.c_uint8),
        ("rJumpwidth",ctypes.c_uint8)
    ]

class MsgFilter(ctypes.Structure):
    _fields_ = [
        ("direction",ctypes.c_uint8),
        ("filterType",ctypes.c_uint8),
        ("filterMode",ctypes.c_uint8),
        ("protocol",ctypes.c_uint8),
        ("msgIdList",ctypes.c_char_p),
        ("msgIdLen",ctypes.c_uint32),
        ("reserved",ctypes.c_uint32 * 4)
    ]

class RESULT(enum.Enum):
    SUCCESS = 0,
    NO_PORT_FOUND = -1,
    PORT_NOT_OPEN = -2,
    NO_DEVICE_FOUND = -3,
    IENGINE_CONNECT_FAIL = -4,
    NO_MESSAGE_RECIEVED = -5,
    DEVICE_NOT_SUPORT = -6,

    ERR_OPERATE_NOT_MATCH_PROTOCOL = -100,
    ERR_FUNCTION_WRONG_PARAMIT = -101,
    ERR_NO_ENOUGH_SPACE = -102,
    ERR_NO_ENOUGH_MEMORY = -103,
    ERR_DEVICE_RESPONSE_TIMEOUT = -104,
    ERR_DEVICE_EXEC_COMMAND_FAIL = -105,
    ERR_DEVICE_RESPONSE_INVALID = -106,

class ProtocolType(enum.Enum):
    CAN = 0,
    LIN = 1



class WizbusChannel:
    def __init__(self, chn_name, buffer_size):
        self.channel_name = chn_name.encode('utf-8')
        self.buffer_size = buffer_size
        # 假设已经加载了动态库，并且所有外部函数都已正确声明。
        self.dll = ctypes.CDLL(".\dll\wizbus_lib.dll")

    def get_lib_version(self):
        version = b'0' * 256
        length  = len(version)
        resp = self.dll.wbGetLibVersion(ctypes.c_char_p(version),ctypes.c_uint16(length))
        if resp == 0:
            cut = version.split(b'\x00')[0]
            version = cut.decode('utf-8')
            version_out = 'wizbus版本号：'+version
        return version_out

    def get_channel_name(self):
        return self.channel_name.decode()

    def open(self):
        print(f"open channel:{self.get_channel_name()}")
        ret = self.open_channel()
        self.set_receive_enable(True)
        return ret

    def open_channel(self):
        print(bytes(self.get_channel_name(),encoding = "utf-8"))
        print(ctypes.c_uint16(self.buffer_size))
        return self.dll.wbOpenChn(bytes(self.get_channel_name(),encoding = "utf-8"), ctypes.c_uint16(self.buffer_size))

    def set_receive_enable(self, enable):
        return self.dll.wbEnableRecvByChn(ctypes.c_char_p(self.channel_name), ctypes.c_bool(enable))

    def close(self):
        return self.dll.wbCloseChn(ctypes.c_char_p(self.channel_name))

    def set_filter(self, direction, filter_type, filter_mode, id_list, protocol):
        # Assuming id_list is a list of MsgID structures.
        id_array = (ctypes.c_uint32 * len(id_list))(*id_list)
        return self.dll.wbSetRecvFilterParamit(
            ctypes.c_char_p(self.channel_name),
            ctypes.c_byte(direction),
            ctypes.c_byte(filter_type),
            ctypes.c_byte(filter_mode),
            id_array,
            ctypes.c_uint32(len(id_list)),
            ctypes.c_byte(protocol)
        )

    def clear_filter(self):
        return self.dll.wbClearRecvFilter(ctypes.c_char_p(self.channel_name))

    def clear_recv_queue(self):
        return self.dll.wbClearRecvQueue(ctypes.c_char_p(self.channel_name))

    def get_msg_number_in_rx_queue(self):
        number = ctypes.c_uint32(0)
        ret = self.dll.wbGetMsgNumInRecvQueue(ctypes.c_char_p(self.channel_name), ctypes.byref(number))
        return ret, number.value

    def send_msg(self, msg):
        # Assuming msg is a TxMsg structure.
        return self.dll.wbSendMsg(ctypes.c_char_p(self.channel_name), ctypes.byref(msg))

    def recv_msg(self, max_wait_time, msgs=None):
        if msgs is None:
            msgs = []

        array_type = ctypes.c_void_p * len(msgs)  # Placeholder for RxMsg structure.
        msg_array = array_type(*msgs)
        received_count = ctypes.c_short(len(msgs))

        ret = self.dll.wbRecvMsg(
            ctypes.c_char_p(self.channel_name),
            msg_array,
            ctypes.byref(received_count),
            ctypes.c_uint32(max_wait_time)
        )

        # Update msgs with received messages.
        # This part would need the actual definition of RxMsg to work properly.

        return ret, msgs

    def set_msg_recv_callback(self, callback):
        CALLBACK_TYPE = ctypes.CFUNCTYPE(None, ctypes.POINTER(ctypes.c_void_p))  # Placeholder for RxMsg structure.
        cb_wrapper = CALLBACK_TYPE(callback)
        return self.dll.wbSetMsgRecvCallBack(ctypes.c_char_p(self.channel_name), cb_wrapper)

    def clear_msg_recv_callback(self):
        return self.dll.wbClearMsgRecvCallBack(ctypes.c_char_p(self.channel_name))

    def set_cycle_msg_in_hw(self, index, cycle, delay, msg):
        # Assuming msg is a TxMsg structure.
        return self.dll.wbSetCycleMsgInHw(
            ctypes.c_char_p(self.channel_name),
            ctypes.c_short(index),
            ctypes.c_ushort(cycle),
            ctypes.c_ushort(delay),
            ctypes.byref(msg)
        )

    def set_cycle_msg_if_enable(self, index):
        return self.dll.wbEnableCycleMsgInHw(ctypes.c_char_p(self.channel_name), ctypes.c_short(index))

    def del_cycle_msg_in_hw(self, index):
        return self.dll.wbDelCycleMsgInHw(ctypes.c_char_p(self.channel_name), ctypes.c_short(index))


class WizbusGlobal:
    def __init__(self):
        pass
    startIengineAsSevice = True
    dll = ctypes.CDLL(r".\wizbus_lib.dll")
    @staticmethod
    def LibInit():
        dllpath = (ctypes.c_char * 512)()
        WizbusGlobal.dll.getDllPath(ctypes.cast(dllpath, ctypes.c_char_p))
        dllpathstr = bytes(dllpath).decode('utf-8')
        iEnginePath = dllpathstr + "\\iEngine_Pro.exe"
        enginePath = iEnginePath.encode('utf-8')
        ret = WizbusGlobal.dll.wbLibInitAndStartIengine(ctypes.c_char_p(enginePath),ctypes.c_bool(WizbusGlobal.startIengineAsSevice))
        return ret
    @staticmethod
    def getLibVersion():
        version = (ctypes.c_char * 128)()
        resp = WizbusGlobal.dll.wbGetLibVersion(ctypes.cast(version, ctypes.c_char_p),128)
        if resp == 0:
            str = 'wizbus版本号：' + bytes(version).decode('utf-8')
        return str
    @staticmethod
    def getAvaliableChannel(type,chs):
        time.sleep(1)
        len = 2048
        chns = b'0' * 2048
        if type == ProtocolType.CAN:
            ret = WizbusGlobal.dll.wbGetAvaliableCanChns(ctypes.c_char_p(chns),ctypes.c_uint16(len))
        else:
            ret = WizbusGlobal.dll.wbGetAvaliableLinChns(ctypes.c_char_p(chns),ctypes.c_uint16(len))
        if(ret == RESULT.SUCCESS):
            chns = chns.split(b'\x00')[0]
            chns = chns.decode('utf-8')
            chns = chns.split(',')
            chns = chns.rstrip('\x00')
        return ret
    