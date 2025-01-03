from WizbusDoCAN import *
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
print(channel)


can1=WizbusCAN("CAN1",1000)
print(can1.open())
print(can1.setRecieveEanble())
# print("setCanBaudrate")
# print(can1.setCanBaudrate(800000))

# doCan1=WizbusDoCAN(can1,False)
# print("setUseBrsDiagnostic")
# doCan1.setUseBrsDiagnostic(False)
# print("enableDoCanByChn")
# doCan1.enableDoCanByChn(True)
# print("enableDoCanCanfd")
# doCan1.enableDoCanCanfd(False,16)
# print("setDoCanIds")
# doCan1.setDoCanIds(0x01,0x02)
# print("setDoCanReqExtId")
# doCan1.setDoCanReqExtId(0x03)
# print("setDoCanReqPaddingData")
# doCan1.setDoCanReqPaddingData(0xFF,True)
# print("setDoCanRespExtId")
# doCan1.setDoCanRespExtId(0xFF,True)
# print("setDoCanFlowControlSTmin")
# doCan1.setDoCanFlowControlSTmin(100)
# print("setDoCanFlowControlBlockSize")
# doCan1.setDoCanFlowControlBlockSize(0)
# print("setDoCanFlowControlPaddingData")
# doCan1.setDoCanFlowControlPaddingData(0xff,True)
# print("sendDoCanData")
# data=bytes([0x11,0x01])
# doCan1.sendDoCanData(data,0x00)
# print("recvDoCanData")
# doCan1.recvDoCanData(3000)
# print("clearDoCanConfig")
# doCan1.clearDoCanConfig()
print("closeChn")
print(can1.closeChn())
print(WizbusGlobal.LibExit())
