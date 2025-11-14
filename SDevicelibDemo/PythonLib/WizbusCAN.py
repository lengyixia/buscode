from WizbusChannel import *
import time
    # 端口构造函数，可对应CAN端口
    # 参数:chnName:端口名，对应iEngine上列出的端口名，buffer:允许缓冲的最多帧数
    # 返回值:RespResult.py见
class WizbusCAN(WizbusChannel):
    def __init__(self, chnName, buffer: int):
        super().__init__(chnName, buffer)

    # 设置CAN的波特率
    # 参数:baudrate:波特率
    # 返回值:RespResult.py见
    def setCanBaudrate(self, baudrate):
        if CanBaudrate(baudrate).value:
            resp = self.dll.wbSetCanBaudrate(bytes(self.channelName, encoding="utf-8"), c_uint64(baudrate))
            return RESULT(resp)

    # 设置canfd设置，是否启用CAN-FD功能
    # 参数:enable:是否开启canfd
    # 返回值:RespResult.py见
    def setCanfdEnable(self, fdEnable):
        resp = self.dll.wbSetCanfdOption(bytes(self.channelName, encoding="utf-8"),c_uint8(fdEnable),c_uint8(0x00))
        return RESULT(resp)

    # 使用CANFD功能和采用 brs时，设定数据段波特率
    # 参数:baudrate:波特率
    # 返回值:RespResult.py见
    def setCanDataBaudrate(self, baudrate):
        resp = self.dll.wbSetCanDataBaudrate(bytes(self.channelName, encoding="utf-8"),c_uint64(baudrate))
        return RESULT(resp)

    # 设置CAN的模式
    # 参数:mode:模式(0：normal mode，1：listen only mode)
    # 返回值：RespResult.py见
    def setCanWorkMode(self, mode):
        resp = self.dll.wbSetCanWorkMode(bytes(self.channelName, encoding="utf-8"), c_uint8(mode))
        return RESULT(resp)

    # 设定CAN端口的收发器的发送模式
    # 参数:type:0 turbo mode高速模式,1:fifo mode队列模式
    # 返回值：RespResult.py见
    def setCanTxQueueType(self, type):
        resp = self.dll.wbSetCanTxQueueType(bytes(self.channelName, encoding="utf-8"), c_uint8(type))
        return RESULT(resp)

    # 是否启用120Ω终端电阻
    # 参数:enable:是否开启
    # 返回值:RespResult.py见
    def setCanResistorState(self, enable):
        resp = self.dll.wbEnableCanResistor(bytes(self.channelName, encoding="utf-8"),c_uint8(enable))
        return RESULT(resp)

    # 按波特率获取支持的采样点列表。
    # 参数：rate:波特率，sampleList：采样点列表,isDataField:指示符,0:仲裁段，1:数据段
    # 返回值:RespResult.py见
    def getCanSamplePoint(self, baudrate, sampleList,isDataField):
        sampleListLen=c_uint16(128)
        sampleArray=(SamplePoint*sampleListLen.value)()
        resp = self.dll.wbGetCanSamplePointList(bytes(self.channelName, encoding="utf-8"),c_uint64(baudrate), sampleArray, byref(sampleListLen),c_uint8(isDataField))
        if resp==0:
            for i in range(sampleListLen.value):
                sampleList.append(sampleArray[i])
        return RESULT(resp)

    # 为CAN通道设置用户定义的采样点
    # 参数： sample:采样点结构体，isDataField:指示符，0:仲裁段，1:数据段
    # 返回值:RespResult.py见
    def setCanSamplePoint(self, sample_point: SamplePoint, option: c_uint8, is_data_field: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.wbSetCanSamplePoint(port_bytes, sample_point, option, is_data_field)
        return RESULT(ret)

    # 发送CAN数据帧
    # 参数:canid:can消息Id,data:发送的数据,option:发送can或者can fd帧(canFd=0x80,can=0x00)
    # 返回值:RespResult.py见
    def sendCanMsg(self, canid, data,option):
        datalen = len(data)
        resp = self.dll.wbSendCanDataMsg(bytes(self.channelName, encoding="utf-8"), c_uint32(canid),c_char_p(data),c_uint8(datalen),c_uint8(option))
        return RESULT(resp)
        
    #读取一条CAN消息
    #参数:flag:(bit0:canfd,bit1:remote frame,bit2:txframe),id:收到的帧id，dataPtr:指向收到的数据可变数组，readDataLen：收到的字节数，errcode：发生错误时的错误码，timeinfo:用户定义的用于接收时间的数据地址,maxWaitTime:最长等待时间
    #canid:can消息Id,data:接收数据的数组,timeStamp:消息时间,errcode:错误码,maxWaitTime:最长读取时间
    #返回值:RespResult.py见
    def recvCanMsg(self,flag:c_uint8,canid:c_uint32,data:bytearray,errCode:c_uint16,timeStamp:c_uint64,maxWaitTime):
        time.sleep(0.01)
        buffer = (c_char * 255)()
        readDataLen=c_uint8(255)
        resp = self.dll.wbRecvCanMsg(bytes(self.channelName, encoding="utf-8"),
                                       byref(flag),
                                       byref(canid),
                                       cast(buffer, c_char_p),
                                       byref(readDataLen),
                                       byref(timeStamp),
                                       byref(errCode),
                                       c_uint32(maxWaitTime))
        data.extend(buffer[:readDataLen.value])
        return RESULT(resp)
    
    # 加载数据库文件
    # ldfPath: 要加载的数据库文件的路径
    # 成功返回RESULT.SUCCESS，失败返回见RespResult模块的RESULT
    def loadDbcFile(self, ldfPath: str):
        nm = bytes(self.channelName, 'utf-8')
        filePath = bytes(ldfPath, 'utf-8')
        ret = self.dll.wbLoadDbcFile(c_char_p(nm), c_char_p(filePath))

        return RESULT(ret)
    
    # 卸载Dbc数据库文件
    # 参数: 无
    # 成功返回RESULT.SUCCESS，失败返回见RespResult模块的RESULT
    def unloadDbcFile(self):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.wbUnloadDbcFile(c_char_p(nm))

        return RESULT(ret)
    
    # 获取Dbc文件中的ECU列表
    # ecuNameList: 调用成功存储数据库中所有支持的Ecu
    # 成功返回RESULT.SUCCESS，失败返回见RespResult模块的RESULT
    def getDbcEcuList(self, ecuNameList: List):
        nm = bytes(self.channelName, 'utf-8')
        length = 2048
        ecuNames = b'\x00' * length
        ret = self.dll.wbGetDbcEcuList(c_char_p(nm), c_char_p(ecuNames), length)
        if ret == RESULT.SUCCESS.value:
            try:
                decoded_ecuNames = ecuNames.rstrip(b'\x00').decode('utf-8')
            except UnicodeDecodeError:
                print("Error decoding decoded_ecuNames as UTF-8")
                decoded_ecuNames = ""
            ecuNameList.clear()
            ecuNameList.extend(decoded_ecuNames.split(','))
            
        return RESULT(ret)
    
    # 更改指定信号的rawValue值
    # frameName: 帧名  signalName: 信号名  rawValue: 要更改的rawValue值
    # 成功返回RESULT.SUCCESS，失败返回见RespResult模块的RESULT
    def changeCanSignalRawValue(self, frameName: str, signalName: str, rawValue: c_longlong):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        fs = bytes(signalName, 'utf-8')

        ret = self.dll.wbChangeCanSignalRawValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), c_longlong(rawValue))

        return RESULT(ret)
    
    # 更改指定信号的phyValue值
    # frameName: 帧名  signalName: 信号名  phyNalue: 要更改的phyNalue值
    # 成功返回RESULT.SUCCESS，失败返回见RespResult模块的RESULT
    def changeCanSignalPhyValue(self, frameName: str, signalName: str, phyNalue: c_double):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        fs = bytes(signalName, 'utf-8')

        ret = self.dll.wbChangeCanSignalPhyValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), c_double(phyNalue))

        return RESULT(ret)
    
    # 根据帧名发送一帧CAN消息
    # frameName: 帧名  option: 其他选项：bit7：是否使用canfd，bit6：是否使用变化波特率
    # 成功返回RESULT.SUCCESS，失败返回见RespResult模块的RESULT
    def sendCanFrame(self, frameName: str, option: c_uint8):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')

        ret = self.dll.wbSendCanFrame(c_char_p(nm), c_char_p(ff), c_uint8(option))

        return RESULT(ret)
    
    # 获取指定信号的rawValue值
    # frameName: 帧名  signalName: 信号名  rawValue: 函数调用成功返回指定信号的rawValue
    # 成功返回RESULT.SUCCESS，失败返回见RespResult模块的RESULT
    def getCanSignalRawValue(self, frameName: str, signalName: str, rawValue: c_ulonglong):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        fs = bytes(signalName, 'utf-8')

        ret = self.dll.wbGetCanSignalRawValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), byref(rawValue))

        return RESULT(ret)
    
    # 获取指定信号的phyValue值
    # frameName: 帧名  signalName: 信号名  phyValue: 函数调用成功返回指定信号的phyValue
    # 成功返回RESULT.SUCCESS，失败返回见RespResult模块的RESULT
    def getCanSignalPhyValue(self, frameName: str, signalName: str, phyValue: c_double):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        fs = bytes(signalName, 'utf-8')

        ret = self.dll.wbGetCanSignalPhyValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), byref(phyValue))

        return RESULT(ret)
    
    # 从一帧数据中获取指定信号的phyValue值
    # frameName: 帧名  signalName: 信号名  rawData: 要解析的帧数据  phyValue: 函数调用成功返回指定信号的phyValue
    # 成功返回RESULT.SUCCESS，失败返回见RespResult模块的RESULT
    def getCanSignalPhyValueFromRaw(self, frameName: str, signalName: str, rawData: bytes, phyValue: c_double):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        fs = bytes(signalName, 'utf-8')
        length = len(rawData)

        ret = self.dll.wbGetCanSignalPhyValueFromRaw(c_char_p(nm), c_char_p(ff), c_char_p(fs), c_char_p(rawData), byref(c_uint8(length)), byref(phyValue))

        return RESULT(ret)
    
    # 获取数据库中的所有帧名
    # frameNames: 函数调用完成存储获取的所有帧名
    # 成功返回RESULT.SUCCESS，失败返回见RespResult模块的RESULT
    def getAllCanFrameNames(self, frameNames: list):
        frameNames.clear()
        nm = bytes(self.channelName, 'utf-8')
        number = c_int(1024)
        doubleArr = b'\x00' * number.value * 120
        ret = self.dll.wbGetAllCanFrameNames(c_char_p(nm), c_char_p(doubleArr), byref(number))
        if ret == RESULT.SUCCESS.value:
            frameNames.clear()
            for i in range(number.value):
                frameNames.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))

        return RESULT(ret)
    
    # 获取某个ECU支持的所有帧
    # ecuName: Ecu名字  frameNames: 函数调用完成存储获取的所有帧名
    # 成功返回RESULT.SUCCESS，失败返回见RespResult模块的RESULT
    def getAllCanFrameNamesInEcu(self, ecuName: str, frameNames: list):
        frameNames.clear()
        nm = bytes(self.channelName, 'utf-8')
        ecu = bytes(ecuName, 'utf-8')
        number = c_int(4096)
        doubleArr = b'\x00' * number.value * 120
        ret = self.dll.wbGetAllCanFrameNamesInEcu(c_char_p(nm), c_char_p(ecu), c_char_p(doubleArr), byref(number))

        if ret == RESULT.SUCCESS.value:
            frameNames.clear()
            for i in range(number.value):
                frameNames.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))

        return RESULT(ret)
    
    # 获取数据库包含的所有信号
    # signalNames: 函数调用完成存储获取的所有信号名
    # 成功返回RESULT.SUCCESS，失败返回见RespResult模块的RESULT
    def getAllCanSignalNames(self, signalNames: list):
        signalNames.clear()
        nm = bytes(self.channelName, 'utf-8')
        number = c_int(20000)
        doubleArr = b'\x00' * number.value * 120
        ret = self.dll.wbGetAllCanSignalNames(c_char_p(nm), c_char_p(doubleArr), byref(number))
        print('number', number.value)
        if ret == RESULT.SUCCESS.value:
            signalNames.clear()
            for i in range(number.value):
                signalNames.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))

        return RESULT(ret)
    
    # 获取帧中带有的所有信号
    # frameName: 帧名  signalNames: 函数调用完成存储获取的所有信号名
    # 成功返回RESULT.SUCCESS，失败返回见RespResult模块的RESULT
    def getCanSignalsInFrame(self, frameName: str, signalNames: list):
        signalNames.clear()
        nm = bytes(self.channelName, 'utf-8')
        fm = bytes(frameName, 'utf-8')
        number = c_int(512)
        doubleArr = b'\x00' * number.value * 120
        ret = self.dll.wbGetCanSignalsInFrame(c_char_p(nm), c_char_p(fm), c_char_p(doubleArr), byref(number))
        if ret == RESULT.SUCCESS.value:
            signalNames.clear()
            for i in range(number.value):
                signalNames.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))

        return RESULT(ret)
    
    # 接收一帧Can消息
    # flag: 用户定义的用于存放 flag 的变量，bit7:canfd 指示， bit6：brs 指示，bit0：tx 指示  
    # 成功返回RESULT.SUCCESS，失败返回见RespResult模块的RESULT
    def recvCanMsgExt(self, flag: c_uint8, id: c_uint32, data: bytearray, timeinfo: c_uint64, errCode: c_uint16, 
                      msgName: bytearray, maxWaitTime: c_uint32):
        nm = bytes(self.channelName, 'utf-8')
        rxdata = (c_char * 255)()
        length = c_uint8(255)
        msgnm = (c_char * 200)()
        ret = self.dll.wbRecvCanMsgExt(c_char_p(nm), byref(flag), byref(id), cast(rxdata, c_char_p), byref(length), byref(timeinfo), byref(errCode), cast(msgnm, c_char_p), maxWaitTime)
        
        if(ret == RESULT.SUCCESS.value):
            data.extend(rxdata[: length.value])
            msgName.extend(bytes(msgnm).rstrip(b'\x00'))

        return RESULT(ret)
    
    # 在rawData中改变指定信号的phyValue
    # rawData: 数据  frameName: 帧名  signalName: 信号名  phyValue: 要设置的PhyValue的目标值
    # 成功返回RESULT.SUCCESS，失败返回见RespResult模块的RESULT
    def setCanSignalPhyValueToFrameRaw(self, rawData: bytearray, frameName: str, signalName: str, phyValue: c_double):
        nm = bytes(self.channelName, 'utf-8')
        fm = bytes(frameName, 'utf-8')
        sm = bytes(signalName, 'utf-8')
        rawBytes = bytes(rawData)
        dataLen = len(rawBytes)
        ret = self.dll.wbSetCanSignalPhyValueToFrameRaw(c_char_p(nm), c_char_p(rawBytes), dataLen, fm, sm, c_double(phyValue))
        if ret == RESULT.SUCCESS.value:
            rawData.clear()
            rawData.extend(rawBytes)
        return RESULT(ret)
    
    # 在rawData中改变指定信号的rawValue
    # rawData: 数据  frameName: 帧名  signalName: 信号名  rawValue: 要设置的rawValue的目标值
    # 成功返回RESULT.SUCCESS，失败返回见RespResult模块的RESULT
    def setCanSignalRawValueToFrameRaw(self, rawData: bytearray, frameName: str, signalName: str, rawValue: c_uint64):
        nm = bytes(self.channelName, 'utf-8')
        fm = bytes(frameName, 'utf-8')
        sm = bytes(signalName, 'utf-8')
        rawBytes = bytes(rawData)
        dataLen = len(rawBytes)
        ret = self.dll.wbSetCanSignalRawValueToFrameRaw(c_char_p(nm), c_char_p(rawBytes), dataLen, fm, sm, c_uint64(rawValue))
        if ret == RESULT.SUCCESS.value:
            rawData.clear()
            rawData.extend(rawBytes)
        return RESULT(ret)
    
    def set_canfd_option(self, enable: c_bool, brs_enable: c_bool):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.wbSetCanfdOption(port_bytes, enable, brs_enable)
        return RESULT(ret)
    





    
        
