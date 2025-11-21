from SDev_LIN import *

class DoLINWorkMode(c_uint8):
    Master = 0
    Slave = 1

class SDev_DoLIN:
    '''SDev_DoLIN的构造函数，会自动使能Dolin功能
    参数:
        linchannel: SDev_LIN实例
        mode: Dolin工作模式，见DoLINWorkMode(Master:0, Slave:1)
        Nad: nad
    '''
    def __init__(self, linchannel: SDev_LIN, mode: DoLINWorkMode, Nad: int):
        self.__LINChannel = linchannel
        self.enableDoLin(True)
        self.setDolinParameters(mode, Nad)

    '''使能Dolin
    参数:
        enable: (1:使能, 0:不使能)
    '''
    def enableDoLin(self, enable: c_uint8):
        name = self.__LINChannel.channelName
        nm = bytes(name, 'utf-8')
        resp = self.__LINChannel.dll.SDev_EnableDoLin(c_char_p(nm), c_uint8(enable))
        return RESULT(resp)
    
    '''设置Dolin的工作参数(工作模式、nad)
    参数:
        mode: 见DoLINWorkMode(Master:0, Slave:1)
        nad: 诊断设备与Ecu要有相同的Nad
    '''
    def setDolinParameters(self, mode: DoLINWorkMode, nad: int):
        name = self.__LINChannel.channelName
        nm = bytes(name, 'utf-8')
        ret = self.__LINChannel.dll.SDev_SetDoLinMode(c_char_p(nm), c_uint8(mode))
        if (ret != RESULT.SUCCESS.value):
            return RESULT(ret)
        if (mode == 0):
            ret = self.__LINChannel.dll.SDev_SetDoLinMasterNad(c_char_p(nm), c_uint8(nad))
        else:
            ret= self.__LINChannel.dll.SDev_SetDoLinSlaveNad(c_char_p(nm), c_uint8(nad))
        return RESULT(ret)
    
    '''设置Dolin的帧填充
    参数:
       enable: 1启用帧填充 0禁用帧填充
       padding: 填充数据
    '''
    def setDoLinPadding(self, enable: c_uint8, padding: c_uint8):
        name = self.__LINChannel.channelName
        nm = bytes(name, 'utf-8')
        resp = self.__LINChannel.dll.SDev_SetDoLinPadding(c_char_p(nm), c_uint8(enable), c_uint8(padding))
        return RESULT(resp)
    
    '''设置帧间隔
    参数:
        stmin: 帧间隔
    '''
    def setDoLinStMin(self ,stmin: c_uint8):
        name = self.__LINChannel.channelName
        nm = bytes(name, 'utf-8')
        resp = self.__LINChannel.dll.SDev_SetDoLinStMin(c_char_p(nm),c_uint8(stmin))
        return RESULT(resp)
    
    '''当设备工作在master模式下，若data长度大于0，发送3c+数据，若data长度等于0，发送3d，当用户发送一个请求并且需要回复时，需要调用该函数两次，第一次发送3c+数据，第二次发送3d
    当设备工作在slave模式下，发送应答数据，注意当工作在master模式下，请使用send_dolindata_waitresp代替sendDolinData
    参数:
        data: 数据
    '''
    def sendDolinData(self, data: bytes, max_time: c_uint32):
        port_bytes = bytes(self.__LINChannel.channelName, 'utf-8')
        ret = self.__LINChannel.dll.SDev_SendDoLinData(port_bytes, data, len(data), max_time)
        return RESULT(ret)
    
    '''当需要master发送的nad为7f，但是用配置的nad接收情形下使用该函数进行发送
    '''
    def sendDolinDataWithOption(self, data: bytes, use_nad7f: c_uint8, maxtime: c_uint32):
        port_bytes = bytes(self.__LINChannel.channelName, 'utf-8')
        ret = self.__LINChannel.dll.SDev_SendDoLinDataWithOption(port_bytes, data, len(data), use_nad7f, maxtime)
        return RESULT(ret)
    
    '''当工作在主机模式使用该函数接收从机响应数据，当工作在从机模式使用该函数接收主机请求数据
    参数:
        lin_id: 报文id
        Nad: 消息nad
        data: 报文数据
        max_waittime: 最长等待时间
    '''
    def recvDoLinData(self, lin_id: c_uint8, Nad: c_uint8, data: bytearray, max_waittime: c_uint16):
        data.clear()
        name = self.__LINChannel.channelName
        nm = bytes(name, 'utf-8')
        data_ptr = (c_char * 4096)()
        length = c_uint16(4096)
        # 调用 C 函数
        result = self.__LINChannel.dll.SDev_RecvDoLinData(c_char_p(nm), byref(lin_id), byref(Nad), cast(data_ptr, c_char_p), byref(length), max_waittime)
        data.extend(data_ptr[:length.value])
        return RESULT(result)
    
    '''设置读取dolin数据的回调函数
    函数定义示例:
    def dolinCallBack(linId: c_uint8, Nad: c_uint8, data: bytes, datalen: c_uint16, error: int):
        extracted_data = []
        for i in range(datalen):
            extracted_data.append(data[i])
        data_str = "".join([hex(byte)[2:].zfill(2) for byte in extracted_data])
        result_str = f"linId: {hex(linId)}, Nad: {hex(Nad)}, data: {data_str}, datalen: {datalen}, error: {error}"
        print(result_str)
    Rxmes  = CFUNCTYPE(None, c_byte, c_byte, POINTER(c_byte), c_ushort, c_int)
    callback_rx = Rxmes(dolinCallBack)
    最后将callback_rx传入SetRecvDoLinDataCallBack即可
    '''
    # 设置接收诊断数据的回调函数
    # 参数:func使用CFUNC封装好的函数
    # 函数定义示例:
    # def dolinCallBack(linId: c_uint8, Nad: c_uint8, data: bytes, datalen: c_uint16, error: int):
    #     extracted_data = []
    #     for i in range(datalen):
    #         extracted_data.append(data[i])
    #     data_str = "".join([hex(byte)[2:].zfill(2) for byte in extracted_data])
    #     result_str = f"linId: {hex(linId)}, Nad: {hex(Nad)}, data: {data_str}, datalen: {datalen}, error: {error}"
    #     print(result_str)
    # Rxmes  = CFUNCTYPE(None, c_byte, c_byte, POINTER(c_byte), c_ushort, c_int)
    # callback_rx = Rxmes(dolinCallBack)
    # 最后将callback_rx传入SetRecvDoLinDataCallBack即可
    # 返回值:RespResult.py见
    def setRecvDoLinDataCallBack(self, func):
        nm = bytes(self.__LINChannel.channelName, 'utf-8')
        resp = self.__LINChannel.dll.SDev_SetRecvDoLinDataCallBack(c_char_p(nm),func)
        return RESULT(resp)
    
    # 清除注册的回调函数
    # 参数:无
    # 返回值:RespResult.py见
    def clearRecvDoLinDataCallBack(self):
        nm = bytes(self.__LINChannel.channelName, 'utf-8')
        resp = self.__LINChannel.dll.SDev_ClearRecvDoLinDataCallBack(c_char_p(nm))
        return RESULT(resp)
    
    def send_dolindata_waitresp(self, data: bytes, use_nad7f: c_uint8, max_send_reqtime: c_uint32, need_resp: c_uint8, 
                                recv_respdelay: c_uint16, max_recpresp_time: c_uint32, maxtime_if_nrc78: c_uint8, recvnrc78_times: c_uint8, 
                                resp_nad: c_uint8, resp_data: bytearray):
        resp_data.clear()
        port_bytes = bytes(self.__LINChannel.channelName, 'utf-8')
        resp_bytes = b'\x00' * 4096
        resp_len = c_uint16(4096)
        ret = self.__LINChannel.dll.SDev_SendDoLinDataWaitResp(port_bytes, data, len(data), use_nad7f, max_send_reqtime, need_resp, recv_respdelay, max_recpresp_time, maxtime_if_nrc78, byref(recvnrc78_times),
                                                            byref(resp_nad), c_char_p(resp_bytes), byref(resp_len))
        if ret == RESULT.SUCCESS.value:
            resp_data.extend(resp_bytes[:resp_len.value])
        
        return RESULT(ret)
    
    def add_diagnosticReq_to_schedule(self, schedule_tablename: str, diagnostic_name: str, diagnostic_msg: LinDiagScheduleTableMsg):
        port_bytes = bytes(self.__LINChannel.channelName, 'utf-8')
        sct_bytes = bytes(schedule_tablename, 'utf-8')
        diagnostic_bytes = bytes(diagnostic_name, 'utf-8')
        ret = self.__LINChannel.dll.SDev_AddDiagnosticReqToSchedule(port_bytes, sct_bytes, diagnostic_bytes, diagnostic_msg)
        return RESULT(ret)
    
    def remove_diagnosticreq_from_schedule(self, schedule_tablename: str, dianostic_name: str):
        port_bytes = bytes(self.__LINChannel.channelName, 'utf-8')
        sct_bytes = bytes(schedule_tablename, 'utf-8')
        diagnostic_bytes = bytes(dianostic_name, 'utf-8')
        ret = self.__LINChannel.dll.SDev_RemoveDiagnosticReqFromSchedule(port_bytes, sct_bytes, diagnostic_bytes)
        return RESULT(ret)
    
    def change_diagnosticreqdata_in_schedule(self, schedule_tablename: str, diagnostic_name: str, data: bytes):
        port_bytes = bytes(self.__LINChannel.channelName, 'utf-8')
        sct_bytes = bytes(schedule_tablename, 'utf-8')
        diagnostic_bytes = bytes(diagnostic_name, 'utf-8')
        ret = self.__LINChannel.dll.SDev_ChangeDiagnosticReqDataInSchedule(port_bytes, sct_bytes, diagnostic_bytes, data, len(data))
        return RESULT(ret)
