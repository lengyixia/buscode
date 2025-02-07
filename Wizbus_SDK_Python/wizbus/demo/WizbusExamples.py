import sys
import os
current_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(current_dir)
sys.path.append(parent_dir)

from WizbusGlobal import *
from WizbusLin import *
from WizbusDoLIN import *
from WizbusCAN import *
from WizbusDoCAN import *
import time
from struct import *

WizbusGlobal.LibInit(r".\dll\wizbus_lib.dll")
canChannelList=[]
WizbusGlobal.getAvaliableChannel(Protocol.BusCAN,canChannelList)
print(canChannelList)

if(len(canChannelList)>0):
    can1=WizbusCAN(canChannelList[0],1000)
    can1.open()
    id=0x01
    data=b'\x12\x21\x22\x22\x22\x22\x22\x22'
    for i in range(0,100):
        can1.sendCanMsg(id, data,0x00)

    doCanOnCan1=WizbusDoCAN(can1,True)
    doCanOnCan1.setDoCanIds(0x01,0x02)
    data=bytes([0x11,0x01])
    doCanOnCan1.sendDoCanData(data,0x00)

    data=bytes('', 'utf-8').zfill(128)
    recdataLen=c_uint16(128)
    doCanOnCan1.recvDoCanData(data,recdataLen,6000)
    print(data.hex(),recdataLen)
    can1.closeChannel()


chnList = []
WizbusGlobal.getAvaliableChannel(Protocol.BusLIN,chnList)
if(len(chnList) > 0):
    chnLin = chnList[0]
    linChannel = WizbusLIN(chnLin, 1000)
    linChannel.open()
    # set linversion (optional)
    linChannel.setLinVersion(LinVersion.Version2_0)
    # set baudrate (optional)
    linChannel.setLinBaudRate(19200)
    data = b'\x11\x22\x33\x44\x55\x66\x77\x88'
    # Send ID and data
    print (linChannel.linMasterSendData(0x10, data))

    time.sleep(5)
    data2 = b''
    data3 = b'\x22\x33\x44\x55\x66\x77\x99\x22'
    linChannel.setLinSlaveData(0x20, data3, True)
    linChannel.EnableSlaveData(0x20, True, True)
    linChannel.linMasterSendData(0x20, data2)
    time.sleep(5)
    flag = ctypes.c_uint8(0)
    linid = ctypes.c_uint8(0)
    data= bytearray(b'')
    checkSum = ctypes.c_uint8(0)
    times = TIMESTAMP()
    errcode = tagErrorCode()
    recvTimes = 0
    while recvTimes < 10:
        recvTimes = recvTimes + 1
        err = tagErrorCode()
        ret = linChannel.recvLinMsg(flag, linid, data, checkSum, times, errcode, 500)
        if(ret != RESULT.SUCCESS):
            break
        print(f"Recieve lin data:id:{hex(linid.value)},flag:{flag.value},time:{times.alltime},errcode:{errcode.errCode}, errmudle:{errcode.moduleName},data:{binascii.hexlify(data).decode('utf-8')}")
        print (ret)
        
    # Send id and recieve slave's data
    data2 = b''
    linChannel.linMasterSendData(0x20, data2)

    # DoLIN diagnostic demo part
    
    wizbusDoLin = WizbusDoLIN(linChannel, DoLINWorkMode.Master, 2)
    wizbusDoLin.setDoLinPadding(False, 0x77)
    diagnosticData = b'\x10\x03'
    ret = wizbusDoLin.sendDoLinData(diagnosticData, 1000, 1, 10, 1000)
    print ('sendDoLinData ret:', ret)
    flag = c_uint8()
    data= bytearray(b'')
    timeinfo = c_uint64()
    errcode = c_uint16()
    id = c_uint64(0x3c)
    nad = c_uint8(0)
    time.sleep(5)
    ret = wizbusDoLin.recvDoLinData(id, nad, data, 1000)
    if(ret.value == 0):
        print (f"Recv diagnostic data:{data}")
    else:
        print (f"Recv diagnostic data fail:{ret}")


print(chnList)