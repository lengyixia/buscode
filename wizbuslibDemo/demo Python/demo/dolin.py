import sys
import os
current_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(current_dir)
sys.path.append(parent_dir)

from WizbusGlobal import *
from WizbusDoLIN import *
import time
import binascii

# 导入dll库，并启动IEngine_Pro
WizbusGlobal.LibInit()
# 获取版本号
version = bytearray(b'')
WizbusGlobal.getLibVersion(version)
print(version.decode('utf-8'))

# 获取lin接口
time.sleep(0.1)
chnList = []
WizbusGlobal.getAvaliableChannel(Protocol.BusLIN, chnList)
print('可用的lin接口如下: ', chnList)
# 创建lin对象并对其进行参数设置
channelLin1 = WizbusLIN('LIN1', 1000)
channelLin2 = WizbusLIN('LIN2', 1000)
channelLin1.open()
channelLin2.open()
channelLin1.setLinBaudRate(19200)
channelLin2.setLinBaudRate(19200)
channelLin1.setLinVersion(LinVersion.Version2_0)
channelLin2.setLinVersion(LinVersion.Version2_0)

# 创建Dolin对象，并使能Dolin，并将dolin1设置为主机，dolin2设置为从机，这里在构造函数中设置工作模式以及nad，还可以通过调用setDolinMode设置
dolin1 = WizbusDoLIN(channelLin1, DoLINWorkMode.Master, 0x3)
dolin2 = WizbusDoLIN(channelLin2, DoLINWorkMode.Slave, 0x3)
dolin1.enableDoLin(True)
dolin2.enableDoLin(True)
dolin1.sendDoLinData(b'\x11\x22\x33\x44\x55\x66\x77\x88', 1000, 1, 1000, 1000)
time.sleep(0.1)

# 设置padding数值
# dolin1.setDoLinPadding(True, 0x33)

# 设置两帧间隔
# dolin1.setDoLinStMin(1)

# data: 发送的诊断数据
data = b'\x11\x22\x33\x44\x55\x66'
time.sleep(0.1)


# 在lin2上接收lin1发的诊断数据
linId = c_uint8(0)
nad = c_uint8(0)
data = bytearray(b'')

ret = dolin2.recvDoLinData(linId, nad, data, 1000)
print('recvDoLinData', ret)
print(f"Recieve lin data:id:{hex(linId.value)},data:{binascii.hexlify(data).decode('utf-8')}")
if ret == RESULT.SUCCESS:
    time.sleep(0.1)
    ret1 = dolin2.sendDoLinData(b'\x11\x22\x33\x44\x85\x66', 0, 0, 0, 0)
    time.sleep(0.3)
    linId = c_uint8(0)
    nad = c_uint8(0)
    data = bytearray(b'')

    ret = dolin1.recvDoLinData(linId, nad, data, 1000)
    print('recvDoLinData', ret)
    print(f"Recieve lin data:id:{hex(linId.value)},data:{binascii.hexlify(data).decode('utf-8')}")

WizbusGlobal.LibExit()
