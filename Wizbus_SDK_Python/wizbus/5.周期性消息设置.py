from Wizbus import *
import time
import re


#dll导入
load_dll(r'.\wizbus_lib.dll')
LibInit()


#获取版本号
version=GetLibVersion()
print(version)
time.sleep(1)


#获取设备名称以及通道名称
GetAvaliableChns()


#打开通道
OpenCanChn("CAN1",1000)
OpenCanChn("CAN3",1000)




#周期性消息设定
message1 = TxDataMessage()
message1.messageID.canid.canid = 0x34
message1.dataLeng = 8
message1.data = b'\x12\x12\x13\x12\x12\x12\x12\x12'
message1.option.CanOption.isCanFd = 0x00  #bit7,0:std,1canfd  ,bit6,0:no brs 1:brs
message1.option.CanOption.frameType = 0


message2 = TxDataMessage()
message2.messageID.canid.canid = 0x67
message2.dataLeng = 8
message2.data = b'\x12\x12\x13\x12\x12\x12\x12\x12'
message2.option.CanOption.isCanFd = 0x00  #bit7,0:std,1canfd  ,bit6,0:no brs 1:brs
message2.option.CanOption.frameType = 0

message3 = TxDataMessage()
message3.messageID.canid.canid = 0x22
message3.dataLeng = 8
message3.data = b'\x12\x12\x13\x12\x12\x12\x12\x12'
message3.option.CanOption.isCanFd = 0x00  #bit7,0:std,1canfd  ,bit6,0:no brs 1:brs
message3.option.CanOption.frameType = 0

message4 = TxDataMessage()
message4.messageID.canid.canid = 0x45
message4.dataLeng = 8
message4.data = b'\x12\x12\x13\x12\x12\x12\x12\x12'
message4.option.CanOption.isCanFd = 0x00  #bit7,0:std,1:canfd  ,bit6,0:no brs 1:brs
message4.option.CanOption.frameType = 0


message = TxDataMessage()
message.messageID.canid.canid = 0x45
message.dataLeng = 8
message.data = b'\x12\x12\x13\x12\x12\x12\x12\x12'
message.option.CanOption.isCanFd = 0x00  #bit7,0:std,1canfd  ,bit6,0:no brs 1:brs
message.option.CanOption.frameType = 0



#设置周期性消息
SetCycleMsgInHw("CAN1",1,1,1,message)

set_id = message.messageID.canid.canid
set_dataLeng = message.dataLeng
set_data = message.data
set_option = message.option.CanOption.isCanFd
set_frametype = message.option.CanOption.frameType


# SetCycleMsgInHw("CAN1",message1,2,1,1)
# SetCycleMsgInHw("CAN1",message2,3,1,1)
# SetCycleMsgInHw("CAN1",message3,4,1,1)
# SetCycleMsgInHw("CAN1",message4,5,1,1)


a,b,c,d = GetCycleMsgInHw("CAN1",1)
print(set_id,set_dataLeng,set_data,set_option,set_frametype)

print(type(str(set_data)))
set_data_str = str(set_data)
def extract_numbers(text):
    pattern = r'\d+'
    numbers = re.findall(pattern,text)
    for i in range(0,len(numbers)):
        numbers[i] = int(numbers[i])
    return numbers

set_data_list = extract_numbers(set_data_str)

print("set",set_data_list)

data = a.data
data = data[0:a.dataLeng]
for i in range(0,len((data))):
    data[i] = hex(data[i])
    data[i] = int(data[i][2:])


print(a.messageID.canid.canid,a.dataLeng,data,a.option.CanOption.isCanFd,a.option.CanOption.frameType)

#使能周期性消息
EnableCycleMsgInHw("CAN1",1,1)
# EnableCycleMsgInHw("CAN1",1,2)
# EnableCycleMsgInHw("CAN1",1,3)
# EnableCycleMsgInHw("CAN1",1,4)
# EnableCycleMsgInHw("CAN1",1,5)



#移除周期性消息
DelCycleMsgInHw("CAN1",0)
DelCycleMsgInHw("CAN1",1)
DelCycleMsgInHw("CAN1",2)
DelCycleMsgInHw("CAN1",3)
DelCycleMsgInHw("CAN1",4)
DelCycleMsgInHw("CAN1",5)


time.sleep(2)

LibExit()