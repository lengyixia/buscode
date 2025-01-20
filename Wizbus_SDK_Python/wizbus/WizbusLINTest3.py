from WizbusGlobal import *
from WizbusLin import *

WizbusGlobal.LibInit()

channelLin1 = WizbusLIN('LIN1', 1000)
channelLin1.open()
channelLin1.setLinBaudRate(19200)
channelLin1.setLinVersion(LinVersion.Version2_0)

channelLin2 = WizbusLIN('LIN2', 1000)
channelLin2.open()
channelLin2.setLinBaudRate(19200)
channelLin2.setLinVersion(LinVersion.Version2_0)

ret = channelLin1.createScheduleTable("Lin1ScheduleTable")
print("createScheduleTable", ret)
id1 = LINID()
id1.linid = 0x23
data1 = b'\x11\x11\x11\x11\x22\x22\x22\x22'
ret = channelLin1.addScheduleData("Lin1ScheduleTable", id1, data1, 1000)
print("addScheduleData1", ret)

id2 = LINID()
id2.linid = 0x13
data2 = b'\x22\x22\x22\x22\x11\x11\x11\x11'
ret = channelLin1.addScheduleData("Lin1ScheduleTable", id2, data2, 1000)
print("addScheduleData2", ret)

ret = channelLin1.startScheduleTable("Lin1ScheduleTable")
print("startScheduleTable", ret)

ret = channelLin2.linMasterSendData(0x23, b'')

WizbusGlobal.LibExit()
