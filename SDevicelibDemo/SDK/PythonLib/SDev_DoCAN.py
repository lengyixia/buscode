from .SDev_CAN import *

class SDev_DoCAN:
    '''基于一个can端口对象构造docan对象
    参数: 
        channel: SDev_Channel类型对象
    示例:
    '''
    def __init__(self,channel: SDev_Channel):
        self.channel = channel
        self.dll = channel.dll
        self.enableDoCan(True)

    '''启用/禁用CAN诊断功能
    参数:
        enable: 0禁用，1启用
    '''
    def enableDoCan(self, enable: c_uint8):
        resp = self.dll.SDev_EnableDoCanByChn(bytes(self.channel.channelName, encoding="utf-8"), enable)
        return RESULT(resp)
        
    '''清空之前CAN诊断的参数配置
    示例:
    '''
    def clearDoCanConfig(self):
        resp = self.dll.SDev_ClearDoCanConfig(bytes(self.channel.channelName, encoding="utf-8"))
        return RESULT(resp)
        
    '''使能/禁用使用CAN-FD进行CAN诊断
    参数:
        enable: 0禁用 1开启
        dlc: CAN-FD数据长度
    '''
    def enableCanfdForDoCAN(self, enable: c_uint8, dlc: c_uint8):
        resp = self.dll.SDev_EnableDoCanCanfd(bytes(self.channel.channelName, encoding="utf-8"), enable, dlc)
        return RESULT(resp)
    
    '''设定请求ID以及回复ID
    参数:
        requestId: 请求ID
        responseId: 回复ID
    '''
    def setDoCanIds(self, requestId: c_uint32, responseId: c_uint32):
        resp = self.dll.SDev_SetDoCanIds(bytes(self.channel.channelName, encoding="utf-8"), requestId, responseId)
        return RESULT(resp)
        
    '''使能/禁用请求扩展ID
    参数:
        requestExtId: 请求扩展ID
        enable: 1使能，0禁用
    '''
    def setDoCanReqExtId(self, requestExtId: c_uint8, enable: c_uint8):
        resp = self.dll.SDev_SetDoCanReqExtId(bytes(self.channel.channelName, encoding="utf-8"), requestExtId, enable)
        return RESULT(resp)
        
    '''设定填充字节，不满指定数据长度时进行填充的值
    参数:
        reqPadding: 填充字节
        enable: 1使能，0禁用
    '''
    def setDoCanReqPaddingData(self, reqPadding: c_uint8, enable: c_uint8):
        resp = self.dll.SDev_SetDoCanReqPadding(bytes(self.channel.channelName, encoding="utf-8"), reqPadding, enable)
        return RESULT(resp)
    
    '''设定回复扩展id
    参数:
        respExtId: 回复扩展id
        enable: 1使能，0禁用
        
    '''
    def setDoCanRespExtId(self, respExtId: c_uint8, enable: c_uint8):
        resp = self.dll.SDev_SetDoCanRespExtId(bytes(self.channel.channelName, encoding="utf-8"), respExtId, enable)
        return RESULT(resp)
    
    '''设置flow control最小间隔时间
    参数:
        stMin: 最小时间间隔
    '''
    def setDoCanFlowControlSTmin(self, stMin: c_uint8):
        resp = self.dll.SDev_SetDoCanFlowControlSTmin(bytes(self.channel.channelName, encoding="utf-8"), stMin)
        return RESULT(resp)
        
    '''设置流控帧blocksize默认为0即可
    '''
    def setDoCanFlowControlBlockSize(self, blockSize: c_uint8):
        resp = self.dll.SDev_SetDoCanFlowControlBlockSize(bytes(self.channel.channelName, encoding="utf-8"), blockSize)
        return RESULT(resp)
        
    '''使能/禁用流控帧填充字节
    参数:
        padding: 流控帧填充字节
        enable: 0禁用，1使能
    '''
    def setDoCanFlowControlPaddingData(self, padding: c_uint8, enable: c_uint8):
        port_bytes = bytes(self.channel.channelName,encoding = "utf-8")
        ret = self.dll.SDev_SetDoCanFlowControlPadding(port_bytes, padding, enable)
        return RESULT(ret)
    
    '''发送诊断数据
    参数:
        data: 诊断数据
        option: 
    '''
    def sendDoCanData(self, data: bytes, option: c_uint8, maxTime: c_uint16):
        datalen = len(data)
        resp = self.dll.SDev_SendDoCanData(bytes(self.channel.channelName, encoding="utf-8"), data, datalen, option, maxTime)
        return RESULT(resp)
    
    '''发送诊断请求并等待回复
    参数:
        data: 诊断请求数据
        option: 选项：bit0：当使用canfd时是否使用brs
        max_sendreq_time: 如果超过这个时间上位机没收到下位机发送成功的命令，则判定这次诊断请求发送失败
        need_resp: 是否需要回复
        max_recvresp_time: 接收回复的最长等待时间
        max_time_if_nrc78: 收到78命令后最长的等待时间，超时则判定为诊断失败
    '''
    def sendDoCanDataWaitResp(self, data: bytes, option: c_uint8, max_sendreq_time: c_uint32, need_resp: c_uint8, max_recvresp_time: c_uint32, maxtime_if_nrc78: c_uint32, recv_nrc78: c_uint8, resp_data: bytearray):
        resp_data.clear()
        port_bytes = bytes(self.channel.channelName,encoding = "utf-8")
        buffter = b'\x00' * 4096
        resp_data_len = c_uint16(4096)
        ret = self.dll.SDev_SendDoCanDataWaitResp(port_bytes, c_char_p(data), len(data), option, max_sendreq_time, need_resp, max_recvresp_time, maxtime_if_nrc78, byref(recv_nrc78), c_char_p(buffter), byref(resp_data_len))
        resp_data.extend(buffter[: resp_data_len.value])
        return RESULT(ret)
        
    '''接收诊断数据
    参数:
        data: 诊断时ECU返回的诊断数据
        maxTime: 调用函数后最长等待时间
    '''
    def recvDoCanData(self, data:bytearray, maxTime: c_uint16):
        recdataLen=c_uint16(4096)
        buffter = (c_char * 4096)()
        resp = self.dll.SDev_RecvDoCanData(bytes(self.channel.channelName, encoding="utf-8"), cast(buffter, c_char_p), byref(recdataLen), maxTime)
        if(resp==0):
            data.extend(buffter[:recdataLen.value])
        return RESULT(resp)
        
    '''通过注册回调函数来接收消息，同一个端口同一时间只能注册一个回调函数，注册函数后，使用wb_ReadMessage函数将读取不到消息
    参数:
        cb: ctypes包装好的回调函数
    '''
    def setRecvDoCanDataCallBack(self,cb):
        resp= self.dll.SDev_SetRecvDoCanDataCallBack(bytes(self.channel.channelName,encoding = "utf-8"), cb)
        return RESULT(resp)
         
    '''通过注册回调函数来接收消息，同一个端口同一时间只能注册一个回调函数，注册函数后，使用wb_ReadMessage函数将读取不到消息
    '''
    def clearRecvDoCanDataCallBack(self):
        resp= self.dll.SDev_ClearRecvDoCanDataCallBack(bytes(self.channel.channelName,encoding = "utf-8"))
        return RESULT(resp)
    
    '''开启CAN通道发送TesterPresent
    '''
    def startDoCanAutoTesterPresent(self, option: c_uint8, max_delaytime: c_uint32, resp_callback):
        port_bytes = bytes(self.channel.channelName, 'utf-8')
        resp = self.dll.SDev_StartDoCanAutoTesterPresent(port_bytes, option, max_delaytime, resp_callback)
        return RESULT(resp)
    
    '''关闭CAN通道发送TesterPresent
    '''
    def stopDoCanAutoTesterPresent(self):
        port_bytes = bytes(self.channel.channelName, 'utf-8')
        resp = self.dll.SDev_StopDoCanAutoTesterPresent(port_bytes)
        return RESULT(resp)