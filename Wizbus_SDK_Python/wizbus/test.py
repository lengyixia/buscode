from WizbusChannel import *
from WizbusGlobal import *
from WizbusMessage import *
import binascii
import ctypes
import struct
import time

WizbusGlobal.setDllPath(r".\dll\wizbus_lib.dll")
print(WizbusGlobal.LibInit())
channel = []
WizbusGlobal.getAvaliableChannel(Protocol.BusCAN,channel)
# print(channel)

channel1=WizbusChannel("CAN1",1000)
print(channel1.openChn())
print(channel1.enableRecvByChn())


test=(c_uint32*2)(0x13,0x34)
int_p_obj = cast(pointer(test),POINTER(c_uint32))
#filter结构体对象
filter = MessageFilter()
#filter结构体对象赋值
filter.directionfilter = 1#tx
filter.filtertype = 2#id过滤
filter.filtermode = 1#黑名单
filter.protocol = 0#can+canfd都过滤
filter.idList =int_p_obj
filter.idLeng =2
#4.在“CAN1”上设置filter结构体
print(channel1.setRecvFilter(filter))
print(channel1.getRecvFilter("CAN1"))
#设置发送的id和data的起始数值

bytearray = [0x11, 0x22, 0x33, 0x44, 0x00, 0x66, 0x77, 0x88]

txId=TXMessageID()
canId=CANID()
canId.canid=0x01
txId.canid=canId
txData=TxDataMessage()
txData.messageID=txId
txData.data=bytes(bytearray)
txData.dataLeng=8

for i in range(0,50):
    time.sleep(0.1)
    #5.在can1上发送data消息
    channel1.sendMsg(txData)
    #6.接收“can1”消息，并且过滤，最后输出列表
    channel1.recvMsg(500)

#7.退出lib
print(wizbus.libExit())
