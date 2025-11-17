# This Python file uses the following encoding: utf-8
from ctypes import *
from RespResult import *
from WizbusMessage import *
import ctypes
import struct
from typing import List

from WizbusGlobal import WizbusGlobal

    # 端口构造函数，可对应CAN LIN FlexRay
    # 参数:chnName:端口名，对应iEngine上列出的端口名，buffer:允许缓冲的最多帧数
    # 返回值:RespResult.py见
class WizbusChannel:
    def __init__(self,chnName,buffer:int):
        self.dll = WizbusGlobal.dll
        self.channelName = chnName
        self.maxBuffer = buffer

    #获取端口名
    #返回值:字符串，比如"CAN1"
    def getChannelName(self):
        return self.channelName
    
    #获取当前端口对应的Wizbus名
    #返回值:devcieName：可变数组，比如"WB200006"
    def getDeviceName(self, deviceName: bytearray):
        tmpName = (ctypes.c_byte * 20)()
        tmpNameLen = c_uint8(20)
        ret = self.dll.SDev_GetDeviceTime(bytes(self.channelName,encoding = "utf-8"), cast(tmpName, c_char_p), tmpNameLen)
        print('tmpName', tmpNameLen.value)
        deviceName.extend(bytes(tmpName).rstrip(b'\x00'))
        return RESULT(ret)

    #打开端口
    #返回值:RespResult.py见
    def __openChannel(self):
        resp = self.dll.SDev_OpenChn(bytes(self.channelName,encoding ="utf-8" ),c_uint16(self.maxBuffer))
        return RESULT(resp)

    # 使能通过端口名接收数据
    # 返回值:RespResult.py见
    def setRecieveEanbled(self):
        resp = self.dll.SDev_EnableRecvByChn(bytes(self.channelName,encoding = "utf-8"),True)
        return RESULT(resp)
    
    def setRecieveDisabled(self):
        port_bytes = bytes(self.channelName, 'utf-8')
        resp = self.dll.SDev_EnableRecvByChn(port_bytes, False)
        return RESULT(resp)

    # 打开端口并使能通过端口名接收数据
    # 返回值:RespResult.py见
    def open(self):
        resp=self.__openChannel()
        self.setRecieveEanbled()
        return RESULT(resp)

    #关闭端口
    #返回值:RespResult.py见
    def close(self):
        resp = self.dll.SDev_CloseChn(bytes(self.channelName,encoding = "utf-8"))
        return RESULT(resp)

    # 设置端口的过滤规则
    # 参数: filter:结构体
    # 返回值:RespResult.py见
    def setFilter(self, filter: MessageFilter):
        resp = self.dll.SDev_SetRecvFilter(bytes(self.channelName,encoding = "utf-8"), byref(filter))
        return RESULT(resp)
    
    # 清除端口的过滤规则
    # 返回值:RespResult.py见
    def clearFilter(self):
        resp = self.dll.SDev_ClearRecvFilter(bytes(self.channelName, encoding = "utf-8"))
        return RESULT(resp)
    
    #清空接收缓冲区的所有数据
    #返回值:RespResult.py见
    def clearRecvQueue(self):
        resp = self.dll.SDev_ClearRecvQueue(bytes(self.channelName, encoding = "utf-8"))
        return RESULT(resp)
    
    #读取缓冲区的msg个数
    #参数: number:队列中的msg数目
    #返回值:RespResult.py见
    def getMsgNumberInRxQueue(self, number: c_uint32):
        resp = self.dll.SDev_GetMsgNumInRecvQueue(bytes(self.channelName,encoding = "utf-8"), byref(number))
        return RESULT(resp)
        
    #发送can lin flexray信息
    #参数: msg:要发送的消息
    #返回值:RespResult.py见
    def sendMsg(self, msg: TxDataMessage):
        resp= self.dll.SDev_SendMsg(bytes(self.channelName,encoding = "utf-8"), byref(msg))
        return RESULT(resp)
        

    #接收can lin flexray信息
    #参数:msgs:接收消息的列表,wantedRecvNumber:期望接收消息的个数,maxWaitTime:最长等待时间，为0时读取10ms
    #返回值:RespResult.py见
    def recvMsg(self, msgs: list, real_readnum: c_uint32, maxWaitTime: c_uint32):
        real_readnum = c_uint32(4096)
        message_array = RxDataMessage * real_readnum.value()
        ret = self.dll.SDev_RecvMsg(bytes(self.channelName,encoding = "utf-8"), message_array, byref(real_readnum), maxWaitTime)
        if ret == 0:
           for i in range(0,real_readnum.value):
               msgs.append(message_array[i])
        return RESULT(ret)
        
    #通过注册回调函数来接收消息，同一个端口同一时间只能注册一个回调函数，注册函数后，使用wb_ReadMessage函数将读取不到消息
    #参数:cb:ctypes包装好的回调函数，具体见demo
    #返回值:RespResult.py见
    def setMsgRecvCallBack(self,cb):
        resp= self.dll.SDev_SetMsgRecvCallBack(bytes(self.channelName,encoding = "utf-8"),cb)
        return RESULT(resp)
        
    #清除回调函数
    #返回值:RespResult.py见
    def clearMsgRecvCallBack(self):
        resp = self.dll.SDev_ClearMsgRecvCallBack(bytes(self.channelName,encoding = "utf-8"))
        return RESULT(resp)
        
    #设定/修改周期性消息
    #参数：index：索引，cycle：消息周期，delay：消息延迟，msg：消息，
    #返回值:RespResult.py见
    # 注意参数顺序
    def setCycleMsgInHw(self,index,cycle,delay,msg:TxDataMessage):
        resp = self.dll.SDev_SetCycleMsgInHw(bytes(self.channelName,encoding = "utf-8"),c_uint16(index), c_uint16(cycle),c_uint16(delay),byref(msg))
        return RESULT(resp)
        
    #保存下位机周期性消息
    #参数：index：索引，enable:使能
    #返回值:RespResult.py见
    # 注意enable和index顺序
    def setCycleMsgEnabled(self,index,enable):
        resp = self.dll.SDev_EnableCycleMsgInHw(bytes(self.channelName,encoding = "utf-8"),c_uint16(index),c_uint8(enable))
        return RESULT(resp)
        
    # 删除周期性消息
    # 参数：index：索引
    # 返回值:RespResult.py见
    def delCycleMsgInHw(self,index):
        resp = self.dll.SDev_DelCycleMsgInHw(bytes(self.channelName,encoding = "utf-8"),c_uint16(index))
        return RESULT(resp)
    
    def recvMsgBlocked(self, msg_list: list, max_wait_time: c_uint32):
        msg_array = (RxDataMessage * 1000)()
        msg_num = c_uint32(1000)
        ret = self.dll.SDev_RecvMsgBlocked(bytes(self.channelName,encoding = "utf-8"), msg_array, byref(msg_num), max_wait_time)
        if ret == RESULT.value:
            msg_list.clear()
            for index in range(msg_num.value):
                msg_list.append(msg_array[index])
        return RESULT(ret)