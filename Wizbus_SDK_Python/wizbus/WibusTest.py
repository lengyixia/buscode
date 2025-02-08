import numbers
import sys
import os

from WizbusGlobal import *
from WizbusLin import *
WizbusGlobal.LibInit()
time.sleep(10)
channel1 = WizbusLIN("LIN13", 1000)
ret = channel1.open()
print("open", ret)
ret = channel1.setLinVersion(LinVersion.Version2_0)
print("setLinVersion", ret)
ret = channel1.setLinBaudRate(19200)
print("setLinBaudRate", ret)

ret = channel1.setLinSlaveData(0x1, b'\x11\x22\x33\x44\x55\x66\x77\x88', 0)
ret = channel1.setLinSlaveData(0x2, b'\x11\x22\x33\x44\x55\x66\x77\x88', 0)
ret = channel1.setLinSlaveData(0x3, b'\x11\x22\x33\x44\x55\x66\x77\x88', 0)
ret = channel1.setLinSlaveData(0x4, b'\x11\x22\x33\x44\x55\x66\x77\x88', 0)
ret = channel1.setLinSlaveData(0x5, b'\x11\x22\x33\x44\x55\x66\x77\x88', 0)
ret = channel1.setLinSlaveData(0x6, b'\x11\x22\x33\x44\x55\x66\x77\x88', 0)
ret = channel1.setLinSlaveData(0x7, b'\x11\x22\x33\x44\x55\x66\x77\x88', 0)
ret = channel1.setLinSlaveData(0x8, b'\x11\x22\x33\x44\x55\x66\x77\x88', 0)
ret = channel1.setLinSlaveData(0x9, b'\x11\x22\x33\x44\x55\x66\x77\x88', 0)
ret = channel1.setLinSlaveData(0x10, b'\x11\x22\x33\x44\x55\x66\x77\x88', 0)
ret = channel1.setLinSlaveData(0x11, b'\x11\x22\x33\x44\x55\x66\x77\x88', 0)
ret = channel1.setLinSlaveData(0x12, b'\x11\x22\x33\x44\x55\x66\x77\x88', 0)
ret = channel1.setLinSlaveData(0x13, b'\x11\x22\x33\x44\x55\x66\x77\x88', 0)
ret = channel1.setLinSlaveData(0x14, b'\x11\x22\x33\x44\x55\x66\x77\x88', 0)
ret = channel1.setLinSlaveData(0x15, b'\x11\x22\x33\x44\x55\x66\x77\x88', 0)
ret = channel1.EnableSlaveData(-1, True, 0)

number=0
print("setLinSlaveData", ret)
def rxmessage(para):
    global number
    obj = para.__getitem__(0)
    dataLen = obj.dataLeng
    rec_data = obj.data
    data = []
    if dataLen > 0:
        for ch in rec_data[:dataLen - 1]:
            data.append(ch)
    print("data", data)

    if obj.messageID.linid.linid == 0x01:
        arr = bytearray(data)
        WizbusGlobal.encodeDataByRaw(arr, 33, 7, False, number)
        WizbusGlobal.encodeDataByRaw(arr, 49, 7, False, number)
        number=number+1
        print("arr", arr)
        # channel1.setLinSlaveData(obj.messageID.linid.linid, bytes(arr), 0)
    if obj.messageID.linid.linid == 0x03:
        arr = bytearray(data)
        WizbusGlobal.encodeDataByRaw(arr, 33, 7, False, number)
        WizbusGlobal.encodeDataByRaw(arr, 49, 7, False, number)
        print("arr", arr)
        number=number+1
        # channel1.setLinSlaveData(obj.messageID.linid.linid, bytes(arr), 0)



Rxmes  = CFUNCTYPE(None,POINTER(RxDataMessage))
callback_rx = Rxmes(rxmessage)


print("EnableSlaveData", ret)
ret = channel1.setMsgRecvCallBack(callback_rx)
print("setMsgRecvCallBack", ret)
while 1:
    time.sleep(1)

