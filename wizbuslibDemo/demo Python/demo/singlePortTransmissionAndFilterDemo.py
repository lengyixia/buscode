import sys
import os
current_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(current_dir)
sys.path.append(parent_dir)

from WizbusCAN import *
from WizbusGlobal import *
import time

WizbusGlobal.LibInit(r'.\dll\wizbus_lib.dll')
channel = []
WizbusGlobal.getAvaliableChannel(Protocol.BusCAN,channel)
print("channel:",channel)

can1=WizbusCAN("CAN1",1000)
can1.open()

test=(c_uint32*2)(0x13,0x34)
int_p_obj = cast(pointer(test),POINTER(c_uint32))
filter = MessageFilter()
filter.directionfilter = 1#tx
filter.filtertype = 0#id过滤
filter.filtermode = 1#黑名单
filter.protocol = 0#can+canfd都接收
filter.idList =int_p_obj
filter.idLeng =2
can1.setFilter(filter)

#设置发送的id起始数值
for i in range(0,5):
    time.sleep(0.3)
    can1.sendCanMsg(i, b'\x12\x21\x22\x22\x22\x22\x22\x22',0x00)
    #6.接收“can1”消息，并且过滤，最后输出列表
    flag = c_uint8()
    id = c_uint32(33)
    dataArray= bytearray(b'')
    timeStamp = c_uint64()
    errcode = c_uint16()
    can1.recvCanMsg(flag,id,dataArray,errcode,timeStamp,3000)
    print("flag:",flag.value)
    print("id:",id)
    print("dataArray:",dataArray.hex())
    print("timeStamp:",timeStamp)
    print("errcode:",errcode)
can1.close()
WizbusGlobal.LibExit()