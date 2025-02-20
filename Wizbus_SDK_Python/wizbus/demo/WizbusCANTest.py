import sys
import os
current_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(current_dir)
sys.path.append(parent_dir)

from WizbusCAN import *
from WizbusGlobal import *
import datetime
# from WizbusMessage import *
import binascii
import ctypes
import struct
import time

print(WizbusGlobal.LibInit(r".\dll\wizbus_lib.dll"))
channel = []
WizbusGlobal.getAvaliableChannel(Protocol.BusCAN,channel)
print(channel)

can1=WizbusCAN("CAN1",1000)
print("open")
print(can1.open())

print("setRecieveEanbled")
print(can1.setRecieveEanbled())

print("setCanBaudrate")
print(can1.setCanBaudrate(CanBaudrate.BAUDRATE_800000.value))

print("setCanfdEnable")
print(can1.setCanfdEnable(True))

print("setCanDataBaudrate")
print(can1.setCanDataBaudrate(CanFdBaudrate.BAUDRATE_2000000.value))

print("setCanWorkMode")
print(can1.setCanWorkMode(0x01))

print("setCanTxQueueType")
print(can1.setCanTxQueueType(0x01))

print("setCanResistorState")
print(can1.setCanResistorState(True))

print("getCanSamplePoint")

sampleList=[]
print(can1.getCanSamplePoint(CanBaudrate.BAUDRATE_500000.value,sampleList,False))

for i in sampleList:
    print(i.sample)

print("setCanSamplePoint")
sample = SamplePoint()
sample.baudrate =CanBaudrate.BAUDRATE_500000.value #500k
sample.sample = 87.5
sample.pro_seg = 12
sample.phase_seg1 = 12
sample.phase_seg2 = 1
sample.preDivider = 2
sample.rJumpwidth = 1
print(can1.setCanSamplePoint(sample,0))


can2=WizbusCAN("CAN2",1000)
print("open")
print(can2.open())

print("setRecieveEanbled")
print(can2.setRecieveEanbled())

print("setCanBaudrate")
print(can2.setCanBaudrate(CanBaudrate.BAUDRATE_800000.value))

print("setCanfdOption")
print(can2.setCanfdEnable(True))

print("setCanDataBaudrate")
print(can2.setCanDataBaudrate(CanFdBaudrate.BAUDRATE_2000000.value))

print("setCanWorkMode")
print(can2.setCanWorkMode(0x01))

print("setCanTxQueueType")
print(can2.setCanTxQueueType(0x01))

print("setCanResistorState")
print(can2.setCanResistorState(True))

print(can2.setCanSamplePoint(sample,0))

print("sendCanMsg")
print(can1.sendCanMsg(0x4, b'\x12\x21\x22\x22\x22\x22\x22\x22',0x80))

print("recvCanMsg")
flag = c_uint8()
id = c_uint32(33)
dataArray= bytearray(b'')
timeStamp = c_uint64()
errcode = c_uint16()
print(can2.recvCanMsg(flag,id,dataArray,timeStamp,errcode,3000))
print(dataArray.hex())
print(id.value)

ret = can2.loadDbcFile("D:\workArea\DemoAPT-IPC.dbc")
print('loadDbcFile', ret)
ret = can1.loadDbcFile("D:\workArea\DemoAPT-IPC.dbc")
print('loadDbcFile', ret)

ecuNames = []
ret = can1.getDbcEcuList(ecuNames)
print('getDbcEcuList', ret)
print('ecu列表:', ecuNames)

frameNameList = []
ret = can1.getAllCanFrameNamesInEcu('ICM_IB', frameNameList)
print('getAllCanFrameNamesInEcu', ret)
print('frameNameList', frameNameList)

allFrameList = []
ret = can1.getAllCanFrameNames(allFrameList)
print('getAllCanFrameNames', ret)
print('allFrameList', allFrameList)

signalList = []
ret = can1.getAllCanSignalNames(signalList)
print('getAllCanSignalNames', ret)
print('signalList', signalList)

signalList2 = []
ret = can1.getCanSignalsInFrame('Audio_Source_Status', signalList2)
print('getCanSignalsInFrame', ret)
print('signalList2', signalList2)
rawValue = c_longlong(0)

ret = can1.getCanSignalRawValue('Audio_Source_Status', 'ASSAudSrcChType', rawValue)
print('getCanSignalRawValue', ret)
print('rawValue', rawValue.value)
ret = can1.changeCanSignalRawValue('Audio_Source_Status', 'ASSAudSrcChType', 5)
print('changeCanSignalRawValue', ret)
rawValue1 = c_longlong(0)
ret = can1.getCanSignalRawValue('Audio_Source_Status', 'ASSAudSrcChType', rawValue1)
print('getCanSignalRawValue', ret)
print('rawValue', rawValue1.value)

phyValue = c_double(0)
ret = can1.getCanSignalPhyValue('Audio_Source_Status', 'ASSAudSrcChType', phyValue)
print('getCanSignalPhyValue', ret)
print('phyValue', phyValue.value)
ret = can1.changeCanSignalPhyValue('Audio_Source_Status', 'ASSAudSrcChType', 1.0)
print('changeCanSignalPhyValue', ret)
phyValue1 = c_double(0)
ret = can1.getCanSignalPhyValue('Audio_Source_Status', 'ASSAudSrcChType', phyValue1)
print('getCanSignalPhyValue', ret)
print('phyValue', phyValue1.value)

# ("messageID", RxMessageID),
#         ("dataLeng", c_uint16),
#         ("data", c_uint8 * 256),
#         ("m_errCode", tagErrorCode),
#         ("m_timestamp", TIMESTAMP),
#         ("option", OPTION),
#         ("isTx", c_uint8), # bit7:1:发送的消息，0：接收的消息
#         ("chnname", c_int8 * 20), # 接收到这条消息的端口名
#         ("frameName", c_int8 * 120),
#         ("pototcol", c_uint8)
def rxmessage(para):
    messageStruct = para.__getitem__(0)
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
    print(f"Recieve CanCallBack data: \n Len: {dataLen} Data: {bytes(recData)[:dataLen]} errCode: {errCode.errCode} moduleName:{errCode.moduleName} time: {final_time} isCanfd: {isCanfd} isBrs: {isBrs} frameType: {frameType} isTx: {isTx} chnname: {bytes(chnname).decode('utf-8')} frameName: {bytes(frameName).decode('utf-8')} protocol: {protocol}")

Rxmes  = CFUNCTYPE(None,POINTER(RxDataMessage))
callback_rx = Rxmes(rxmessage)

print(can2.setMsgRecvCallBack(callback_rx))

ret = can1.sendCanFrame('Audio_Source_Status', 0x80)
print('sendCanFrame', ret)
ret = can1.sendCanFrame('Audio_Source_Status', 0x80)
ret = can1.sendCanFrame('Audio_Source_Status', 0x80)

time.sleep(3)
ret = can1.sendCanFrame('Audio_Source_Status', 0x80)
print('sendCanFrame', ret)


flag = c_uint8(0)
id = c_uint32(0)
data = bytearray(b'')
timeinfo = TIMESTAMP()
errcode = tagErrorCode()
msgName = bytearray(b'')
ret = can1.sendCanFrame('Audio_Source_Status', 0x80)
print('sendCanFrame', ret)
ret = can1.sendCanFrame('Audio_Source_Status', 0x80)
print('sendCanFrame', ret)
ret = can1.sendCanFrame('Audio_Source_Status', 0x80)
print('sendCanFrame', ret)
ret = can2.recvCanMsgExt(flag, id, data, timeinfo, errcode, msgName, 1000)
print(f"Recieve can data:id:{hex(id.value)},flag:{flag.value},time:{timeinfo.alltime},errcode:{errcode.errCode}, errmudle:{errcode.moduleName},data:{binascii.hexlify(data).decode('utf-8')},msgName{msgName}")

rawData = bytearray(b'\x00\x10')
ret = can1.setCanSignalPhyValueToFrameRaw(rawData, 'Audio_Source_Status', 'ASSAudSrcChType', 2)
can1.sendCanMsg(0x1c, bytes(rawData), 0)
phyValue = c_double(0)
ret = can1.getCanSignalPhyValueFromRaw('Audio_Source_Status', 'ASSAudSrcChType', bytes(rawData), phyValue)
print('pohyValue', phyValue)
ret = can1.setCanSignalRawValueToFrameRaw(rawData, 'Audio_Source_Status', 'ASSAudSrcChType', 1)
can1.sendCanMsg(0x1c, bytes(rawData), 0)
time.sleep(20)
ret = can1.unloadDbcFile()
print('unloadDbcFile', ret)
ret = can2.unloadDbcFile()
print('unloadDbcFile', ret)
print(can1.close())

print(can2.close())
print(WizbusGlobal.LibExit())
