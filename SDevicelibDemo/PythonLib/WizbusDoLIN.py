import enum
from WizbusLin import *
from ctypes import *
from RespResult import *

class DoLINWorkMode(enum.Enum):
    Master = 0
    Slave = 1

class WizbusDoLIN:
    # WibusDoLIN的构造函数
    # 参数:wizbusLin:创建的WizbusLIN的实例 mode:见DoLINWorkMode(Master:0, Slave:1)
    def __init__(self, wizbusLin:WizbusLIN, mode: DoLINWorkMode, Nad: int):
        self.__useBrsDiagnostic = False
        self.__LINChannel = wizbusLin
        self.enableDoLin(True)
        self.setDolinMode(mode, Nad)

    # 使能Dolin
    # 参数:enable (True:使能, False:不使能)
    # 返回值:RespResult.py见
    def enableDoLin(self, enable: bool):
        name = self.__LINChannel.channelName
        nm = bytes(name, 'utf-8')
        v = 1 if enable else 0
        resp = self.__LINChannel.dll.SDev_EnableDoLin(c_char_p(nm), c_uint8(v))
        return RESULT(resp)
    
    # 设置Dolin的工作参数
    # 参数:mode:见DoLINWorkMode(Master:0, Slave:1)  nad:诊断设备与Ecu要有相同的Nad
    # 返回值:RespResult.py见
    def setDolinParameters(self, mode: DoLINWorkMode, nad: int):
        name = self.__LINChannel.channelName
        nm = bytes(name, 'utf-8')
        ret = self.__LINChannel.dll.SDev_SetDoLinMode(c_char_p(nm), c_uint8(mode.value))
        if (ret != RESULT.SUCCESS.value):
            return RESULT(ret)
        if (mode.value == 0):
            ret = self.__LINChannel.dll.SDev_SetDoLinMasterNad(c_char_p(nm), c_uint8(nad))
        else:
            ret= self.__LINChannel.dll.SDev_SetDoLinSlaveNad(c_char_p(nm), c_uint8(nad))
        return RESULT(ret)
    
    # 设置Dolin的帧填充
    # 参数:enable:True:启用帧填充, False:禁用帧填充 padding:填充的字节
    # 返回值:RespResult.py见
    def setDoLinPadding(self, enable: bool, padding: c_uint8):
        name = self.__LINChannel.channelName
        nm = bytes(name, 'utf-8')
        resp = self.__LINChannel.dll.SDev_SetDoLinPadding(c_char_p(nm), c_uint8(enable), c_uint8(padding))
        return RESULT(resp)
    
    # 设置帧间隔
    # stMin:帧间隔
    # 返回值:RespResult.py见
    def setDoLinStMin(self ,stMin: c_uint8):
        name = self.__LINChannel.channelName
        nm = bytes(name, 'utf-8')
        resp = self.__LINChannel.dll.SDev_SetDoLinStMin(c_char_p(nm),c_uint8(stMin))
        return RESULT(resp)
    
    # 发送Lin诊断数据
    # 参数:data:诊断数据 maxTimeBeforeSend3D: needResp:是否需要响应 send3dDelay:  maxTimeSend3D:
    # 返回值:RespResult.py见
    def sendDoLinData(self, data: bytes, maxTimeBeforeSend3D: c_uint32, needResp: c_uint8, send3dDelay: c_uint16, maxTimeSend3D: c_uint32):
        name = self.__LINChannel.channelName
        nm = bytes(name, 'utf-8')
        length = len(data)
        if length == 0:
            return RESULT(-101)
        else:
            ret = self.__LINChannel.dll.wbSendDoLinDataExt(c_char_p(nm), c_char_p(data),c_uint16(length), c_uint32(maxTimeBeforeSend3D), c_uint8(needResp), c_uint16(send3dDelay), c_uint32(maxTimeSend3D))
        return RESULT(ret)

    # 接收Lin诊断的响应
    # linId:响应报文的Id Nad:响应设备的nad data:响应的数据 recvDtLen:接收到的实际字节数 maxWaitTime:最长等待时间
    # 返回值:RespResult.py见
    def recvDoLinData(self, linId: c_uint8, Nad: c_uint8, data: bytearray, maxWaitTime: c_uint16):
        data.clear()
        name = self.__LINChannel.channelName
        nm = bytes(name, 'utf-8')
        data_ptr = (c_char * 4096)()
        length = c_uint16(4096)
        # 调用 C 函数
        result = self.__LINChannel.dll.SDev_RecvDoLinData(c_char_p(nm), byref(linId), byref(Nad), cast(data_ptr, c_char_p), byref(length), maxWaitTime)
        data.extend(data_ptr[:length.value])
        return RESULT(result)
    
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
