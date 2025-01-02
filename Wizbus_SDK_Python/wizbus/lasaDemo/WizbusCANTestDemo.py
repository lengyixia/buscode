from WizbusCAN import *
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

can1=WizbusCAN("CAN1",1000)
print(can1.openChn())
print(can1.enableRecvByChn())
print("setCanBaudrate")
print(can1.setCanBaudrate(800000))

print("setCanfdOption")
print(can1.setCanfdOption(True,True))

print("setCanDataBaudrate")
print(can1.setCanDataBaudrate(800000))

print("setCanTxQueueType")
print(can1.setCanTxQueueType(0x01))

print("setCanWorkMode")
print(can1.setCanWorkMode(0x01))

print("setCanTxQueueType")
print(can1.setCanTxQueueType(0x01))

print("enableCanResistor")
print(can1.enableCanResistor(True))

print("getCanSamplePointList")
rate=c_uint64()
rate=800000
print(can1.getCanSamplePointList(rate,True))

print("setCanSamplePoint")
sample = SamplePoint()
sample.baudrate = 5000
sample.sample = 3.1
sample.pro_seg = 0
sample.phase_seg1 = 0
sample.phase_seg2 = 0
sample.preDivider = 0
sample.rJumpwidth = 0
# print(can1.setCanSamplePoint(sample,0,0))
print("sendCanDataMsg")
print(can1.sendCanDataMsg(0x12, b'\x11\x22\x22\x22\x22\x22\x22\x22'))

print("recvCanMsg")
print(can1.recvCanMsg(1000))

print(can1.closeChn())
print(WizbusGlobal.LibExit())
