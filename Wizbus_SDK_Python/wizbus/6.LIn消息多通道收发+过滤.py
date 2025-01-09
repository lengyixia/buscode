from WizbusGlobal import *
from WizbusLin import *
from threading import Thread
import time
import binascii

# 定义LIN1通道发送函数
def send_LIN1(lin1_sendid1, lin1_sendid2):
    time.sleep(3)
    ret = channelLin1.linMasterSendData(lin1_sendid1, b'')
    if ret == RESULT.SUCCESS:
        print("send LIN head with data success")
    ret = channelLin1.linMasterSendData(lin1_sendid2, b'')
    if ret == RESULT.SUCCESS:
        print("send LIN head with data success")

    while True:
        time.sleep(0.1)
        ret = channelLin1.linMasterSendData(lin1_sendid1, b'')
        if ret == RESULT.SUCCESS:
            print("send LIN head with data success")
        time.sleep(2)
        ret = channelLin1.linMasterSendData(lin1_sendid2, b'')
        if ret == RESULT.SUCCESS:
            print("send LIN head with data success")

def rec_LIN1(LIN1_salveid1,LIN1_salvedata1, LIN1_salveid2,LIN1_salvedata2,):
    ret1 = channelLin1.setLinSlaveData(LIN1_salveid1, LIN1_salvedata1, False)
    ret2 = channelLin1.EnableSlaveData(LIN1_salveid1, True, False)
    ret3 = channelLin1.setLinSlaveData(LIN1_salveid2, LIN1_salvedata2, False)
    ret4 = channelLin1.EnableSlaveData(LIN1_salveid2, True, False)
    time.sleep(4)
    print(ret1, ret2, 'slaveset')
    if(ret1 == RESULT.SUCCESS and ret2 == RESULT.SUCCESS and ret3 == RESULT.SUCCESS and ret4 == RESULT.SUCCESS):
        while True:
            time.sleep(5)
            flag = c_uint8(0)
            linid = c_uint8(0)
            checksum = c_uint8(0)
            data= bytearray(b'')
            times = TIMESTAMP()
            errcode = tagErrorCode()
            channelLin1.recvLinMsg(flag, linid, data, checksum, times, errcode, 1000)
            print(f"Recieve lin data:id:{hex(linid.value)},flag:{flag.value},time:{times.alltime},errcode:{errcode.errCode}, errmudle:{errcode.moduleName},data:{binascii.hexlify(data).decode('utf-8')}")

def rec_LIN2(LIN2_salveid1,LIN2_salvedata1, LIN2_salveid2,LIN2_salvedata2):
    time.sleep(1)
    ret1 = channelLin2.setLinSlaveData(LIN2_salveid1, LIN2_salvedata1, False)
    ret2 = channelLin2.EnableSlaveData(LIN2_salveid1, True, False)
    ret3 = channelLin2.setLinSlaveData(LIN2_salveid2, LIN2_salvedata2, False)
    ret4 = channelLin2.EnableSlaveData(LIN2_salveid2, True, False)
    print(ret1,ret2,"salveset")
    if ret1 == RESULT.SUCCESS and ret2 == RESULT.SUCCESS and ret3 == RESULT.SUCCESS and ret4 == RESULT.SUCCESS :
        while True:
            time.sleep(2)
            flag = c_uint8(0)
            linid = c_uint8(0)
            checksum = c_uint8(0)
            data= bytearray(b'')
            times = TIMESTAMP()
            errcode = tagErrorCode()
            channelLin1.recvLinMsg(flag, linid, data, checksum, times, errcode, 100)
            print(f"Recieve lin data:id:{hex(linid.value)},flag:{flag.value},time:{times.alltime},errcode:{errcode.errCode}, errmudle:{hex(errcode.moduleName)},data:{binascii.hexlify(data).decode('utf-8')}")

if __name__ == '__main__':
    # lib库初始化，并启动IEngine_Pro
    WizbusGlobal.LibInit()
    # 获取所有在线的Wizbus设备名称
    devNameList = []
    WizbusGlobal.getDeviceNames(devNameList)
    print('在线设备如下:', devNameList)
    # 获取所有可用的lin端口
    avaliableLinChannel = []
    WizbusGlobal.getAvaliableChannel(Protocol.BusLIN, avaliableLinChannel)
    print('当前可用的lin端口如下:', avaliableLinChannel)
    # 实例化LIN1，并对其初始化
    channelLin1 = WizbusLIN('LIN1', 1000)
    channelLin1.open()
    channelLin1.setLinBaudRate(19200)
    channelLin1.setLinVersion(LinVersion.Version2_0)
    # 实例化LIN2
    channelLin2 = WizbusLIN('LIN2', 1000)
    channelLin2.open()
    channelLin2.setLinBaudRate(19200)
    channelLin2.setLinVersion(LinVersion.Version2_0)
    # LIN1设置为主设备
    LIN1_sendid1 = 0x01
    LIN2_slaveid1 = 0x01
    LIN1_sendid2 = 0x13
    LIN2_slaveid2 = 0x13
    LIN2_salvedata1 = b'\x0a\x11\x14\x11\x11\x11\x11\x11'
    LIN2_salvedata2 = b'\x0b\x22\x14\x11\x11\x11\x11\x11'
    # 设置过滤器，在通道2上过滤0x13、0x34消息
    test = (c_uint32 * 2)(0x13, 0x34)
    int_p_obj = cast(pointer(test), POINTER(c_uint32))
    filter = MessageFilter()
    filter.directionfilter = 0
    filter.filtertype = 0
    filter.filtermode = 1
    filter.idList = int_p_obj
    filter.idLeng = 2
    channelLin1.setFilter(filter)
    # 线程的传参设置
    sendLIN1 = Thread(target = send_LIN1,kwargs = {"lin1_sendid1":LIN1_sendid1, "lin1_sendid2":LIN1_sendid2})

    recLIN2 = Thread(target=rec_LIN2,
                     kwargs={"LIN2_salveid1": LIN2_slaveid1, "LIN2_salvedata1": LIN2_salvedata1, "LIN2_salveid2": LIN2_slaveid2, "LIN2_salvedata2": LIN2_salvedata2})
    # 8.开启4个线程
    sendLIN1.start()
    recLIN2.start()
