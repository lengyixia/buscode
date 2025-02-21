import sys
import os
import datetime
current_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(current_dir)
sys.path.append(parent_dir)

from WizbusGlobal import *
from WizbusLin import *
import binascii

WizbusGlobal.LibInit(r".\dll\wizbus_lib.dll")
chnList = []
WizbusGlobal.getAvaliableChannel(Protocol.BusLIN, chnList)
chanelLin1 = WizbusLIN('LIN21', 1000)
chanelLin2 = WizbusLIN('LIN22', 1000)
ret = chanelLin1.open()
print('open', ret)
ret = chanelLin2.open()
print('open', ret)
chanelLin1.setLinBaudRate(19200)
chanelLin1.setLinVersion(LinVersion.Version2_0)
chanelLin2.setLinBaudRate(19200)
chanelLin2.setLinVersion(LinVersion.Version2_0)
ret = chanelLin1.loadLdfFile("D:\devTool\ZSDB122403_BX1E_High_12V_DHU2Cfg_IHU_LIN2_230111.ldf")
print('loadLdfFile', ret)
ret = chanelLin2.loadLdfFile("D:\devTool\ZSDB122403_BX1E_High_12V_DHU2Cfg_IHU_LIN2_230111.ldf")
print('loadLdfFile', ret)
ecuList = []

ret = chanelLin1.getLdfEcuList(ecuList)
print('getLdfEcuList', ret)
print('ecuList', ecuList)

ecuFrameList = []
ret = chanelLin1.getAllLinFrameNamesInEcu('CDSM_IHU_LIN2', ecuFrameList, True)
print('getAllLinFrameNamesInEcu', ret)
print('ecuFrameList', ecuFrameList)

allLinFrameNames = []
ret = chanelLin1.getAllLinFrameNames(allLinFrameNames)
print('getAllLinFrameNames', ret)
print('allLinFrameNames', allLinFrameNames)

signalsInframe = []
ret = chanelLin1.getLinSignalsInFrame('CdsmIhu_Lin2Fr01_IHU_LIN2', signalsInframe)
print('getLinSignalsInFrame', ret)
print('signalsInframe', signalsInframe)

# rawValue1 = c_longlong(0)
# ret = chanelLin1.getLinSignalRawValue('CdsmIhu_Lin2Fr01_IHU_LIN2', 'SldgCSDPosn_IHU_LIN2', rawValue1)
# print('getLinSignalRawValue', ret)
# print('rawValue1', rawValue1.value)

# ret = chanelLin1.changeLinSignalRawValue('CdsmIhu_Lin2Fr01_IHU_LIN2', 'SldgCSDPosn_IHU_LIN2', 1)
# print('changeLinSignalRawValue', ret)

# rawValue2 = c_longlong(0)
# ret = chanelLin1.getLinSignalRawValue('CdsmIhu_Lin2Fr01_IHU_LIN2', 'SldgCSDPosn_IHU_LIN2', rawValue2)
# print('getLinSignalRawValue', ret)
# print('rawValue2', rawValue2.value)

phyValue1 = c_double(0)
ret = chanelLin1.getLinSignalPhyValue('CdsmIhu_Lin2Fr01_IHU_LIN2', 'SldgCSDPosn_IHU_LIN2', phyValue1)
print('getLinSignalPhyValue', ret)
print('phyValue1', phyValue1.value)

ret = chanelLin1.changeLinSignalPhyValue('CdsmIhu_Lin2Fr01_IHU_LIN2', 'SldgCSDPosn_IHU_LIN2', 2.0)
print('changeLinSignalPhyValue', ret)

phyValue2 = c_double(0)
ret = chanelLin1.getLinSignalPhyValue('CdsmIhu_Lin2Fr01_IHU_LIN2', 'SldgCSDPosn_IHU_LIN2', phyValue2)
print('getLinSignalPhyValue', ret)
print('phyValue2', phyValue2.value)

signalNames = []
ret = chanelLin1.getAllLinSignalNames(signalNames)
print('getAllLinSignalNames', ret)
print('signalNames', signalNames)


# ret = chanelLin2.linSlaveSetFrame('CdsmIhu_Lin2Fr01_IHU_LIN2')
# print('linSlaveSetFrame', ret)

# ret = chanelLin2.EnableSlaveData(0x1c, True, False)
# print('EnableSlaveData', ret)

# ret = chanelLin1.linMasterSendFrameId('CdsmIhu_Lin2Fr01_IHU_LIN2')
# print('linMasterSendFrameId', ret)

ret = chanelLin1.linMasterSendFrame('CdsmIhu_Lin2Fr01_IHU_LIN2')
print('linMasterSendFrame', ret)

# def rxmessage(para):
#     print('rxmessage')
#     obj = para.__getitem__(0)
#     rec_data = obj.data
#     phyValue2 = c_double(0)
#     ret = chanelLin2.getLinSignalPhyValueFromRaw('CdsmIhu_Lin2Fr01_IHU_LIN2', 'SldgCSDPosn_IHU_LIN2', bytes(rec_data), phyValue2)
#     print('phyValue2', phyValue2.value)
#     print('getLinSignalPhyValueFromRaw', ret)
#     print(bytes(obj.frameName).decode('utf-8'))

# Rxmes  = CFUNCTYPE(None,POINTER(RxDataMessage))
# callback_rx = Rxmes(rxmessage)

# print(chanelLin2.setMsgRecvCallBack(callback_rx))
flag = c_uint8(0)
id = c_uint8(0)
data = bytearray(b'')
checkSum = c_uint8(0)
timeStamp = TIMESTAMP()
errCode = tagErrorCode()
msgName = bytearray(b'')
ret = chanelLin1.linMasterSendFrame('CdsmIhu_Lin2Fr01_IHU_LIN2')
print('linMasterSendFrame', ret)
ret = chanelLin1.linMasterSendFrame('CdsmIhu_Lin2Fr01_IHU_LIN2')
print('linMasterSendFrame', ret)
ret = chanelLin1.linMasterSendFrame('CdsmIhu_Lin2Fr01_IHU_LIN2')
print('linMasterSendFrame', ret)

ret = chanelLin2.recvLinMsgExt(flag, id, data, checkSum, timeStamp, errCode, msgName, 1000)
print('recvLinMsgExt', ret)
print(f"Recieve lin data:id:{hex(id.value)},flag:{flag.value},time:{timeStamp.alltime},errcode:{errCode.errCode}, errmudle:{errCode.moduleName},data:{binascii.hexlify(data).decode('utf-8')},msgName{msgName}")
phyValue = c_double(0)
ret = chanelLin2.changeLinSignalPhyValue('CdsmIhu_Lin2Fr01_IHU_LIN2', 'SldgCSDPosn_IHU_LIN2', 2.0)
ret = chanelLin2.getLinSignalPhyValueFromRaw('CdsmIhu_Lin2Fr01_IHU_LIN2', 'SldgCSDPosn_IHU_LIN2', bytes(data), phyValue)
print('getLinSignalPhyValueFromRaw', ret)
print("phyValue.value", phyValue.value)
print('rawValue', data)
def rxmessage(para):
    messageStruct = para.__getitem__(0)
    messageID = messageStruct.messageID
    Id = messageID.linid.linid
    dataLen = messageStruct.dataLeng
    recData = messageStruct.data
    errCode = messageStruct.m_errCode
    timest =  messageStruct.m_timestamp
    base_time = datetime.datetime(1970, 1, 1)
    total_microseconds = timest.TSP.time_t * 1000000 + timest.TSP.millisecond * 1000 + timest.TSP.microsecond
    time_delta = datetime.timedelta(hours=8, microseconds=total_microseconds)
    final_time = base_time + time_delta
    option =  messageStruct.option.LinOption
    needAddChecksum = 1 if (option.needAddChecksum) else 0
    isTx = 1 if (messageStruct.isTx) else 0
    chnname =  messageStruct.chnname
    frameName =  messageStruct.frameName
    protocol =  messageStruct.protocol
    phyValue2 = c_double(0)
    ret = chanelLin2.getLinSignalPhyValueFromRaw('CdsmIhu_Lin2Fr01_IHU_LIN2', 'SldgCSDPosn_IHU_LIN2', bytes(recData), phyValue2)
    print('getLinSignalPhyValueFromRaw', ret)
    print('phyValue2', phyValue2.value)
    print(f"Recieve LinCallBack data: \n Id:{hex(Id)} Len: {dataLen} Data: {bytes(recData)[:dataLen]} errCode: {errCode.errCode} moduleName:{errCode.moduleName} time: {final_time} isTx: {isTx} needAddChecksum: {needAddChecksum} chnname: {bytes(chnname).decode('utf-8')} frameName: {bytes(frameName).decode('utf-8')} protocol: {protocol}")
    # print("obj.frameName", bytes(obj.frameName).decode('utf-8'))

Rxmes  = CFUNCTYPE(None,POINTER(RxDataMessage))
callback_rx = Rxmes(rxmessage)

print(chanelLin2.setMsgRecvCallBack(callback_rx))

time.sleep(5)
data = bytearray(bytes(b'\x04\x00\x00\x00\x00'))
print("len(rawData)", len(data))
ret = chanelLin1.setLinSignalPhyValueToFrameRaw(data, 'CdsmIhu_Lin2Fr01_IHU_LIN2', 'SldgCSDPosn_IHU_LIN2', 0.0)
print('setLinSignalPhyValueToFrameRaw', ret)
print('rawData', data)
phyValue3 = c_double(0)
ret = chanelLin1.getLinSignalPhyValueFromRaw('CdsmIhu_Lin2Fr01_IHU_LIN2', 'SldgCSDPosn_IHU_LIN2', bytes(data), phyValue3)
print('getLinSignalPhyValueFromRaw', ret)
print('phyValue3', phyValue3.value)
time.sleep(2)
ret = chanelLin1.linMasterSendData(0x1c, bytes(data))

ret = chanelLin1.setLinSignalRawValueToFrameRaw(data, 'CdsmIhu_Lin2Fr01_IHU_LIN2', 'SldgCSDPosn_IHU_LIN2', 5)
print('setLinSignalRawValueToFrameRaw', ret)
ret = chanelLin1.linMasterSendData(0x1c, bytes(data))

print('linMasterSendData', ret)


ret = chanelLin1.unLoadLdfFile()
print('unLoadLdfFile', ret)



