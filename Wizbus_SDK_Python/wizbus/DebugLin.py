
import time

from WizbusCAN import WizbusCAN
from WizbusGlobal import *
from WizbusDoLIN import WizbusDoLIN, DoLINWorkMode
from WizbusFlexray import WizbusFR
from WizbusLin import LinVersion, WizbusLIN

WizbusGlobal.LibInit()
WizbusGlobal.getAvaliableChannel(Protocol.BusCAN,[])
channel1 = WizbusCAN("CAN1", 1000)
ret = channel1.open()
print(ret)
fr_chnnList = []
WizbusGlobal.getAvaliableChannel(Protocol.BusFLEXRAY, fr_chnnList)
frChannel1 = WizbusFR('fr1', 1000)
frChannel1.open()

channelLin1 = WizbusLIN('LIN3', 1000)
channelLin1.open()
channelLin1.setLinBaudRate(19200)
channelLin1.setLinVersion(LinVersion.Version2_0)

# frChannel1.setFrMsgOption(1)

def start_frdata():

    frChannel1.loadFibexFile("D:\oldpc\workspace\SmartMonkey\SmartMonkey\dingyu\dbc\ZSDB123502_CX1E_800V_BackboneFR_231109.xml")
    frChannel1.changeFrSignalRawValue("CemBackBoneFr02","VehModMngtGlbSafe1UsgModSts",0x02)
    ret = frChannel1.startSendFrFrame('CemBackBoneFr02')




def start_candata():
    channel1.sendCanMsg(0x24D, b'\x00\x00\x80\xE4\x00\x05\x60\x00', 0x00)
    time.sleep(0.1)
    #0x0, 0xC9, 0xC9, 0x0, 0x5, 0x70, 0x0, 0x54
    channel1.sendCanMsg(0x22A, b'\x00\xC9\xC9\x00\x05\x70\x00\x54', 0x00)
    time.sleep(0.1)
    channel1.sendCanMsg(0x005, b'\x00\xC9\xC9\x00\x05\x70\x00\x54', 0x00)
    time.sleep(0.1)
    channel1.sendCanMsg(0x010, b'\x00\x00\x00\x00\x00\x00\x00\x00', 0x00)
    time.sleep(0.1)
    channel1.sendCanMsg(0x070, b'\x00\x00\x05\x00\x00\x00\x00\x00', 0x00)
    time.sleep(0.1)
    channel1.sendCanMsg(0x075, b'\x00\x00\x05\x00\x00\x00\x00\x00', 0x00)
    time.sleep(0.1)

def start_lindata():
    #0x0, 0x0, 0x0, 0x4, 0x0, 0x0, 0x0, 0x0
    time.sleep(1)
    channelLin1.setLinSlaveData(0x06,  b'\x00\x00\x00\x04\x00\x00\x00', 0)
    channelLin1.setLinSlaveData(0x27,  b'\x00\x00\x00\x00\x00\x00\x00\x00', 0)
    channelLin1.setLinSlaveData(0x29,  b'\x00\x00\x00\x00\x00\x00\x00\x00', 0)
    channelLin1.setLinSlaveData(0x02,  b'\x80\x82\x00\x00\x00\x00\x00\x00', 0)
    channelLin1.setLinSlaveData(0x24,  b'\x00\x00\x00\x00\x00\x00\x00\x00', 0)
    channelLin1.setLinSlaveData(0x25,  b'\x00\x00\x00\x00\x00\x00\x00\x00', 0)
    channelLin1.setLinSlaveData(0x07,  b'\x00\x00\x00\x00\x00\x00\x00\x00', 0)
    channelLin1.setLinSlaveData(0x10,  b'\x00\x00\x00\x00\x00\x99\x00\x00', 0)
    channelLin1.setLinSlaveData(0x26,  b'\x99\x00\x00\x00\x00\x00\x00\x00', 0)
    channelLin1.setLinSlaveData(0x03,  b'\x00\x00\x00\x00\x00\x00\x00\x00', 0)
    channelLin1.setLinSlaveData(0x04,  b'\x00\x00\x00\x00\x00\x00\x00', 0)
    channelLin1.setLinSlaveData(0x09,  b'\x00\x00\x00\x00\x82\x82\x00', 0)
    channelLin1.setLinSlaveData(0x28,  b'\xFF\x1F\x00\x00\x00\x00\xFF', 0)
    channelLin1.setLinSlaveData(0x3A,  b'\x00\x00\x00\x00\x00\x00\x00', 0)
    channelLin1.setLinSlaveData(0x16,  b'\x00\x00\x00\x00\x00\x00\x00', 0)
    channelLin1.setLinSlaveData(0x1E,  b'\x00\x00\x00\x00\x00\x00\x00', 0)
    channelLin1.EnableSlaveData(-1,True,0)
def rxmessage(para):
    obj = para.__getitem__(0)
    datalen = obj.dataLeng
    rec_data = obj.data
    data = []
    if datalen>0:
        for c in rec_data[:datalen]:
            data.append(c)
        arr = bytearray(data)
        if obj.messageID.linid.linid == 0x04 :
            WizbusGlobal.encodeDataByRaw(arr,33,7,False,0x64)
            WizbusGlobal.encodeDataByRaw(arr,49,7,False,0x64)
            print("arr",arr)
            channelLin1.setLinSlaveData(obj.messageID.linid.linid,bytes(arr),0)
        elif obj.messageID.linid.linid == 0x06:
            WizbusGlobal.encodeDataByRaw(arr, 0, 10, False, 0x64)
            WizbusGlobal.encodeDataByRaw(arr, 26, 2, False, 0x01) #0x00:BattRlySts_Open; 0x01:BattRlySts_Clsd
            WizbusGlobal.encodeDataByRaw(arr, 15, 9, False, 0x1FF)  #//Soc电压 17.7V
            channelLin1.setLinSlaveData(obj.messageID.linid.linid,bytes(arr),0)
start_frdata()
start_lindata()
Rxmes  = CFUNCTYPE(None,POINTER(RxDataMessage))
callback_rx = Rxmes(rxmessage)
channelLin1.setMsgRecvCallBack(callback_rx)
while 1:
    start_candata()
    time.sleep(1)