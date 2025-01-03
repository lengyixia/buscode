# This Python file uses the following encoding: utf-8
import time
from ctypes import *
import RespError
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

    def getChannelName(self):
        return self.channelName

    #打开端口
    #参数:chnname:端口名，queueSize:缓冲区大小
    #返回值:successful:0，fail:见RespError.py
    def __openChn(self):
        resp = self.dll.wbOpenChn(bytes(self.channelName,encoding ="utf-8" ),c_uint16(self.maxBuffer))
        if resp == 0:
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbOpenChn,renturn:%d" % returnResp, respErrorName)
            return respErrorName

    # 设定是否可以通过端口名接收数据
    # 参数:chnname:通道名，value:是否接收
    # 返回值:successful:0，fail:见RespError.py
    def enableRecvByChn(self):
        resp = self.dll.wbEnableRecvByChn(bytes(self.channelName,encoding = "utf-8"),True)
        if resp == 0:
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbEnableRecvByChn,renturn:%d" % returnResp, respErrorName)
            return respErrorName

    def open(self):
        ret=self.__openChn()
        self.enableRecvByChn(self.channelName,True)
        return ret

    #关闭端口
    #参数:chnname:端口名
    #返回值:successful:0，fail:见RespError.py
    def closeChn(self):
        resp = self.dll.wbCloseChn(c_char_p(bytes(self.channelName,encoding = "utf-8")))
        if resp == 0:
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbCloseChn,renturn:%d" % returnResp, respErrorName)
            return respErrorName

    # 设置端口的过滤方式
    # 端口:pchnname:端口名字，filter:结构体
    # 返回值: successful:0 ,fail:见RespError.py
    def setRecvFilter(self,filter:MessageFilter):
        resp = self.dll.wbSetRecvFilter(bytes(self.channelName,encoding = "utf-8"),byref(filter))
        if resp == 0:
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbSetRecvFilter,renturn:%d" % returnResp, respErrorName)
        return resp
    
    # 清除过滤规则
    # 参数：chnname：端口名字
    # 返回值: successful:0 ,fail:见RespError.py
    def clearRecvFilter(self):
        resp = self.dll.wbClearRecvFilter(bytes(self.channelName,encoding = "utf-8"))
        if resp == 0:
            return resp
        else:
          returnResp = resp
          respErrorName = RespError.Error(resp).name
          print("functionerrer:wbClearRecvFilter,renturn:%d" % returnResp, respErrorName)
          return respErrorName
    
    #清空接收缓冲区的所有数据
    #参数:chnname:端口
    #返回值: successful:0 ,fail:见RespError.py
    def clearRecvQueue(self):
        resp = self.dll.wbClearRecvQueue(bytes(self.channelName,encoding = "utf-8"))
        if resp == 0:
         return resp
        else:
          returnResp = resp
          respErrorName = RespError.Error(resp).name
          print("functionerrer:wbClearRecvQueue,renturn:%d" % returnResp, respErrorName)
          return respErrorName
    def getMsgNumberInRxQueue(self,number:POINTER):
            resp = self.dll.wbGetMsgNumInRecvQueue(bytes(self.channelName,encoding = "utf-8"),number)
            if resp == 0:
                return resp
            else:
              returnResp = resp
              respErrorName = RespError.Error(resp).name
              print("functionerrer:wbGetMsgNumInRecvQueue,renturn:%d" % returnResp, respErrorName)
              return respErrorName
        
    #端口发送和接收消息
    #参数: chnname:端口名字,message:消息
    #返回值: successful:0 ,fail:见RespError.py
    def sendMsg(self,message):
        resp= self.dll.wbSendMsg(bytes(self.channelName,encoding = "utf-8"),byref(message))
        if resp == 0:
         return resp
        else:
         returnResp = resp
         respErrorName = RespError.Error(resp).name
         print("functionerrer:wbSendMsg,renturn:%d" % returnResp, respErrorName)
         return respErrorName
        
    #接收消息
    #参数:chnname:端口,message:接收消息的数组,bufferlen:期望接收消息的个数，值为数组元素的个数,realReadNum:实际读到的数据的个数,maxWaitTime:最长等待时间，为0时读取10ms
    #返回值: successful:0 ,fail:见RespError.py
    def recvMsg(self,maxWaitTime):#接收值从参数传出
     message = RxDataMessage * 10
     array = message()
     bufferlen =bytes('', 'utf-8').zfill(10)
     resp = self.dll.wbRecvMsg(bytes(self.channelName,encoding = "utf-8"),
                                array,
                                c_char_p(bufferlen),
                                c_uint32(maxWaitTime))
     if resp == 0:
        count = int(binascii.hexlify(bufferlen.split(b'\x00')[0]))
        print(count)
        print("count",count)
        DataArray = []
        IdArray = []
        for i in range(0,count):
            DataArray.append([array[i].data[j] for j in range(0, array[i].dataLeng)])
            IdArray.append(array[i].messageID.canid.canid)
        print(DataArray,IdArray)
        return DataArray,IdArray
     else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbRecvMsg,renturn:%d" % returnResp, respErrorName)
        return respErrorName
        
    #通过注册回调函数来接收消息，同一个端口同一时间只能注册一个回调函数，注册函数后，使用wb_ReadMessage函数将读取不到消息
    #参数:chnname:端口
    #返回值: successful:0 ,fail:见RespError.py
    def setMsgRecvCallBack(self,pyFunction):
         Rxmes  = CFUNCTYPE(None,POINTER(RxDataMessage))
         callback_rx = Rxmes(pyFunction)
         resp= self.dll.wbSetMsgRecvCallBack(bytes(self.channelName,encoding = "utf-8"),callback_rx)
         if resp == 0:
            return resp
         else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbSetMsgRecvCallBack,renturn:%d" % returnResp, respErrorName)
            return respErrorName
        
    #清除回调函数
    #参数:chnname:端口
    #返回值: successful:0 ,fail:见RespError.py
    def clearMsgRecvCallBack(self):
     resp = self.dll.wbClearMsgRecvCallBack(bytes(self.channelName,encoding = "utf-8"))
     if resp == 0:
        return resp
     else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearMsgRecvCallBack,renturn:%d" % returnResp, respErrorName)
        return respErrorName
        
    #设定/修改周期性消息
    #参数：chnname：设备号，msg：消息，index：索引，cycle：消息周期，delay：消息延迟
    #返回值:successful:0 ,fail:见RespError.py
    # 注意参数顺序
    def setCycleMsgInHw(self,index,cycle,delay,msg):
     resp = self.dll.wbSetCycleMsgInHw(bytes(self.channelName,encoding = "utf-8"),
                                    c_uint16(index), c_uint16(cycle),
                                    c_uint16(delay),byref(msg))
     if resp == 0:
        print("setcyclemessage：",resp)
        return resp
     else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetCycleMsgInHw,renturn:%d" % returnResp, respErrorName)
        return respErrorName
        
    #保存下位机周期性消息
    #参数：chnname：设备号,enable:使能，index：索引
    #返回值:successful:0 ,fail:见RespError.py
    # 注意enable和index顺序
    def enableCycleMsgInHw(self,enable,index):
     resp = self.dll.wbEnableCycleMsgInHw(bytes(self.channelName,encoding = "utf-8"),
                                       c_uint8(enable),
                                       c_uint16(index))
     if resp == 0:
        return resp
     else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbEnableCycleMessage,renturn:%d" % returnResp, respErrorName)
        return respErrorName
        
    # 删除周期性消息
    # 参数：chnname：设备号，inde：索引
    # 返回值:successful:0 ,fail:见RespError.py
    def delCycleMsgInHw(self,index):
     resp = self.dll.wbDelCycleMsgInHw(bytes(self.channelName,encoding = "utf-8"),c_uint16(index))
     if resp == 0:
        return resp
     else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbDelCycleMsgInHw,renturn:%d" % returnResp, respErrorName)
        return respErrorName