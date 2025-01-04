from WizbusCAN import *
from WizbusGlobal import *
# from WizbusMessage import *
import binascii
import ctypes
import struct
import time

print(WizbusGlobal.LibInit(r".\dll\wizbus_lib.dll"))
channel = []
WizbusGlobal.getAvaliableChannel(Protocol.BusCAN,channel)
print(channel)

can1=WizbusCAN("CAN1",1000)
print("open")
print(can1.open())

print("setRecieveEanbled")
print(can1.setRecieveEanbled())

print("setCanBaudrate")
print(can1.setCanBaudrate(CanBaudrate.BAUDRATE_800000.value))

print("setCanfdOption")
print(can1.setCanfdEnable(True))

print("setCanDataBaudrate")
print(can1.setCanDataBaudrate(CanFdBaudrate.BAUDRATE_2000000.value))

print("setCanWorkMode")
print(can1.setCanWorkMode(0x01))

print("setCanTxQueueType")
print(can1.setCanTxQueueType(0x01))

print("setCanResistorState")
print(can1.setCanResistorState(True))


print("getCanSamplePoint")
sample = SamplePoint()
sampleListLen = bytes('', 'utf-8').zfill(1)
print(sampleListLen.hex())
print(sample.sample)
print(can1.getCanSamplePoint(CanBaudrate.BAUDRATE_800000.value,sample,sampleListLen,False))
print(sample.sample)
print(sampleListLen.hex())

print("setCanSamplePoint")

sample.baudrate =CanBaudrate.BAUDRATE_500000.value #500k
sample.sample = 87.5
sample.pro_seg = 12
sample.phase_seg1 = 12
sample.phase_seg2 = 1
sample.preDivider = 2
sample.rJumpwidth = 1
print(can1.setCanSamplePoint(sample,0))


can2=WizbusCAN("CAN2",1000)
print("open")
print(can2.open())

print("setRecieveEanbled")
print(can2.setRecieveEanbled())

print("setCanBaudrate")
print(can2.setCanBaudrate(CanBaudrate.BAUDRATE_800000.value))

print("setCanfdOption")
print(can2.setCanfdEnable(True))

print("setCanDataBaudrate")
print(can2.setCanDataBaudrate(CanFdBaudrate.BAUDRATE_2000000.value))

print("setCanWorkMode")
print(can2.setCanWorkMode(0x01))

print("setCanTxQueueType")
print(can2.setCanTxQueueType(0x01))

print("setCanResistorState")
print(can2.setCanResistorState(True))

print(can2.setCanSamplePoint(sample,0))

print("sendCanMsg")
print(can1.sendCanMsg(0x4, b'\x12\x21\x22\x22\x22\x22\x22\x22',0x80))

print("recvCanMsg")
flag = c_uint8()
id = c_uint32(33)
dataptr= bytes('', 'utf-8').zfill(64)
readDataLen = c_uint8(64)
timeinfo = c_uint64()
errcode = c_uint16()
print(id.value)
print(can2.recvCanMsg(flag,id,dataptr,readDataLen,timeinfo,errcode,3000))
print(dataptr.hex())
print(readDataLen.value)
print(id.value)

print(can1.closeChannel())
print(can2.closeChannel())
print(WizbusGlobal.LibExit())
