import sys
import os
current_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(current_dir)
sys.path.append(parent_dir)

from WizbusGlobal import *
from WizbusLin import *
from WizbusDoLIN import *
from time import *
import binascii
WizbusGlobal.LibInit(r".\dll\wizbus_lib.dll")
channList = []
WizbusGlobal.getAvaliableChannel(Protocol.BusLIN, channList)
print(channList)
channellin1 = WizbusLIN('LIN1', 10000)
ret1 = channellin1.open()
print('open', ret1)
channellin1.setLinBaudRate(19200)
channellin1.setLinVersion(LinVersion.Version2_0)
channelDolin1 = WizbusDoLIN(channellin1, DoLINWorkMode.Master, 0x1)
channelDolin1.enableDoLin(True)
channelDolin1.sendDoLinData(b'\x10\x01', 1000, 1, 10, 1000)
sleep(5)
linid = c_uint8(0)
nad = c_uint8(0)
dolinResp = bytearray(b'')
channelDolin1.recvDoLinData(linid, nad, dolinResp, 1000)
print()
print (f"linId: {hex(linid.value)} Nad: {nad.value} dolinResp: {binascii.hexlify(dolinResp).decode('utf-8')}")
def dolinCallBack(linId: c_uint8, Nad: c_uint8, data: bytes, datalen: c_uint16, error: int):
        extracted_data = []
        for i in range(datalen):
            extracted_data.append(data[i])
        data_str = "".join([hex(byte)[2:].zfill(2) for byte in extracted_data])
        result_str = f"linId: {hex(linId)}, Nad: {hex(Nad)}, data: {data_str}, datalen: {datalen}, error: {error}"
        print(result_str)
        # print(f"linId:{hex(linId)}, Nad:{hex(Nad)}, data:{data.__contains__}, datalen:{datalen}, error:{error}")
Rxmes  = CFUNCTYPE(None, c_byte, c_byte, POINTER(c_byte), c_ushort, c_int)
callback_rx = Rxmes(dolinCallBack)
channelDolin1.setRecvDoLinDataCallBack(callback_rx)
sleep(1)
channelDolin1.sendDoLinData(b'\x10\x01', 1000, 1, 10, 1000)
sleep(1)
channelDolin1.sendDoLinData(b'\x10\x01', 1000, 1, 10, 1000)
sleep(1)
channelDolin1.sendDoLinData(b'\x10\x01', 1000, 1, 10, 1000)
sleep(1)
channelDolin1.clearRecvDoLinDataCallBack()
channelDolin1.sendDoLinData(b'\x10\x01', 1000, 1, 10, 1000)
sleep(1)
print('setDoLinPadding', channelDolin1.setDoLinPadding(True, 0x77))
print('setDoLinStMin', channelDolin1.setDoLinStMin(0xdd))
