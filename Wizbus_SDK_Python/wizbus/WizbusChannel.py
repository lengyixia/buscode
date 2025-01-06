# This Python file uses the following encoding: utf-8
import time
from ctypes import *
import RespResult
import WizbusMessage
from WizbusMessage import *
import binascii
import ctypes
import struct

from WizbusGlobal import WizbusGlobal

class WizbusChannel:
    def __init__(self,channelName,maxBuffer:int):
        self.dll=WizbusGlobal.dll
        self.channelName=channelName
        self.maxBuffer=maxBuffer

    #获取端口名
    #返回值:字符串，比如"CAN1"
    def getChannelName(self):
        return self.channelName
    
    def getDeviceName(self, devcieName: bytearray):
        tmpName = (ctypes.c_byte * 20)()
        tmpNameLen = c_uint8(20)
        ret = self.dll.wbGetDeviceNameByChn(bytes(self.channelName,encoding = "utf-8"), cast(tmpName, c_char_p), tmpNameLen)
        print('tmpName', tmpNameLen.value)
        devcieName.extend(bytes(tmpName).rstrip(b'\x00'))
        return RespResult.RESULT(ret)

    #打开端口
    #返回值:RespResult.py见
    def __openChannel(self):
        resp = self.dll.wbOpenChn(bytes(self.channelName,encoding ="utf-8" ),c_uint16(self.maxBuffer))
        return RespResult.RESULT(resp)

    # 使能通过端口名接收数据
    # 返回值:RespResult.py见
    def setRecieveEanbled(self):
        resp = self.dll.wbEnableRecvByChn(bytes(self.channelName,encoding = "utf-8"),True)
        return RespResult.RESULT(resp)

    # 打开端口并使能通过端口名接收数据
    # 返回值:RespResult.py见
    def open(self):
        resp=self.__openChannel()
        self.setRecieveEanbled()
        return RespResult.RESULT(resp)

    #关闭端口
    #返回值:RespResult.py见
    def closeChannel(self):
        resp = self.dll.wbCloseChn(bytes(self.channelName,encoding = "utf-8"))
        return RespResult.RESULT(resp)

    # 设置端口的过滤规则
    # 参数: filter:结构体
    # 返回值:RespResult.py见
    def setFilter(self,filter:MessageFilter):
        resp = self.dll.wbSetRecvFilter(bytes(self.channelName,encoding = "utf-8"),byref(filter))
        return RespResult.RESULT(resp)
    
    # 清除端口的过滤规则
    # 返回值:RespResult.py见
    def clearFilter(self):
        resp = self.dll.wbClearRecvFilter(bytes(self.channelName,encoding = "utf-8"))
        return RespResult.RESULT(resp)
    
    #清空接收缓冲区的所有数据
    #返回值:RespResult.py见
    def clearRecvQueue(self):
        resp = self.dll.wbClearRecvQueue(bytes(self.channelName,encoding = "utf-8"))
        return RespResult.RESULT(resp)
    
    #读取缓冲区的msg个数
    #参数: number:队列中的msg数目
    #返回值:RespResult.py见
    def getMsgNumberInRxQueue(self,number:c_uint32):
            resp = self.dll.wbGetMsgNumInRecvQueue(bytes(self.channelName,encoding = "utf-8"),byref(number))
            return RespResult.RESULT(resp)
        
    #发送can lin flexray信息
    #参数: message:消息
    #返回值:RespResult.py见
    def sendMsg(self,message:TxDataMessage):
        resp= self.dll.wbSendMsg(bytes(self.channelName,encoding = "utf-8"),byref(message))
        return RespResult.RESULT(resp)
        

    #接收can lin flexray信息
    #参数:message:接收消息的数组,bufferlen:期望接收消息的个数，值为数组元素的个数,realReadNum:实际读到的数据的个数,maxWaitTime:最长等待时间，为0时读取10ms
    #返回值:RespResult.py见
    def recvMsg(self,dataArray,idArray,maxWaitTime):#接收值从参数传出
     message = RxDataMessage * 10
     array = message()
     bufferlen =c_uint16(10)
     resp = self.dll.wbRecvMsg(bytes(self.channelName,encoding = "utf-8"),
                                array,
                                byref(bufferlen),
                                c_uint32(maxWaitTime))
     if resp == 0:
        for i in range(0,bufferlen.value):
            dataArray.append(array[i].data[0:array[i].dataLeng])
            idArray.append(array[i].messageID.canid.canid)
        return RespResult.RESULT(resp)
     else:
        return RespResult.RESULT(resp)
        
    #通过注册回调函数来接收消息，同一个端口同一时间只能注册一个回调函数，注册函数后，使用wb_ReadMessage函数将读取不到消息
    #参数:callback_rx:ctypes包装好的回调函数，具体见demo
    #返回值:RespResult.py见
    def setMsgRecvCallBack(self,callback_rx):
         resp= self.dll.wbSetMsgRecvCallBack(bytes(self.channelName,encoding = "utf-8"),callback_rx)
         return RespResult.RESULT(resp)
        
    #清除回调函数
    #参数:chnname:端口
    #返回值:RespResult.py见
    def clearMsgRecvCallBack(self):
     resp = self.dll.wbClearMsgRecvCallBack(bytes(self.channelName,encoding = "utf-8"))
     return RespResult.RESULT(resp)
        
    #设定/修改周期性消息
    #参数：chnname：设备号，msg：消息，index：索引，cycle：消息周期，delay：消息延迟
    #返回值:RespResult.py见
    # 注意参数顺序
    def setCycleMsgInHw(self,index,cycle,delay,msg:TxDataMessage):
     resp = self.dll.wbSetCycleMsgInHw(bytes(self.channelName,encoding = "utf-8"),
                                    c_uint16(index), c_uint16(cycle),
                                    c_uint16(delay),byref(msg))
     if resp == 0:
        print("setcyclemessage：",resp)
        return RespResult.RESULT(resp)
     else:
        return RespResult.RESULT(resp)
        
    #保存下位机周期性消息
    #参数：chnname：设备号,enable:使能，index：索引
    #返回值:RespResult.py见
    # 注意enable和index顺序
    def setCycleMsgEnabled(self,index,enable):
     resp = self.dll.wbEnableCycleMsgInHw(bytes(self.channelName,encoding = "utf-8"),c_uint16(index),c_uint8(enable))
     return RespResult.RESULT(resp)
        
    # 删除周期性消息
    # 参数：chnname：设备号，inde：索引
    # 返回值:RespResult.py见
    def delCycleMsgInHw(self,index):
     resp = self.dll.wbDelCycleMsgInHw(bytes(self.channelName,encoding = "utf-8"),c_uint16(index))
     return RespResult.RESULT(resp)