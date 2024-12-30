#Dolin诊断

from Wizbus import *
import time



#导入dll库
load_dll(r'.\wizbus_lib.dll')
LibInit()

#获取版本号
version = GetLibVersion()
print(version)

#获取lin接口
time.sleep(0.1)
GetAvaliableLinChns()
#打开linchannel
OpenChn("LIN1",300)
OpenChn("LIN3",300)
#使能lin缓冲区
EnableRecvByLinChn("LIN1",1)
EnableRecvByLinChn("LIN3",1)

#使能lin
a = EnableDoLin("LIN1",1)
a1 = EnableDoLin("LIN3",1)
print(a,"a",a1,"a1")


#设置lin1为主机模式
b = SetDoLinMode("LIN1",0)
#设置lin3为从机模式
b1 = SetDoLinMode("LIN3",1)
print(b,"b",b1,"b1")


#设置padding数值
# c = SetDoLinPadding("LIN1",0,3)
# print(c,"c")

#设置两帧间隔
# d = SetDoLinStMin("LIN1",1)
# print(d,"d")

#master发送nad
e = SetDoLinMasterNad("LIN1",3)
print(e,'e')

#salve发送nad
f = SetDoLinSlaveNad("LIN3",3)
print(f,"f")

#data:发送的诊断数据
data = b'\x11\x22\x33\x44\x55\x66'
time.sleep(0.1)


#在LIN1上发送诊断数据
SendDoLinData("LIN1",data,6)
time.sleep(0.02)
SendDoLinData("LIN1",data,0)# 发送数据3d


time.sleep(0.1)
#在LIN3上接收LIN1发的诊断数据
resp = RecvDoLinData("LIN3",800)


if resp ==0:
    #从机返回发送data
  # 主设备发送3d
    time.sleep(0.1)
    resp1 = SendDoLinData("LIN3", b'\x11\x22\x33\x44\x85\x66',6)
    print(resp1,"send on lIN3")
    #在主机上接收从机返回发送的data
    time.sleep(0.1)
    RecvDoLinData("LIN1",800)
    LibExit()
else:
    LibExit()
LibExit()