import sys
import os
current_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(current_dir)
sys.path.append(parent_dir)

from WizbusGlobal import *
from WizbusLin import *
import binascii
WizbusGlobal.LibInit(r".\dll\wizbus_lib.dll")
chnList = []
# 获取可用通道
ret = WizbusGlobal.getAvaliableChannel(Protocol.BusLIN ,chnList)
print('getAvaliableChannel', ret)
print(chnList)
linChannel = WizbusLIN(chnList[0], 1000)
# 打开通道
ret= linChannel.open()
print('open', ret)
# 设置lin版本
ret = linChannel.setLinVersion(LinVersion.Version1_3)
print('setLinVersion', ret)
# 设置波特率
ret = linChannel.setLinBaudRate(19200)
print('setLinBaudRate', ret)
data1 = b'\x11\x22\x33\x44\x55\x66\x77\x88'
# 发送主机消息
ret = linChannel.linMasterSendData(0x10, data1)
# 使能校验和
linChannel.setAutoCalcChecksum(True)
ret = linChannel.linMasterSendData(0x11, data1)
print('linMasterSendData', ret)
print('linMasterSendData', ret)
data2 = b'\x33\x44\x55\x66\x77\x88\x99\x11'
# 设置从机消息
ret = linChannel.setLinSlaveData(0x1, data2, False)
print('setLinSlaveData', ret)
# 使能从机消息
ret = linChannel.EnableSlaveData(0x1, True, False)
print('EnableSlaveData', ret)
# 获取从机消息id
ret = linChannel.setLinSlaveData(0x3c, data2, True)
print('setLinSlaveData', ret)
idList = []
ret = linChannel.getSlaveIds(idList, False)
for id in idList:
    print(hex(id))
# 清除从机消息
ret = linChannel.clearSlaveData(0x1, True)
time.sleep(1)
print('clearSlaveData', ret)
ret = linChannel.getSlaveIds(idList, True)
print('getSlaveIds', ret)
for id in idList:
    print(hex(id))
# 主机发送lin消息头
ret = linChannel.linMasterSendData(0x33, b'')
flag = c_uint8(0)
linid = c_uint8(0)
checksum = c_uint8(0)
data= bytearray(b'')
times = TIMESTAMP()
errcode = tagErrorCode()
linChannel.recvLinMsg(flag, linid, data, checksum, times, errcode, 10000)
print(f"Recieve lin data:id:{hex(linid.value)},flag:{flag.value},time:{times.alltime},errcode:{errcode.errCode}, errmudle:{errcode.moduleName},data:{binascii.hexlify(data).decode('utf-8')}")
WizbusGlobal.LibExit()