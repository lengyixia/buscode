from .SDev_Channel import *

class SDev_FR(SDev_Channel):
    '''flexray端口构造函数
    参数:
        channel_name: 端口名称
        buffer_size: 缓冲区大小
    '''
    def __init__(self, channel_name: str, buffer_size: c_uint16):
        super().__init__(channel_name, buffer_size)

    '''发送flexray自定义消息
    参数:
        option: bit0:start up frame indicator,bit1:sync frame indicator,bit2:Data/nullFrame,bit3:payload preamble indicator
        slotid: frame slot id
        offset: frame offset
        repetition: frame repetition
        data: 存储要发送的数据
    '''
    def sendFrMsg(self, option: c_uint8, slotid: c_uint16, offset: c_uint8, repetition: c_uint8, data: bytes):
        nm = bytes(self.channelName, 'utf-8')
        length = len(data)
        if length == 0:
            ret = self.dll.SDev_SendFrMsg(c_char_p(nm), option, c_uint16(slotid), c_uint8(offset), c_uint8(repetition), None, c_uint8(0))
        else:
            ret = self.dll.SDev_SendFrMsg(c_char_p(nm), option, c_uint16(slotid), c_uint8(offset), c_uint8(repetition), c_char_p(data), c_uint8(length))

        return RESULT(ret)
    
    '''设置flexray周期性消息，最多可设置127条
    参数:
        slotid: frame slot id
        offset: frame offset
        repetition: frame repetition
        data: 要发送的消息数据
    '''
    def setFrTimeTriggerMsg(self, option: c_uint8, slotid: c_uint16, offset: c_uint8, repetition:c_uint8, data: bytes):
        nm = bytes(self.channelName, 'utf-8')
        length = len(data)
        if length == 0:
            ret = self.dll.SDev_SetFrTimeTriggerMsg(c_char_p(nm), c_uint8(option), c_uint16(slotid), c_uint8(offset), c_uint8(repetition), None, c_uint8(0))
        else:
            ret = self.dll.SDev_SetFrTimeTriggerMsg(c_char_p(nm), c_uint8(option), c_uint16(slotid),  c_uint8(offset), c_uint8(repetition), c_char_p(data), c_uint8(length))

        return RESULT(ret)

    '''使能/禁用flexray周期性消息
    参数:
        slotid: frame slot id
        offset: frame offset
        repetition: frame repetition
        enable: 1使能 0禁用
    '''
    def enableFrTimeTriggerMsg(self, slotid: c_uint16, offset: c_uint8, repetition:c_uint8, enable: c_uint8):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_EnableFrTimeTriggerMsg(c_char_p(nm), c_uint16(slotid), c_uint8(offset), c_uint8(repetition), c_uint8(enable))
        return RESULT(ret)
    
    '''保存一帧消息到下位机，下位机会在上电时自动发送
    参数:
        slotid: frame slot id
        offset: frame offset
        repetition: frame repetition
    '''
    def saveFrTimeTriggerMsg(self, slotid: c_uint16, offset: c_uint8, repetition: c_uint8):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_SaveFrTimeTriggerMsg(c_char_p(nm), c_uint16(slotid), c_uint8(offset), c_uint8(repetition))
        return RESULT(ret)
    
    '''删除flexray周期性消息
    参数:
        slotid: frame slot id
        offset: frame offset
        repetition: frame repetition
    '''
    def delFrTimeTriggerMsg(self, slotid: c_uint16, offset: c_uint8, repetition: c_uint8):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_DelFrTimeTriggerMsg(c_char_p(nm), c_uint16(slotid), c_uint8(offset), c_uint8(repetition))
        return RESULT(ret)
    
    '''删除所有flexray周期性消息
    '''
    def delAllFrTimeTriggerMsg(self):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_DelAllFrTimeTriggerMsg(c_char_p(nm))
        return RESULT(ret)

    '''读取一条flexray消息
    参数:
        flag: Other identifiers for this message, bit0: tx indication
        id: frame slot id
        offset: frame offset
        repetition: frame repetition
        cyclecount: frame cycle count
        data: 数据
        time_stamp: 时间戳
        errcode: 错误码
        msgName: 帧名称
        maxWaitTime: 最长等待时间
    '''
    def recvFrMsg(self, flag: c_uint8, id: c_uint16, offset: c_int8, repetition: c_uint8, cyclecount: c_uint8, data: bytearray, time_stamp: c_uint64,
                  errcode: c_uint16, msg_name: bytearray, max_waittime: int):
        data.clear()
        msg_name.clear()
        nm = bytes(self.channelName, 'utf-8')
        rxdata = (c_char * 255)()
        length = c_uint16(255)
        msgnm = (c_char * 120)()
        ret = self.dll.SDev_RecvFrMsg(c_char_p(nm), byref(flag), byref(id), byref(offset), byref(repetition), byref(cyclecount), cast(rxdata, c_char_p), byref(length), byref(time_stamp), byref(errcode), cast(msgnm, c_char_p), c_uint32(max_waittime))
        if(ret == RESULT.SUCCESS.value):
            data.extend(rxdata[: length.value])
            msg_name.extend(bytes(msgnm).rstrip(b'\x00'))
        return RESULT(ret)
    
    '''给端口加载fibex文件
    参数:
        file_name: fibex文件路径
    '''
    def loadFibexFile(self, file_name: str):
        nm = bytes(self.channelName, 'utf-8')
        fn = bytes(file_name, 'utf-8')
        ret = self.dll.SDev_LoadFrDbFile(c_char_p(nm), c_char_p(fn))
        return RESULT(ret)
    
    '''卸载端口加载的fibex文件
    '''
    def unloadFibexFile(self):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_UnloadFrDbFile(c_char_p(nm))
        return RESULT(ret)
    
    '''获取fibex数据库含有的所有ecu
    参数:
        ecu_list: 用户传入空列表，函数调用成功ecu以字符串形式存储在列表中
    '''
    def getFibexEcuList(self, ecu_list: list):
        nm = bytes(self.channelName, 'utf-8')
        length = 4096
        ecuNms = b'\x00' * length
        ret = self.dll.SDev_GetFrEcuListInDb(c_char_p(nm), c_char_p(ecuNms), 4096)
        print('ecuNms', ecuNms)
        if(ret == RESULT.SUCCESS.value):
            # 尝试解码并处理可能的异常
            try:
                decoded_ecuNms = ecuNms.rstrip(b'\x00').decode('utf-8')
            except UnicodeDecodeError:
                print("Error decoding channels as UTF-8")
                decoded_ecuNms = ""
            # 将处理后的结果存储到 deviceList 列表中
            ecu_list.clear()
            ecu_list.extend(decoded_ecuNms.split(','))
        return RESULT(ret)
    
    '''把数据库中的节点配置导出到文件
    参数:
        ecu_name: ecu名称
        file_name: 文件路径
    '''
    def exportEcuParaToFile(self, ecu_name: str, file_name: str):
        nm = bytes(self.channelName, 'utf-8')
        fe = bytes(ecu_name, 'utf-8')
        fn = bytes(file_name, 'utf-8')
        ret = self.dll.SDev_ExportEcuParaToFile(c_char_p(nm), c_char_p(fe), c_char_p(fn))
        return RESULT(ret)
    
    '''查询flexray总线参数
    参数:
        ecu_name: ecu名称
        para: 存储flexray总线配置参数，详见Fr_ControllerParamit
    '''
    def getFrProtocolParaInFibex(self, ecu_name: str, para: Fr_ControllerParamit):
        nm = bytes(self.channelName, 'utf-8')
        fe = bytes(ecu_name, 'utf-8')
        ret = self.dll.SDev_GetFrProtocolParaInDb(c_char_p(nm), c_char_p(fe), byref(para))
        return RESULT(ret)
    
    '''从文件中导入节点配置信息
    参数:
        file_name: 文件路径
    '''
    def importEcuParaFromFile(self, file_name: str):
        nm = bytes(self.channelName, 'utf-8')
        fe = bytes(file_name, 'utf-8')
        ret = self.dll.SDev_ImportEcuParaFromFile(c_char_p(nm), c_char_p(fe))

        return RESULT(ret)
    
    '''传入ecu名称根据ecu名称设置数据库中定义的参数到下位机flexray控制器中
    参数:
        ecu_name: ecu名称
        to_slave: 0：配置到主机，1：配置到从机
    '''
    def setFrProtocolPara(self, ecu_name: str, to_slave: int):
        nm = bytes(self.channelName, 'utf-8')
        fe = bytes(ecu_name, 'utf-8')
        ret = self.dll.SDev_SetFrProtocolPara(c_char_p(nm), c_char_p(fe), c_uint8(to_slave))
        return RESULT(ret)
    
    '''设定总线参数
    参数:
        para: 定义了flexray总线相关参数，详见Fr_ControllerParamit
        ecu_name: ecu名称
        to_slave: 0：配置到主机，1：配置到从机
    '''
    def setFrProtocolParaExt(self, para: Fr_ControllerParamit, ecu_name: str, to_slave: int):
        nm = bytes(self.channelName, 'utf-8')
        fe = bytes(ecu_name, 'utf-8')
        ret = self.dll.SDev_SetFrProtocolParaExt(c_char_p(nm), byref(para), c_char_p(fe), c_uint8(to_slave))

        return RESULT(ret)
    
    '''读取数据库中一条消息的rawvalue
    参数:
        frame_name: 帧名称
        sig_name: 信号名称
        value: rawvalue
    '''
    def getFrSignalRawValue(self, frame_name: str, sig_name: str, value: c_int64):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frame_name, 'utf-8')
        fs = bytes(sig_name, 'utf-8')
        ret = self.dll.SDev_GetFrSignalRawValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), byref(value))

        return RESULT(ret)
    
    '''修改数据库中一个信号的 rawvalue。如果此帧已经配置到下位机，同步更新下位机的数据
    参数:
        frame_name: 帧名称
        signal_name: 信号名称
        value: rawvalue
    '''
    def changeFrSignalRawValue(self, frame_name: str, signal_name: str, value: int):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frame_name, 'utf-8')
        fs = bytes(signal_name, 'utf-8')
        ret = self.dll.SDev_ChangeFrSignalRawValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), value)

        return RESULT(ret)
    
    '''读取数据库中一条消息的 PhyValue
    参数:
        frame_name: 帧名称
        signal_name: 信号名称
        value: phyvalue
    '''
    def getFrSignalPhyValue(self, frame_name: str, signal_name: str, value: c_double):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frame_name, 'utf-8')
        fs = bytes(signal_name, 'utf-8')
        ret = self.dll.SDev_GetFrSignalPhyValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), byref(value))

        return RESULT(ret)
    
    '''修改数据库中一个信号的 phyValue。如果此帧已经配置到下位机，同步更新下位机的数据
    参数:
        frame_name: 帧名称
        signal_name: 信号名称
        value: phyvalue
    '''
    def changeFrSignalPhyValue(self, frame_name: str, signal_name: str, value: c_double):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frame_name, 'utf-8')
        fs = bytes(signal_name, 'utf-8')
        ret = self.dll.SDev_ChangeFrSignalPhyValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), c_double(value))
        return RESULT(ret)
    
    '''根据帧名称发送一次数据库中的指定消息
    参数:
        frame_name: 参数名称
    '''
    def sendFrFrameOnce(self, frame_name: str, option: c_uint8):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frame_name, 'utf-8')
        ret = self.dll.SDev_SendFrFrameOnce(c_char_p(nm), c_char_p(ff), c_uint8(option))
        return RESULT(ret)
    
    '''把数据库中一帧信号的信息配置到下位机，并开始周期性发送
    参数:
        frame_name: 帧名称
    '''
    def startSendFrFrame(self, frame_name: str, option: c_uint8):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frame_name, 'utf-8')
        ret = self.dll.SDev_StartSendFrFrame(c_char_p(nm), c_char_p(ff), c_uint8(option))

        return RESULT(ret)

    '''根据帧名称停止发送指定消息
    参数:
        frame_name: 帧名称
    '''
    def stopSendFrFrame(self, frame_name: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frame_name, 'utf-8')
        ret = self.dll.SDev_StopSendFrFrame(c_char_p(nm), c_char_p(ff))

        return RESULT(ret)
    
    '''根据帧名称保存数据库中指定帧到下位机
    参数:   
        frame_name: 帧名称
    '''
    def saveFrFrameToDevice(self, frame_name: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frame_name, 'utf-8')
        ret = self.dll.SDev_SaveFrFrameToDevice(c_char_p(nm), c_char_p(ff))

        return RESULT(ret)
    
    '''根据帧名称从下位机中删除数据库中的指定帧
    参数:
        frame_name: 帧名称
    '''
    def delFrFrameFromDevice(self, frame_name: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frame_name, 'utf-8')
        ret = self.dll.SDev_DelFrFrameFromDevice(c_char_p(nm), c_char_p(ff))

        return RESULT(ret)
    
    '''获取数据库中包含的所有帧名称
    参数:
        framename_list: 用户传入空列表，函数调用成功帧名称以字符串形式存储在列表中
    '''
    def getAllFrFrameNames(self, framename_list: list):
        framename_list.clear()
        nm = bytes(self.channelName, 'utf-8')
        number = c_int(1024)
        doubleArr = b'\x00' * number.value * 120
        ret = self.dll.SDev_GetAllFrFrameNames(c_char_p(nm), c_char_p(doubleArr), byref(number))
        if ret == RESULT.SUCCESS.value:
            framename_list.clear()
            for i in range(number.value):
                framename_list.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))
        return RESULT(ret)
    
    '''根据ecu名称获取指定ecu包含的所有帧名称
    参数:
        ecu_name: ecu名称
        framename_list: 传入空列表，函数调用成功帧名称以字符串形式存储在列表当中
        get_outputframe: 是否只读取发送帧名，true:值读取发送帧名，false:读取所有类型
    '''
    def getAllFrFrameNamesInEcu(self, ecu_name: str, framename_list: list, get_outputframe: bool):
        nm = bytes(self.channelName, 'utf-8')
        ecu = bytes(ecu_name, 'utf-8')
        number = c_int(1024)
        doubleArr = b'\x00' * number.value * 120
        ret = self.dll.SDev_GetAllFrFrameNamesInEcu(c_char_p(nm), c_char_p(ecu), c_char_p(doubleArr), byref(number), c_uint8(get_outputframe))
        if ret == RESULT.SUCCESS.value:
            framename_list.clear()
            for i in range(number.value):
                framename_list.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))
        return RESULT(ret)
    
    '''读取数据库中包含的所有信号
    参数:
        signalname_list: 用户传入空列表，函数调用成功信号以字符串形式存储在列表当中
    '''
    def getAllFrSignalNames(self, signalname_list: list):
        nm = bytes(self.channelName, 'utf-8')
        number = c_int(20000)
        doubleArr = b'\x00' * number.value * 120
        ret = self.dll.SDev_GetAllFrSignalNames(c_char_p(nm), c_char_p(doubleArr), byref(number))
        if ret == RESULT.SUCCESS.value:
            signalname_list.clear()
            for i in range(number.value):
                signalname_list.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))


        return RESULT(ret)
    
    '''根据帧名称读取指定帧包含的所有信号
    参数:
        frame_name: 帧名称
        signalname_list: 用户传入空列表，函数调用成功后信号名称以字符串形式存入列表当中
    '''
    def getFrSignalsInFrame(self, frame_name: str, signalname_list: list):
        nm = bytes(self.channelName, 'utf-8')
        fm = bytes(frame_name, 'utf-8')
        number = c_int(512)
        doubleArr = b'0' * number.value * 120
        ret = self.dll.SDev_GetFrSignalsInFrame(c_char_p(nm), c_char_p(fm), c_char_p(doubleArr), byref(number))
        if ret == RESULT.SUCCESS.value:
            signalname_list.clear()
            for i in range(number.value):
                signalname_list.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))
        return RESULT(ret)
    
    '''从原始数据数组中解析出指定帧中指定信号的phyvalue
    参数:
        frame_name: 帧名称
        signal_name: 信号名称
        rawdata: 原始数据字节数组
        phyvalue: phyvalue
        '''
    def getFrSignalPhyValueFromRaw(self, frame_name: str, signal_name: str, rawdata: bytes, phyvalue: c_double):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frame_name, 'utf-8')
        fs = bytes(signal_name, 'utf-8')
        length = len(rawdata)
        ret = self.dll.SDev_GetFrSignalPhyValueFromRaw(c_char_p(nm), c_char_p(ff), c_char_p(fs), c_char_p(rawdata),byref(c_uint8(length)), byref(phyvalue))
        return RESULT(ret)
    
    '''根据传入的phyvalue对原始数据进行编码
    '''
    def setFrSignalPhyValueToFrameRaw(self, rawdata: bytearray, frame_name: str, signal_name: str, phyvalue: c_double):
        nm = bytes(self.channelName, 'utf-8')
        fm = bytes(frame_name, 'utf-8')
        sm = bytes(signal_name, 'utf-8')
        rawBytes = bytes(rawdata)
        dataLen = len(rawBytes)
        ret = self.dll.SDev_SetFrSignalPhyValueToFrameRaw(c_char_p(nm), c_char_p(rawBytes), dataLen, fm, sm, c_double(phyvalue))
        if ret == RESULT.SUCCESS.value:
            rawdata.clear()
            rawdata.extend(rawBytes)
        return RESULT(ret)
    
    def setFrSignalRawValueToFrameRaw(self, rawdata: bytearray, frame_name: str, signal_name: str, rawvalue: c_uint64):
        nm = bytes(self.channelName, 'utf-8')
        fm = bytes(frame_name, 'utf-8')
        sm = bytes(signal_name, 'utf-8')
        rawBytes = bytes(rawdata)
        dataLen = len(rawBytes)
        ret = self.dll.SDev_SetFrSignalRawValueToFrameRaw(c_char_p(nm), c_char_p(rawBytes), dataLen, fm, sm, c_uint64(rawvalue))
        if ret == RESULT.SUCCESS.value:
            rawdata.clear()
            rawdata.extend(rawBytes)    
        return RESULT(ret)


