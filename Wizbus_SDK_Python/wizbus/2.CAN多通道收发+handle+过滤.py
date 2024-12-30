from Wizbus import *
import time
from threading import Thread

#线程1 CAN1上发送
def sendCAN1(CAN1id,CAN1data):
    for i in range(0,10000):
        time.sleep(0.01)
        CAN1id = (CAN1id + 0x01) & 0xFF
        r = SendCanDataMsg("CAN1", CAN1id, CAN1data)
        print("sendCAN1success")

#线程2 CAN2上发送
def sendCAN2(CAN2id,CAN2data):
    for i in range(0,10000):
        time.sleep(0.01)
        CAN2id = (CAN2id+0x01)&0xFF
        SendCanDataMsg("CAN2", CAN2id, CAN2data)
        print("sendCAN2success")


#线程3,接收handle消息并输出
def rec(handle1,handle2):
    while True:
        try:
            flag1,idone,dataone,readDataLen1, timeinfo1 =RecvMsgByCanHandle(handle1,300,"CAN1")
            flag2,idtwo,datatwo,readDataLen2, timeinfo2 =RecvMsgByCanHandle(handle2,300,"CAN2")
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
    EnableRecvByChn("CAN1",1)
    EnableRecvByChn("CAN2",1)

    #设置CAN1上发送的id和data,设置CAN2上发送的id和data
    CAN1id = 0x01
    CAN1data = b'\x11\x11\x11\x11\x11\x11\x11\x11'
    CAN2id = 0x02
    CAN2data = b'\x22\x22\x22\x22\x22\x22\x22\x22'



    test=(c_uint32*2)(0x13,0x34)
    int_p_obj = cast(pointer(test),POINTER(c_uint32))



    #过滤CAN1filter设置
    filter_one = MessageFilter()
    filter_one.directionfilter = 1
    filter_one.filtertype = 2
    filter_one.filtermode = 1
    filter_one.protocol = 0
    filter_one.idList =int_p_obj
    filter_one.idLeng = 2


    #过滤CAN2filter设置
    filter_two = MessageFilter()
    filter_two.directionfilter = 1
    filter_two.filtertype = 2
    filter_two.filtermode = 1
    filter_two.protocol = 0
    filter_two.idList = int_p_obj
    filter_two.idLeng = 2



    #4.创建两个handle
    handle1 = CreateHandle(500)
    handle2 = CreateHandle(500)
    print(handle1, handle2)



    #5.把设置好的filter给对应的handle
    BindFilterToCanHandle(handle1, filter_one)
    BindFilterToCanHandle(handle2, filter_two)


    #6.把两个handle分别添加给CAN1和CAN2
    BindChnToHandle(handle1,"CAN1")
    BindChnToHandle(handle2,"CAN2")



    #线程的传参设置
    sendCAN1 = Thread(target=sendCAN1, kwargs={"CAN1id": CAN1id, "CAN1data": CAN1data})
    sendCAN2 = Thread(target=sendCAN2, kwargs={"CAN2id": CAN2id, "CAN2data": CAN2data})
    rec = Thread(target=rec, kwargs={"handle1": handle1, "handle2": handle2})


    #8.开启三个线程
    sendCAN1.start()
    sendCAN2.start()
    rec.start()


