import sys
import os
current_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(current_dir)
sys.path.append(parent_dir)

from WizbusGlobal import *
from WizbusLin import *
WizbusGlobal.LibInit(r".\dll\wizbus_lib.dll")
chnList = []
ret1 = WizbusGlobal.getAvaliableChannel(Protocol.BusLIN ,chnList)
print('getAvaliableChannel', ret1)
print(chnList)
linChannel = WizbusLIN(chnList[0], 1000)
ret2= linChannel.open()
print('open', ret2)
ret3 = linChannel.setLinVersion(LinVersion.Version1_3)
print('setLinVersion', ret3)
ret4 = linChannel.setLinBaudRate(19200)
print('setLinBaudRate', ret4)
data1 = b'\x11\x22\x33\x44\x55\x66\x77\x88'
ret5 = linChannel.linMasterSendData(0x10, data1)
print('linMasterSendData', ret5)
data2 = b'\x33\x44\x55\x66\x77\x88\x99\x11'
ret6 = linChannel.setLinSlaveData(0x1, data2, True)
print('setLinSlaveData', ret6)
ret7 = linChannel.EnableSlaveData(0x1, True, True)
print('EnableSlaveData', ret7)
ret8 = linChannel.clearSlaveData(0x1, True)
print('clearSlaveData', ret8)

WizbusGlobal.LibExit()
