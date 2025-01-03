from WizbusChannel import *


class WizbusCAN(WizbusChannel):
    def __init__(self, channelName, maxBuffer: int):
        super().__init__(channelName, maxBuffer)

    # 设置CAN的波特率
    # 参数:chnname:端口,baudrate:波特率
    # 返回值:successful:0 ,fail:见RespError.py
    def setCanBaudrate(self, baudrate):
        if CanBaudrate(baudrate).value:
            resp = self.dll.wbSetCanBaudrate(bytes(self.channelName, encoding="utf-8"), c_uint64(baudrate))
            if resp == 0:
                print("set baudrate success")
                return resp
            else:
                returnResp = resp
                respErrorName = RespError.Error(resp).name
                print("functionerrer:wbSetCanBaudrate,renturn:%d" %
                      returnResp, respErrorName)
                return respErrorName
        else:
            raise ValueError[("CanBaudrate value wrong")]

    # 设置canfd设置，是否启用CAN-FD功能，和是否使用可变波特率
    # 参数:chnname:端口,enable:是否开启canfd,brsenable:可变波特率
    # 返回值:successful:0 ,fail:见RespError.py
    def setCanfdOption(self, enable, brsEnbale):
        resp = self.dll.wbSetCanfdOption(bytes(self.channelName, encoding="utf-8"),c_uint8(enable),c_uint8(brsEnbale))
        if resp == 0:
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbSetCanfdOption,renturn:%d" %returnResp, respErrorName)
            return respErrorName

    # 使用CANFD功能和采用 brs时，设定数据段波特率
    # 参数:chnname:端口，baudrate:波特率
    # 返回值:successful:0 ,fail:见RespError.py
    def setCanDataBaudrate(self, baudrate):
        resp = self.dll.wbSetCanDataBaudrate(bytes(self.channelName, encoding="utf-8"),c_uint64(baudrate))
        if resp == 0:
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbSetCanDataBaudrate,renturn:%d" %returnResp, respErrorName)
            return respErrorName

    # 设置CAN的模式
    # 参数:chnname:端口，mode:模式(0：normal mode，1：listen only mode)
    # 返回值：successful:0 ,fail:见RespError.py
    def setCanWorkMode(self, mode):
        resp = self.dll.wbSetCanWorkMode(bytes(self.channelName, encoding="utf-8"), c_uint8(mode))
        if resp == 0:
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbSetCanWorkMode,renturn:%d" %returnResp, respErrorName)
            return respErrorName

    # 设定CAN端口的收发器的发送模式
    # 参数: chnName:已经打开的端口,mode:0 turbo mode高速模式,1:fifo mode队列模式
    # 返回值：successful:0 ,fail:见RespError.py
    def setCanTxQueueType(self, mode):
        resp = self.dll.wbSetCanTxQueueType(bytes(self.channelName, encoding="utf-8"), c_uint8(mode))
        if resp == 0:
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbSetCanTxQueueType,renturn:%d" %returnResp, respErrorName)
            return respErrorName

    # 是否启用120Ω终端电阻
    # 参数:chnname:端口,enable:是否开启
    # 返回值:successful:0 ,fail:见RespError.py
    def enableCanResistor(self, enable):
        resp = self.dll.wbEnableCanResistor(bytes(self.channelName, encoding="utf-8"),c_uint8(enable))
        if resp == 0:
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbEnableCanResistor,renturn:%d" %returnResp, respErrorName)
            return respErrorName

    # 按速率获取当前采样点列表。
    # 参数：chnname：通道名称，rate:波特率，sampleList：采样点列表。sampleListLen：采样点列表长度,isDataField:指示符，是否设置了仲裁参数或数据字段参数（CANFD）
    # 返回值:successful:0 ,fail:见RespError.py
    # sampleList从参数传入
    def getCanSamplePointList(self, baudrate, isDataField):
        sampleList = SamplePoint()
        sampleListLen = bytes('', 'utf-8').zfill(1)
        resp = self.dll.wbGetCanSamplePointList(bytes(self.channelName, encoding="utf-8"),c_uint64(baudrate), byref(sampleList), c_char_p(sampleListLen),c_uint8(isDataField))
        if resp == 0:
            print(sampleListLen, sampleList)
            return sampleListLen, sampleList
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbGetCanSamplePointList,renturn:%d" %returnResp, respErrorName)
            return respErrorName

    # 为CAN通道设置用户定义的采样点
    # 参数：chnname：通道名， sample:采样点结构体，option：指示符，是否参数是用户定义的（0），isDataField:指示符，0:仲裁段，1:数据段 是否设置了仲裁参数或数据字段参数（CANFD）。
    # 返回值:successful:0 ,fail:见RespError.py
    def setCanSamplePoint(self, sample, option, isDataField):
        resp = self.dll.wbSetCanSamplePoint(bytes(self.channelName, encoding="utf-8"),byref(sample), c_uint8(option), c_uint8(isDataField))
        if resp == 0:
            return resp
        else:
            returnResp = resp
            print(returnResp)
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbSetCanSamplePoint,renturn:%d" %
                  returnResp, respErrorName)
            return respErrorName

    # 发送CAN数据帧
    # 参数:chnname:端口,id:can消息Id,data:data,dataLen:数据长度,useCanFd:是否使用canFd 0x80,0xc0
    # 返回值:successful:0,fail:见RespError.py
    # 参考C#
    def sendCanDataMsg(self, id, data):
        datalen = len(data)
        resp = self.dll.wbSendCanDataMsg(bytes(self.channelName, encoding="utf-8"), c_uint32(id),c_char_p(data),c_uint8(datalen),c_uint8(0xc0))#现在只能发CANFD，改
        if resp == 0:
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbSendCanDataMsg,renturn:%d" %returnResp, respErrorName)
            return respErrorName
        
    #读取一条CAN消息
    #参数:chnname:端口,flag:(bit0:canfd,bit1:remote frame,bit2:txframe),
    #id:can消息Id,dataptr:接收数据的数组,readDataLen:本帧接收到的数据长度,timeinfo:消息时间,errcode:错误码,maxWaitTime:最长读取时间
    #返回值:successful:0,fail:见RespError.py
    def recvCanMsg(self,maxWaitTime):
        time.sleep(0.01)
        flag = bytes('', 'utf-8').zfill(8)  #tx:bit0 rx；bit0   0：rx,1:tx   can:0,canfd1,brs:0,nobrs:1
        id = bytes('', 'utf-8').zfill(4)
        dataptr = bytes('', 'utf-8').zfill(64)
        readDataLen = c_uint8(64)
        timeinfo = bytes('', 'utf-8').zfill(8)
        errcode = bytes('', 'utf-8').zfill(2)
        resp = self.dll.wbRecvCanMsg(bytes(self.channelName, encoding="utf-8"),
                                       c_char_p(flag),
                                       c_char_p(id),
                                       c_char_p(dataptr),
                                       byref(readDataLen),
                                       c_char_p(timeinfo),
                                       c_char_p(errcode),
                                       c_uint32(maxWaitTime))
        if resp == 0:
            flag = hex(int.from_bytes(flag.split(b'00')[0],byteorder='little', signed=False))
            id = hex(int.from_bytes(id.split(b'\x00')[0],byteorder='little', signed=True))
            readDataLen = int.from_bytes(readDataLen,byteorder='little', signed=True)
            dataptr = binascii.hexlify(dataptr[0:readDataLen])
            timeinfo = timeinfo.split(b'00')[0]
            Reclist = [flag,id,dataptr,readDataLen,timeinfo,errcode]
            print("Recsuccess")
            print(Reclist)
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbRecvCanMsg,renturn:%d" % returnResp, respErrorName)
            return respErrorName
