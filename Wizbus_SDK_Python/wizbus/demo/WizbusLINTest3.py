import sys
import os
current_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(current_dir)
sys.path.append(parent_dir)

from WizbusGlobal import *
from WizbusLin import *

WizbusGlobal.LibInit()
time.sleep(5)
# chnList = []
# WizbusGlobal.getAvaliableChannel(Protocol.BusLIN, chnList)
channelLin1 = WizbusLIN('LIN21', 1000)
channelLin1.open()
channelLin1.setLinBaudRate(19200)
channelLin1.setLinVersion(LinVersion.Version2_0)

channelLin2 = WizbusLIN('LIN22', 1000)
channelLin2.open()
channelLin2.setLinBaudRate(19200)
channelLin2.setLinVersion(LinVersion.Version2_0)

channelLin1.loadLdfFile("D:\devTool\ZSDB122403_BX1E_High_12V_DHU2Cfg_IHU_LIN2_230111.ldf")
channelLin2.loadLdfFile("D:\devTool\ZSDB122403_BX1E_High_12V_DHU2Cfg_IHU_LIN2_230111.ldf")

ret = channelLin2.createScheduleTable("Lin1ScheduleTable")
print("createScheduleTable", ret)
id1 = LINID()
id1.linid = 0x23
data1 = b'\x11\x11\x11\x11\x22\x22\x22\x22'
ret = channelLin2.addScheduleData("Lin1ScheduleTable", id1, data1, 1000)
print("addScheduleData1", ret)

id2 = LINID()
id2.linid = 0x13
data2 = b'\x22\x22\x22\x22\x11\x11\x11\x11'
ret = channelLin1.addScheduleData("Lin1ScheduleTable", id2, data2, 1000)
print("addScheduleData2", ret)

ret = channelLin1.addScheduleLdfFrame('CdsmIhu_Lin2Fr01_IHU_LIN2', 'SldgCSDPosn_IHU_LIN2', 1, False, 100)

ret = channelLin2.startScheduleTable("Lin1ScheduleTable")

print("startScheduleTable", ret)

time.sleep(20)

WizbusGlobal.LibExit()
