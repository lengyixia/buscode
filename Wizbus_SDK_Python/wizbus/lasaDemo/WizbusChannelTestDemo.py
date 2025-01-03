from WizbusChannel import *
from WizbusGlobal import *
# from WizbusMessage import *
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


# test=(c_uint32*2)(0x13,0x34)
# int_p_obj = cast(pointer(test),POINTER(c_uint32))
# #filter结构体对象
# filter = MessageFilter()
# #filter结构体对象赋值
# filter.directionfilter = 1#tx
# filter.filtertype = 2#id过滤
# filter.filtermode = 1#黑名单
# filter.protocol = 0#can+canfd都过滤
# filter.idList =int_p_obj
# filter.idLeng =2
# #4.在“CAN1”上设置filter结构体
# print(channel1.setRecvFilter(filter))

# bytearray = [0x11, 0x22, 0x33, 0x44, 0x00, 0x66, 0x77, 0x88]

# txId=TXMessageID()
# canId=CANID()
# canId.canid=0x01
# txId.canid=canId
# txData=TxDataMessage()
# txData.messageID=txId
# txData.data=bytes(bytearray)
# txData.dataLeng=8

# def rxmessage(para):
#        print("lasa")
#        obj = para.__getitem__(0)
#        Len = obj.dataLeng
#        rec_data = obj.data
#        data = []
#        data.append([rec_data[i] for i in range(0, Len)])
#        if obj.messageID.linid.linid == 0:
#           if obj.messageID.canid.canid == 0:
#             if obj.messageID.flexrayid.slotid == 0:
#                 raise AttributeError("id callback wrong")
#             else:
#                 id =hex(obj.messageID.flexrayid.slotid)
#           else:
#               id = hex(obj.messageID.canid.canid)
#        else:
#           id = hex(obj.messageID.linid.linid)
#        print(id,data)
#        return id,data
# print(f"channel1.setMsgRecvCallBack(rxmessage):{channel1.setMsgRecvCallBack(rxmessage)}")

# for i in range(0,4):
#     time.sleep(0.1)
#     #5.在can1上发送data消息
#     channel1.sendMsg(txData)
#     #6.接收“can1”消息，并且过滤，最后输出列表
#     # channel1.recvMsg(500)

# #7.退出lib
# print("---------------------------------------------------")
# print(channel1.getChannelName())

# # print(channel1.getCanRecvFilter())
# print(channel1.clearRecvFilter())
# number=c_uint32()
# print(channel1.getMsgNumberInRxQueue(byref(number)))
# print(number)
# print("clearRecvQueue")
# print(channel1.clearRecvQueue())
# print("clearMsgRecvCallBack")
# print(channel1.clearMsgRecvCallBack())
# print("closeChn")
# index=c_uint16()
# index=1
# cycle=c_uint16()
# cycle=100
# delay=c_uint16()
# delay=100

# message = TxDataMessage()
# message.messageID.canid.canid = 0x45
# message.dataLeng = 8
# message.data = b'\x12\x12\x13\x12\x12\x12\x12\x12'
# message.option.CanOption.isCanFd = 0x00  #bit7,0:std,1canfd  ,bit6,0:no brs 1:brs
# message.option.CanOption.frameType = 0

# print(channel1.setCycleMsgInHw(index,cycle,delay,message))
# print(channel1.enableCycleMsgInHw(True,index))
# print("delCycleMsgInHw")
# print(channel1.delCycleMsgInHw(index))
print(channel1.closeChn())

print(WizbusGlobal.LibExit())
