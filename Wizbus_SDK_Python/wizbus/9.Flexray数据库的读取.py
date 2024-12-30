from Wizbus import *
import time

load_dll("./wizbus_lib.dll")
LibInit()
time.sleep(0.1)
#获取在线的所有的flexray通道
GetAvaliableFrChns()

#打开flexray 通道
OpenFrChn("fr1",300)
OpenFrChn("fr2",300)

#fibex文件加载
LoadFibexFile("fr1",r'C:\users\波波\Desktop\DBC\FlexaryDemo.xml')
LoadFibexFile("fr2",r'C:\users\波波\Desktop\DBC\FlexaryDemo.xml')



#对指定的通道取消加载fibex文件
# UnLoadFibexFile("fr1")



#对指定通道的ECU列表输出
list_fr1 = GetFibexEcuList("fr1")
print(list_fr1)
list_fr2 = GetFibexEcuList("fr2")
print(list_fr2)

#配置wizbus flexray 通讯参数
SetFrProtocolPara("fr1","CEM",0)
SetFrProtocolPara("fr2","VGM",0)

# 把数据库中节点配置信息导出到文件
ExportEcuParaToFile("fr1","VGM",r"D:/xml/uu.xml")
ExportEcuParaToFile("fr2","CEM",r"D:/xml/uu.xml")





# 通过消息名称输出改消息下的signal列表
signallist = GetFrSignalsInFrame("fr1","AsdmBackBoneFr14")
print(signallist)




# 获取信号的phyvalue以及rawvalue
rawvalue = GetFrSignalRawValue("fr1","AsdmBackBoneFr14","ValtPrkgFailrNotif_UB")
print(rawvalue)
phyvalue = GetFrSignalPhyValue("fr1","AsdmBackBoneFr14","ObjFrntRi2DstLgtOfObjFrntRi")
print(phyvalue)




# 获取所有的消息名称以及信号名称
r17 = GetAllFrFrameNames("fr1")
print(r17,"r17")
r18 = GetAllFrSignalNames("fr1")
print(r18,"r18")

# 获取消息对象
message = GetFrFrameInfo("fr1","AsdmBackBoneFr14")
print(message.slotId,message.baseCycle,message.cycleRepetition)


# 获取信号对象
signal = GetFrSignalInfo("fr1","ObjFrntRi2DstLgtOfObjFrntRi")
print(signal.maxPhyValue,signal.minPhyValue,signal.valueRange)


LibExit()