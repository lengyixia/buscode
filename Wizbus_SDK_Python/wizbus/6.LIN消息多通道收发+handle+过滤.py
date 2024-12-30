from Wizbus import *
from threading import Thread
import time

def send_LIN1(LIN1_sendid):
    time.sleep(0.1)
    resp = LinMasterSendHead("LIN1", LIN1_sendid)
    if resp == 0:
        print("send LIN head with data success")
    # time.sleep(0.1)
    while True:
        time.sleep(0.1)
        resp = LinMasterSendHead("LIN1",LIN1_sendid)
        if resp == 0 :
            print("send LIN head with data success")


def rec_LIN1(LIN1_salveid,LIN1_salvedata,handle1):
    resp1 = SetLinSlaveData("LIN1",LIN1_salveid, LIN1_salvedata,1,0)
    resp2 =  EnableLinSlaveData("LIN1", LIN1_salveid,0,0)
    print(resp1,resp2,"salveset")
    if resp1 == 0 and resp2 == 0 :
        while True:
            time.sleep(0.1)
            resp3 = RecvMsgByLinHandle(handle1, 300)
            print("recmsg LIN1", resp3)


def rec_LIN2(LIN2_salveid,LIN2_salvedata,handle2):
    resp1 = SetLinSlaveData("LIN2",LIN2_salveid, LIN2_salvedata,1,0)
    resp2 =  EnableLinSlaveData("LIN2", LIN2_salveid, 1,0)
    print(resp1,resp2,"salveset")
    if resp1 == 0 and resp2 == 0 :
        time.sleep(0.1)
        resp3 = RecvMsgByLinHandle(handle2, 300)
        print("recmsg", resp3)
        # while True:

def rec_LIN3(LIN3_salveid,LIN3_salvedata,handle3):
    resp1 = SetLinSlaveData("LIN3",LIN3_salveid, LIN3_salvedata,1)
    resp2 =  EnableLinSlaveData("LIN3", LIN3_salveid,1)
    # print(resp1,resp2,"salveset")
    if resp1 == 0 :
        time.sleep(0.1)
        print("888")
        resp3 = RecvMsgByLinHandle(handle3, 300)
        print("recmsg", resp3)
        while True:
            time.sleep(0.1)
            print("888")
            resp3 = RecvMsgByLinHandle(handle3,300)
            print("recmsg",resp3)

def rec_LIN4(LIN4_salveid,LIN4_salvedata,handle4):
    resp1 = SetLinSlaveData("LIN4",LIN4_salveid, LIN4_salvedata,1)
    resp2 =  EnableLinSlaveData("LIN4", LIN4_salveid, 1)
    print(resp1,resp2,"salveset")
    if resp1 == 0 and resp2 == 0 :
        while True:
            time.sleep(0.1)
            resp3 = RecvMsgByLinHandle(handle4,300,"LIN4")
            print("recmsg",resp3)


if __name__ == '__main__':
    load_dll(r'.\wizbus_lib.dll')
    LibInit()
    time.sleep(1)

    GetDevNames()
    GetAvaliableLinChns()
    r1 = OpenLinChn("LIN1",1000)
    EnableRecvByLinChn("LIN1",1)
    r2 = OpenLinChn("LIN2",1000)
    EnableRecvByLinChn("LIN2", 1)
    r3 = OpenLinChn("LIN3",1000)
    EnableRecvByLinChn("LIN3", 1)
    r4 = OpenLinChn("LIN4",1000)
    EnableRecvByLinChn("LIN4", 1)


    r5 = SetLinBaudrate("LIN1",10000)
    r7 = SetLinBaudrate("LIN2",10000)
    r5 = SetLinBaudrate("LIN3",10000)
    r7 = SetLinBaudrate("LIN4",10000)


    #LIN1设置为主设备
    LIN1_sendid = 0x01


    LIN1_salveid = 0x01
    LIN1_salvedata = b'\x11\x11\x14\x11\x11\x11\x11\x11'
    LIN2_salveid = 0x01
    LIN2_salvedata = b'\x22\x22\x22\x22\x22\x22\x22\x22'
    LIN3_salveid = 0x01
    LIN3_salvedata = b'\x31\x32\x33\x34\x33\x33\x33\x33'
    LIN4_salveid = 0x01
    LIN4_salvedata = b'\x44\x44\x44\x44\x44\x44\x44\x44'

    #设置handle
    handle1 = CreateLinRecvHandle(500)
    handle2 = CreateLinRecvHandle(500)
    handle3 = CreateLinRecvHandle(500)
    handle4 = CreateLinRecvHandle(500)


    #6.把两个handle分别添加给LIN4和LIN5
    BindChnToLinHandle(handle1,"LIN1")
    BindChnToLinHandle(handle2,"LIN2")
    BindChnToLinHandle(handle3,"LIN3")
    BindChnToLinHandle(handle4,"LIN4")

    test = (c_uint32 * 2)(0x13, 0x34)
    int_p_obj = cast(pointer(test), POINTER(c_uint32))
    filter = MessageFilter()

    filter.directionfilter = 0
    filter.filtertype = 0
    filter.filtermode = 1
    filter.idList = int_p_obj
    filter.idLeng = 2

    BindFilterToLinHandle(handle1,filter)
    BindFilterToLinHandle(handle2,filter)
    BindFilterToLinHandle(handle3,filter)
    BindFilterToLinHandle(handle4,filter)


    # 线程的传参设置
    sendLIN1 = Thread(target = send_LIN1,kwargs = {"LIN1_sendid":LIN1_sendid})


    recLIN1 = Thread(target=rec_LIN1,
                     kwargs={"LIN1_salveid": LIN1_salveid, "LIN1_salvedata": LIN1_salvedata, "handle1": handle1})
    recLIN2 = Thread(target=rec_LIN2,
                     kwargs={"LIN2_salveid": LIN2_salveid, "LIN2_salvedata": LIN2_salvedata, "handle2": handle2})
    recLIN3 = Thread(target=rec_LIN3,
                     kwargs={"LIN3_salveid": LIN3_salveid, "LIN3_salvedata": LIN3_salvedata, "handle3": handle3})
    recLIN4 = Thread(target=rec_LIN4,
                     kwargs={"LIN4_salveid": LIN4_salveid, "LIN4_salvedata": LIN4_salvedata, "handle4": handle4})



    # 8.开启4个线程
    sendLIN1.start()

    recLIN1.start()


    #recLIN2.start()


    #recLIN3.start()


    # recLIN4.start()










