from WizbusChannel import *
from RespResult import *
class WizbusFR(WizbusChannel):
    # 继承自WizbusChannel构造一个FlexRay端口
    # 参数: channelName: 通道名  maxBuffer: 缓冲大小 
    # 返回值: 无
    def __init__(self, channelName, maxBuffer):
        self.__option = 0
        super().__init__(channelName, maxBuffer)

    # 设置其他项
    # 参数: option: 消息的其他选项，为0即可
    # 返回值: 无
    def setFrMsgOption(self, option: int):
        self.__option = option

    # 发送自定义消息
    # slotId: Flexray id  offset: 周期  repetition: 重复  data: Flexray数据
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def sendFrMsg(self, slotId: c_uint16, offset: c_uint8, repetition: c_uint8, data: bytes):
        nm = bytes(self.channelName, 'utf-8')
        length = len(data)
        if length == 0:
            ret = self.dll.wbSendFrMsg(c_char_p(nm), c_uint8(self.__option), c_uint16(slotId), c_uint8(offset), c_uint8(repetition), None, c_uint8(0))
        else:
            ret = self.dll.wbSendFrMsg(c_char_p(nm), c_uint8(self.__option), c_uint16(slotId), c_uint8(offset), c_uint8(repetition), c_char_p(data), c_uint8(length))

        return RESULT(ret)
    
    # 设置flexray周期性消息
    # 参数: slotId: Flexray id  offset: 周期  repetition: 重复  data: Flexray数据
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def setFrTimeTriggerMsg(self, slotId: c_uint16, offset: c_uint8, repetition:c_uint8, data: bytes):
        nm = bytes(self.channelName, 'utf-8')
        length = len(data)
        if length == 0:
            ret = self.dll.wbSetFrTimeTriggerMsg(c_char_p(nm), c_uint8(self.__option), c_uint16(slotId), c_uint8(offset), c_uint8(repetition), None, c_uint8(0))
        else:
            ret = self.dll.wbSetFrTimeTriggerMsg(c_char_p(nm), c_uint8(self.__option), c_uint16(slotId),  c_uint8(offset), c_uint8(repetition), c_char_p(data), c_uint8(length))

        return RESULT(ret)

    # 使能/禁用flexray周期性消息
    # 参数: slotId: Flexray id  offset: 周期  repetition: 重复  enable: 是否使能flexray消息, False：不使能 True：使能
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def enableFrTimeTriggerMsg(self, slotId: c_uint16, offset: c_uint8, repetition:c_uint8, enable: bool):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.wbEnableFrTimeTriggerMsg(c_char_p(nm), c_uint16(slotId), c_uint8(offset), c_uint8(repetition), c_uint8(enable))

        return RESULT(ret)
    
    # 保存一帧数据到下位机，下位机会在上电时自动发送
    # 参数: slotId: Flexray id  offset: 周期  repetition: 重复  
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def saveFrTimeTriggerMsg(self, slotId: c_uint16, offset: c_uint8, repetition: c_uint8):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.wbSaveFrTimeTriggerMsg(c_char_p(nm), c_uint16(slotId), c_uint8(offset), c_uint8(repetition))

        return RESULT(ret)
    
    # 删除flexray周期性消息
    # 参数: slotId: Flexray id  offset: 周期  repetition: 重复  
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def delFrTimeTriggerMsg(self, slotId: c_uint16, offset: c_uint8, repetition: c_uint8):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.wbDelFrTimeTriggerMsg(c_char_p(nm), c_uint16(slotId), c_uint8(offset), c_uint8(repetition))

        return RESULT(ret)
    
    # 删除所有的flexray周期性消息
    # 参数: 无
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def delAllFrTimeTriggerMsg(self):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.wbDelAllFrTimeTriggerMsg(c_char_p(nm))

        return RESULT(ret)

    # 读取一条flexray消息
    # 参数: id: 收到的fr消息的id  offset: 收到的fr消息的周期参数  repetition: 收到的fr消息的重复参数
    # cyclecount: 收到的fr消息的循环计数  data: 收到的fr消息的data数据  time: 时间戳  errorcode: 错误码  msgName: 消息名称  maxWaitTime: 最长等待时间
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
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
    

    # 导入fibex
    # 参数: fileName: fibex文件路径
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def loadFibexFile(self, fileName: str):
        nm = bytes(self.channelName, 'utf-8')
        fn = bytes(fileName, 'utf-8')
        ret = self.dll.wbLoadFibexFile(c_char_p(nm), c_char_p(fn))

        return RESULT(ret)
    
    # 卸载fibex
    # 参数: 无
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def unloadFibexFile(self):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.wbUnloadFibexFile(c_char_p(nm))

        return RESULT(ret)
    
    # 获取fibex数据库中ecu节点的信息
    # 参数: ecuList: 存储ecu节点信息的列表
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def getFibexEcuList(self, ecuList: list):
        nm = bytes(self.channelName, 'utf-8')
        length = 4096
        ecuNms = b'\x00' * length

        ret = self.dll.wbGetFibexEcuList(c_char_p(nm), c_char_p(ecuNms), 4096)
        if(ret == RESULT.SUCCESS.value):
            # 尝试解码并处理可能的异常
            try:
                decoded_ecuNms = ecuNms.rstrip(b'\x00').decode('utf-8')
            except UnicodeDecodeError:
                print("Error decoding channels as UTF-8")
                decoded_ecuNms = ""
            # 将处理后的结果存储到 deviceList 列表中
            ecuList.clear()
            ecuList.extend(decoded_ecuNms.split(','))

        return RESULT(ret)
    
    # 把数据库中节点配置信息导出到文件
    # 参数: ecuName: Ecu名字  fileName: 文件路径
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def exportEcuParaToFile(self, ecuName: str, fileName: str):
        nm = bytes(self.channelName, 'utf-8')
        fe = bytes(ecuName, 'utf-8')
        fn = bytes(fileName, 'utf-8')
        ret = self.dll.wbExportEcuParaToFile(c_char_p(nm), c_char_p(fe), c_char_p(fn))

        return RESULT(ret)
    
    # 查询flexray 总线参数
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def getFrProtocolParaInFibex(self, ecuName: str, para: Fr_ControllerParamit):
        nm = bytes(self.channelName, 'utf-8')
        fe = bytes(ecuName, 'utf-8')
        ret = self.dll.wbGetFrProtocolParaInFibex(c_char_p(nm), c_char_p(fe), byref(para))

        return RESULT(ret)
    
    # 从文件中导入节点配置信息
    # fileName: 文件路径
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def importEcuParaFromFile(self, fileName: str):
        nm = bytes(self.channelName, 'utf-8')
        fe = bytes(fileName, 'utf-8')
        ret = self.dll.wbImportEcuParaFromFile(c_char_p(nm), c_char_p(fe))

        return RESULT(ret)
    
    # 设定 Fibex 数据库中选中的 ecuName 节点的参数到下位机 FLEXRAY 控制器中
    # 下位机有 2 个 FLEXRAY 控制器，配置到哪个由 toSlave 参数决定
    # 参数: ecuName: Ecu名 toSlave: 0：配置到主机，1：配置到从机
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def setFrProtocolPara(self, ecuName: str, toSlave: int):
        nm = bytes(self.channelName, 'utf-8')
        fe = bytes(ecuName, 'utf-8')
        fSlave = 1 if toSlave else 0

        ret = self.dll.wbSetFrProtocolPara(c_char_p(nm), c_char_p(fe), c_uint8(fSlave))

        return RESULT(ret)
    
    # 设定总线参数
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def setFrProtocolParaExt(self, para: Fr_ControllerParamit, ecuName: str, toSlave: int):
        nm = bytes(self.channelName, 'utf-8')
        fe = bytes(ecuName, 'utf-8')
        fSlave = 1 if toSlave else 0

        ret = self.dll.wbSetFrProtocolParaExt(c_char_p(nm), byref(para), c_char_p(fe), c_uint8(fSlave))

        return RESULT(ret)
    
    # 读取数据库中一条消息的 RawValue
    # 参数: frameName: 帧名  signalName: 信号名  value:原始值(调用成功后，可通过.value方法读取出原始值)
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def getFrSignalRawValue(self, frameName: str, signalName: str, value: c_int64):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        fs = bytes(signalName, 'utf-8')
        ret = self.dll.wbGetFrSignalRawValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), byref(value))

        return RESULT(ret)
    
    # 修改数据库中一个信号的 rawvalue。如果此帧已经配置到下位机，同步更新下位机的数据
    # 参数: frameName: 帧名  signalName: 信号名  value: 修改的目标值
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def changeFrSignalRawValue(self, frameName: str, signalName: str, value: int):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        fs = bytes(signalName, 'utf-8')

        ret = self.dll.wbChangeFrSignalRawValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), value)

        return RESULT(ret)
    
    # 读取数据库中一条消息的 PhyValue
    # 参数: frameName: 帧名  signalName: 信号名  value: 用户定义的存消息值的c_double变量
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def getFrSignalPhyValue(self, frameName: str, signalName: str, value: c_double):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        fs = bytes(signalName, 'utf-8')
        ret = self.dll.wbGetFrSignalPhyValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), byref(value))

        return RESULT(ret)
    
    # 修改数据库中一个信号的 phyValue。如果此帧已经配置到下位机，同步更新下位机的数据
    # 参数: frameName: 帧名  signalName: 信号名  value: 修改的目标值
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def changeFrSignalPhyValue(self, frameName: str, signalName: str, value: c_double):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        fs = bytes(signalName, 'utf-8')
        ret = self.dll.wbChangeFrSignalPhyValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), c_double(value))

        return RESULT(ret)
    
    # 发送一次数据库中的一帧消息
    # 参数: frameName: 帧名
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def sendFrFrameOnce(self, frameName: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        ret = self.dll.wbSendFrFrameOnce(c_char_p(nm), c_char_p(ff), c_uint8(self.__option))

        return RESULT(ret)
    
    # 把数据库中一帧信号的信息配置到下位机，并开始周期性发送
    # 参数: frameName: 帧名
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def startSendFrFrame(self, frameName: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        ret = self.dll.wbStartSendFrFrame(c_char_p(nm), c_char_p(ff), c_uint8(self.__option))

        return RESULT(ret)

    # 停止发送一帧消息
    # 参数: frameName: 帧名
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def stopSendFrFrame(self, frameName: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        ret = self.dll.wbStopSendFrFrame(c_char_p(nm), c_char_p(ff))

        return RESULT(ret)
    
    # 保存一帧数据库中的消息到下位机
    # 参数: frameName: 帧名
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def saveFrFrameToDevice(self, frameName: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        ret = self.dll.wbSaveFrFrameToDevice(c_char_p(nm), c_char_p(ff))

        return RESULT(ret)
    
    # 从下位机中删除一帧已经配置的消息
    # 参数: frameName: 帧名
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def delFrFrameFromDevice(self, frameName: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        ret = self.dll.wbDelFrFrameFromDevice(c_char_p(nm), c_char_p(ff))

        return RESULT(ret)
    
    # 读取数据库中所有消息列表，消息名称存在一个列表中
    # 参数: frameName: 帧名列表，调用函数成功所有的帧的名字将存入其中
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def getAllFrFrameNames(self, frameName: list):
        frameName.clear()
        nm = bytes(self.channelName, 'utf-8')
        number = c_int(1024)
        doubleArr = b'\x00' * number.value * 120
        ret = self.dll.wbGetAllFrFrameNames(c_char_p(nm), c_char_p(doubleArr), byref(number))
        if ret == RESULT.SUCCESS.value:
            frameName.clear()
            for i in range(number.value):
                frameName.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))

        return RESULT(ret)
    
    # 读取数据库中指定Ecu的所有消息列表，消息名称存在一个列表中
    # 参数: ecuName: Ecu名  frameName: 帧名列表，调用函数成功所有的帧的名字将存入其中
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def getAllFrFrameNamesInEcu(self, ecuName: str, frameNames: list, getOutputFrame: bool):
        nm = bytes(self.channelName, 'utf-8')
        ecu = bytes(ecuName, 'utf-8')
        number = c_int(1024)
        doubleArr = b'\x00' * number.value * 120
        ret = self.dll.wbGetAllFrFrameNamesInEcu(c_char_p(nm), c_char_p(ecu), c_char_p(doubleArr), byref(number), c_uint8(getOutputFrame))

        if ret == RESULT.SUCCESS.value:
            frameNames.clear()
            for i in range(number.value):
                frameNames.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))


        return RESULT(ret)
    
    # 读取数据库中所有信号列表，消息名称存在一个list中
    # 参数: signalNames: 信号名列表，调用函数成功所有的信号的名字将存入其中
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def getAllFrSignalNames(self, signalNames: list):
        nm = bytes(self.channelName, 'utf-8')
        number = c_int(20000)
        doubleArr = b'\x00' * number.value * 120
        ret = self.dll.wbGetAllFrSignalNames(c_char_p(nm), c_char_p(doubleArr), byref(number))
        print('number', number.value)
        if ret == RESULT.SUCCESS.value:
            signalNames.clear()
            for i in range(number.value):
                signalNames.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))


        return RESULT(ret)
    
    # 读取数据库指定帧中的所有信号列表，消息名称存在一个列表中
    # 参数: frameName：帧名  signalNames: 信号名列表，调用函数成功所有的信号的名字将存入其中
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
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
    
    def getFrSignalPhyValueFromRaw(self, frameName: str, signalName: str, rawData: bytes, phyValue: c_double):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        fs = bytes(signalName, 'utf-8')
        length = len(rawData)

        ret = self.dll.wbGetFrSignalPhyValueFromRaw(c_char_p(nm), c_char_p(ff), c_char_p(fs), c_char_p(rawData),byref(c_uint8(length)), byref(phyValue))

        return RESULT(ret)
    
    def setFrSignalPhyValueToFrameRaw(self, rawData: bytearray, frameName: str, signalName: str, phyValue: c_double):
        nm = bytes(self.channelName, 'utf-8')
        fm = bytes(frameName, 'utf-8')
        sm = bytes(signalName, 'utf-8')
        rawBytes = bytes(rawData)
        dataLen = len(rawBytes)
        ret = self.dll.wbSetFrSignalPhyValueToFrameRaw(c_char_p(nm), c_char_p(rawBytes), dataLen, fm, sm, c_double(phyValue))
        if ret == RESULT.SUCCESS.value:
            rawData.clear()
            rawData.extend(rawBytes)
        return RESULT(ret)
    
    def setFrSignalRawValueToFrameRaw(self, rawData: bytearray, frameName: str, signalName: str, rawValue: c_uint64):
        nm = bytes(self.channelName, 'utf-8')
        fm = bytes(frameName, 'utf-8')
        sm = bytes(signalName, 'utf-8')
        rawBytes = bytes(rawData)
        dataLen = len(rawBytes)
        ret = self.dll.wbSetFrSignalRawValueToFrameRaw(c_char_p(nm), c_char_p(rawBytes), dataLen, fm, sm, c_uint64(rawValue))
        if ret == RESULT.SUCCESS.value:
            rawData.clear()
            rawData.extend(rawBytes)
        return RESULT(ret)


