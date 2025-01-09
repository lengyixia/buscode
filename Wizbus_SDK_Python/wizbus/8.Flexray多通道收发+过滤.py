from WizbusGlobal import *
from WizbusFlexray import *
import time

# 线程1: fr1发送
def sendFr1(id1, offset, repetition, data):
    for i in range(0, 10000):
        time.sleep(0.01)
        




if __name__ == '__main__':
    WizbusGlobal.LibInit()
    time.sleep(0.1)
    # 获取在线的所有的Flexray通道
    frList = [] 
    WizbusGlobal.getAvaliableChannel(Protocol.BusFLEXRAY, frList)
    print('当前在线的所有flexray通道如下：')
    # 实例化并打开flexray通道
    channelFr1 = WizbusFR('fr1', 1000)
    channelFr1.open()
    channelFr2 = WizbusFR('fr2', 1000)
    channelFr2.open()
    # fibex文件加载
    channelFr1.loadFibexFile("D:\devTool\SDB20102_EX11_BackboneFR_210430.xml")
    