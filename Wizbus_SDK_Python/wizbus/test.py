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
print(can1.closeChn())
print(WizbusGlobal.LibExit())
