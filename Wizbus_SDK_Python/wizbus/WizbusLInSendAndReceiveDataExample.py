from WizbusGlobal import *
from WizbusLin import *
WizbusGlobal.LibInit('.\wizbus_lib.dll')
chhlist = []
WizbusGlobal.getAvaliableChannel(Protocol.BusLIN, chhlist)
print(chhlist)
devNameList = []
WizbusGlobal.getDeviceNames(devNameList)
print(devNameList)
channelLin1 = WizbusLIN(chhlist[0], 10000)
channelLin1.open()
print(channelLin1.setLinVersion(LinVersion.Version2_0))
print(channelLin1.setLinBaudRate(19200))
slaveIdList = []
print(channelLin1.getSlaveIds(slaveIdList, False))
print(slaveIdList)
data1 = b'\x11\x22\x33\x44\x55\x66\x77\x88'
print(channelLin1.linMasterSendData(0x11, data1))
data2 = b'\x22\x33\x44\x55\x66\x77\x88\x99'
print(channelLin1.setLinSlaveData(0x33, data2, True))
print(channelLin1.EnableSlaveData(0x33, True, True))
channelLin1.linMasterSendData(0x33, b'')
slaveIdList = []
print(channelLin1.getSlaveIds(slaveIdList, True))

print(slaveIdList)
WizbusGlobal.LibExit()