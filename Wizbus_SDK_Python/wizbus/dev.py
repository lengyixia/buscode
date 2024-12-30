import RespError
from Wizbus import *
import time


#周期性消息



load_dll(r'.\wizbus_lib.dll')
LibInit()

version=GetLibVersion()
print(version)
time.sleep(1)

GetDevNames()
GetAvaliableChns()
# data = 'AF80C5'
# SendCommandTodev("SZ5A6666",data)
# SendCommandWaitResponse("SZ5A6666",data,300)

#OpenCanChn("CAN1",1000)
OpenCanChn("CAN1",1000)


#index=1的周期性消息

Pro = Protocol.CAN.value
print("pro",Pro)


message = TxDataMessage()
message.messageID.canid.canid = 0x13
message.dataLeng = 8
message.data = b'\x12\x12\x13\x12\x12\x12\x12\x12'
message.option.CanOption.isCanFd = 0xC0  #bit7,0:std,1canfd  ,bit6,0:no brs 1:brs
message.option.CanOption.frameType = 1

message1 = TxDataMessage()
message1.messageID.canid.canid = 0x34
message1.dataLeng = 8
message1.data = b'\x12\x12\x13\x12\x12\x12\x12\x12'
message1.option.CanOption.isCanFd = 0xC0  #bit7,0:std,1canfd  ,bit6,0:no brs 1:brs
message1.option.CanOption.frameType = 1


message2 = TxDataMessage()
message2.messageID.canid.canid = 0x67
message2.dataLeng = 8
message2.data = b'\x12\x12\x13\x12\x12\x12\x12\x12'
message2.option.CanOption.isCanFd = 0xC0  #bit7,0:std,1canfd  ,bit6,0:no brs 1:brs
message2.option.CanOption.frameType = 1

message3 = TxDataMessage()
message3.messageID.canid.canid = 0x22
message3.dataLeng = 8
message3.data = b'\x12\x12\x13\x12\x12\x12\x12\x12'
message3.option.CanOption.isCanFd = 0xC0  #bit7,0:std,1canfd  ,bit6,0:no brs 1:brs
message3.option.CanOption.frameType = 1

message4 = TxDataMessage()
message4.messageID.canid.canid = 0x45
message4.dataLeng = 8
message4.data = b'\x12\x12\x13\x12\x12\x12\x12\x12'
message4.option.CanOption.isCanFd = 0xC0  #bit7,0:std,1canfd  ,bit6,0:no brs 1:brs
message4.option.CanOption.frameType = 1



UpdateCycleMessage("SZ5A6666",message,Pro,0,1,1,1)
# UpdateCycleMessage("SZ5A6666",message1,Pro,0,2,1,1)
# UpdateCycleMessage("SZ5A6666",message2,Pro,0,3,1,1)
# UpdateCycleMessage("SZ5A6666",message3,Pro,0,4,1,1)
# UpdateCycleMessage("SZ5A6666",message4,Pro,0,5,1,1)

EnableCycleMessage("SZ5A6666",Pro,1,1)
# EnableCycleMessage("SZ5A6666",Pro,1,2)
# EnableCycleMessage("SZ5A6666",Pro,1,3)
# EnableCycleMessage("SZ5A6666",Pro,1,4)
# EnableCycleMessage("SZ5A6666",Pro,1,5)


RecvMessage("CAN1",1000)

#RemoveCycleMessage("SZ5A6666",1)
#
# GetCycleMessage("SZ5A6666",1)

# GetMacAddr("SZ5A6666")
# RemoveCycleMessage("SZ5A6666",1)
# RemoveCycleMessage("SZ5A6666",2)
# RemoveCycleMessage("SZ5A6666",3)
# RemoveCycleMessage("SZ5A6666",4)
# RemoveCycleMessage("SZ5A6666",5)







# SetIpAddress("SZ5A6666",b'1233323112312323',23,23,23)
# GetIpSettings("SZ5A6666")







LibExit()