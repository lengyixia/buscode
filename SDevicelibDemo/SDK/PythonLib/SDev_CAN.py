from .SDev_Channel import *

class SDev_CAN(SDev_Channel):
    '''
    # 实例化一个CAN1通道，缓冲区大小设为1000
    can_chn = SDev_CAN('CAN1', 1000)
    '''
    def __init__(self, chnName: str, buffer: int):
        super().__init__(chnName, buffer)

    '''设置CAN仲裁段波特率
    参数:
        baudrate: 参见CanBaudrate
    示例:
        # 设置CAN1通道波特率为1M
        ret = can_chn.setCanBaudrate(CanBaudrate.BAUDRATE_1000000)
        print('setCanBaudrate', ret)
    '''
    def setCanBaudrate(self, baudrate: c_uint64):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_SetCanBaudrate(port_bytes, baudrate)
        return RESULT(ret)

    '''设置CAN-FD相关设置，是否启用CAN-FD功能，是否启用BRS
    参数:
        enable: 是否启用CAN-FD，0禁用，1启用
        brs_enable: 是否启用BRS，0禁用，1启用
    示例:
        ret = can_chn.setCanfdOption(True, True)
        print('setCanfdOption', ret)
    '''
    def setCanfdOption(self, enable: c_uint8, brs_enable: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_SetCanfdOption(port_bytes, enable, brs_enable)
        return RESULT(ret)

    '''设置数据段波特率，只有使能通道CAN-FD该设置才能生效
    参数:
        baudrate: 参见CanBaudrate
    示例:
        # 设置数据段波特率，只有使能通道CAN-FD该设置才能生效
        ret = can_chn.setCanDataBaudrate(CanBaudrate.BAUDRATE_1250000)
        print('setCanDataBaudrate', ret)
    '''
    def setCanDataBaudrate(self, baudrate: c_uint64):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_SetCanDataBaudrate(port_bytes, baudrate)
        return RESULT(ret)

    '''设置CAN工作模式
    参数:
        work_mode: 0：normal mode，1：listen only mode
    示例:
        # 设置CAN工作模式
        ret = can_chn.setCanWorkMode(1)
        print('setCanWorkMode')
    '''
    def setCanWorkMode(self, work_mode: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_SetCanWorkMode(port_bytes, work_mode)
        return RESULT(ret)

    '''设定CAN端口的收发器的发送模式
    参数:
        type: 0 turbo mode高速模式,1:fifo mode队列模式
    '''
    def setCanTxQueueType(self, type: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_SetCanTxQueueType(port_bytes, type)
        return RESULT(ret)

    '''启用/禁用120欧姆终端电阻
    参数:
        enable: 0禁用 1启用
    '''
    def enableCanResistor(self, enable: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_EnableCanResistor(port_bytes, enable)
        return RESULT(ret)

    '''获取当前CAN配置的采样点信息
    参数:
        option: 指示该采样点是否是用户自定义，1: yes 0: no
        samplepoint: 采样点信息，参见SamplePoint
        is_datafield: 指示仲裁段或数据段，0仲裁段，1数据段
    示例:
        # 获取数据段采样点信息
        ret = can_chn.getCanSamplePoint(option, sample_point, True)
        print('getCanSamplePoint', ret)
        print(sample_point.baudrate, sample_point.phase_seg1, sample_point.phase_seg2, sample_point.sample, sample_point.preDivider, sample_point.rJumpwidth, sample_point.pro_seg)
        # 获取仲裁段采样点信息
        sample_point1 = SamplePoint()
        option1 = c_uint8(0) # 指示是否是用户自定义采样点
        ret = can_chn.getCanSamplePoint(option1, sample_point1, False)
        print('getCanSamplePoint', ret)
        print(sample_point1.baudrate, sample_point1.phase_seg1, sample_point1.phase_seg2, sample_point1.sample, sample_point1.preDivider, sample_point1.rJumpwidth, sample_point1.pro_seg)
        print('option1', option1.value)
    '''
    def getCanSamplePoint(self, option: c_uint8, samplepoint: SamplePoint, is_datafield: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_GetCanSamplePoint(port_bytes, byref(option), byref(samplepoint), is_datafield)
        return RESULT(ret)

    '''为CAN通道设置采样点信息
    参数: 
        sample_point: 采样点信息，参见SamplePoint
        option: 指示是否是用户自定义采样点，1: yes 0: no
        is_data_field: 指示仲裁段或数据段，0仲裁段，1数据段
    示例:
        # 为CAN通道设置采样点信息
        config_samplepoint = SamplePoint()
        config_samplepoint.baudrate = CanBaudrate.BAUDRATE_400000
        config_samplepoint.phase_seg1 = 12
        config_samplepoint.phase_seg2 = 1
        # 设置BRP
        config_samplepoint.preDivider = 1
        # 设置SJW
        config_samplepoint.rJumpwidth = 1
        config_samplepoint.sample = 80.0
        ret = can_chn.setCanSamplePoint(config_samplepoint, 1, False)
    '''
    def setCanSamplePoint(self, sample_point: SamplePoint, option: c_uint8, is_data_field: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_SetCanSamplePoint(port_bytes, sample_point, option, is_data_field)
        return RESULT(ret)

    '''发送CAN消息
    参数:
        canid: CAN消息id
        data: bytes类型用于存储要发送的帧消息
        option: send option：bit7：canfd(1canfd，0canstd)，bit6：brs(1启用brs，0禁用brs)
    示例:
        # 发送CAN消息，id设置为0x11，数据设置为\x11\x22\x33\x44，启用canfd和brs
        ret = can_chn.sendCanMsg(0x11, b'\x11\x22\x33\x44', 0xc0)
        print('sendCanMsg', ret)

    '''
    def sendCanMsg(self, canid: c_uint32, data: bytes, option: c_uint8):
        date_len = len(data)
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_SendCanDataMsg(port_bytes, canid, data, date_len, option)
        return RESULT(ret)
    
    '''接收一条CAN消息
    参数:
        flag: bit7: canfd indication, bit6: brs indication, bit0: tx indication
        canid: 接收到的消息id 详见RxMessageID
        data: 消息数据 bytes类型
        time_stmap: 时间戳 详见TIMESTAMP
        error_code: 错误码 详见tagErrorCode
        max_waittime: 等待时间
    示例:
        # 接收一条CAN消息
        flag = c_uint8(0)
        canid = RxMessageID()
        data = bytearray(b'')
        time_stamp = TIMESTAMP()
        error_code = tagErrorCode()
        ret = can_chn.recvCanMsg(flag, canid, data, time_stamp, error_code, 1000)
        # 将时间戳转换为时间精确到微秒
        recv_time = datetime.fromtimestamp(time_stamp.tstp.time_+time_stamp.tsp.millisecond/1000+time_stamp.tsp.microsecond/1000000)
        # 将canid转换为16进制
        msg_id = hex(canid.canid)
        # 通过flag判断消息是否是canfd消息，消息方向，消息是否启用brs
        is_canfd = 1 if flag.value & 0x80 else 0
        is_tx = 1 if flag.value & 0x20 else 0
        is_enablebrs = 1 if flag.value & 0x40 else 0
        print(f'recv data: time: {recv_time}  msgid: {msg_id}  is_canfd: {is_canfd}  is_tx: {is_tx}  is_enablebrs: {is_enablebrs}  data: {data.hex()}')
    '''
    def recvCanMsg(self, flag: c_uint8, canid: c_uint32, data: bytearray, time_stmap: c_uint64, error_code: c_uint16, max_waittime: c_uint32):
        port_bytes = bytes(self.channelName, 'utf-8')
        buffer = (c_char * 255)()
        buffer_len = c_uint8(255)
        ret = self.dll.SDev_RecvCanMsg(port_bytes, byref(flag), byref(canid), cast(buffer, c_char_p),
                                       byref(buffer_len), byref(time_stmap), byref(error_code), c_uint32(max_waittime))
        data.extend(buffer[: buffer_len.value])
        return RESULT(ret)
    
    '''加载dbc文件
    参数:
        dbc_path: dbc文件路径
    '''
    def loadDbcFile(self, dbc_path: str):
        port_bytes = bytes(self.channelName, 'utf-8')
        file_path = bytes(dbc_path, 'utf-8')
        ret = self.dll.SDev_LoadCanDbFile(port_bytes, c_char_p(file_path))
        return RESULT(ret)
    
    '''卸载dbc文件
    '''
    def unloadDbcFile(self):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_UnloadCanDbFile(port_bytes)
        return RESULT(ret)
    
    '''获取dbc文件中的ecu列表
    参数:
        ecuname_list: 传入空列表，函数调用成功获取到的ecu存储在列表中返回
    示例:
        # 获取dbc文件中的ecu列表
        ecuname_list = []
        ret = can_chn.getDbcEcuList(ecuname_list)
        print('getDbcEcuList', ret)
        print('ecuname_list', ecuname_list)
    '''
    def getDbcEcuList(self, ecuname_list: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        length = 2048
        ecuNames = b'\x00' * length
        ret = self.dll.SDev_GetCanEcuListInDb(c_char_p(port_bytes), c_char_p(ecuNames), length)
        if ret == RESULT.SUCCESS.value:
            decoded_ecuNames = ecuNames.rstrip(b'\x00').decode('utf-8')
            ecuname_list.clear()
            ecuname_list.extend(decoded_ecuNames.split(','))            
        return RESULT(ret)
    
    '''修改解析后内存中某个信号的值
    参数:
        frame_name: 帧名
        signal_name: 信号名
        raw_value: 信号
    '''
    def changeCanSignalRawValue(self, frame_name: str, signal_name: str, raw_value: c_longlong):
        port_bytes = bytes(self.channelName, 'utf-8')
        frame_bytes = bytes(frame_name, 'utf-8')
        signal_bytes = bytes(signal_name, 'utf-8')
        ret = self.dll.SDev_ChangeCanSignalRawValue(port_bytes, frame_bytes, signal_bytes, raw_value)
        return RESULT(ret)
    
    '''更改指定信号的phyValue值
    参数:
        frame_name: 帧名
        signal_name: 信号名
        phy_value: 物理值
    '''
    def changeCanSignalPhyValue(self, frame_name: str, signal_name: str, phy_value: c_double):
        port_bytes = bytes(self.channelName, 'utf-8')
        frame_bytes = bytes(frame_name, 'utf-8')
        signal_bytes = bytes(signal_name, 'utf-8')
        ret = self.dll.SDev_ChangeCanSignalPhyValue(port_bytes, frame_bytes, signal_bytes, phy_value)
        return RESULT(ret)
    
    '''根据帧名发送一帧CAN消息
    参数:
        frame_name: 帧名
        option: 其他选项：bit7：是否使用canfd，bit6：是否使用变化波特率
    '''
    def sendCanFrame(self, frame_name: str, option: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        frame_bytes = bytes(frame_name, 'utf-8')
        ret = self.dll.SDev_SendCanFrame(port_bytes, frame_bytes, c_uint8(option))
        return RESULT(ret)
    
    '''获取指定信号的rawValue值
    参数:
        frame_name: 帧名
        signal_name: 信号名
        raw_value: 信号的rawValue值
    '''
    def getCanSignalRawValue(self, frame_name: str, signal_name: str, raw_value: c_ulonglong):
        port_bytes = bytes(self.channelName, 'utf-8')
        frame_bytes = bytes(frame_name, 'utf-8')
        signal_bytes = bytes(signal_name, 'utf-8')
        ret = self.dll.wbGetCanSignalRawValue(port_bytes, frame_bytes, signal_bytes, byref(raw_value))
        return RESULT(ret)
    
    '''获取指定信号的phyvalue值
    参数:
        frame_name: 帧名
        signal_name: 信号名
        phyvalue: 信号的phyValue值
    '''
    def getCanSignalPhyValue(self, frame_name: str, signal_name: str, phy_value: c_double):
        port_bytes = bytes(self.channelName, 'utf-8')
        frame_bytes = bytes(frame_name, 'utf-8')
        signal_bytes = bytes(signal_name, 'utf-8')
        ret = self.dll.wbGetCanSignalPhyValue(port_bytes, frame_bytes, signal_bytes, byref(phy_value))
        return RESULT(ret)
    
    '''从一帧数据中获取指定信号的phyValue值
    参数:
        frame_name: 帧名
        signal_name: 信号名
        rawdata: 要解析的帧数据
        phyvalue: 获取到的phyvalue值
    示例:
        # 从一帧数据中获取指定信号的phyValue值
        rawdata = b'\x00\x00\x00\x00\x00\x00\x02\x00'
        phyvalue = c_double(0)
        ret = can_chn.getCanSignalPhyValueFromRaw('HUT1', 'ACDispSts', rawdata, phyvalue)
        print('getCanSignalPhyValueFromRaw', ret)
        print('phyvalue', phyvalue.value)
    '''
    def getCanSignalPhyValueFromRaw(self, frame_name: str, signal_name: str, rawdata: bytes, phyvalue: c_double):
        port_bytes = bytes(self.channelName, 'utf-8')
        frame_bytes = bytes(frame_name, 'utf-8')
        signal_bytes = bytes(signal_name, 'utf-8')
        length = len(rawdata)
        ret = self.dll.SDev_GetCanSignalPhyValueFromRaw(port_bytes, frame_bytes, signal_bytes, c_char_p(rawdata), byref(c_uint8(length)), byref(phyvalue))
        return RESULT(ret)
    
    '''获取数据库中的所有帧名
    参数:
        frame_list: 用户传入空列表，函数调用成功获取到的帧名以字符串形式存储在列表中
    示例:
        # 获取数据库中的所有帧名
        framename_list = []
        ret = can_chn.getAllCanFrameNames(framename_list)
        print('getAllCanFrameNames', ret)
        print('framename_list', framename_list)
    示例:
    '''
    def getAllCanFrameNames(self, frame_list: list):
        frame_list.clear()
        port_bytes = bytes(self.channelName, 'utf-8')
        number = c_int(1024)
        doubleArr = b'\x00' * number.value * 120
        ret = self.dll.SDev_GetAllCanFrameNames(port_bytes, c_char_p(doubleArr), byref(number))
        if ret == RESULT.SUCCESS.value:
            frame_list.clear()
            for i in range(number.value):
                frame_list.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))
        return RESULT(ret)
    
    '''获取某个ECU支持的所有帧
    参数:
        ecuname: ecu名称
        frame_list: 存储所有的帧名称，用户传入空列表获取的所有帧存入列表当中传出
    示例:
        # 获取某个ECU支持的所有帧
        ecu_framelist= []
        ret = can_chn.getAllCanFrameNamesInEcu('ACD', ecu_framelist)
        print('getAllCanFrameNamesInEcu', ret)
        print('ecu_framelist', ecu_framelist)
    '''
    def getAllCanFrameNamesInEcu(self, ecuname: str, frame_list: list):
        frame_list.clear()
        nm = bytes(self.channelName, 'utf-8')
        ecu = bytes(ecuname, 'utf-8')
        number = c_int(4096)
        doubleArr = b'\x00' * number.value * 120
        ret = self.dll.SDev_GetAllCanFrameNamesInEcu(c_char_p(nm), c_char_p(ecu), c_char_p(doubleArr), byref(number))

        if ret == RESULT.SUCCESS.value:
            frame_list.clear()
            for i in range(number.value):
                frame_list.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))

        return RESULT(ret)
    
    '''获取数据库包含所有信号
    参数:
        signal_list: 用户传入空列表，函数调用成功列表存储所有信号名传出
    示例:
        # 获取数据库包含所有信号
        signalname_list = []
        ret = can_chn.getAllCanSignalNames(signalname_list)
        print('getAllCanSignalNames', ret)
        print('signalname_list', signalname_list)
    '''
    def getAllCanSignalNames(self, signal_list: list):
        signal_list.clear()
        nm = bytes(self.channelName, 'utf-8')
        number = c_int(20000)
        doubleArr = b'\x00' * number.value * 120
        ret = self.dll.SDev_GetAllCanSignalNames(c_char_p(nm), c_char_p(doubleArr), byref(number))
        print('number', number.value)
        if ret == RESULT.SUCCESS.value:
            signal_list.clear()
            for i in range(number.value):
                signal_list.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))

        return RESULT(ret)
    
    '''获取帧中所有的信号存储在列表中传出
    参数:
        framename: 帧名称
        signal_list: 函数调用成功所有信号存储在列表中传出
    示例:
        # 获取帧中所有的信号存储在列表中传出
        signalname_inframe_list = []
        ret = can_chn.getCanSignalsInFrame('HUT1', signalname_inframe_list)
        print('getCanSignalsInFrame', ret)
        print('signalname_inframe_list', signalname_inframe_list)
    '''
    def getCanSignalsInFrame(self, framename: str, signal_list: list):
        signal_list.clear()
        nm = bytes(self.channelName, 'utf-8')
        fm = bytes(framename, 'utf-8')
        number = c_int(512)
        doubleArr = b'\x00' * number.value * 120
        ret = self.dll.SDev_GetCanSignalsInFrame(c_char_p(nm), c_char_p(fm), c_char_p(doubleArr), byref(number))
        if ret == RESULT.SUCCESS.value:
            signal_list.clear()
            for i in range(number.value):
                signal_list.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))
        return RESULT(ret)
    
    '''接收一帧总线上的CAN消息
    参数:
        flag: bit7:canfd 指示， bit6：brs 指示，bit0：tx 指示  
        id: 消息id
        data: 函数调用成功后，接收到的消息存储在data中返回
        timeinfo: 消息的时间戳
        errCode: 错误码
        msgName: 消息在数据库中的名称，如果消息没在数据库中定义，则msgName为空
        maxWaitTime: 最长等待时间
    示例:
        # 接收一帧总线上的CAN消息
        flag = c_uint8(0)
        id = RxMessageID()
        data = bytearray(b'')
        timeinfo = TIMESTAMP()
        errorcode = tagErrorCode() # errorcode记录下位机错误，我们只需要关心errCode即可
        msg_name = bytearray(b'')
        ret = can_chn.recvCanMsgExt(flag, id, data, timeinfo, errorcode, msg_name, 1000)
        print('recvCanMsgExt', ret)
        # 将时间戳转换为时间精确到微秒
        recv_time = datetime.fromtimestamp(time_stamp.tsp.time_t+time_stamp.tsp.millisecond/1000+time_stamp.tsp.microsecond/1000000)
        # 根据返回的flag解析，是否使用canfd，是否使能brs，以及数据方向
        is_canfd = 1 if flag.value & 0x80 else 0
        is_tx = 1 if flag.value & 0x20 else 0
        is_enablebrs = 1 if flag.value & 0x40 else 0
        # 将接收到的消息名称转换为字符串
        msgname_str= msg_name.decode()
        # 将接收到的消息id转换为16进制
        msg_id = hex(id.canid)
        print(f'recv data: time: {recv_time}  msgid: {msg_id}  is_canfd: {is_canfd}  is_tx: {is_tx}  is_enablebrs: {is_enablebrs} msgname: {msgname_str}  data: {data.hex()}')
    '''
    def recvCanMsgExt(self, flag: c_uint8, id: c_uint32, data: bytearray, timeinfo: c_uint64, errCode: c_uint16, 
                      msgName: bytearray, maxWaitTime: c_uint32):
        nm = bytes(self.channelName, 'utf-8')
        rxdata = (c_char * 255)()
        length = c_uint8(255)
        msgnm = (c_char * 200)()
        ret = self.dll.SDev_RecvCanMsgExt(c_char_p(nm), byref(flag), byref(id), cast(rxdata, c_char_p), byref(length), byref(timeinfo), byref(errCode), cast(msgnm, c_char_p), maxWaitTime)
        
        if(ret == RESULT.SUCCESS.value):
            data.extend(rxdata[: length.value])
            msgName.extend(bytes(msgnm).rstrip(b'\x00'))

        return RESULT(ret)
    
    '''在传入的rawData中改变指定信号的phyValue
    参数:
        rawData: rawdata
        frameName: 帧名称
        signalName: 信号名称
        phyValue: 物理值
    示例:
        # 在传入的rawData中改变指定信号的phyValue
        rawdata = bytearray(b'\x00\x00\x00\x00\x00\x00\x00\x00')
        ret = can_chn.setCanSignalPhyValueToFrameRaw(rawdata, 'HUT1', 'ACDispSts', 1)
        print('setCanSignalPhyValueToFrameRaw', ret)
        print('rawdata', bytes(rawdata))
    '''
    def setCanSignalPhyValueToFrameRaw(self, rawData: bytearray, frameName: str, signalName: str, phyValue: c_double):
        nm = bytes(self.channelName, 'utf-8')
        fm = bytes(frameName, 'utf-8')
        sm = bytes(signalName, 'utf-8')
        rawBytes = bytes(rawData)
        dataLen = len(rawBytes)
        ret = self.dll.SDev_SetCanSignalPhyValueToFrameRaw(c_char_p(nm), c_char_p(rawBytes), dataLen, fm, sm, c_double(phyValue))
        if ret == RESULT.SUCCESS.value:
            rawData.clear()
            rawData.extend(rawBytes)
        return RESULT(ret)
    
    '''在rawData中改变指定信号的rawValue
    参数:
    rawData: 数据
    frameName: 帧名称
    signalName: 信号名称
    rawvalue: 信号rawvalue值
    示例:
        # 在传入的rawData中改变指定信号的rawValue
        rawdata = bytearray(b'\x00\x00\x00\x00\x00\x00\x00\x00')
        ret = can_chn.setCanSignalRawValueToFrameRaw(rawdata, 'HUT1', 'ACDispSts', 1)
        print('setCanSignalRawValueToFrameRaw', ret)
        print('rawdata', bytes(rawdata))
    '''
    def setCanSignalRawValueToFrameRaw(self, rawData: bytearray, frameName: str, signalName: str, rawValue: c_uint64):
        nm = bytes(self.channelName, 'utf-8')
        fm = bytes(frameName, 'utf-8')
        sm = bytes(signalName, 'utf-8')
        rawBytes = bytes(rawData)
        dataLen = len(rawBytes)
        ret = self.dll.SDev_SetCanSignalRawValueToFrameRaw(c_char_p(nm), c_char_p(rawBytes), dataLen, fm, sm, c_uint64(rawValue))
        if ret == RESULT.SUCCESS.value:
            rawData.clear()
            rawData.extend(rawBytes)
        return RESULT(ret)
    
    def sendCanFrameHasE2E(self, framename: str, option: c_uint8, rollingcounter: c_int, call_back):
        port_bytes = bytes(self.channelName, 'utf-8')
        frame_bytes = bytes(framename, 'utf-8')
        ret = self.dll.SDev_SendCanFrameHasE2E(port_bytes, frame_bytes, option, rollingcounter, call_back)
        return RESULT(ret)
    
    





    
        
