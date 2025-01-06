from WizbusChannel import *


class WizbusCAN(WizbusChannel):
    def __init__(self, channelName, maxBuffer: int):
        super().__init__(channelName, maxBuffer)

    # 设置CAN的波特率
    # 参数:baudrate:波特率
    # 返回值:RespResult.py见
    def setCanBaudrate(self, baudrate):
        if CanBaudrate(baudrate).value:
            resp = self.dll.wbSetCanBaudrate(bytes(self.channelName, encoding="utf-8"), c_uint64(baudrate))
            return RespResult.RESULT(resp)
        else:
            raise ValueError[("CanBaudrate value wrong")]

    # 设置canfd设置，是否启用CAN-FD功能
    # 参数:enable:是否开启canfd
    # 返回值:RespResult.py见
    def setCanfdEnable(self, enable):
        resp = self.dll.wbSetCanfdOption(bytes(self.channelName, encoding="utf-8"),c_uint8(enable),c_uint8(0x00))
        return RespResult.RESULT(resp)

    # 使用CANFD功能和采用 brs时，设定数据段波特率
    # 参数:baudrate:波特率
    # 返回值:RespResult.py见
    def setCanDataBaudrate(self, baudrate):
        resp = self.dll.wbSetCanDataBaudrate(bytes(self.channelName, encoding="utf-8"),c_uint64(baudrate))
        return RespResult.RESULT(resp)

    # 设置CAN的模式
    # 参数:mode:模式(0：normal mode，1：listen only mode)
    # 返回值：RespResult.py见
    def setCanWorkMode(self, mode):
        resp = self.dll.wbSetCanWorkMode(bytes(self.channelName, encoding="utf-8"), c_uint8(mode))
        return RespResult.RESULT(resp)

    # 设定CAN端口的收发器的发送模式
    # 参数:mode:0 turbo mode高速模式,1:fifo mode队列模式
    # 返回值：RespResult.py见
    def setCanTxQueueType(self, mode):
        resp = self.dll.wbSetCanTxQueueType(bytes(self.channelName, encoding="utf-8"), c_uint8(mode))
        return RespResult.RESULT(resp)

    # 是否启用120Ω终端电阻
    # 参数:enable:是否开启
    # 返回值:RespResult.py见
    def setCanResistorState(self, enable):
        resp = self.dll.wbEnableCanResistor(bytes(self.channelName, encoding="utf-8"),c_uint8(enable))
        return RespResult.RESULT(resp)

    # 按波特率获取支持的采样点列表。
    # 参数：rate:波特率，sampleList：采样点列表。sampleListLen：采样点列表长度,isDataField:指示符，是否设置了仲裁参数或数据字段参数（CANFD）
    # 返回值:RespResult.py见
    def getCanSamplePoint(self, baudrate, sampleList,sampleListLen:c_uint16,isDataField):
        sampleArray=(SamplePoint*sampleListLen.value)()
        resp = self.dll.wbGetCanSamplePointList(bytes(self.channelName, encoding="utf-8"),c_uint64(baudrate), sampleArray, byref(sampleListLen),c_uint8(isDataField))
        if resp==0:
            for i in range(sampleListLen.value):
                sampleList.append(sampleArray[i])
        return RespResult.RESULT(resp)

    # 为CAN通道设置用户定义的采样点
    # 参数： sample:采样点结构体，isDataField:指示符，0:仲裁段，1:数据段 是否设置了仲裁参数或数据字段参数（CANFD）。
    # 返回值:RespResult.py见
    def setCanSamplePoint(self, sample:SamplePoint,isDataField):
        resp = self.dll.wbSetCanSamplePoint(bytes(self.channelName, encoding="utf-8"),byref(sample), c_uint8(1), c_uint8(isDataField))
        return RespResult.RESULT(resp)

    # 发送CAN数据帧
    # 参数:id:can消息Id,data:发送的数据,dataLen:数据长度,option:是否使用(canFd=0x80,can=0x00)
    # 返回值:RespResult.py见
    # 参考C#
    def sendCanMsg(self, id, data,option):
        datalen = len(data)
        resp = self.dll.wbSendCanDataMsg(bytes(self.channelName, encoding="utf-8"), c_uint32(id),c_char_p(data),c_uint8(datalen),c_uint8(option))
        return RespResult.RESULT(resp)
        
    #读取一条CAN消息
    #参数:flag:(bit0:canfd,bit1:remote frame,bit2:txframe),id:收到的帧id，dataPtr:指向收到的数据的指针，readDataLen：收到的字节数，errcode：发生错误时的错误码，timeinfo:用户定义的用于接收时间的数据地址,maxWaitTime:最长等待时间
    #id:can消息Id,dataptr:接收数据的数组,readDataLen:本帧接收到的数据长度,timeinfo:消息时间,errcode:错误码,maxWaitTime:最长读取时间
    #返回值:RespResult.py见
    def recvCanMsg(self,flag:c_uint8,id:c_uint32,dataPtr:bytes,readDataLen:c_uint8,errcode:c_uint16,timeinfo:c_uint64,maxWaitTime):
        time.sleep(0.01)
        resp = self.dll.wbRecvCanMsg(bytes(self.channelName, encoding="utf-8"),
                                       byref(flag),
                                       byref(id),
                                       c_char_p(dataPtr),
                                       byref(readDataLen),
                                       byref(timeinfo),
                                       byref(errcode),
                                       c_uint32(maxWaitTime))
        return RespResult.RESULT(resp)
        
