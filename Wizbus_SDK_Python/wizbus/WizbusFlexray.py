from WizbusChannel import *
from RespResult import *
class WizbusFR(WizbusChannel):
    def __init__(self, channelName, maxBuffer):
        self.__option = 0
        super().__init__(channelName, maxBuffer)

    def setFrMsgOption(self, option: c_uint8):
        self.__option = option

    def sendFrMsg(self, slotId: c_uint16, offset: c_uint8, repetition: c_uint8, data: bytes):
        nm = bytes(self.channelName, 'utf-8')
        length = len(data)
        if length == 0:
            ret = self.dll.wbSendFrMsg(c_char_p(nm), c_uint8(self.__option), c_uint16(slotId), c_uint8(offset), c_uint8(repetition), None, c_uint8(0))
        else:
            ret = self.dll.wbSendFrMsg(c_char_p(nm), c_uint8(self.__option), c_uint16(slotId), c_uint8(offset), c_uint8(repetition), c_char_p(data), c_uint8(length))

        return RESULT(ret)
    
    def setFrTimeTriggerMsg(self, slotId: c_uint16, offset: c_uint8, repetition:c_uint8, data: bytes):
        nm = bytes(self.channelName, 'utf-8')
        length = len(data)
        if length == 0:
            ret = self.dll.wbSetFrTimeTriggerMsg(c_char_p(nm), c_uint8(self.__option), c_uint16(slotId), c_uint8(offset), c_uint8(repetition), None, c_uint8(0))
        else:
            ret = self.dll.wbSetFrTimeTriggerMsg(c_char_p(nm), c_uint8(self.__option), c_uint16(slotId),  c_uint8(offset), c_uint8(repetition), c_char_p(data), c_uint8(length))

        return RESULT(ret)

    def enableFrTimeTriggerMsg(self, slotId: c_uint16, offset: c_uint8, repetition:c_uint8, enable: bool):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.wbEnableFrTimeTriggerMsg(c_char_p(nm), c_uint16(slotId), c_uint8(offset), c_uint8(repetition), c_uint8(enable))

        return RESULT(ret)
    
    def saveFrTimeTriggerMsg(self, slotId: c_uint16, offset: c_uint8, repetition: c_uint8):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.wbSaveFrTimeTriggerMsg(c_char_p(nm), c_uint16(slotId), c_uint8(offset), c_uint8(repetition))

        return RESULT(ret)
    
    def delFrTimeTriggerMsg(self, slotId: c_uint16, offset: c_uint8, repetition: c_uint8):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.wbDelFrTimeTriggerMsg(c_char_p(nm), c_uint16(slotId), c_uint8(offset), c_uint8(repetition))

        return RESULT(ret)
    
    def delAllFrTimeTriggerMsg(self):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.wbDelAllFrTimeTriggerMsg(c_char_p(nm))

        return RESULT(ret)

    def recvFrMsg(self, flag: c_uint8, id: c_uint16, offset: c_int8, repetition: c_uint8, cyclecount: c_uint8, data: bytearray, time: c_uint64,
                  errcode: c_uint16, msgName: bytearray, maxWaitTime: int):
        nm = bytes(self.channelName, 'utf-8')
        rxdata = (c_char * 255)()
        length = c_uint16(255)
        msgnm = (c_char * 120)()
        ret = self.dll.wbRecvFrMsg(c_char_p(nm), byref(flag), byref(id), byref(offset), byref(repetition), byref(cyclecount), cast(rxdata, c_char_p), byref(length), byref(time), byref(errcode), cast(msgnm, c_char_p), c_uint32(maxWaitTime))
        if(ret == RESULT.SUCCESS.value):
            data.extend(rxdata[: length.value])
            msgName.extend(bytes(msgnm).rstrip(b'\x00'))
        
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
                decoded_ecuNms = ecuNms.decode('utf-8').rstrip(r'0').rstrip('\x00')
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
        ret = self.dll.wbExportEcuParaToFile(c_char_p(nm), c_char_p(fe), c_char_p(fn))

        return RESULT(ret)
    
    def getFrProtocolParaInFibex(self, ecuName: str, para: Fr_ControllerParamit):
        nm = bytes(self.channelName, 'utf-8')
        fe = bytes(ecuName, 'utf-8')
        ret = self.dll.wbGetFrProtocolParaInFibex(c_char_p(nm), c_char_p(fe), byref(para))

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

        ret = self.dll.wbSetFrProtocolParaExt(c_char_p(nm), byref(para), c_char_p(fe), c_uint8(fSlave))

        return RESULT(ret)
    
    def getFrSignalRawValue(self, frameName: str, signalName: str, value: c_int64):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        fs = bytes(signalName, 'utf-8')
        ret = self.dll.wbGetFrSignalRawValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), byref(value))

        return RESULT(ret)
    
    def changeFrSignalRawValue(self, frameName: str, signalName: str, value: c_int64):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        fs = bytes(signalName, 'utf-8')

        ret = self.dll.wbChangeFrSignalRawValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), value)

        return RESULT(ret)
    
    def getFrSignalPhyValue(self, frameName: str, signalName: str, value: c_double):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        fs = bytes(signalName, 'utf-8')
        ret = self.dll.wbGetFrSignalPhyValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), byref(value))

        return RESULT(ret)
    
    def changeFrSignalPhyValue(self, frameName: str, signalName: str, value: c_double):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        fs = bytes(signalName, 'utf-8')
        ret = self.dll.wbChangeFrSignalPhyValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), c_double(value))

        return RESULT(ret)
    
    def sendFrFrameOnce(self, frameName: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        ret = self.dll.wbSendFrFrameOnce(c_char_p(nm), c_char_p(ff), c_uint8(self.__option))

        return RESULT(ret)
    
    def startSendFrFrame(self, frameName: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        ret = self.dll.wbStartSendFrFrame(c_char_p(nm), c_char_p(ff), c_uint8(self.__option))

        return RESULT(ret)

    def stopSendFrFrame(self, frameName: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        ret = self.dll.wbStopSendFrFrame(c_char_p(nm), c_char_p(ff))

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
        frameName.clear()
        nm = bytes(self.channelName, 'utf-8')
        number = c_int(1024)
        doubleArr = b'0' * number.value * 120
        ret = self.dll.wbGetAllFrFrameNames(c_char_p(nm), c_char_p(doubleArr), byref(number))
        if ret == RESULT.SUCCESS.value:
            frameName.clear()
            for i in range(number.value):
                frameName.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))

        return RESULT(ret)
    
    def getAllFrFrameNamesInEcu(self, ecuName: str, frameNames: list, getOutputFrame: bool):
        nm = bytes(self.channelName, 'utf-8')
        ecu = bytes(ecuName, 'utf-8')
        number = c_int(1024)
        doubleArr = b'0' * number.value * 120
        ret = self.dll.wbGetAllFrFrameNamesInEcu(c_char_p(nm), c_char_p(ecu), c_char_p(doubleArr), byref(number), c_uint8(getOutputFrame))

        if ret == RESULT.SUCCESS.value:
            frameNames.clear()
            for i in range(number):
                frameNames.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))


        return RESULT(ret)
    
    def getAllFrSignalNames(self, signalNames: list):
        nm = bytes(self.channelName, 'utf-8')
        number = c_int(2048)
        doubleArr = b'0' * number * 120
        ret = self.dll.wbGetAllFrSignalNames(c_char_p(nm), c_char_p(doubleArr), byref(number))

        if ret == RESULT.SUCCESS.value:
            signalNames.clear()
            for i in range(number):
                signalNames.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))


        return RESULT(ret)
    
    def getFrSignalsInFrame(self, frameName: str, signalNames: list):
        nm = bytes(self.channelName, 'utf-8')
        fm = bytes(frameName, 'utf-8')
        number = c_int(512)
        doubleArr = b'0' * number.value * 120
        ret = self.dll.wbGetFrSignalsInFrame(c_char_p(nm), c_char_p(fm), c_char_p(doubleArr), byref(number))
        if ret == RESULT.SUCCESS.value:
            signalNames.clear()
            for i in range(number.value):
                signalNames.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))

        return RESULT(ret)
    



