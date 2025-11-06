import sys
import os
current_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(current_dir)
sys.path.append(parent_dir)

from WizbusDoCAN import *
from WizbusGlobal import *
import time
from threading import Thread

#"CAN1"发送诊数据
def send1(doCan1,data):
    ret=doCan1.sendDoCanData(data,100)
    print("send1:",ret)

def receive1(doCan1,maxwaittime):
    time.sleep(0.2)
    data=bytearray(b'')
    doCan1.recvDoCanData(data,maxwaittime)
    print("receive1:",data.hex())

def send2(doCan2, data):
    ret = doCan2.sendDoCanData(data,100)
    print("send2:",ret)

def receive2(doCan2,maxwaittime):
    time.sleep(0.1)
    data=bytearray(b'')
    doCan2.recvDoCanData(data,maxwaittime)
    print("receive2:",data.hex())

print(WizbusGlobal.LibInit(r"lib/Dll_x64/wizbus_lib.dll"))
channel = []
WizbusGlobal.getAvaliableChannel(Protocol.BusCAN,channel)
print(channel)

can1=WizbusCAN("CAN1",1000)
print(can1.open())
print(can1.setRecieveEanbled())
print("setCanBaudrate")
print(can1.setCanBaudrate(CanBaudrate.BAUDRATE_800000.value))
doCan1=WizbusDoCAN(can1)
doCan1.setDoCanIds(0x14,0x12)
doCan1.setDoCanReqExtId(0x03,True)
doCan1.setDoCanRespExtId(0x04,True)
doCan1.setDoCanReqPaddingData(0xFF,True)
doCan1.setDoCanFlowControlSTmin(111)
doCan1.setDoCanFlowControlBlockSize(32)
doCan1.setDoCanFlowControlPaddingData(0xEE,True)

can2=WizbusCAN("CAN2",1000)
print(can2.open())
print(can2.setRecieveEanbled())
print("setCanBaudrate")
print(can2.setCanBaudrate(CanBaudrate.BAUDRATE_800000.value))
doCan2=WizbusDoCAN(can2)
doCan2.setDoCanIds(0x12,0x14)
doCan2.setDoCanReqExtId(0x04,True)
doCan2.setDoCanRespExtId(0x03,True)
doCan2.setDoCanReqPaddingData(0xEE,True)
doCan2.setDoCanFlowControlSTmin(111)
doCan2.setDoCanFlowControlBlockSize(32)
doCan2.setDoCanFlowControlPaddingData(0xDD,True)

doCan1SendThread = Thread(target=send1, kwargs={"doCan1":doCan1,"data": b"\x11\x01"})
doCan1ReceiveThread= Thread(target=receive1, kwargs={"doCan1":doCan1,"maxwaittime": 300})
doCan2SendThread = Thread(target=send2, kwargs={"doCan2": doCan2, "data": b"\x10\x01"})
doCan2ReceiveThread = Thread(target=receive2, kwargs={"doCan2": doCan2, "maxwaittime": 300})
doCan1SendThread.start()
time.sleep(0.1)
doCan2ReceiveThread.start()
time.sleep(0.1)
doCan2SendThread.start()
time.sleep(0.1)
doCan1ReceiveThread.start()
time.sleep(10)
doCan1.clearDoCanConfig()
doCan2.clearDoCanConfig()
can1.close()
can2.close()
print(WizbusGlobal.LibExit())
