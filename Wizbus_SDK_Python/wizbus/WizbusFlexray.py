from WizbusChannel import *
from RespResult import *
class WizbusFR(WizbusChannel):
    def __init__(self, channelName, maxBuffer):
        super().__init__(channelName, maxBuffer)

    def setFrMsgOption(self, option: c_uint8):
        self.__option = option

    def sendFrMsg(self, slotId: c_uint16, offset: c_uint8, repetition: c_uint8, data: bytes):
        nm = bytes(self.channelName, 'utf-8')
        length = len(data)
        if length == 0:
            ret = self.dll.wbSendFrMsg(nm, self.__option, slotId, offset, repetition, None, 0)
        else:
            ret = self.dll.wbSendFrMsg(nm, self.__option, slotId, offset, repetition, c_char_p(data), length)

        return RESULT(ret)
    
    def setFrTimeTriggerMsg(self, slotId: c_uint16, offset: c_uint8, repetition:c_uint8, data: bytes):
        nm = bytes(self.channelName, 'utf-8')
        length = len(data)
        if length == 0:
            ret = self.dll.wbSetFrTimeTriggerMsg(nm, self.__option, slotId, offset, repetition, None, 0)
        else:
            ret = self.dll.wbSetFrTimeTriggerMsg(nm, self.__option, slotId, offset, repetition, c_char_p(data), length)

    def enableFrTimeTriggerMsg(self, slotId: c_uint16, offset: c_uint8, repetition:c_uint8, enable: bool):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.wbEnableFrTimeTriggerMsg(nm, slotId, offset, repetition, enable)

        return RESULT(ret)
    
    def saveFrTimeTriggerMsg(self, slotId: c_uint16, offset: c_uint8, repetition: c_uint8):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.wbSaveFrTimeTriggerMsg(nm, slotId, slotId, offset, repetition)

        return RESULT(ret)
    
    def delFrTimeTriggerMsg(self, slotId: c_uint16, offset: c_uint8, repetition: c_uint8):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.wbSaveFrTimeTriggerMsg(nm, slotId, offset, repetition)

        return RESULT(ret)
    
    def delAllFrTimeTriggerMsg(self):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.wbDelAllFrTimeTriggerMsg(nm)

        return RESULT(ret)

    def recvFrMsg(self, flag: c_uint8, id: c_uint16, offset: c_int8, repetition: c_uint8, cyclecount: c_uint8, data: bytes, time: c_uint64,
                  errcode: c_uint16, msgName: bytes, maxWaitTime: int):
        nm = bytes(self.channelName, 'utf-8')
        data_ptr = (c_char * 255)()
        length = c_uint16(255)
        msgnm_ptr = (c_char * 120)()
        ret = self.dll.wbRecvFrMsg(c_char_p(nm), byref(flag), byref(id), byref(offset), byref(length), byref(cyclecount), byref(errcode), c_char_p(msgnm_ptr), maxWaitTime)
        if(ret == RESULT.SUCCESS.value):
            data_ptr = bytes(data_ptr).decode('utf-8')
            memmove(data, data_ptr.encode('utf-8'), len(data_ptr) + 1)
            msgnm_ptr = bytes(msgnm_ptr).decode('utf-8')
            memmove(msgName, msgnm_ptr.encode('utf-8'), len(msgnm_ptr) + 1)
        
        return RESULT(ret)
    
    def loadFibexFile(self, fileName: str):
        nm = bytes(self.channelName, 'utf-8')
        fn = bytes(fileName, 'utf-8')
        ret = self.dll.wbLoadFibexFile(c_char_p(nm), c_char_p(fn))

        return RESULT(ret)
    
    def unloadFibexFile(self):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.wbUnloadFibexFile(c_char_p(nm))

        return RESULT(ret)
    
    def getFibexEcuList(self, ecuList: list):
        nm = bytes(self.channelName, 'utf-8')
        length = 4096
        ecuNms = b'0' * length

        ret = self.dll.wbGetFibexEcuList(c_char_p(nm), c_char_p(ecuNms), 4096)
        if(ret == RESULT.SUCCESS.value):
            # 尝试解码并处理可能的异常
            try:
                decoded_ecuNms = ecuNms.decode('utf-8').rstrip('\x00')
            except UnicodeDecodeError:
                print("Error decoding channels as UTF-8")
                decoded_ecuNms = ""
            # 将处理后的结果存储到 deviceList 列表中
            ecuList.clear()
            ecuList.extend(decoded_ecuNms.split(','))

        return RESULT(ret)
    
    def exportEcuParaToFile(self, ecuName: str, fileName: str):
        nm = bytes(self.channelName, 'utf-8')
        fe = bytes(ecuName, 'utf-8')
        fn = bytes(fileName, 'utf-8')
        ret = self.dll.wbGetFibexEcuList(c_char_p(nm), c_char_p(fe), c_char_p(fn))

        return RESULT(ret)
    
    def getFrProtocolParaInFibex(self, ecuName: str, para: Fr_ControllerParamit):
        nm = bytes(self.channelName, 'utf-8')
        fe = bytes(ecuName, 'utf-8')
        ret = self.dll.wbGetFibexEcuList(c_char_p(nm), c_char_p(fe), byref(para))

        return RESULT(ret)
    
    def importEcuParaFromFile(self, fileName: str):
        nm = bytes(self.channelName, 'utf-8')
        fe = bytes(fileName, 'utf-8')
        ret = self.dll.wbImportEcuParaFromFile(c_char_p(nm), c_char_p(fe))

        return RESULT(ret)
    
    def setFrProtocolPara(self, ecuName: str, toSlave: bool):
        nm = bytes(self.channelName, 'utf-8')
        fe = bytes(ecuName, 'utf-8')
        fSlave = 1 if toSlave else 0

        ret = self.dll.wbSetFrProtocolPara(c_char_p(nm), c_char_p(fe), c_uint8(fSlave))

        return RESULT(ret)
    
    def setFrProtocolParaExt(self, para: Fr_ControllerParamit, ecuName: str, toSlave: bool):
        nm = bytes(self.channelName, 'utf-8')
        fe = bytes(ecuName, 'utf-8')
        fSlave = 1 if toSlave else 0

        ret = self.dll.wbSetFrProtocolParaExt(c_char_p(nm), para, c_char_p(fe), c_uint8(fSlave))

        return RESULT(ret)
    
    def getFrSignalRawValue(self, frameName: bytes, signalName: bytes, value: c_int64):
        nm = bytes(self.channelName, 'utf-8')

        ret = self.dll.wbSetFrProtocolParaExt(c_char_p(nm), c_char_p(frameName), c_char_p(signalName), byref(value))

        return RESULT(ret)
    
    def changeFrSignalRawValue(self, frameName: str, signalName: str, value: c_int64):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        fs = bytes(signalName, 'utf-8')

        ret = self.dll.wbSetFrProtocolParaExt(c_char_p(nm), c_char_p(ff), c_char_p(fs), value)

        return RESULT(ret)
    
    def getFrSignalPhyValue(self, frameName: bytes, signalName: bytes, value: c_double):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.wbSetFrProtocolParaExt(c_char_p(nm), c_char_p(frameName), c_char_p(signalName), byref(value))

        return RESULT(ret)
    
    def changeFrSignalPhyValue(self, frameName: str, signalName: str, value: c_double):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        fs = bytes(signalName, 'utf-8')
        ret = self.dll.wbChangeFrSignalPhyValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), byref(value))

        return RESULT(ret)
    
    def sendFrFrameOnce(self, frameName: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        ret = self.dll.wbSendFrFrameOnce(c_char_p(nm), c_char_p(ff), self.__option)

        return RESULT(ret)
    
    def startSendFrFrame(self, frameName: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        ret = self.dll.wbStartSendFrFrame(c_char_p(nm), c_char_p(ff), self.__option)

        return RESULT(ret)

    def stopSendFrFrame(self, frameName: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        ret = self.dll.wbStartSendFrFrame(c_char_p(nm), c_char_p(ff), self.__option)

        return RESULT(ret)
    
    def saveFrFrameToDevice(self, frameName: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        ret = self.dll.wbSaveFrFrameToDevice(c_char_p(nm), c_char_p(ff))

        return RESULT(ret)
    
    def delFrFrameFromDevice(self, frameName: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        ret = self.dll.wbDelFrFrameFromDevice(c_char_p(nm), c_char_p(ff))

        return RESULT(ret)
    
    def getAllFrFrameNames(self, frameName: list):
        nm = bytes(self.channelName, 'utf-8')
        number = c_uint16(1024)
        doubleArr = b'0' * number
        ret = self.dll.wbGetAllFrFrameNames(c_char_p(nm), c_char_p(ff))