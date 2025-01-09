from WizbusChannel import *

    # 端口构造函数，可对应CAN端口
    # 参数:chnName:端口名，对应iEngine上列出的端口名，buffer:允许缓冲的最多帧数
    # 返回值:RespResult.py见
class WizbusCAN(WizbusChannel):
    def __init__(self, chnName, buffer: int):
        super().__init__(chnName, buffer)

    # 设置CAN的波特率
    # 参数:baudrate:波特率
    # 返回值:RespResult.py见
    def setCanBaudrate(self, baudrate):
        if CanBaudrate(baudrate).value:
            resp = self.dll.wbSetCanBaudrate(bytes(self.channelName, encoding="utf-8"), c_uint64(baudrate))
            return RESULT(resp)

    # 设置canfd设置，是否启用CAN-FD功能
    # 参数:enable:是否开启canfd
    # 返回值:RespResult.py见
    def setCanfdEnable(self, fdEnable):
        resp = self.dll.wbSetCanfdOption(bytes(self.channelName, encoding="utf-8"),c_uint8(fdEnable),c_uint8(0x00))
        return RESULT(resp)

    # 使用CANFD功能和采用 brs时，设定数据段波特率
    # 参数:baudrate:波特率
    # 返回值:RespResult.py见
    def setCanDataBaudrate(self, baudrate):
        resp = self.dll.wbSetCanDataBaudrate(bytes(self.channelName, encoding="utf-8"),c_uint64(baudrate))
        return RESULT(resp)

    # 设置CAN的模式
    # 参数:mode:模式(0：normal mode，1：listen only mode)
    # 返回值：RespResult.py见
    def setCanWorkMode(self, mode):
        resp = self.dll.wbSetCanWorkMode(bytes(self.channelName, encoding="utf-8"), c_uint8(mode))
        return RESULT(resp)

    # 设定CAN端口的收发器的发送模式
    # 参数:type:0 turbo mode高速模式,1:fifo mode队列模式
    # 返回值：RespResult.py见
    def setCanTxQueueType(self, type):
        resp = self.dll.wbSetCanTxQueueType(bytes(self.channelName, encoding="utf-8"), c_uint8(type))
        return RESULT(resp)

    # 是否启用120Ω终端电阻
    # 参数:enable:是否开启
    # 返回值:RespResult.py见
    def setCanResistorState(self, enable):
        resp = self.dll.wbEnableCanResistor(bytes(self.channelName, encoding="utf-8"),c_uint8(enable))
        return RESULT(resp)

    # 按波特率获取支持的采样点列表。
    # 参数：rate:波特率，sampleList：采样点列表,isDataField:指示符,0:仲裁段，1:数据段
    # 返回值:RespResult.py见
    def getCanSamplePoint(self, baudrate, sampleList,isDataField):
        sampleListLen=c_uint16(128)
        sampleArray=(SamplePoint*sampleListLen.value)()
        resp = self.dll.wbGetCanSamplePointList(bytes(self.channelName, encoding="utf-8"),c_uint64(baudrate), sampleArray, byref(sampleListLen),c_uint8(isDataField))
        if resp==0:
            for i in range(sampleListLen.value):
                sampleList.append(sampleArray[i])
        return RESULT(resp)

    # 为CAN通道设置用户定义的采样点
    # 参数： sample:采样点结构体，isDataField:指示符，0:仲裁段，1:数据段
    # 返回值:RespResult.py见
    def setCanSamplePoint(self, sample:SamplePoint,isDataField):
        resp = self.dll.wbSetCanSamplePoint(bytes(self.channelName, encoding="utf-8"),byref(sample), c_uint8(1), c_uint8(isDataField))
        return RESULT(resp)

    # 发送CAN数据帧
    # 参数:canid:can消息Id,data:发送的数据,option:发送can或者can fd帧(canFd=0x80,can=0x00)
    # 返回值:RespResult.py见
    def sendCanMsg(self, canid, data,option):
        datalen = len(data)
        resp = self.dll.wbSendCanDataMsg(bytes(self.channelName, encoding="utf-8"), c_uint32(canid),c_char_p(data),c_uint8(datalen),c_uint8(option))
        return RESULT(resp)
        
    #读取一条CAN消息
    #参数:flag:(bit0:canfd,bit1:remote frame,bit2:txframe),id:收到的帧id，dataPtr:指向收到的数据可变数组，readDataLen：收到的字节数，errcode：发生错误时的错误码，timeinfo:用户定义的用于接收时间的数据地址,maxWaitTime:最长等待时间
    #canid:can消息Id,data:接收数据的数组,timeStamp:消息时间,errcode:错误码,maxWaitTime:最长读取时间
    #返回值:RespResult.py见
    def recvCanMsg(self,flag:c_uint8,canid:c_uint32,data:bytearray,errCode:c_uint16,timeStamp:c_uint64,maxWaitTime):
        time.sleep(0.01)
        buffer = (c_char * 255)()
        readDataLen=c_uint8(255)
        resp = self.dll.wbRecvCanMsg(bytes(self.channelName, encoding="utf-8"),
                                       byref(flag),
                                       byref(canid),
                                       cast(buffer, c_char_p),
                                       byref(readDataLen),
                                       byref(timeStamp),
                                       byref(errCode),
                                       c_uint32(maxWaitTime))
        data.extend(buffer[:readDataLen.value])
        return RESULT(resp)
        
