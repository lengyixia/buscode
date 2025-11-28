from .SDev_XcpType import *

class SDevXCPGlobal:
    dll = None

    @staticmethod
    def LibInit(dll_path: str = 'D:\\DingyuProject\\businsight4\\SDevicelibDemo\\SDK\Dll\Dll_x64\SDevXcpLib.dll', sdevicemanager_path: str = 'SDK\Dll\Dll_x64\SDeviceManager\SDeviceManager.exe'):
        SDevXCPGlobal.dll = CDLL(dll_path)
        sdevicepath_bytes = bytes(sdevicemanager_path, 'utf-8')
        ret = SDevXCPGlobal.dll.xcpDllInitExt(sdevicepath_bytes, True)
        return RESULT(ret)
    
    @staticmethod 
    def getXcpLibVersion(version: bytearray):
        versionBt = (c_char * 128)()
        length = c_uint8(128)
        SDevXCPGlobal.dll.getXcpLibVersion(cast(versionBt, c_char_p), length)
        version.clear()
        version.extend(versionBt[: length.value].rstrip(b'\x00'))
    
    @staticmethod
    def getXcpCanChannels(channels: list):
        length = 4096
        channelNames = b'\x00' * length
        ret = SDevXCPGlobal.dll.getXcpCanChannels(c_char_p(channelNames), length)
        channels.clear()
        if RESULT(ret) == RESULT.XCP_SUCCESS:
            channels.extend(channelNames.decode('utf-8').rstrip('\x00').split(','))
        return RESULT(ret)
    
    @staticmethod
    def openA2LFile(filePath: str):
        fp = bytes(filePath, 'utf-8')
        ret = SDevXCPGlobal.dll.openA2LFile(fp)
        return RESULT(ret)
    
    @staticmethod
    def getDaqChannels(channelNum: c_int):#
        ret = SDevXCPGlobal.dll.getDaqChannels(byref(channelNum))
        return RESULT(ret)
    
    @staticmethod
    def getDaqChannelInfo(channel: int, channelName: bytearray, channelNumber: c_char, cycle: c_uint64):#
        versionBytes = b'\x00' * 16384
        ret = SDevXCPGlobal.dll.getDaqChannelInfoExt(channel, c_char_p(versionBytes), 9042, byref(channelNumber), byref(cycle))
        if RESULT(ret) == RESULT.XCP_SUCCESS:
            channelName.extend(versionBytes.rstrip(b'\x00'))
        return RESULT(ret)
    
    @staticmethod
    def setCanchnsCallback(self, callBack):
        SDevXCPGlobal.dll.setCanchnsCallback(self.xcp_handle, callBack)
    
    @staticmethod
    def viewMeasureOption(name: str, option: MeasuredInfo):
        nm = bytes(name, 'utf-8')
        ret = SDevXCPGlobal.dll.viewMeasureOptionExt(c_char_p(nm), byref(option))
        return RESULT(ret)
    
    @staticmethod
    def viewCaliOption(name: str, option: CharactorInfo):
        nm = bytes(name, 'utf-8')
        ret = SDevXCPGlobal.dll.viewCaliOptionExt(c_char_p(nm), byref(option))
        return RESULT(ret)
    
    @staticmethod
    def setA2LUsedEcuName(name: str):
        nm = bytes(name, 'utf-8')
        ret = SDevXCPGlobal.dll.setA2LUsedEcuName(c_char_p(nm))
        return RESULT(ret)
    
    @staticmethod
    def getECUListInA2L(ecuList: list):
        length = 4096
        ecus = b'\x00' * length
        ret = SDevXCPGlobal.dll.getECUListInA2L(c_char_p(ecus), length)
        ecuList.clear()
        if RESULT(ret) == RESULT.XCP_SUCCESS:
            ecuList.extend(ecus.decode('utf-8').rstrip('\x00').split(';'))
        return RESULT(ret)
    
    @staticmethod
    def getECUInfoOfCAN(info: EcuParamit):
        ret = SDevXCPGlobal.dll.getECUInfoOfCANExt(byref(info))
        return RESULT(ret)
    
    @staticmethod
    def getCalibrationList(calList: list, length: c_uint32):
        calTmp = b'\x00' * length
        ret = SDevXCPGlobal.dll.getCalibrationList(c_char_p(calTmp), length)
        calList.clear()
        if RESULT(ret) == RESULT.XCP_SUCCESS:
            calList.extend(calTmp.decode('utf-8').rstrip('\x00').rsplit(';'))
        return RESULT(ret)
    
    @staticmethod   
    def getMeasurementList(meaList: list, length: c_uint32):
        meaTmp = b'\x00' * length
        ret = SDevXCPGlobal.dll.getMeasurementList(c_char_p(meaTmp), length)
        meaList.clear()
        if RESULT(ret) == RESULT.XCP_SUCCESS:
            meaList.extend(meaTmp.decode('utf-8').rstrip('\x00').rsplit(';'))
        return RESULT(ret)
    
    @staticmethod
    def viewCaliOption(name: str, option: CharactorInfo):
        nm = bytes(name, 'utf-8')
        ret = SDevXCPGlobal.dll.viewCaliOptionExt(c_char_p(nm), byref(option))
        return RESULT(ret)
    
    @staticmethod
    def viewMeasureOption(name: str, option: MeasuredInfo):
        nm = bytes(name, 'utf-8')
        ret = SDevXCPGlobal.dll.viewMeasureOptionExt(c_char_p(nm), byref(option))
        return RESULT(ret)
    
    @staticmethod
    def getElementDemitition(name: str, dimetion: CalibrationValueDimention):#
        nm = bytes(name, 'utf-8')
        ret = SDevXCPGlobal.dll.getElementDemitition(c_char_p(nm), byref(dimetion))
        return RESULT(ret)

    @staticmethod
    def getDeviceSegmentInfo(xcpSegList: list):#
        bufferNumber = 128
        realSegNumber = c_uint8(0)
        xcpSegments = (XcpSegment * bufferNumber)()
        ret = SDevXCPGlobal.dll.getDeviceSegmentInfo(byref(xcpSegments), bufferNumber, byref(realSegNumber))
        xcpSegList.clear()
        if RESULT(ret) == RESULT.XCP_SUCCESS:
            for i in range(realSegNumber.value):
                xcpSegList.append(xcpSegments[i])
        return RESULT(ret)

    @staticmethod
    def LibExit():
        ret = SDevXCPGlobal.dll.xcpDllExit()
        return RESULT(ret)
    
    @staticmethod
    def getXcpDllPath(path: bytearray):
        path_bytes = b'\x00' * 1024
        ret = SDevXCPGlobal.dll.getXcpDllPath(path_bytes, len(path_bytes))
        path.extend(path_bytes.strip(b'\x00'))
        return RESULT(ret)
    
class SDevXCPInstance:
    def __init__(self):
        self.xcp_handle = c_void_p()
        ret = SDevXCPGlobal.dll.createXcpHandle(byref(self.xcp_handle))
        if ret != RESULT.XCP_SUCCESS.value:
            print('Error creating XCPHandle',ret)
    
    def __del__(self):
        SDevXCPGlobal.dll.destroyXcpHandle(self.xcp_handle)
        
    def setXcpCommParamit(self, port: str, useCanFd: c_bool, isBrs: c_bool, info: EcuParamit):
        pt = bytes(port, 'utf-8')
        ret = SDevXCPGlobal.dll.setXcpCommParamitExt(self.xcp_handle, c_char_p(pt), useCanFd, isBrs, byref(info))
        return RESULT(ret)
    
    def setXcpCalcKeyDllPath(self, dll_path: str):
        dp = bytes(dll_path, 'utf-8')
        ret = SDevXCPGlobal.dll.setXcpCalcKeyDllPath(self.xcp_handle, c_char_p(dp))
        return RESULT(ret)
    
    def setXcpCommParamit(self, port: str, useCanFd: c_bool, isBrs: c_bool, info: EcuParamit):
        pt = bytes(port, 'utf-8')
        ret = SDevXCPGlobal.dll.setXcpCommParamitExt(self.xcp_handle, c_char_p(pt), useCanFd, isBrs, byref(info))   
        return RESULT(ret)
    
    def setXcpCalcKeyDllPath(self, dllPath: str):
        dp = bytes(dllPath, 'utf-8')
        ret = SDevXCPGlobal.dll.setXcpCalcKeyDllPath(self.xcp_handle, c_char_p(dp))
        return RESULT(ret)
    
    def connectXcpDevice(self):
        ret = SDevXCPGlobal.dll.connectXcpDevice(self.xcp_handle)
        return RESULT(ret)
    
    def disConnectXcpDevice(self):
        ret = SDevXCPGlobal.dll.disConnectXcpDevice(self.xcp_handle)
        return RESULT(ret)
    
    def testDeviceConnectState(self):
        ret = SDevXCPGlobal.dll.testDeviceConnectState(self.xcp_handle)
        return RESULT(ret)
    
    def getSlaveStatus(self, status: SlaveStatus):
        ret = SDevXCPGlobal.dll.getSlaveStatus(self.xcp_handle, byref(status))
        return RESULT(ret)
    
    ###
    def readCalibrationValue(self, name: str, xcpList: list, dimetion: CalibrationValueDimention):#
        nm = bytes(name, 'utf-8')
        eleNum = c_int(16384)
        xcpEles = (XcpElements * eleNum.value)()
        ret = SDevXCPGlobal.dll.readCalibrationValueExt(self.xcp_handle, c_char_p(nm), byref(xcpEles), byref(eleNum), byref(dimetion))
        xcpList.clear()
        if RESULT(ret) == RESULT.XCP_SUCCESS:
            for i in range(eleNum.value):
                xcpList.append(xcpEles[i])
        return RESULT(ret)
    
    def readCalibrationValueByAddr(self, addr: c_int, extAddr: c_uint8, type: ElementsType, xcpList: list, eleNum: int = 1):#
        xcpEles = (XcpElements * eleNum)()
        ret = SDevXCPGlobal.dll.readCalibrationValueByAddr(self.xcp_handle, addr, extAddr, type, byref(xcpEles), eleNum)
        xcpList.clear()
        if RESULT(ret) == RESULT.XCP_SUCCESS:
            for i in range(eleNum):
                xcpList.append(xcpEles[i])
        return RESULT(ret)
    
    def readCalibrationValueByIndexExt(self, name: str, xcpList: list, dimetion: CalibrationValueDimention, fromIndex: c_uint32, readNumber: c_uint32):
        nm = bytes(name, 'utf-8')
        eleNum = c_int(readNumber)
        xcpEles = (XcpElements * eleNum.value)()
        ret = SDevXCPGlobal.dll.readCalibrationValueByIndexExt(self.xcp_handle, c_char_p(nm), byref(xcpEles), byref(eleNum), byref(dimetion), fromIndex, readNumber)
        xcpList.clear()
        if RESULT(ret) == RESULT.XCP_SUCCESS:
            for i in range(eleNum.value):
                xcpList.append(xcpEles[i])
        return RESULT(ret)
                
    def readMeasurementValue(self, name: str, xcpEle: XcpElements, arrIndex: c_uint32 = 0):
        nm = bytes(name, 'utf-8')
        ret = SDevXCPGlobal.dll.readMeasurementValue(self.xcp_handle, c_char_p(nm), byref(xcpEle), arrIndex)
        return RESULT(ret)
    
    def readMeasurementAllValue(self, name :str, xcpList: list):
        nm = bytes(name, 'utf-8')
        eleNum = c_int(0)
        xcpEles = (XcpElements * 16384)()
        ret = SDevXCPGlobal.dll.readMeasurementAllValue(self.xcp_handle, c_char_p(nm), byref(xcpEles), 16384, byref(eleNum))
        xcpList.clear()
        if RESULT(ret) == RESULT.XCP_SUCCESS:
            for i in range(eleNum.value):
                xcpList.append(xcpEles[i])
        return RESULT(ret)

    def readMeasurementValueByAddr(self, addr: c_uint32, extAddr: c_uint8, xcpList: list, type: ElementsType, readNumber: c_uint32 = 1):
        xcpEles = (XcpElements * readNumber)()
        xcpEles[0].elementType = type
        ret = SDevXCPGlobal.dll.readMeasurementValueByAddr(self.xcp_handle, addr, extAddr, byref(xcpEles), readNumber)
        xcpList.clear()
        if RESULT(ret) == RESULT.XCP_SUCCESS:
            for i in range(readNumber):
                xcpList.append(xcpEles[i])
        return RESULT(ret)

    def setCalibrationValue(self, name: str, values: list):#
        nm = bytes(name, 'utf-8')
        eleNum = len(values)
        xcpEles = (XcpElements * eleNum)()
        for i in range(eleNum):
            xcpEles[i] = values[i]
        ret = SDevXCPGlobal.dll.setCalibrationValue(self.xcp_handle, c_char_p(nm), byref(xcpEles), eleNum)

        return RESULT(ret)
    
    def setCalibrationValueExt(self, name: str, values: list, startIndex: c_uint32):#
        nm = bytes(name, 'utf-8')
        eleNum = len(values)
        xcpEles = (XcpElements * eleNum)()
        for i in range(eleNum):
            xcpEles[i] = values[i]
        ret = SDevXCPGlobal.dll.setCalibrationValueExt(self.xcp_handle, c_char_p(nm), byref(xcpEles), eleNum, startIndex)
        return RESULT(ret)
    
    def setCalibrationValueByAddr(self, addr: c_int, extAddr: c_uint8, values: list):
        valCount = len(values)
        xcpEles = (XcpElements * valCount)()
        for i in range(valCount):
            xcpEles[i] = values[i]
        ret = SDevXCPGlobal.dll.setCalibrationValueByAddr(self.xcp_handle, addr, extAddr, byref(xcpEles), valCount)
        return RESULT(ret)
    
    def setXcpCalPage(self, mode: c_uint8, segmentNum: c_uint8, pageNum: c_uint8):#
        ret = SDevXCPGlobal.dll.setXcpCalPage(self.xcp_handle, mode, segmentNum, pageNum)
        return RESULT(ret)
    
    def getXcpCalPage(self, mode: c_uint8, segmentNum: c_uint8, pageNum: c_uint8):#
        ret = SDevXCPGlobal.dll.getXcpCalPage(self.xcp_handle, mode, segmentNum, byref(pageNum))
        return RESULT(ret)
    
    def clearAndStopAllDaq(self, alsoStop: bool):
        ret = SDevXCPGlobal.dll.clearAndStopAllDaq(self.xcp_handle, alsoStop)
        return RESULT(ret)
    
    def addMeasuredToDaqByName(self, channel: int, name: str, arrayIndex: c_uint32 = 0):
        nm = bytes(name, 'utf-8')
        ret = SDevXCPGlobal.dll.addMeasuredToDaqByName(self.xcp_handle, channel, c_char_p(nm), arrayIndex)
        return RESULT(ret)
    
    def addMeasureInfoToDaq(self, channel: int, name: str, addr: c_uint32, extAddr: c_uint8, type: ElementsType):#
        nm = bytes(name, 'utf-8')
        ret = SDevXCPGlobal.dll.addMeasureInfoToDaq(self.xcp_handle, channel, c_char_p(nm), addr, extAddr, type)
        return RESULT(ret)

    def configDaqConfigToDevice(self, startAtNow: bool):
        ret = SDevXCPGlobal.dll.configDaqConfigToDevice(self.xcp_handle, startAtNow)
        return RESULT(ret)
    
    def startDaqlist(self, channel: int):
        ret = SDevXCPGlobal.dll.startDaqlist(self.xcp_handle, channel)
        return RESULT(ret)
    
    def startAllDaqList(self):
        ret = SDevXCPGlobal.dll.startAllDaqList(self.xcp_handle)
        return RESULT(ret)
    
    def stopAllDaqList(self):
        ret = SDevXCPGlobal.dll.stopAllDaqList(self.xcp_handle)
        return RESULT(ret)
    
    def clearDaqRecvBuffer(self):
        ret = SDevXCPGlobal.dll.clearDaqRecvBuffer(self.xcp_handle)
        return RESULT(ret)
    
    def setDaqValueBufferSize(self, maxCount: c_uint32):
        ret = SDevXCPGlobal.dll.setDaqValueBufferSize(self.xcp_handle, maxCount)
        return RESULT(ret)
    
    def getDaqReadValueCount(self, maxCount: c_uint32):
        ret = SDevXCPGlobal.dll.getDaqReadValueCount(self.xcp_handle, byref(maxCount))
        return RESULT(ret)
    
    def readDaqMeasuredValue(self, valueList: list):
        valueCount = c_int(16384)
        daqMeasures = (DaqMeasuredValue * valueCount.value)()
        ret = SDevXCPGlobal.dll.readDaqMeasuredValue(self.xcp_handle, byref(daqMeasures), byref(valueCount))
        valueList.clear()
        if RESULT(ret) == RESULT.XCP_SUCCESS:
            for i in range(valueCount.value):
                valueList.append(daqMeasures[i])
        return RESULT(ret)
    
    def setMeasuredDaqValueCallback(self, function):
        ret = SDevXCPGlobal.dll.setMeasuredDaqValueCallback(self.xcp_handle, function)
        return RESULT(ret)
    
    def startWriteLog(self, path:str):
        pt = bytes(path, 'utf-8')
        ret = SDevXCPGlobal.dll.startWriteLog(self.xcp_handle, c_char_p(pt))
        return RESULT(ret)

    def stopWriteLog(self):
        ret = SDevXCPGlobal.dll.stopWirteLog(self.xcp_handle)
        return RESULT(ret) 
    
    def stopDaqlist(self, channel: c_int):
        ret = SDevXCPGlobal.dll.stopDaqlist(self.xcp_handle, channel)
        return RESULT(ret)
    
    

    

class MyPrint:
    @staticmethod
    def printEcuPara(info):
        print(f'broadCastCanId: {info.broadCastCanId}  masterCanId: {info.masterCanId}  slaveCanId: {info.slaveCanId}    maxDlc: {info.maxDlc} daqIdNum: {info.daqIdNum}')
        for i in range(info.daqIdNum):
            print(f'channel: {info.daqIds[i].channel}, id: {info.daqIds[i].id}')
    @staticmethod
    def printCharactorInfo(option):
        print(f'name: {option.name.decode()}  elementType: {CalibrationValueType.enumName(option.elementType.value)}  address: {option.address}  extAddress: {option.extAddress}  unit: {option.unit.decode()}  upLimit: {option.upLimit}  lowLimit: {option.lowLimit}  byteOrder: {option.byteOrder}  valueType: {ElementsType.enumName(option.valueType.value)}')
    @staticmethod
    def printMeasuredInfo(option):
        print(f'name: {option.name.decode()}  address: {option.address}  extAddress: {option.extAddress}  unit: {option.unit.decode()}  upLimit: {option.upLimit}  lowLimit: {option.lowLimit}  byteOrder: {option.byteOrder}  valueType: {ElementsType.enumName(option.valueType.value)}')
    @staticmethod
    def printSlaveStatus(option):
        print(f'respNumber: {option.respNumber}  sessState: {option.sessState}  ptnStated: {option.ptnStated}  stateNumber: {option.stateNumber}  sessionId: {option.sessionId}')
    @staticmethod
    def printCalibrationValueDimention(option):
        print(f'type: {CalibrationValueType.enumName(option.type.value)}  ValueNumber: {option.ValueNumber.ValueBlkNumber}')
    @staticmethod
    def printXcpElements(option):
        print(f'elementType: {ElementsType.enumName(option.elementType.value)}  Data: {option.Myvalue()}')
    @staticmethod
    def printDaqMeasuredValue(option):
        print(f'chnName: {bytes(option.chnName).decode()}  time: {option.time}')
        MyPrint.printXcpElements(option.value)
    @staticmethod
    def printXcpPage(xcpPage):
        print(f'pageNumber: {xcpPage.pageNumber}  ecuAcessType: {ECU_ACCESS_TYPE.enumName(xcpPage.ecuAcessType.value)}  xcpReadAccessType: {XCP_READ_ACCESS_TYPE.enumName(xcpPage.xcpReadAccessType.value)}  xcpWriteAccessType: {XCP_WRITE_ACCESS_TYPE.enumName(xcpPage.xcpWriteAccessType.value)}')
    @staticmethod
    def printDeviceSegmentInfo(option):
        for i in range(option.realPageNum):
            MyPrint.printXcpPage(option.pages[i])
    @staticmethod
    def printSlaveStatus(option):
        print(f'respNumber: {option.respNumber}')
        MyPrint.printSessionState(option.sessState)
        MyPrint.printProtectionState(option.ptnStated)
        print(f'stateNumber: {option.stateNumber}  sessionId: {bytes(option.sessionId)}')

    @staticmethod
    def printSessionState(option):
        print(f'storeCalReq: {option.storeCalReq}  reserve1: {option.reserve1}  storeDaqReq: {option.storeDaqReq}  clearDaqReq: {option.clearDaqReq}  reserve2: {option.reserve2}  daqRunning: {option.daqRunning}  resume: {option.resume}')
    @staticmethod
    def printProtectionState(option):
        print(f'CalPage: {option.CalPage}  reserve1: {option.reserve1}  daq: {option.daq}  stim: {option.stim}  pgm: {option.pgm}  reserve2: {option.reserve2}')
