from WizbusChannel import WizbusChannel
from WizbusGlobal import WizbusGlobal
from RespResult import *
import enum
from ctypes import *
from typing import List
import time
import binascii


class LinVersion(enum.Enum):
    Version1_3 = 0,
    Version2_0 = 1

class WizbusLIN(WizbusChannel):
    def __init__(self, chnname: str, maxBuffer: int):
        super().__init__(chnname, maxBuffer)
        self.__autoCalcChecksum = True

    def setAutoCalcChecksum(self, calcCheckSum: bool):
        self.__autoCalcChecksum = calcCheckSum

    # 设置lin的波特率
    def setLinBaudRate(self, baudrate: int):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.wbSetLinBaudrate(c_char_p(nm), c_short(baudrate))
        return RESULT(ret)
    
    def setLinVersion(self, linVersion: LinVersion):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.wbSetLinVersion(c_char_p(nm), c_uint8(linVersion.value))
        return RESULT(ret)
    
    def linMasterSendData(self, linId: int, data: bytes):
        nm = bytes(self.channelName, 'utf-8')
        length = len(data)
        option = 1 if self.__autoCalcChecksum else 0
        if length > 0:
            ret = self.dll.wbLinMasterSendHeadWithData(c_char_p(nm), c_uint8(linId), c_char_p(data), c_uint8(length), c_uint8(option))
        else:
            ret = self.dll.wbLinMasterSendHeadWithData(c_char_p(nm), c_uint8(linId), None, c_uint8(length), c_uint8(option))
        return RESULT(ret)
    
    def setLinSlaveData(self, linId: int, data: bytes, saveFlag: bool):
        nm = bytes(self.channelName, 'utf-8')
        length = len(data)
        option = 1 if self.__autoCalcChecksum else 0
        fg = 1 if saveFlag else 0
        if length == 0:
            ret = self.dll.wbSetLinSlaveData(c_char_p(nm), c_uint8(linId), None, c_uint8(length), c_uint8(option), c_uint8(fg))
        else:
            ret = self.dll.wbSetLinSlaveData(c_char_p(nm), c_uint8(linId), c_char_p(data), c_uint8(length), c_uint8(option), c_uint8(fg))
        return RESULT(ret)
    
    def EnableSlaveData(self, linId: int, enable: bool, saveFlag: bool):
        nm = bytes(self.channelName, 'utf-8')
        en = 1 if enable else 0
        fg = 1 if saveFlag else 0
        ret = self.dll.wbEnableLinSlaveData(c_char_p(nm), c_uint8(linId), c_uint8(en), c_uint8(fg))
        return RESULT(ret)
    
    def clearSlaveData(self, linId: int, saveFlag: bool):
        print()
        nm = bytes(self.channelName, 'utf-8')
        fg = 1 if saveFlag else 0
        ret = self.dll.wbClearLinSlaveData(c_char_p(nm), c_uint8(linId), c_uint8(fg))
        return RESULT(ret)

    def getSlaveIds(self, ids: list,saveFlag: bool):
        nm = bytes(self.channelName, 'utf-8')
        fg = 1 if saveFlag else 0
        midIds = bytes("","utf-8").zfill(16)
        length = len(midIds)
        ret = self.dll.wbGetSlaveIds(c_char_p(nm), c_char_p(midIds), byref(c_uint8(length)), c_uint8(fg))
        return RESULT(ret)
    
    def RecvLinMsg(self, flag:c_uint8, linid: c_uint8, data: bytearray, checkSum: c_uint8, time: c_uint64, errcode: c_uint16, waitTime: c_uint32):
        nm = bytes(self.channelName, 'utf-8')
        # 创建一个长度为 8 的可修改的字节缓冲区
        rxData = bytes("","utf-8").zfill(8)
        length = len(rxData)

        # 调用 wbRecvLinMsg 函数
        resp = self.dll.wbRecvLinMsg(nm, byref(flag), byref(linid), data, byref(c_uint8(length)), byref(checkSum), byref(time), byref(errcode), waitTime)
        print('flag', flag)
        print('linid', linid)
        return RESULT(resp)




    
