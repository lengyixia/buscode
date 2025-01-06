from WizbusCAN import *


class WizbusDoCAN:
    #基于一个can端口对象构造docan对象
    #参数：channel：WizbusCAN对象，useBrsDiagnostic:是否开启brs
    #返回值:RespResult.py见
    def __init__(self,channel:WizbusCAN,useBrsDiagnostic:bool):
        self.channel=channel
        self.useBrsDiagnostic=useBrsDiagnostic
        self.dll=channel.dll
        self.__enableDoCan(True)

    #启用CANFD BRS
    #参数：useBrsDiagnostic:是否开启
    #返回值:RespResult.py见
    def setUseBrsDiagnostic(self,useBrsDiagnostic:bool):
        self.useBrsDiagnostic=useBrsDiagnostic

    #启用诊断功能
    #参数：enable:是否开启
    #返回值:RespResult.py见
    def __enableDoCan(self,enable):
        resp = self.dll.wbEnableDoCanByChn(bytes(self.channel.channelName, encoding="utf-8"),c_uint8(enable))
        return RESULT(resp)
        
    # 清除之前DoCan设定
    #返回值:RespResult.py见
    def clearDoCanConfig(self):
        resp = self.dll.wbClearDoCanConfig(bytes(self.channel.channelName, encoding="utf-8"))
        return RESULT(resp)
        
    #是否使用canfd功能
    #参数：enable:是否开启0:不启用，1 ：启用,dlc:长度，设定诊断时canfd一帧的数据长度：有效值为8、12、16、20、24、32、48、64
    #返回值:RespResult.py见
    def enableCanfdForDoCAN(self,enable,dlc):
        resp = self.dll.wbEnableDoCanCanfd(bytes(self.channel.channelName, encoding="utf-8"),c_uint8(enable),c_uint8(dlc))
        return RESULT(resp)
        
    # 设定发送请求和回复的ID
    # 参数：requestId:请求id,responseId:回复id
    # 返回值:RespResult.py见
    def setDoCanIds(self,requestId,responseId):
        resp = self.dll.wbSetDoCanIds(bytes(self.channel.channelName, encoding="utf-8"),c_uint32(requestId),c_uint32(responseId))
        return RESULT(resp)
        
    # 设置发送给前端的Flow Control ID 扩展ID，不设定时使用和request 相同的ID
    # 参数:fcid:扩展ID，enable:是否启用扩展id
    # 返回值:RespResult.py见
    def setDoCanReqExtId(self,fcid,enable):
        resp = self.dll.wbSetDoCanReqExtId(bytes(self.channel.channelName, encoding="utf-8"),c_uint32(fcid),c_uint8(enable))
        return RESULT(resp)
        
    # 设定发送请求时，每帧不足 8字节部分填充的值
    # 参数:padding:填充,enable:是否填充，True：填充，False：不填充
    # 返回值:RespResult.py见
    def setDoCanReqPaddingData(self,padding,enable):
        resp = self.dll.wbSetDoCanReqPaddingData(bytes(self.channel.channelName, encoding="utf-8"),c_uint8(padding),bool(enable))
        return RESULT(resp)
        
    # 回复时是否添加 external id
    # 参数:respon_externId:回复扩展id,enable:是否开启0:不启用,1:启用
    # 返回值:RespResult.py见
    def setDoCanRespExtId(self,respon_externId,enable):
        resp = self.dll.wbSetDoCanRespExtId(bytes(self.channel.channelName, encoding="utf-8"), c_uint16(respon_externId), c_uint8(enable))
        return RESULT(resp)
        
    # 设置发送Flow control时最小间隔时间字段填充的值
    # 参数：stmin：发送方发送连续帧的最小时间间隔
    # 返回值：RespResult.py见
    def setDoCanFlowControlSTmin(self,stmin):
        resp = self.dll.wbSetDoCanFlowControlSTmin(bytes(self.channel.channelName, encoding="utf-8"),c_uint8(stmin))
        return RESULT(resp)
        
    # 设置发送Flow control时，blocksize值，当 blocksize为0时，告诉对方没有流控帧了，可以无限制发送，当 blocksize为n时：（不为0） 告诉接下来发n针后再发留空帧
    # 参数:blocksize：留空帧
    # 返回值：RespResult.py见
    def setDoCanFlowControlBlockSize(self,blocksize):
        resp = self.dll.wbSetDoCanFlowControlBlockSize(bytes(self.channel.channelName, encoding="utf-8"), c_uint8(blocksize))
        return RESULT(resp)
        
    # 设置发送Flow control时，不足8字节部分填充的数据
    # 参数:padding:填充的数据,enable:是否添加
    # 返回值：RespResult.py见
    def setDoCanFlowControlPaddingData(self,padding,enable):
        resp = self.dll.wbSetDoCanFlowControlPaddingData(bytes(self.channel.channelName, encoding="utf-8"), c_char_p(padding),c_uint8(enable))
        return RESULT(resp)
        
    # isotp发送回复
    # 参数：docandata:诊断内容，比如1101
    # 返回值：RespResult.py见
    def sendDoCanData(self,docandata,maxTime:c_uint16):
        datalen=len(docandata)
        option=0x00
        if(self.useBrsDiagnostic):
            option=0x01
        resp = self.dll.wbSendDoCanData(bytes(self.channel.channelName, encoding="utf-8"),c_char_p(docandata),c_uint16(datalen),c_uint8(option),maxTime)
        return RESULT(resp)
        
    # isotp接收请求
    # 参数：data:诊断时ECU返回的诊断数据，recdataLen：数据字节数，maxWaitTime：调用函数后最长等待时间
    # 返回值：RespResult.py见
    def recvDoCanData(self,data:bytearray,maxWaitTime):
        recdataLen=c_uint16(4096)
        buffter = (c_char * 4096)()
        resp = self.dll.wbRecvDoCanData(bytes(self.channel.channelName, encoding="utf-8"),cast(buffter, c_char_p),byref(recdataLen),c_uint16(maxWaitTime))
        if(resp==0):
            data.extend(buffter[:recdataLen.value])
        return RESULT(resp)
        
    #通过注册回调函数来接收消息，同一个端口同一时间只能注册一个回调函数，注册函数后，使用wb_ReadMessage函数将读取不到消息
    #参数:callback_rx:ctypes包装好的回调函数，具体见demo 
    #返回值:RespResult.py见
    def setRecvDoCanDataCallBack(self,callback_rx):#DOCANRECVFUNC
         resp= self.dll.wbSetRecvDoCanDataCallBack(bytes(self.channel.channelName,encoding = "utf-8"),callback_rx)
         return RESULT(resp)
         
    #通过注册回调函数来接收消息，同一个端口同一时间只能注册一个回调函数，注册函数后，使用wb_ReadMessage函数将读取不到消息
    #返回值:RespResult.py见
    def clearRecvDoCanDataCallBack(self):
         resp= self.dll.wbClearRecvDoCanDataCallBack(bytes(self.channel.channelName,encoding = "utf-8"))
         return RESULT(resp)