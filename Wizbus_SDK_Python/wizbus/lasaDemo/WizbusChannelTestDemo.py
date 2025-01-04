from WizbusChannel import *
from WizbusGlobal import *
from Wizbus import *
import binascii
import ctypes
import struct
import time

# This Python file uses the following encoding: utf-8
import sys
from PySide6.QtWidgets import QApplication


if __name__ == "__main__":
    app = QApplication(sys.argv)
    print(WizbusGlobal.LibInit(r".\dll\wizbus_lib.dll"))
    channel = []
    WizbusGlobal.getAvaliableChannel(Protocol.BusCAN,channel)
    # print(channel)

    channel1=WizbusChannel("CAN1",1000)

    print("getChannelName")
    print(channel1.getChannelName())

    print("open")
    print(channel1.open())

    print("setRecieveEanbled")
    print(channel1.setRecieveEanbled())

    # test=(c_uint32*2)(0x13,0x34)
    # int_p_obj = cast(pointer(test),POINTER(c_uint32))
    # filter = MessageFilter()
    # filter.directionfilter = 1#tx
    # filter.filtertype = 2#id过滤
    # filter.filtermode = 1#黑名单
    # filter.protocol = 0#can+canfd都过滤
    # filter.idList =int_p_obj
    # filter.idLeng =2
    # print("setFilter")
    # print(channel1.setFilter(filter))

    # print("clearFilter")
    # print(channel1.clearFilter())

    # number=c_uint32(3)
    # print("getMsgNumberInRxQueue")
    # print(channel1.getMsgNumberInRxQueue(number))
    # print(number)

    # print("clearRecvQueue")
    # print(channel1.clearRecvQueue())

    channel2=WizbusChannel("CAN2",1000)
    print("open")
    print(channel2.open())
    print("setRecieveEanble")
    print(channel2.setRecieveEanbled())

    Rxmes  = CFUNCTYPE(None,POINTER(RxDataMessage))
    def rxmessage(para):
           print("lasa")
           obj = para.__getitem__(0)
           Len = obj.dataLeng
           rec_data = obj.data
           data = []
           data.append([rec_data[i] for i in range(0, Len)])
           if obj.messageID.linid.linid == 0:
              if obj.messageID.canid.canid == 0:
                if obj.messageID.flexrayid.slotid == 0:
                    raise AttributeError("id callback wrong")
                else:
                    id =hex(obj.messageID.flexrayid.slotid)
              else:
                  id = hex(obj.messageID.canid.canid)
           else:
              id = hex(obj.messageID.linid.linid)
           print(id,data)
           return id,data
    callback_rx = Rxmes(rxmessage)
    print("setMsgRecvCallBack")
    print(channel2.setMsgRecvCallBack(callback_rx))
    SetMsgRecvCallBack("CAN2")

    bytearray = [0x11, 0x22, 0x33, 0x44, 0x00, 0x66, 0x77, 0x88]
    txId=TXMessageID()
    canId=CANID()
    canId.canid=0x01
    txId.canid=canId
    txData=TxDataMessage()
    txData.messageID=txId
    txData.data=bytes(bytearray)
    txData.dataLeng=8
    for i in range(0,4):
        time.sleep(0.1)
        channel1.sendMsg(txData)
        channel1.sendMsg(txData)
        # DataArray = []
        # IdArray = []
        # channel2.recvMsg(DataArray,IdArray,500)
        # print(IdArray,DataArray)

    # print("clearMsgRecvCallBack")
    # print(channel1.clearMsgRecvCallBack())

    # print("setCycleMsgEnabled")
    # print(channel1.setCycleMsgEnabled(1,True))

    # print("setCycleMsgInHw")
    # print(channel1.setCycleMsgInHw(1,1000,100,txData))

    # print("delCycleMsgInHw")
    # print(channel1.delCycleMsgInHw(1))

    # print("closeChannel")
    # print(channel1.closeChannel())

    print(WizbusGlobal.LibExit())
    sys.exit(app.exec())


