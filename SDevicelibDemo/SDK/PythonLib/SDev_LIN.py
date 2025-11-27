from .SDev_Channel import *

class LinVersion(c_uint8):
    Version1_3 = 0
    Version2_0 = 1

class SDev_LIN(SDev_Channel):
    '''SDev_LIN构造函数，自动使能自动校验和
    参数:
        chn_name: 通道名称
        buffer_size: 缓冲区大小
    '''
    def __init__(self, chn_name: str, buffer_size: int):
        super().__init__(chn_name, buffer_size)
        self.__autoCalcChecksum = True
        self.__userCheckSum = 0

    # 使能/禁用下位机计算校验和
    # 参数: True: 使能  False: 禁用
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def setAutoCalcChecksum(self, calcCheckSum: bool):
        self.__autoCalcChecksum = calcCheckSum

    def setUserCheckSum(self, userCheckSum: int):
        self.__userCheckSum = userCheckSum

    '''设定LIN通道通信的波特率
    参数:
        baudrate: 波特率,范围(1k, 20k)
    '''
    def setLinBaudRate(self, baudrate: c_uint16):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_SetLinBaudrate(c_char_p(nm), baudrate)
        return RESULT(ret)
    
    '''设定此端口LIN通信使用的LIN协议版本
    参数:
        lin_version: LIN协议版本参见LinVersion定义
    '''
    def setLinVersion(self, lin_version: c_uint8):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_SetLinVersion(c_char_p(nm), c_uint8(lin_version))
        return RESULT(ret)
    
    '''以主机模式发送 LIN 数据帧
    参数:
        lin_id: 消息id(0x00,0x3f)
        data: 要发送的数据, 当传入的数据是空时, 只发送帧头, 由从机响应后面的数据部分
    
    '''
    def linMasterSendData(self, lin_id: c_uint8, data: bytes):
        nm = bytes(self.channelName, 'utf-8')
        length = len(data)
        option = 1 if self.__autoCalcChecksum else 0
        if length > 0:
            ret = self.dll.SDev_LinMasterSendHeadWithData(c_char_p(nm), c_uint8(lin_id), c_char_p(data), c_uint8(length), c_uint8(option))
        else:
            ret = self.dll.SDev_LinMasterSendHeadWithData(c_char_p(nm), c_uint8(lin_id), None, c_uint8(length), c_uint8(option))
        return RESULT(ret)
    
    '''以从机模式设置从机数据
    参数:
        lin_id: 消息id(0x00,0x3f)
        data: 从机响应时发送的数据
        save_flag: 指示消息是否保存在下位机
        
    '''
    def setLinSlaveData(self, lin_id: c_uint8, data: bytes, save_flag: c_uint8):
        nm = bytes(self.channelName, 'utf-8')
        length = len(data)
        option = 1 if self.__autoCalcChecksum else 0
        if length == 0:
            ret = self.dll.SDev_SetLinSlaveData(c_char_p(nm), c_uint8(lin_id), None, c_uint8(length), c_uint8(option), c_uint8(save_flag))
        else:
            ret = self.dll.SDev_SetLinSlaveData(c_char_p(nm), c_uint8(lin_id), c_char_p(data), c_uint8(length), c_uint8(option), c_uint8(save_flag))
        return RESULT(ret)
    
    '''使能/禁用下位机从机消息
    参数:
        lin_id: 消息id
        enable: 1使能，0禁用
        save_flag: 是否将该操作保存到下位机方便下次使用
    '''
    def EnableSlaveData(self, lin_id: c_uint8, enable: c_uint8, save_flag: c_uint8):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_EnableLinSlaveData(c_char_p(nm), c_uint8(lin_id), c_uint8(enable), c_uint8(save_flag))
        return RESULT(ret)
    
    '''删除lin_id对应下位机从机消息
    参数:
        lin_id: 消息id
        save_flag: 是否将该操作保存到下位机方便下次使用
        
    '''
    def clearSlaveData(self, lin_id: c_uint8, save_flag: c_uint8):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_ClearLinSlaveData(c_char_p(nm), c_uint8(lin_id), c_uint8(save_flag))
        return RESULT(ret)

    '''查询配置的所有slave消息id
    参数:
        slaveid_list: 用户可传入一个空列表，函数调用成功以cuint8数据格式存储所有id返回
        save_flag: 指示查询的是否是配置在下位机的消息
        
    '''
    def getSlaveIds(self, slaveid_list: list, save_flag: bool):
        slaveid_list.clear()
        nm = bytes(self.channelName, 'utf-8')
        midIds = bytes("","utf-8").zfill(16)
        length = c_uint64(len(midIds))
        ret = self.dll.SDev_GetSlaveIds(c_char_p(nm), c_char_p(midIds), byref(length), c_uint8(save_flag))
        idsBytes = bytes(midIds[:length.value])
        for byte in idsBytes:
            slaveid_list.append(byte)
        return RESULT(ret)
    
    '''读取一条LIN消息
    参数:
        flag: Other identifiers for this message, bit7: canfd indication, bit6: brs indication, bit0: tx indication
        linid: msg id
        data: 存储LIN消息数据
        check_sum: 校验和
        time_stamp: 时间戳
        error_code: 错误码
        max_waittime: 最长等待时间
    '''
    def recvLinMsg(self, flag: c_uint8, linid: c_uint8, data: bytearray, check_sum: c_uint8, time_stamp: c_uint64, error_code: c_uint16, max_waittime: c_uint32):
        nm = bytes(self.channelName, 'utf-8')
        data.clear()
        # 创建一个长度为 8 的可修改的字节缓冲区
        rxData = bytes("","utf-8").zfill(8)
        length = c_uint8(8)
        # 调用 wbRecvLinMsg 函数
        resp = self.dll.SDev_RecvLinMsg(nm, byref(flag), byref(linid), c_char_p(rxData), byref(length), byref(check_sum), byref(time_stamp), byref(error_code), max_waittime)
        data.extend(rxData[: length.value].rstrip(b'\x00'))
        return RESULT(resp)
    
    '''加载LDF文件
    参数:
        ldf_path: Ldf文件的路径
        
    '''
    def loadLdfFile(self, ldf_path: str):
        nm = bytes(self.channelName, 'utf-8')
        filePath = bytes(ldf_path, 'utf-8')
        ret = self.dll.SDev_LoadLinDbFile(c_char_p(nm), c_char_p(filePath))
        return RESULT(ret)
    
    '''卸载LDF文件
    
    '''
    def unLoadLdfFile(self):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_UnloadLinDbFile(c_char_p(nm))

        return RESULT(ret)
    
    '''获取LDF文件中包含的所有ECU
    参数:
        ecuname_list: 函数调用成功存储所有解析出来的ecu
    '''
    # 获取LDF文件中的所有ECU
    # ecuNameList: 用户传入用于存储ECU名字的列表
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def getLdfEcuList(self, ecuname_list: list):
        nm = bytes(self.channelName, 'utf-8')
        length = 2048
        ecuNames = b'\x00' * length
        ret = self.dll.SDev_GetLinEcuListInDb(c_char_p(nm), c_char_p(ecuNames), length)
        if ret == RESULT.SUCCESS.value:
            try:
                decoded_ecuNames = ecuNames.decode('utf-8').rstrip('\x00')
            except UnicodeDecodeError:
                print("Error decoding channels as UTF-8")
                decoded_ecuNames = ""
            ecuname_list.clear()
            ecuname_list.extend(decoded_ecuNames.split(','))
        return RESULT(ret)
    
    '''更改指定信号rawvalue
    参数:
        frame_name: 帧名称
        signal_name: 信号名称
        rawvalue: rawvalue
    '''
    def changeLinSignalRawValue(self, frame_name: str, signal_name: str, rawvalue: c_longlong):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frame_name, 'utf-8')
        fs = bytes(signal_name, 'utf-8')
        ret = self.dll.SDev_ChangeLinSignalRawValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), c_longlong(rawvalue))
        return RESULT(ret)
    
    '''更改指定信号的phyValue
    参数:
        frame_name: 帧名称
        signal_name: 信号名称
        phyvalue: phyvalue
    '''
    def changeLinSignalPhyValue(self, frame_name: str, signal_name: str, phyvalue: c_double):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frame_name, 'utf-8')
        fs = bytes(frame_name, 'utf-8')
        ret = self.dll.SDev_ChangeLinSignalPhyValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), c_double(phyvalue))
        return RESULT(ret)

    '''主机发送帧头
    参数:
        frame_name: 帧名
    '''
    def linMasterSendFrameId(self, frame_name: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frame_name, 'utf-8')
        ret = self.dll.SDev_LinMasterSendFrameId(c_char_p(nm), c_char_p(ff))
        return RESULT(ret)
    
    '''主机根据帧名称发送指定帧
    参数:
        frame_name: 帧名
    '''
    def linMasterSendFrame(self, frame_name: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frame_name, 'utf-8')
        option = 1 if self.__autoCalcChecksum else 0
        ret = self.dll.SDev_LinMasterSendFrame(c_char_p(nm), c_char_p(ff), c_uint8(option), c_uint8(self.__userCheckSum))
        return RESULT(ret)
    
    '''根据帧名称设置从机任务要响应的帧
    参数:
        frame_name: 帧名称
    '''
    def linSlaveSetFrame(self, frame_name: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frame_name, 'utf-8')
        option = 1 if self.__autoCalcChecksum else 0
        ret = self.dll.SDev_LinSlaveSetFrame(c_char_p(nm), c_char_p(ff), c_uint8(option), c_uint8(self.__userCheckSum))
        return RESULT(ret)
    
    '''根据帧名称山粗从机任务要响应的帧
    参数:
        frame_name: 帧名
    '''
    def linSlaveDelFrame(self, frame_name: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frame_name, 'utf-8')
        ret = self.dll.SDev_LinSlaveDelFrame(c_char_p(nm), c_char_p(ff))
        return RESULT(ret)
    
    '''根据帧名称与信号名称获取指定帧中指定信号的rawvalue
    参数:
        frame_name: 帧名
        signal_name: 信号名称
        rawvalue: 存储获取到的rawvalue
    '''
    def getLinSignalRawValue(self, frame_name: str, signal_name: str, rawvalue: c_ulonglong):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frame_name, 'utf-8')
        fs = bytes(signal_name, 'utf-8')
        ret = self.dll.SDev_GetLinSignalRawValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), byref(rawvalue))
        return RESULT(ret)
    
    '''根据帧名称以及信号名称获取指定帧中指定信号的phyvalue
    参数:
        frame_name: 帧名
        signal_name: 信号名称
        phyvalue: 存储获取到的phyvalue
        
    '''
    def getLinSignalPhyValue(self, frame_name: str, signal_name: str, phyvalue: c_double):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frame_name, 'utf-8')
        fs = bytes(signal_name, 'utf-8')
        ret = self.dll.SDev_GetLinSignalPhyValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), byref(phyvalue))
        return RESULT(ret)
    
    
    '''传入帧名称信号名称以及报文，根据获取指定帧中指定信号的phyvalue
    参数:

    '''
    def getLinSignalPhyValueFromRaw(self, frame_name: str, signal_name: str, rawdata: bytes, phyvalue: c_double):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frame_name, 'utf-8')
        fs = bytes(signal_name, 'utf-8')
        length = len(rawdata)
        ret = self.dll.SDev_GetLinSignalPhyValueFromRaw(c_char_p(nm), c_char_p(ff), c_char_p(fs), c_char_p(rawdata), c_uint16(length), byref(phyvalue))
        return RESULT(ret)
    
    '''获取数据库中的所有帧名
    参数:
        framename_list: 用户可以传入空列表，函数调用成功帧名称以字符串形式存储在列表当中
    '''
    def getAllLinFrameNames(self, framename_list: list):
        framename_list.clear()
        nm = bytes(self.channelName, 'utf-8')
        number = c_int(1024)
        doubleArr = b'\x00' * number.value * 120
        ret = self.dll.SDev_GetAllLinFrameNames(c_char_p(nm), c_char_p(doubleArr), byref(number))
        if ret == RESULT.SUCCESS.value:
            framename_list.clear()
            for i in range(number.value):
                framename_list.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))

        return RESULT(ret)
    
    '''根据ECU名称获取ECU中包含的所有帧名称
    参数:
        ecuname: Ecu名称
        framename_list: 用户传入空列表，函数调用成功帧名称以字符串形式存储在列表中
        get_outputframe: True：包含输出帧 False：不包含输出帧
    '''
    def getAllLinFrameNamesInEcu(self, ecuname: str, framename_list: list, get_outputframe: bool):
        framename_list.clear()
        nm = bytes(self.channelName, 'utf-8')
        ecu = bytes(ecuname, 'utf-8')
        number = c_int(4096)
        doubleArr = b'\x00' * number.value * 120
        ret = self.dll.SDev_GetAllLinFrameNamesInEcu(c_char_p(nm), c_char_p(ecu), c_char_p(doubleArr), byref(number), c_uint8(get_outputframe))
        if ret == RESULT.SUCCESS.value:
            framename_list.clear()
            for i in range(number.value):
                framename_list.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))
        return RESULT(ret)
    
    '''获取数据库中所有信号名称
    参数:
        signalname_list: 用户传入空列表。函数调用成功信号名称以字符串形式存储在列表中
    '''
    def getAllLinSignalNames(self, signalname_list: list):
        signalname_list.clear()
        nm = bytes(self.channelName, 'utf-8')
        number = c_int(20000)
        doubleArr = b'\x00' * number.value * 120
        ret = self.dll.SDev_GetAllLinSignalNames(c_char_p(nm), c_char_p(doubleArr), byref(number))
        if ret == RESULT.SUCCESS.value:
            signalname_list.clear()
            for i in range(number.value):
                signalname_list.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))
        return RESULT(ret)
    
    '''传入帧名称获取指定帧中所有信号名称
    参数:
        frame_name: 帧名称
        signalname_list: 用户传入空列表函数调用成功，信号以字符串形式存储在列表当中
    '''
    def getLinSignalsInFrame(self, frame_name: str, signalname_list: list):
        signalname_list.clear()
        nm = bytes(self.channelName, 'utf-8')
        fm = bytes(frame_name, 'utf-8')
        number = c_int(512)
        doubleArr = b'\x00' * number.value * 120
        ret = self.dll.SDev_GetLinSignalsInFrame(c_char_p(nm), c_char_p(fm), c_char_p(doubleArr), byref(number))
        if ret == RESULT.SUCCESS.value:
            signalname_list.clear()
            for i in range(number.value):
                signalname_list.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))
        return RESULT(ret)
    
    '''接收一条LIN消息
    '''
    def recvLinMsgExt(self, flag: c_uint8, id: c_uint8, data: bytearray, checksum: c_uint8, timestamp: c_uint64, errorcode: c_uint16, message_name: bytearray, max_waittime: int):
        data.clear()
        message_name.clear()
        nm = bytes(self.channelName, 'utf-8')
        rxdata = (c_char * 255)()
        length = c_uint16(255)
        msgnm = (c_char * 200)()
        ret = self.dll.SDev_RecvLinMsgExt(c_char_p(nm), byref(flag), byref(id), cast(rxdata, c_char_p), byref(length), byref(checksum), byref(timestamp), byref(errorcode), 
                                       cast(msgnm, c_char_p), max_waittime)
        if(ret == RESULT.SUCCESS.value):
            data.extend(rxdata[: length.value])
            message_name.extend(bytes(msgnm).rstrip(b'\x00'))

        return RESULT(ret)
    
    '''创建一个调度表
    参数:
        schedule_tablename: 调度表名称
    '''
    def createScheduleTable(self, schedule_tablename: str):
        nm = bytes(self.channelName, 'utf-8')
        sn = bytes(schedule_tablename, 'utf-8')
        ret = self.dll.SDev_CreateScheduleTable(c_char_p(nm), c_char_p(sn))
        return RESULT(ret)
    
    '''根据调度表名称销毁指定调度表
    参数:
        schedule_tablename: 调度表名称
    '''
    def destroyScheduleTable(self, schedule_tablename: str):
        nm = bytes(self.channelName, 'utf-8')
        sn = bytes(schedule_tablename, 'utf-8')
        ret = self.dll.SDev_DestroyScheduleTable(c_char_p(nm), c_char_p(sn))
        return RESULT(ret)
    
    '''向调度表中添加一条自定义消息
    参数:
        schedule_tablename: 调度表名称
        id: 消息id，详见LINID定义
        data: 消息数据
        delay_time： 延迟时间ms
    '''
    def addScheduleData(self, schedule_tablename: str, id: LINID, data: bytes, delay_time: int):
        nm = bytes(self.channelName, 'utf-8')
        sn = bytes(schedule_tablename, 'utf-8')
        autoCheck = 1 if self.__autoCalcChecksum else 0
        length = len(data)
        ret = self.dll.SDev_AddScheduleData(c_char_p(nm), c_char_p(sn), id, c_char_p(data), c_uint8(length), c_uint8(autoCheck), c_uint8(self.__userCheckSum), delay_time)
        return RESULT(ret)
    
    '''根据帧名称向调度表中添加一条数据库中的指定帧
    参数:
        schedule_tablename: 调度表名称
        frame_name: 帧名称
        senddata: 标志位 0:只发送帧头,1:发送帧头+数据
        use_userchecksum: 是否使用用户自定义校验和，1使用，0不使用
    '''
    def addScheduleLdfFrame(self, schedule_tablename: str, frame_name: str, senddata: c_uint8 = 1, use_userchecksum: c_uint8 = 0, delay_time: c_uint32 = 30):
        nm = bytes(self.channelName, 'utf-8')
        sn = bytes(schedule_tablename, 'utf-8')
        fm = bytes(frame_name, 'utf-8')
        ret = self.dll.SDev_AddScheduleLdfFrame(c_char_p(nm), c_char_p(sn), c_char_p(fm), c_uint8(senddata), c_uint8(use_userchecksum), c_uint8(self.__userCheckSum),  delay_time)
        return RESULT(ret)
    
    '''根据消息id从调度表中删除一条消息
    参数:
        schedule_tablename: 调度表名称
        id: 消息id详见LINID定义
    '''
    def removeScheduleData(self, schedule_tablename: str, id: LINID):
        nm = bytes(self.channelName, 'utf-8')
        sn = bytes(schedule_tablename, 'utf-8')
        ret = self.dll.SDev_RemoveScheduleData(c_char_p(nm), c_char_p(sn), id)
        return RESULT(ret)
    
    '''根据帧名称从调度表中删除指定帧
    参数:
        schedule_tablename: 调度表名称
        frame_name: 帧名称
    '''
    def removeScheduleLdfFrame(self, schedule_tablename: str, frame_name: str):
        nm = bytes(self.channelName, 'utf-8')
        sn = bytes(schedule_tablename, 'utf-8')
        fm = bytes(frame_name, 'utf-8')
        ret = self.dll.SDev_RemoveScheduleLdfFrame(c_char_p(nm), c_char_p(sn), c_char_p(fm))
        return RESULT(ret)
    
    '''根据调度表名称使能/禁用一个调度表
    参数:
        scheduletable_name: 调度表名称
        enable: true使能，false禁用
    '''
    def setScheduleEnabled(self, scheduletable_name: str, enable: c_bool):
        port_bytes = bytes(self.channelName, 'utf-8')
        scheduletable_bytes = bytes(scheduletable_name, 'utf-8')
        ret = self.dll.SDev_SetScheduleEnabled(c_char_p(port_bytes), c_char_p(scheduletable_bytes), enable)
        return RESULT(ret)
    
    '''根据调度表名称启动指定调度表
    参数:
        schedule_tablename: 调度表名称
    '''
    def startScheduleTable(self):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_StartScheduleTable(c_char_p(nm))
        return RESULT(ret)
    
    '''根据调度表名称停止指定调度表
    参数:
        schedule_tablename: 调度表名称
    '''
    def stopScheduleTable(self):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_StopScheduleTable(c_char_p(nm))
        return RESULT(ret)
    
    '''根据调度表来进行诊断，调度表通过createScheduleTable创建
    参数:
        scheduletable_name: 调度表名称
        diagnose_name: 诊断名称
        diagnose_message: 诊断消息
    '''
    def addDiagnosticReqToSchedule(self, scheduletable_name: str, diagnose_name: str, diagnose_message: POINTER):
        port_bytes = bytes(self.channelName, 'utf-8')
        scheduletable_bytes = bytes(scheduletable_name, 'utf-8')
        diagnose_bytes = bytes(diagnose_name, 'utf-8')
        ret = self.dll.SDev_AddDiagnosticReqToSchedule(port_bytes, scheduletable_bytes, diagnose_bytes, byref(diagnose_message))
        return RESULT(ret)
    
    def removeDiagnosticReqFromSchedule(self, scheduletable_name: str, diagnose_name: str):
        port_bytes = bytes(self.channelName, 'utf-8')
        scheduletable_bytes = bytes(scheduletable_name, 'utf-8')
        diagnose_bytes = bytes(diagnose_name, 'utf-8')
        ret = self.dll.SDev_RemoveDiagnosticReqFromSchedule(port_bytes, scheduletable_bytes, diagnose_bytes)
        return RESULT(ret)
    
    def changeDiagnosticReqDataInSchedule(self, scheduletable_name: str, diagnose_name: str, data: bytes):
        port_bytes = bytes(self.channelName, 'utf-8')
        scheduletable_bytes = bytes(scheduletable_name, 'utf-8')
        diagnose_bytes = bytes(diagnose_name, 'utf-8')
        ret = self.dll.SDev_ChangeDiagnosticReqDataInSchedule(port_bytes, scheduletable_bytes, diagnose_bytes, data, len(data))
        return RESULT(ret)
    
    '''在rawData中改变指定信号的phyValue
    参数:
        rawdata: 数据
        frame_name: 帧名
        signal_name: 信号名
        phyvalue: 要设置的PhyValue的目标值 
    '''
    def setLinSignalPhyValueToFrameRaw(self, rawdata: bytearray, frame_name: str, signal_name: str, phyvalue: c_double):
        nm = bytes(self.channelName, 'utf-8')
        fm = bytes(frame_name, 'utf-8')
        sm = bytes(signal_name, 'utf-8')
        rawBytes = bytes(rawdata)
        dataLen = len(rawBytes)
        ret = self.dll.SDev_SetLinSignalPhyValueToFrameRaw(c_char_p(nm), c_char_p(rawBytes), dataLen, c_char_p(fm), c_char_p(sm), c_double(phyvalue))
        if ret == RESULT.SUCCESS.value:
            rawdata.clear()
            rawdata.extend(rawBytes)
        return RESULT(ret)
    
    '''在rawData中改变指定信号的rawValue
    参数:
        rawdata: 数据
        frame_name: 帧名
        signal_name: 信号名称
        rawvalue: 要设置的rawValue的目标值
    '''
    def setLinSignalRawValueToFrameRaw(self, rawdata: bytearray, frame_name: str, signal_name: str, rawvalue: c_uint64):
        nm = bytes(self.channelName, 'utf-8')
        fm = bytes(frame_name, 'utf-8')
        sm = bytes(signal_name, 'utf-8')
        rawBytes = bytes(rawdata)
        dataLen = len(rawBytes)
        ret = self.dll.SDev_SetLinSignalRawValueToFrameRaw(c_char_p(nm), c_char_p(rawBytes), dataLen, c_char_p(fm), c_char_p(sm), c_uint64(rawvalue))
        if ret == RESULT.SUCCESS.value:
            rawdata.clear()
            rawdata.extend(rawBytes)
        return RESULT(ret)



    