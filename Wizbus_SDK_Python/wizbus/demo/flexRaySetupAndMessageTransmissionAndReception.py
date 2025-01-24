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

# 配置wizbus flexray 通讯参数
channelFr1.setFrProtocolPara("CEM", 0)
channelFr2.setFrProtocolPara("VGM", 0)

# 修改flexray的信号的rawvalue数值和phyvalue数值
channelFr1.changeFrSignalRawValue("AsdmBackBoneFr14","ValtPrkgFailrNotif_UB",2)
channelFr1.changeFrSignalPhyValue("AsdmBackBoneFr14","ObjFrntRi2DstLgtOfObjFrntRi",200)

#开始发送flexray的消息
ret = channelFr1.startSendFrFrame("AsdmBackBoneFr14")
print('startSendFrFrame', ret)

for i in range(0,100):
    flag = c_uint8(0)
    id = c_uint16(0)
    offset = c_uint8(0)
    repetition = c_uint8(0)
    cyclecount = c_uint8(0)
    data = bytearray(b'')
    times = TIMESTAMP()
    errcode = tagErrorCode()
    msgName = bytearray(b'')
    ret = channelFr1.recvFrMsg(flag, id, offset, repetition, cyclecount, data, times, errcode, msgName, 1000)
    print('recvFr1Msg', ret)
    print(f'flag: {hex(flag.value)}, id: {hex(id.value)}, offset: {offset.value}, repetition: {repetition.value}, cyclecount: {cyclecount.value}, data: {binascii.hexlify(data).decode("utf-8")}, times: {times.alltime}, errCode{errcode.errCode}, moduleName{errcode.moduleName}, msgName{msgName.decode("utf-8")}')
    
# 停止发送flexray消息
ret = channelFr1.stopSendFrFrame("AsdmBackBoneFr14")
print('stopSendFrFrame', ret)
WizbusGlobal.LibExit()