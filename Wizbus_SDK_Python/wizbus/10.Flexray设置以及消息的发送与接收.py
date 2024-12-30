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

#使能接收fr的窗口

EnableRecvByFrChn("fr1",1)
EnableRecvByFrChn("fr2",1)
#fibex文件加载
LoadFibexFile("fr1",r'C:\users\波波\Desktop\DBC\FlexaryDemo.xml')
LoadFibexFile("fr2",r'C:\users\波波\Desktop\DBC\FlexaryDemo.xml')


#配置wizbus flexray 通讯参数
SetFrProtocolPara("fr1","CEM",0)
SetFrProtocolPara("fr2","VGM",0)

# 修改flexray的信号的rawvalue数值和phyvalue数值
ChangeFrSignalRawValue("fr1","AsdmBackBoneFr14","ValtPrkgFailrNotif_UB",2)
r8 = ChangeFrSignalPhyValue("fr1","AsdmBackBoneFr14","ObjFrntRi2DstLgtOfObjFrntRi",200)
print(r8,"r8")

#开始发送flexray的消息
r10 = StartSendFrFrame("fr1","AsdmBackBoneFr14")
print(r10,"r10")

for i in range(0,100):
    RecvFrMsg("fr2",300)


#停止发送flexray的消息
r11 = StopSendFrFrame("fr1","AsdmBackBoneFr14")
print(r11,"r11")


