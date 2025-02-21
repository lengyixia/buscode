import sys
import os
current_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(current_dir)
sys.path.append(parent_dir)
import time
import datetime

from WizbusGlobal import *
from WizbusCAN import *
WizbusGlobal.LibInit()
time.sleep(10)
chnCan1 = WizbusCAN('CAN1', 1000)
chnCan1.open()
chnCan2 = WizbusCAN('CAN2', 1000)
chnCan2.open()


chnCan1.loadDbcFile("D:\workArea\DemoAPT-IPC.dbc")
chnCan2.loadDbcFile("D:\workArea\DemoAPT-IPC.dbc")

def rxmessage(para):
    messageStruct = para.__getitem__(0)
    messageID = messageStruct.messageID
    Id = messageID.canid.canid
    dataLen = messageStruct.dataLeng
    recData = messageStruct.data
    errCode = messageStruct.m_errCode
    timest =  messageStruct.m_timestamp
    base_time = datetime.datetime(1970, 1, 1)
    total_microseconds = timest.TSP.time_t * 1000000 + timest.TSP.millisecond * 1000 + timest.TSP.microsecond
    time_delta = datetime.timedelta(hours=8, microseconds=total_microseconds)
    final_time = base_time + time_delta
    option =  messageStruct.option.CanOption
    isCanfd = 1 if (option.isCanFd & (1 << 7)) else 0
    isBrs = 1 if (option.isCanFd & (1 << 6)) else 0
    frameType = option.frameType
    isTx = 1 if (messageStruct.isTx) else 0
    chnname =  messageStruct.chnname
    frameName =  messageStruct.frameName
    protocol =  messageStruct.protocol
    print(f"Recieve CanCallBack data: \n Id:{hex(Id)} Len: {dataLen} Data: {bytes(recData)[:dataLen]} errCode: {errCode.errCode} moduleName:{errCode.moduleName} time: {final_time} isCanfd: {isCanfd} isBrs: {isBrs} frameType: {frameType} isTx: {isTx} chnname: {bytes(chnname).decode('utf-8')} frameName: {bytes(frameName).decode('utf-8')} protocol: {protocol}")

Rxmes  = CFUNCTYPE(None,POINTER(RxDataMessage))
callback_rx = Rxmes(rxmessage)
chnCan2.setMsgRecvCallBack(callback_rx)

chnCan1.sendCanFrame('Audio_Source_Status', 0xc0)
chnCan1.sendCanFrame('Audio_Source_Status', 0x00)
chnCan1.changeCanSignalPhyValue('Audio_Source_Status', 'ASSAudSrcChType', 1)
chnCan1.sendCanFrame('Audio_Source_Status', 0x00)
chnCan1.sendCanFrame('Audio_Source_Status', 0x00)
chnCan1.sendCanFrame('Audio_Source_Status', 0x00)
chnCan1.sendCanFrame('Audio_Source_Status', 0x00)
chnCan1.sendCanFrame('Audio_Source_Status', 0x00)
chnCan1.sendCanFrame('Audio_Source_Status', 0x00)

time.sleep(20)