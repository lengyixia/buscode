#运行条件：有两个能正常通信的Wizbus4 CAN口，端口名分别为CAN1 CAN2，可在iEngine里修改端口名
import sys
import os
current_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(current_dir)
sys.path.append(parent_dir)

from WizbusCAN import *
from WizbusGlobal import *
import time
from threading import Thread

#线程1 CAN1上发送
def sendCAN1(can1,CAN1id,CAN1data):
    for i in range(0,100):
        time.sleep(0.01)
        CAN1id = (CAN1id + 0x01) & 0xFF
        ret= can1.sendCanMsg( CAN1id, CAN1data,0x00)
        print("sendCAN1success:",ret)

#线程2 CAN2上发送
def sendCAN2(can2,CAN2id,CAN2data):
    for i in range(0,100):
        time.sleep(0.01)
        CAN2id = (CAN2id+0x01)&0xFF
        ret= can2.sendCanMsg( CAN2id, CAN2data,0x00)
        print("sendCAN2success:",ret,)
    
WizbusGlobal.LibInit(r'.\dll\wizbus_lib.dll')
channel = []
WizbusGlobal.getAvaliableChannel(Protocol.BusCAN,channel)
print("channel:",channel)

can1=WizbusCAN("CAN1",1000)
can1.open()

can2=WizbusCAN("CAN2",1000)
can2.open()

test=(c_uint32*2)(0x13,0x34)
int_p_obj = cast(pointer(test),POINTER(c_uint32))
filter1 = MessageFilter()
filter1.directionfilter = 1
filter1.filtertype = 0
filter1.filtermode = 1
filter1.protocol = 0
filter1.idList =int_p_obj
filter1.idLeng =2
can1.setFilter(filter1)

test=(c_uint32*2)(0x13,0x34)
int_p_obj = cast(pointer(test),POINTER(c_uint32))
filter2 = MessageFilter()
filter2.directionfilter = 1
filter2.filtertype = 0
filter2.filtermode = 1
filter2.protocol = 0
filter2.idList =int_p_obj
filter2.idLeng =2
can2.setFilter(filter2)

def rxmessage(para):
       obj = para.__getitem__(0)
       Len = obj.dataLeng
       rec_data = obj.data
       
       data = []
       data.append([hex(rec_data[i]) for i in range(0, Len)])
       if obj.messageID.linid.linid == 0:
          if obj.messageID.canid.canid == 0:
            if obj.messageID.flexrayid.slotid == 0:
                raise AttributeError("id callback wrong")
            else:
                id =hex(obj.messageID.flexrayid.slotid)
          else:
              id = hex(obj.messageID.canid.canid)
       else:
          id = hex(obj.messageID.linid.linid)
       print(id,data)
       return id,data

Rxmes  = CFUNCTYPE(None,POINTER(RxDataMessage))
callback_rx = Rxmes(rxmessage)
can2.setMsgRecvCallBack(callback_rx)
#设置CAN1上发送的id和data,设置CAN2上发送的id和data
CAN1id = 0x01
CAN1data = b'\x11\x11\x11\x11\x11\x11\x11\x11'
CAN2id = 0x02
CAN2data = b'\x22\x22\x22\x22\x22\x22\x22\x22'
 #线程的传参设置
can1Thread = Thread(target=sendCAN1, kwargs={"can1": can1,"CAN1id": CAN1id, "CAN1data": CAN1data})
can2Thread= Thread(target=sendCAN2, kwargs={"can2": can2,"CAN2id": CAN2id, "CAN2data": CAN2data})
#8.开启三个线程
print("start")
can1Thread.start()
can2Thread.start()

time.sleep(5)
can1Thread.join()
can2Thread.join()
can1.close()
can2.close()
#使用BusInsight_Pro查看发送的消息个数
WizbusGlobal.LibExit()