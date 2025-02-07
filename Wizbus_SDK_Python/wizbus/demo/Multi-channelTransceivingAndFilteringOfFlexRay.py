import sys
import os
current_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(current_dir)
sys.path.append(parent_dir)

from WizbusGlobal import *
from WizbusFlexray import *
from threading import Thread
import time

        
#线程1: fr1上发送
def sendfr1(id ,offset ,repetition ,data):
    for i in range(0,10000):
        time.sleep(0.01)
        channelFr1.sendFrMsg(id, offset, repetition, data)
        print("sendFr1success")

#线程2: fr2上发送
def sendfr2(id ,offset ,repetition ,data):
    for i in range(0,10000):
        time.sleep(0.01)
        channelFr2.sendFrMsg(id, offset, repetition, data)
        print("sendFr2success")

#线程3,接收Flexray消息并输出
def rec():
    while True:
        try:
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
            ret = channelFr2.recvFrMsg(flag, id, offset, repetition, cyclecount, data, times, errcode, msgName, 1000)
            print('recvFr2Msg', ret)
            print(f'flag: {hex(flag.value)}, id: {hex(id.value)}, offset: {offset.value}, repetition: {repetition.value}, cyclecount: {cyclecount.value}, data: {binascii.hexlify(data).decode("utf-8")}, times: {times.alltime}, errCode{errcode.errCode}, moduleName{errcode.moduleName}, msgName{msgName.decode("utf-8")}')
        except ValueError as v:
            print("No message received")





if __name__ == '__main__':
    WizbusGlobal.LibInit()
    time.sleep(0.1)
    # 获取在线的所有的Flexray通道
    frList = [] 
    WizbusGlobal.getAvaliableChannel(Protocol.BusFLEXRAY, frList)
    print('当前在线的所有flexray通道如下：', frList)
    # 实例化并打开flexray通道
    channelFr1 = WizbusFR('fr1', 1000)
    ret = channelFr1.open()
    if ret != RESULT.SUCCESS:
        exit()
    channelFr2 = WizbusFR('fr2', 1000)
    ret = channelFr2.open()
    # fibex文件加载
    channelFr1.loadFibexFile("D:\devTool\SDB20102_EX11_BackboneFR_210430.xml")
    channelFr2.loadFibexFile("D:\devTool\SDB20102_EX11_BackboneFR_210430.xml")
    # 配置wizbus flexray 通讯参数
    channelFr1.setFrProtocolPara("CEM", 0)
    channelFr2.setFrProtocolPara("VGM", 0)
    # 设置fr1和fr2上发送的id和offset和repetition和data
    id1 = 0x1e
    offset1 = 2
    repetition1 = 4
    data1 = b'\x11\x11\x11\x11'
    id2 = 0x1e
    offset2 = 2
    repetition2 = 4
    data2 = b'\x22\x22\x22\x22'
    # 设置过滤器
    test=(c_uint32*2)(0x13,0x15)
    int_p_obj = cast(pointer(test),POINTER(c_uint32))

    filter_one = MessageFilter()
    filter_one.directionfilter = 1
    filter_one.filtertype = 2
    filter_one.filtermode = 1
    filter_one.idList =int_p_obj
    filter_one.idLeng = 2
    filter_one.protocol = 2

    filter_two = MessageFilter()
    filter_two.directionfilter = 1
    filter_two.filtertype = 2
    filter_two.filtermode = 1
    filter_two.idList = int_p_obj
    filter_two.idLeng = 2
    filter_two.protocol = 2
    
    channelFr1.setFilter(filter_one)
    channelFr2.setFilter(filter_two)

    sendfr1 = Thread(target=sendfr1, kwargs={"id": id1, "offset": offset1, "repetition":repetition1, "data":data1})
    sendfr2 = Thread(target=sendfr1, kwargs={"id": id2, "offset": offset2, "repetition":repetition2, "data":data2})
    rec = Thread(target=rec)
    sendfr1.start()
    rec.start()

