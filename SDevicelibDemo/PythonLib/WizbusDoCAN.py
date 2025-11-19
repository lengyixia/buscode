from WizbusCAN import *


class WizbusDoCAN:
    #基于一个can端口对象构造docan对象
    #参数：channel：WizbusCAN对象
    #返回值:RespResult.py见
    def __init__(self,channel:WizbusCAN):
        self.channel=channel
        self.dll=channel.dll
        self.enableDoCan(True)

    #启用诊断功能
    #参数：enable:是否开启
    #返回值:RespResult.py见
    def enableDoCan(self, enable: c_uint8):
        resp = self.dll.SDev_EnableDoCanByChn(bytes(self.channel.channelName, encoding="utf-8"), enable)
        return RESULT(resp)
        
    # 清除之前DoCan设定
    #返回值:RespResult.py见
    def clearDoCanConfig(self):
        resp = self.dll.SDev_ClearDoCanConfig(bytes(self.channel.channelName, encoding="utf-8"))
        return RESULT(resp)
        
    #是否使用canfd功能
    #参数：enable:是否开启0:不启用，1 ：启用,dlc:长度，设定诊断时canfd一帧的数据长度：有效值为8、12、16、20、24、32、48、64
    #返回值:RespResult.py见
    def enableCanfdForDoCAN(self, enable: c_uint8, dlc: c_uint8):
        resp = self.dll.SDev_EnableDoCanCanfd(bytes(self.channel.channelName, encoding="utf-8"), enable, dlc)
        return RESULT(resp)
        
    # 设定发送请求和回复的ID
    # 参数：requestId:请求id,responseId:回复id
    # 返回值:RespResult.py见
    def setDoCanIds(self, requestId: c_uint32, responseId: c_uint32):
        resp = self.dll.SDev_SetDoCanIds(bytes(self.channel.channelName, encoding="utf-8"), requestId, responseId)
        return RESULT(resp)
        
    # 设定发送请求时是否添加扩展ID
    # 参数:requestExtId:扩展ID，enable:是否启用扩展id
    # 返回值:RespResult.py见
    def setDoCanReqExtId(self, requestExtId: c_uint8, enable: c_uint8):
        resp = self.dll.SDev_SetDoCanReqExtId(bytes(self.channel.channelName, encoding="utf-8"), requestExtId, enable)
        return RESULT(resp)
        
    # 设定发送请求时，每帧不足 8字节部分填充的值
    # 参数:reqPadding:填充,enable:是否填充，True：填充，False：不填充
    # 返回值:RespResult.py见
    def setDoCanReqPaddingData(self, reqPadding: c_uint8, enable: c_uint8):
        resp = self.dll.SDev_SetDoCanReqPadding(bytes(self.channel.channelName, encoding="utf-8"), reqPadding, enable)
        return RESULT(resp)
        
    # 回复时是否添加 external id
    # 参数:respExtId:回复扩展id,enable:是否开启0:不启用,1:启用
    # 返回值:RespResult.py见
    def setDoCanRespExtId(self, respExtId: c_uint8, enable: c_uint8):
        resp = self.dll.SDev_SetDoCanRespExtId(bytes(self.channel.channelName, encoding="utf-8"), respExtId, enable)
        return RESULT(resp)
        
    # 设置发送Flow control时最小间隔时间字段填充的值
    # 参数：stMin：发送方发送连续帧的最小时间间隔
    # 返回值：RespResult.py见
    def setDoCanFlowControlSTmin(self, stMin: c_uint8):
        resp = self.dll.SDev_SetDoCanFlowControlSTmin(bytes(self.channel.channelName, encoding="utf-8"), stMin)
        return RESULT(resp)
        
    # 设置发送Flow control
    # 参数:blockSize：当 blockSize为0时，告诉对方没有流控帧了，可以无限制发送，当 blockSizee为n时：（不为0） 告诉接下来发n针后再发流控帧
    # 返回值：RespResult.py见
    def setDoCanFlowControlBlockSize(self, blockSize: c_uint8):
        resp = self.dll.SDev_SetDoCanFlowControlBlockSize(bytes(self.channel.channelName, encoding="utf-8"), blockSize)
        return RESULT(resp)
        
    # 设置发送Flow control时，不足8字节部分填充的数据
    # 参数:padding:填充的数据,enable:是否添加
    # 返回值：RespResult.py见
    def setDoCanFlowControlPaddingData(self, padding: c_uint8, enable: c_uint8):
        port_bytes = bytes(self.channel.channelName,encoding = "utf-8")
        ret = self.dll.SDev_SetDoCanFlowControlPadding(port_bytes, padding, enable)
        return RESULT(ret)
        
    # isotp发送回复
    # 参数：data:诊断内容，比如1101,maxTime:发送数据的最长等待时间
    # 返回值：RespResult.py见
    def sendDoCanData(self, data: bytes, option: c_uint8, maxTime: c_uint16):
        datalen = len(data)
        resp = self.dll.SDev_SendDoCanData(bytes(self.channel.channelName, encoding="utf-8"), data, datalen, option, maxTime)
        return RESULT(resp)
    
    # isotp发送请求并等待回复
    # 参数：data:诊断内容，比如10 01,data_len:数据长度,option:选项：bit0：当使用canfd时是否使用brs，max_send_req_time:如果超过这个时间上位机没收到下位机发送成功的命令，则判定这次诊断请求发送失败,need_resp:是否需要回复,max_recv_resp_time:接收回复的最长等待时间,max_time_if_nrc78:收到78命令后最长的等待时间，超时则判定为诊断失败
    # 返回值：RespResult.py见，诊断响应数据，响应数据长度
    def sendDoCanDataWaitResp(self, data: bytes, option: c_uint8, max_sendreq_time: c_uint32, need_resp: c_uint8, max_recvresp_time: c_uint32, maxtime_if_nrc78: c_uint32, recv_nrc78: c_uint8, resp_data: bytearray):
        resp_data.clear()
        port_bytes = bytes(self.channel.channelName,encoding = "utf-8")
        buffter = b'\x00' * 4096
        resp_data_len = c_uint16(4096)
        ret = self.dll.SDev_SendDoCanDataWaitResp(port_bytes, c_char_p(data), len(data), option, max_sendreq_time, need_resp, max_recvresp_time, maxtime_if_nrc78, byref(recv_nrc78), c_char_p(buffter), byref(resp_data_len))
        resp_data.extend(buffter[: resp_data_len.value])
        return RESULT(ret)
        
    # isotp接收请求
    # 参数：data:诊断时ECU返回的诊断数据，recdataLen：数据字节数，maxTime：调用函数后最长等待时间
    # 返回值：RespResult.py见
    def recvDoCanData(self, data:bytearray, maxTime: c_uint16):
        recdataLen=c_uint16(4096)
        buffter = (c_char * 4096)()
        resp = self.dll.SDev_RecvDoCanData(bytes(self.channel.channelName, encoding="utf-8"), cast(buffter, c_char_p), byref(recdataLen), maxTime)
        if(resp==0):
            data.extend(buffter[:recdataLen.value])
        return RESULT(resp)
        
    #通过注册回调函数来接收消息，同一个端口同一时间只能注册一个回调函数，注册函数后，使用wb_ReadMessage函数将读取不到消息
    #参数:cb:ctypes包装好的回调函数，具体见demo 
    #返回值:RespResult.py见
    def setRecvDoCanDataCallBack(self,cb):
        resp= self.dll.SDev_SetRecvDoCanDataCallBack(bytes(self.channel.channelName,encoding = "utf-8"), cb)
        return RESULT(resp)
         
    #通过注册回调函数来接收消息，同一个端口同一时间只能注册一个回调函数，注册函数后，使用wb_ReadMessage函数将读取不到消息
    #返回值:RespResult.py见
    def clearRecvDoCanDataCallBack(self):
        resp= self.dll.SDev_ClearRecvDoCanDataCallBack(bytes(self.channel.channelName,encoding = "utf-8"))
        return RESULT(resp)
    