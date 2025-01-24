import sys
import os
current_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(current_dir)
sys.path.append(parent_dir)

from WizbusDoCAN import *
from WizbusGlobal import *
import binascii
import ctypes
import struct
import time

print(WizbusGlobal.LibInit(r".\dll\wizbus_lib.dll"))
channel = []
WizbusGlobal.getAvaliableChannel(Protocol.BusCAN,channel)
print(channel)

can1=WizbusCAN("CAN2",1000)
print(can1.open())
print(can1.setRecieveEanbled())
print("setCanBaudrate")
print(can1.setCanBaudrate(CanBaudrate.BAUDRATE_800000.value))

doCan1=WizbusDoCAN(can1)
print("setUseBrsDiagnostic")
doCan1.setUseBrsDiagnostic(False)


print("enableCanfdForDoCAN")
print(doCan1.enableCanfdForDoCAN(False,16))

print("setDoCanIds")
print(doCan1.setDoCanIds(0x01,0x02))

print("setDoCanReqExtId")
print(doCan1.setDoCanReqExtId(0x03,True))

print("setDoCanRespExtId")
print(doCan1.setDoCanRespExtId(0x04,True))

print("setDoCanReqPaddingData")
print(doCan1.setDoCanReqPaddingData(0xFF,True))

print("setDoCanFlowControlSTmin")
print(doCan1.setDoCanFlowControlSTmin(111))

print("setDoCanFlowControlBlockSize")
print(doCan1.setDoCanFlowControlBlockSize(32))

print("setDoCanFlowControlPaddingData")
print(doCan1.setDoCanFlowControlPaddingData(0xee,True))

print("sendDoCanData")
data=bytes([0x11,0x01])
print(doCan1.sendDoCanData(data,1000))

print("recvDoCanData")
data=bytearray(b'')
print(doCan1.recvDoCanData(data,6000))
print(data.hex())

def receiveDoCanMsg(data:POINTER(c_uint8),dataLen:c_uint16):
    print(dataLen)
    buffer = bytearray(dataLen)
    for i in range(dataLen):
        buffer[i] = data[i]
    print(buffer.hex())

Rxmes  = CFUNCTYPE(None,POINTER(c_uint8),c_uint16)
callback_rx = Rxmes(receiveDoCanMsg)
print("setRecvDoCanDataCallBack")
print(doCan1.setRecvDoCanDataCallBack(callback_rx))

print("clearRecvDoCanDataCallBack")
print(doCan1.clearRecvDoCanDataCallBack())

print("clearDoCanConfig")
print(doCan1.clearDoCanConfig())
time.sleep(1)
print("closeChannel")
print(can1.close())

print(WizbusGlobal.LibExit())
