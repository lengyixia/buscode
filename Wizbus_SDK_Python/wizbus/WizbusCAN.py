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
        resp = self.dll.wbSetCanfdOption(bytes(self.channelName, encoding="utf-8"),c_uint8(enable),c_uint8(0))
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

    # 按速率获取当前采样点列表。
    # 参数：rate:波特率，sampleList：采样点列表。sampleListLen：采样点列表长度,isDataField:指示符，是否设置了仲裁参数或数据字段参数（CANFD）
    # 返回值:RespResult.py见
    # sampleList从参数传入
    def getCanSamplePoint(self, baudrate, sample,sampleListLen,isDataField):
        sampleList=(SamplePoint*128)()
        resp = self.dll.wbGetCanSamplePointList(bytes(self.channelName, encoding="utf-8"),c_uint64(baudrate), sampleList, c_char_p(sampleListLen),c_uint8(isDataField))
        print(sampleList)
        return RespResult.RESULT(resp)

    # 为CAN通道设置用户定义的采样点
    # 参数：chnname：通道名， sample:采样点结构体，option：指示符，是否参数是用户定义的（0），isDataField:指示符，0:仲裁段，1:数据段 是否设置了仲裁参数或数据字段参数（CANFD）。
    # 返回值:RespResult.py见
    def setCanSamplePoint(self, sample:SamplePoint,isDataField):
        resp = self.dll.wbSetCanSamplePoint(bytes(self.channelName, encoding="utf-8"),byref(sample), c_uint8(1), c_uint8(isDataField))
        return RespResult.RESULT(resp)

    # 发送CAN数据帧
    # 参数:chnname:端口,id:can消息Id,data:data,dataLen:数据长度,useCanFd:是否使用canFd 0x80,0xc0
    # 返回值:RespResult.py见
    # 参考C#
    def sendCanMsg(self, id, data,option):
        datalen = len(data)
        resp = self.dll.wbSendCanDataMsg(bytes(self.channelName, encoding="utf-8"), c_uint32(id),c_char_p(data),c_uint8(datalen),c_uint8(option))
        return RespResult.RESULT(resp)
        
    #读取一条CAN消息
    #参数:chnname:端口,flag:(bit0:canfd,bit1:remote frame,bit2:txframe),
    #id:can消息Id,dataptr:接收数据的数组,readDataLen:本帧接收到的数据长度,timeinfo:消息时间,errcode:错误码,maxWaitTime:最长读取时间
    #返回值:RespResult.py见
    def recvCanMsg(self,flag:c_uint8,id:c_uint32,dataptr:bytes,readDataLen:c_uint8,errcode:c_uint16,timeinfo:c_uint64,maxWaitTime):
        time.sleep(0.01)
        
        print(dataptr)
        resp = self.dll.wbRecvCanMsg(bytes(self.channelName, encoding="utf-8"),
                                       byref(flag),
                                       byref(id),
                                       c_char_p(dataptr),
                                       byref(readDataLen),
                                       byref(timeinfo),
                                       byref(errcode),
                                       c_uint32(maxWaitTime))
        if resp == 0:
            return RespResult.RESULT(resp)
        else:
            return RespResult.RESULT(resp)
        
    # #读取一条CAN消息
    # #参数:chnname:端口,flag:(bit0:canfd,bit1:remote frame,bit2:txframe),
    # #id:can消息Id,dataptr:接收数据的数组,readDataLen:本帧接收到的数据长度,timeinfo:消息时间,errcode:错误码,maxWaitTime:最长读取时间
    # #返回值:RespResult.py见
    # def recvCanMsg(self,maxWaitTime):
    #     time.sleep(0.01)
    #     flag = bytes('', 'utf-8').zfill(8)  #tx:bit0 rx；bit0   0：rx,1:tx   can:0,canfd1,brs:0,nobrs:1
    #     id = bytes('', 'utf-8').zfill(4)
    #     dataptr = bytes('', 'utf-8').zfill(64)
    #     readDataLen = c_uint8(64)
    #     timeinfo = bytes('', 'utf-8').zfill(8)
    #     errcode = bytes('', 'utf-8').zfill(2)
    #     resp = self.dll.wbRecvCanMsg(bytes(self.channelName, encoding="utf-8"),
    #                                    c_char_p(flag),
    #                                    c_char_p(id),
    #                                    c_char_p(dataptr),
    #                                    byref(readDataLen),
    #                                    c_char_p(timeinfo),
    #                                    c_char_p(errcode),
    #                                    c_uint32(maxWaitTime))
    #     if resp == 0:
    #         print(resp)
    #         flag = hex(int.from_bytes(flag.split(b'00')[0],byteorder='little', signed=False))
    #         print("Recsuccess")
    #         id = hex(int.from_bytes(id.split(b'\x00')[0],byteorder='little', signed=True))
    #         print("Recsuccess")
    #         readDataLen = int.from_bytes(readDataLen,byteorder='little', signed=True)
    #         print("Recsuccess")
    #         dataptr = binascii.hexlify(dataptr[0:readDataLen])
    #         timeinfo = timeinfo.split(b'00')[0]
    #         Reclist = [flag,id,dataptr,readDataLen,timeinfo,errcode]
    #         print("Recsuccess")
    #         print(Reclist)
    #         return RespResult.RESULT(resp)
    #     else:
    #         return RespResult.RESULT(resp)
