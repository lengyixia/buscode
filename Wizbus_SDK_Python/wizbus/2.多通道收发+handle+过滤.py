from Wizbus import *
import time
from threading import Thread

#线程1发送CAN1
def sendCAN1(CAN1id,CAN1data):
    for i in range(0,10000):
        time.sleep(0.01)
        CAN1id = (CAN1id + 0x01) & 0xFF
        r = SendCanDataMessage("CAN1", CAN1id, CAN1data)
        print("sendCAN1success")

#线程2发送CAN2
def sendCAN2(CAN2id,CAN2data):
    for i in range(0,10000):
        time.sleep(0.01)
        CAN2id = (CAN2id+0x01)&0xFF
        SendCanDataMessage("CAN2", CAN2id, CAN2data)
        print("sendCAN2success")

#线程3,接收handle消息并输出
def rec(handle1,handle2):
    while True:
        try:
            idone,dataone =RecvMessageByHandle(handle1,1,300)
            idtwo,datatwo =RecvMessageByHandle(handle2,1,300)
            print(idone,dataone,"receive on CAN1")
            print(idtwo,datatwo,"receive on CAN2")
        except ValueError as v:
            print("No message received")


if __name__ == '__main__':

    # 1.导入dll，初始化库
    load_dll(r'.\wizbus_lib.dll')
    LibInit()
    time.sleep(1)

    # 2.获取设备列表
    GetAvaliableChns()

    # 3.打开can接口，最大缓冲区为1000
    OpenCanChn("CAN1", 1000)
    OpenCanChn("CAN2",1000)

    #设置CAN1上发送的id和data,设置CAN2上发送的id和data
    CAN1id = 0x01
    CAN1data = b'\x11\x11\x11\x11\x11\x11\x11\x11'
    CAN2id = 0x02
    CAN2data = b'\x22\x22\x22\x22\x22\x22\x22\x22'

    #过滤CAN1filter设置
    filter_one = MessageFilter()
    filter_one.directionfilter = 1
    filter_one.filtertype = 0
    filter_one.filtermode = 1
    filter_one.para1 = 0x03
    filter_one.para2 = 0x04
    filter_one.protocol = 0

    #过滤CAN2filter设置
    filter_two = MessageFilter()
    filter_two.directionfilter = 1
    filter_two.filtertype = 0
    filter_two.filtermode = 1
    filter_two.para1 = 0x08
    filter_two.para2 = 0x15
    filter_two.protocol = 0


    #4.创建两个handle
    handle1 = CreatHandle(500)
    handle2 = CreatHandle(300)
    print(handle1, handle2)

    #5.把两个handle分别添加给CAN1和CAN2
    AddChnToHandle(handle1, "CAN1")
    AddChnToHandle(handle2,"CAN2")


    #6.把设置好的filter给对应的handle
    SetRecvFilterToHandle(handle1, filter_one)
    SetRecvFilterToHandle(handle2, filter_two)

    #线程的传参设置
    sendCAN1 = Thread(target=sendCAN1, kwargs={"CAN1id": CAN1id, "CAN1data": CAN1data})
    sendCAN2 = Thread(target=sendCAN2, kwargs={"CAN2id": CAN2id, "CAN2data": CAN2data})
    rec = Thread(target=rec, kwargs={"handle1": handle1, "handle2": handle2})


    #8.开启三个线程
    sendCAN1.start()
    sendCAN2.start()
    rec.start()


