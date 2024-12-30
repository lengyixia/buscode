from Wizbus import *
import time
from threading import Thread

#线程1fr1上发送
def sendfr1(id1,offset1,repetition1,data1):
    for i in range(0,10000):
        time.sleep(0.01)
        SendFrMsg("fr1",1,id1,offset1,repetition1,data1)
        print("sendFr1success")

#线程2 fr2上发送
def sendfr2(id2,offset2,repetition2,data2):
    for i in range(0,10000):
        time.sleep(0.01)
        SendFrMsg("fr2",1,id2,offset2,repetition2,data2)
        print("sendFr2success")


#线程3,接收handle消息并输出
def rec(handle1,handle2):
    while True:
        try:
            flag,id,offset,repetition=RecvMsgByFrHandle(handle1,300,"fr1")
            flag2,id2,offset2,repetition2 =RecvMsgByFrHandle(handle2,300,"fr2")
            print(id,id2)
        except ValueError as v:
            print("No message received")


if __name__ == '__main__':
    load_dll("./wizbus_lib.dll")
    LibInit()
    time.sleep(0.1)
    # 获取在线的所有的flexray通道
    GetAvaliableFrChns()

    # 打开flexray 通道
    OpenFrChn("fr1", 300)
    OpenFrChn("fr2", 300)

    # 使能接收fr的窗口

    EnableRecvByFrChn("fr1", 1)
    EnableRecvByFrChn("fr2", 1)
    # fibex文件加载
    LoadFibexFile("fr1", r'C:\users\波波\Desktop\DBC\FlexaryDemo.xml')
    LoadFibexFile("fr2", r'C:\users\波波\Desktop\DBC\FlexaryDemo.xml')

    # 配置wizbus flexray 通讯参数
    SetFrProtocolPara("fr1", "CEM", 0)
    SetFrProtocolPara("fr2", "VGM", 0)








    #设置fr1和fr2上发送的id和offset和repetition和data
    id1 = 0x1E
    offset1 = 2
    repetition1 = 4
    data1 = b'\x11\x11\x11\x11'
    id2 = 0x1E
    offset2 = 2
    repetition2 = 4
    data2 = b'\x22\x22\x22\x22'

    test=(c_uint32*2)(0x13,0x15)
    int_p_obj = cast(pointer(test),POINTER(c_uint32))



    #过滤CAN1filter设置
    filter_one = MessageFilter()
    filter_one.directionfilter = 1
    filter_one.filtertype = 2
    filter_one.filtermode = 1
    filter_one.idList =int_p_obj
    filter_one.idLeng = 2
    filter_one.protocol = 2

    #过滤CAN2filter设置
    filter_two = MessageFilter()
    filter_two.directionfilter = 1
    filter_two.filtertype = 2
    filter_two.filtermode = 1
    filter_two.idList = int_p_obj
    filter_two.idLeng = 2
    filter_two.protocol = 2


    #4.创建两个handle
    handle1 = CreateFrRecvHandle(500)
    handle2 = CreateFrRecvHandle(300)
    print(handle1, handle2)



    #5.把设置好的filter给对应的handle
    BindFilterToFrHandle(handle1, filter_one)
    BindFilterToFrHandle(handle2, filter_two)

    #6.把两个handle分别添加给CAN1和CAN2
    BindChnToFrHandle(handle1,"Fr1")
    BindChnToFrHandle(handle2,"Fr2")


    #线程的传参设置
    sendfr1 = Thread(target=sendfr1, kwargs={"id1": id1, "offset1": offset1,"repetition1":repetition1,data1:"data1"})
    sendfr2 = Thread(target=sendfr1, kwargs={"id2": id2, "offset2": offset2,"repetition2":repetition2,data2:"data2"})
    rec = Thread(target=rec, kwargs={"handle1": handle1, "handle2": handle2})


    #8.开启三个线程
    sendfr1.start()
    sendfr2.start()
    rec.start()


