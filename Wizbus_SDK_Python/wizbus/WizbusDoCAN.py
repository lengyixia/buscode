from WizbusCAN import *

class WizbusDoCAN:
    def __init__(self,channel:WizbusCAN,useBrsDiagnostic:bool):
        self.channel=channel
        self.useBrsDiagnostic=useBrsDiagnostic
        self.dll=channel.dll
        self.enableDoCanByChn(True)

    def setUseBrsDiagnostic(self,useBrsDiagnostic:bool):
        self.useBrsDiagnostic=useBrsDiagnostic

    #启用诊断功能
    #参数：chnname:端口号,enable:是否开启
    #返回值:successful:0,fail:见RespError.py
    def enableDoCanByChn(self,enable):
        resp = self.dll.wbEnableDoCanByChn(bytes(self.channel.channelName, encoding="utf-8"),c_uint8(enable))
        if resp == 0:
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbEnableDoCanByChn,renturn:%d" % returnResp, respErrorName)
            return respErrorName
        
    # 清除之前DoCan设定
    #参数：chnname:端口号,enable:是否开启
    #返回值:successful:0,fail:见RespError.py
    def clearDoCanConfig(self):
        resp = self.dll.wbClearDoCanConfig(bytes(self.channel.channelName, encoding="utf-8"))
        if resp == 0:
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbClearDoCanConfig,renturn:%d" % returnResp, respErrorName)
            return respErrorName
        
    #是否使用canfd功能
    #参数：chnname:端口号,enable:是否开启0:不启用，1 ：启用,dlc:长度，设定诊断时canfd一帧的数据长度：有效值为8、12、16、20、24、32、48、64
    #返回值:successful:0,fail:见RespError.py
    def enableDoCanCanfd(self,enable,dlc):
        resp = self.dll.wbEnableDoCanCanfd(bytes(self.channel.channelName, encoding="utf-8"),c_uint8(enable),c_uint8(dlc))
        if resp == 0 :
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbEnableDoCanCanfd,renturn:%d" % returnResp, respErrorName)
            return respErrorName
        
    # 设定发送请求和回复的ID
    # 参数：chnname:端口号,requestId:请求id,responseId:回复id
    # 返回值:successful:0,fail:见RespError.py
    def setDoCanIds(self,requestId,responseId):
        resp = self.dll.wbSetDoCanIds(bytes(self.channel.channelName, encoding="utf-8"),c_uint32(requestId),c_uint32(responseId))
        if resp == 0:
            print(requestId, responseId)
            return resp
    
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbSetDoCanIds,renturn:%d" % returnResp, respErrorName)
            return respErrorName
        
    # 设置发送给前端的Flow Control ID 扩展ID，不设定时使用和request 相同的ID
    # 参数:chnname:端口号,fcid:Flow Control ID
    # 返回值:successful:0,fail:见RespError.py
    def setDoCanReqExtId(self,fcid):
        resp = self.dll.wbSetDoCanReqExtId(bytes(self.channel.channelName, encoding="utf-8"),c_uint32(fcid))
        if resp == 0:
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbSetDoCanReqExtId,renturn:%d" % returnResp, respErrorName)
            return respErrorName
        
    # 设定发送请求时，每帧不足 8字节部分填充的值
    # 参数:chnname:端口号,padding:填充,enable:是否填充，True：填充，False：不填充
    # 返回值:successful:0,fail:见RespError.py
    def setDoCanReqPaddingData(self,padding,enable):
        resp = self.dll.wbSetDoCanReqPaddingData(bytes(self.channel.channelName, encoding="utf-8"),c_uint8(padding),bool(enable))
        if resp == 0:
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbSetDoCanReqPaddingData,renturn:%d" % returnResp, respErrorName)
            return respErrorName
        
    # 回复时是否添加 external id
    # 参数:chnname:端口号,respon_externId:回复填充id,enable:是否开启0:不启用,1:启用
    # 返回值:successful:0,fail:见RespError.py
    def setDoCanRespExtId(self,respon_externId,enable):
        resp = self.dll.wbSetDoCanRespExtId(bytes(self.channel.channelName, encoding="utf-8"), c_uint16(respon_externId), c_uint8(enable))
        if resp == 0:
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbSetDoCanRespExtId,renturn:%d" % returnResp, respErrorName)
            return respErrorName
        
    # 设置发送Flow control时最小间隔时间字段填充的值
    # 参数：chnname:端口号，stmin：发送方发送连续帧的最小时间间隔
    # 返回值：successful:0,fail:见RespError.py
    def setDoCanFlowControlSTmin(self,stmin):
        resp = self.dll.wbSetDoCanFlowControlSTmin(bytes(self.channel.channelName, encoding="utf-8"),c_uint8(stmin))
        if resp == 0:
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbSetDoCanFlowControlSTmin,renturn:%d" % returnResp, respErrorName)
            return respErrorName
        
    # 设置发送Flow control时，blocksize值，当 blocksize为0时，告诉对方没有流控帧了，可以无限制发送，当 blocksize为n时：（不为0） 告诉接下来发n针后再发留空帧
    # 参数:chnname:端口号，blocksize：留空帧
    # 返回值：successful:0,fail:见RespError.py
    def setDoCanFlowControlBlockSize(self,blocksize):
        resp = self.dll.wbSetDoCanFlowControlBlockSize(bytes(self.channel.channelName, encoding="utf-8"), c_uint8(blocksize))
        if resp == 0:
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbSetDoCanFlowControlBlockSize,renturn:%d" % returnResp, respErrorName)
            return respErrorName
        
    # 设置发送Flow control时，不足8字节部分填充的数据
    # 参数:chnname:端口号,padding:填充的数据,enable:是否添加
    # 返回值：successful:0,fail:见RespError.py
    def setDoCanFlowControlPaddingData(self,padding,enable):
        resp = self.dll.wbSetDoCanFlowControlPaddingData(bytes(self.channel.channelName, encoding="utf-8"), c_char_p(padding),c_uint8(enable))
        if resp == 0:
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbSetDoCanFlowControlPaddingData,renturn:%d" % returnResp, respErrorName)
            return respErrorName
        
    # isotp发送回复
    # 参数：chnname:端口名respone:回复,responseLen:回复长度，bit0：当使用canfd时是否使用brs
    # 返回值：successful:0,fail:见RespError.py
    def sendDoCanData(self,docandata,option):
        datalen=len(docandata)
        resp = self.dll.wbSendDoCanData(bytes(self.channel.channelName, encoding="utf-8"),c_char_p(docandata),c_uint16(datalen),c_uint8(option))
        if resp == 0:
            #print(docandata,datalen)
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbSendDoCanData,renturn:%d" % returnResp, respErrorName)
            return respErrorName
        
    # isotp接收请求
    # 参数：chnname:端口名,requestdata:请求数据,requestLen:请求长度,maxWaitTime:最长等待时间
    # 返回值：successful:0,fail:见RespError.py
    def recvDoCanData(self,maxWaitTime):
        recdata = bytes('', 'utf-8').zfill(128)
        recdataLen = bytes('', 'utf-8').zfill(1)
        resp = self.dll.wbRecvDoCanData(bytes(self.channel.channelName, encoding="utf-8"),c_char_p(recdata),c_char_p(recdataLen),c_uint16(maxWaitTime))
        if resp == 0:
            data = recdata
            data = binascii.hexlify(data.split(b'000000')[0])
            recdataLen = int.from_bytes(recdataLen, byteorder='little', signed=True)
            print(data,recdataLen,"rec")
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbRecvDoCanData,renturn:%d" % returnResp, respErrorName)
            return respErrorName
        
    #通过注册回调函数来接收消息，同一个端口同一时间只能注册一个回调函数，注册函数后，使用wb_ReadMessage函数将读取不到消息
    #参数:chnname:端口
    #返回值: successful:0 ,fail:见RespError.py
    def setRecvDoCanDataCallBack(self,pyFunction):
         Rxmes  = CFUNCTYPE(None,POINTER(c_uint8),c_uint16)
         callback_rx = Rxmes(pyFunction)
         resp= self.dll.wbSetRecvDoCanDataCallBack(bytes(self.channelName,encoding = "utf-8"),callback_rx)
         if resp == 0:
            return resp
         else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbSetMsgRecvCallBack,renturn:%d" % returnResp, respErrorName)
            return respErrorName
         
    #通过注册回调函数来接收消息，同一个端口同一时间只能注册一个回调函数，注册函数后，使用wb_ReadMessage函数将读取不到消息
    #参数:chnname:端口
    #返回值: successful:0 ,fail:见RespError.py
    def clearRecvDoCanDataCallBack(self):
         resp= self.dll.wbClearRecvDoCanDataCallBack(bytes(self.channelName,encoding = "utf-8"))
         if resp == 0:
            return resp
         else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbClearRecvDoCanDataCallBack,renturn:%d" % returnResp, respErrorName)
            return respErrorName