from Wizbus import *
import time
import datetime
from threading import Thread
#线程2发送CAN2
def send(CAN1id,CAN1data):
    for i in range(0,100):
        time.sleep(0.01)
        CAN1id = (CAN1id+0x01)&0xFF
        SendCanDataMessage("CAN1", CAN1id, CAN1data)
        print("sendCAN1success")


#线程3,接收handle消息并输出
def rec(maxtime):
    x = 0
    while True:
        try:
          RecvCanMessage("CAN3",maxtime)
          x = x+1
          print(x)
        except ValueError as v:
            print("No message received")

if __name__ == '__main__':
    load_dll(r'.\wizbus_lib.dll')
    LibInit()
    time.sleep(1)
    GetAvaliableChns()

    OpenCanChn("CAN1",1000)
    OpenCanChn("CAN3",1000)




    CAN1id = 0x12
    CAN1data = b'\x11\x12\x13\x14\x11'
    maxtime = 300
    send = Thread(target=send, kwargs={"CAN1id": CAN1id, "CAN1data": CAN1data})
    rec = Thread(target=rec, kwargs={"maxtime": maxtime})

    send.start()
    rec.start()

#
# load_dll(r'.\wizbus_lib.dll')
# LibInit()
# time.sleep(1)
# GetAvaliableChns()
#
# OpenCanChn("CAN1",1000)
# OpenCanChn("CAN2",1000)
#
# bytearray = [0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88]
# for i in range(0,50):
#     time.sleep(0.3)
#     bytearray[0] = (bytearray[0]+0x23)&0xFF
#     data = bytes(bytearray)
#     SendCanDataMessage("CAN1", 0x12,data)
#
#     # print(i)
#     #time.sleep(0.1)
#     list = RecvCanMessage("CAN2",300)
#
#     print(list)








