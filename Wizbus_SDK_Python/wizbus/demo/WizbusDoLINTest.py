import sys
import os
current_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(current_dir)
sys.path.append(parent_dir)

from WizbusGlobal import *
from WizbusLin import *
from WizbusDoLIN import *
from time import *
WizbusGlobal.LibInit(r".\dll\wizbus_lib.dll")
channList = []
WizbusGlobal.getAvaliableChannel(Protocol.BusLIN, channList)
print(channList)
channellin1 = WizbusLIN('LIN1', 10000)
ret1 = channellin1.open()
print('open', ret1)
ret2 = channellin1.setLinBaudRate(19200)
print('setLinBaudRate', ret2)
ret3 = channellin1.setLinVersion(LinVersion.Version2_0)
print('setLinVersion', ret3)
channelDolin1 = WizbusDoLIN(channellin1, DoLINWorkMode.Slave, 0x1)
ret4 = channelDolin1.enableDoLin(True)
print('enableDolin', ret4)
ret5 = channelDolin1.setDolinMode(DoLINWorkMode.Master, 0x2)
print('setDolinMode', ret5)
ret6 = channelDolin1.setDoLinPadding(True, 0x77)
print('setDoLinPadding', ret6)
ret7 = channelDolin1.setDoLinStMin(100)
print('setDolinSTmin', ret7)