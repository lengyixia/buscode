#运行条件：有两个能正常通信的Wizbus4 CAN口，端口名分别为CAN1 CAN2，可在iEngine里修改端口名
import sys
import os
current_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(current_dir)
sys.path.append(parent_dir)

from WizbusCAN import *
from WizbusGlobal import *
import time

print(WizbusGlobal.LibInit(r".\dll\wizbus_lib.dll"))
libVersion=bytearray(b'')
print(WizbusGlobal.getLibVersion(libVersion))
print(libVersion)
channel = []
WizbusGlobal.getAvaliableChannel(Protocol.BusCAN,channel)
print(channel)

can1=WizbusCAN("CAN1",1000)
can1.open()
can1.setRecieveEanbled()
can1.setCanBaudrate(CanBaudrate.BAUDRATE_800000.value)
#周期性消息设定

message1 = TxDataMessage()
message1.messageID.canid.canid = 0x34
message1.dataLeng = 8
message1.data = b'\x11\x12\x13\x12\x12\x12\x12\x12'
message1.option.CanOption.isCanFd = 0x00  #bit7,0:std,1canfd  ,bit6,0:no brs 1:brs
message1.option.CanOption.frameType = 0

message2 = TxDataMessage()
message2.messageID.canid.canid = 0x67
message2.dataLeng = 8
message2.data = b'\x22\x12\x13\x12\x12\x12\x12\x12'
message2.option.CanOption.isCanFd = 0x00  #bit7,0:std,1canfd  ,bit6,0:no brs 1:brs
message2.option.CanOption.frameType = 0

message3 = TxDataMessage()
message3.messageID.canid.canid = 0x22
message3.dataLeng = 8
message3.data = b'\x33\x12\x13\x12\x12\x12\x12\x12'
message3.option.CanOption.isCanFd = 0x00  #bit7,0:std,1canfd  ,bit6,0:no brs 1:brs
message3.option.CanOption.frameType = 0

message4 = TxDataMessage()
message4.messageID.canid.canid = 0x45
message4.dataLeng = 8
message4.data = b'\x44\x12\x13\x12\x12\x12\x12\x12'
message4.option.CanOption.isCanFd = 0x00  #bit7,0:std,1:canfd  ,bit6,0:no brs 1:brs
message4.option.CanOption.frameType = 0

can2=WizbusCAN("CAN2",1000)
can2.open()
can2.setRecieveEanbled()
can2.setCanBaudrate(CanBaudrate.BAUDRATE_800000.value)
def rxmessage(para):
       obj = para.__getitem__(0)
       Len = obj.dataLeng
       rec_data = obj.data
       data = []
       data.append([hex(rec_data[i]) for i in range(0, Len)])
       print(data)

Rxmes  = CFUNCTYPE(None,POINTER(RxDataMessage))
callback_rx = Rxmes(rxmessage)
can2.setMsgRecvCallBack(callback_rx)

can1.setCycleMsgInHw(1,500,15,message1)
can1.setCycleMsgEnabled(1,True)
can1.setCycleMsgInHw(2,500,15,message2)
can1.setCycleMsgEnabled(2,True)
can1.setCycleMsgInHw(3,500,15,message3)
can1.setCycleMsgEnabled(3,True)
can1.setCycleMsgInHw(4,500,15,message4)
can1.setCycleMsgEnabled(4,True)

time.sleep(10)
can1.delCycleMsgInHw(1)
can1.delCycleMsgInHw(2)
can1.delCycleMsgInHw(3)
can1.delCycleMsgInHw(4)
can1.close()
WizbusGlobal.LibExit()