from WizbusChannel import WizbusChannel
from WizbusGlobal import WizbusGlobal
from RespResult import *
import enum
from ctypes import *
from typing import List
import time
import binascii


class LinVersion(enum.Enum):
    Version1_3 = 0
    Version2_0 = 1

class WizbusLIN(WizbusChannel):
    def __init__(self, chnname: str, maxBuffer: int):
        super().__init__(chnname, maxBuffer)
        self.__autoCalcChecksum = True

    def setAutoCalcChecksum(self, calcCheckSum: bool):
        self.__autoCalcChecksum = calcCheckSum

    # 设置LIN的波特率
    # 参数:baudrate:波特率,范围(10k, 20k)
    # 返回值: RespResult.py见
    def setLinBaudRate(self, baudrate: int):
        nm = bytes(self.channelName, 'utf-8')
        print ('baudrate', baudrate)
        ret = self.dll.wbSetLinBaudrate(c_char_p(nm), c_short(baudrate))
        return RESULT(ret)
    # 设置LIN协议的版本(1.3 or 2.0)
    # 参数:linVersion:lin的版本，见本模块LinVersion
    # 返回值:RespResult.py见
    def setLinVersion(self, linVersion: LinVersion):
        nm = bytes(self.channelName, 'utf-8')
        print(linVersion.value)
        ret = self.dll.wbSetLinVersion(c_char_p(nm), c_uint8(linVersion.value))
        return RESULT(ret)
    
    # 作为lin主节点发送消息
    # 参数:linId:消息id data:要发送的数据，当传入的数据是空时，只发送消息头，由从机响应后面的数据部分
    # 返回值:RespResult.py见
    def linMasterSendData(self, linId: int, data: bytes):
        nm = bytes(self.channelName, 'utf-8')
        length = len(data)
        option = 1 if self.__autoCalcChecksum else 0
        if length > 0:
            ret = self.dll.wbLinMasterSendHeadWithData(c_char_p(nm), c_uint8(linId), c_char_p(data), c_uint8(length), c_uint8(option))
        else:
            ret = self.dll.wbLinMasterSendHeadWithData(c_char_p(nm), c_uint8(linId), None, c_uint8(length), c_uint8(option))
        return RESULT(ret)
    
    # 设置lin的从机消息
    # 参数:linId:要相应的lin报文头的消息id data:从机要发送的数据 saveFlag:是否保存到下位机当中
    # 返回值:RespResult.py见
    def setLinSlaveData(self, linId: int, data: bytes, saveFlag: bool):
        nm = bytes(self.channelName, 'utf-8')
        length = len(data)
        option = 1 if self.__autoCalcChecksum else 0
        fg = 1 if saveFlag else 0
        print(fg, option)
        if length == 0:
            ret = self.dll.wbSetLinSlaveData(c_char_p(nm), c_uint8(linId), None, c_uint8(length), c_uint8(option), c_uint8(fg))
        else:
            ret = self.dll.wbSetLinSlaveData(c_char_p(nm), c_uint8(linId), c_char_p(data), c_uint8(length), c_uint8(option), c_uint8(fg))
        return RESULT(ret)
    
    # 使能lin的从机消息，只有使能从机才能对lin报文头部分进行响应
    # 参数:linId:lin报文头的消息id enable:True使能 False不使能 saveFlag:是否要将从机消息存储到下位机当中
    # 返回值:RespResult.py见
    def EnableSlaveData(self, linId: int, enable: bool, saveFlag: bool):
        nm = bytes(self.channelName, 'utf-8')
        en = 1 if enable else 0
        fg = 1 if saveFlag else 0
        print(en, fg)
        ret = self.dll.wbEnableLinSlaveData(c_char_p(nm), c_uint8(linId), c_uint8(en), c_uint8(fg))
        return RESULT(ret)
    
    # 清除linId对应的从机消息
    # 参数:linId:lin报文头的消息id saveFLag:是否要在下位机中进行保存
    # 返回值:RespResult.py见
    def clearSlaveData(self, linId: int, saveFlag: bool):
        print()
        nm = bytes(self.channelName, 'utf-8')
        fg = 1 if saveFlag else 0
        ret = self.dll.wbClearLinSlaveData(c_char_p(nm), c_uint8(linId), c_uint8(fg))
        return RESULT(ret)

    # 获取所有的从机消息的消息Id
    # 参数:ids列表类型，所有的从机消息id存储到list当中传出 saveFlag:是否要在下位机中进行保存
    # 返回值:RespResult.py见
    def getSlaveIds(self, ids: list,saveFlag: bool):
        nm = bytes(self.channelName, 'utf-8')
        print('saveFlag', saveFlag)
        fg = 1 if saveFlag else 0
        midIds = bytes("","utf-8").zfill(16)
        length = c_uint64(len(midIds))
        ret = self.dll.wbGetSlaveIds(c_char_p(nm), c_char_p(midIds), byref(length), c_uint8(fg))
        idsBytes = bytes(midIds[:length.value])
        for byte in idsBytes:
            ids.append(byte)
        return RESULT(ret)
    
    # 读取一条Lin消息
    # 参数：flag: bit0:tx/rx indicator(1:tx).bit1:checksum indicator(1:has checksum)
    # linid:消息id data:lin消息的数据部分，当只接受到消息头时，data为空
    # checkSum:消息的校验和 time:接收到这条消息的时间
    # 当消息接收到时，总线的errorcode waitTime:最大的等待时间
    def recvLinMsg(self, flag:c_uint8, linid: c_uint8, data: bytes, checkSum: c_uint8, time: c_uint64, errcode: c_uint16, waitTime: c_uint32):
        nm = bytes(self.channelName, 'utf-8')
        # 创建一个长度为 8 的可修改的字节缓冲区
        rxData = bytes("","utf-8").zfill(8)
        length = len(rxData)
        # 调用 wbRecvLinMsg 函数
        resp = self.dll.wbRecvLinMsg(nm, byref(flag), byref(linid), c_char_p(data), byref(c_uint8(length)), byref(checkSum), byref(time), byref(errcode), waitTime)
        return RESULT(resp)




    
