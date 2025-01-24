import sys
import os
current_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(current_dir)
sys.path.append(parent_dir)

from WizbusGlobal import *
from WizbusFlexray import *
from threading import Thread
import time

# 初始化dll，并启动iEngine_Pro
WizbusGlobal.LibInit()
time.sleep(0.1)
# 获取在线的所有的flexray通道
frList = []
WizbusGlobal.getAvaliableChannel(Protocol.BusFLEXRAY, frList)

# 实例化并打开flexray通道
channelFr1 = WizbusFR('fr1', 1000)
channelFr1.open()
channelFr2 = WizbusFR('fr2', 1000)
channelFr2.open()

# fibex文件加载
channelFr1.loadFibexFile("D:\devTool\SDB20102_EX11_BackboneFR_210430.xml")
channelFr2.loadFibexFile("D:\devTool\SDB20102_EX11_BackboneFR_210430.xml")

# 对指定的通道取消加载fibex文件
channelFr2.unloadFibexFile()

# 对指定通道的ECU列表输出
list_fr1 = []
channelFr1.getFibexEcuList(list_fr1)
list_fr2 = []
channelFr2.getFibexEcuList(list_fr2)

#配置wizbus flexray 通讯参数
channelFr1.setFrProtocolPara("CEM",0)
channelFr2.setFrProtocolPara("VGM",0)

# 把数据库中节点配置信息导出到文件
channelFr1.exportEcuParaToFile('VGM', r'D:/devTool/xml/fr1Test.xml')
channelFr2.exportEcuParaToFile('CEM', r'D:/devTool/xml/fr2Test.xml')

# 通过消息名称输出该消息下的signal列表
list_signalIn = []
channelFr1.getFrSignalsInFrame('AsdmBackBoneFr14', list_signalIn)
print(list_signalIn)

# 获取信号的phyvalue以及rawvalue
rawvalue = c_int64(0)
channelFr1.getFrSignalRawValue("AsdmBackBoneFr14", "ValtPrkgFailrNotif_UB", rawvalue)
print('rawvalue', rawvalue)
phyvalue = c_int64(0)
channelFr1.getFrSignalRawValue("AsdmBackBoneFr14", "ObjFrntRi2DstLgtOfObjFrntRi", phyvalue)
print('phyvalue', phyvalue)

# 获取所有消息名称以及信号名称
list_frame = []
channelFr1.getAllFrFrameNames(list_frame)
print('所有的消息名称如下: ', list_frame)
list_signal = []
channelFr1.getAllFrSignalNames(list_signal)
print('所有的信号名称如下: ', list_signal)

WizbusGlobal.LibExit()
