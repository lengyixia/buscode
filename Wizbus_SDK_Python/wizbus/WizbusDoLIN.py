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
    def __init__(self, wizbusLin:WizbusLIN, mode: DoLINWorkMode, Nad: c_uint8):
        self.__useBrsDiagnostic = False
        self.__LINChannel = wizbusLin
        ret = self.enableDoLin(True)
        print ('enableDoLin', ret)
        ret = self.setDolinMode(mode, c_uint8(Nad))
        print ('setDolinMode', ret)

    # 使能Dolin
    # 参数:enable (True:使能, False:不使能)
    # 返回值:RespResult.py见
    def enableDoLin(self, enable: bool):
        name = self.__LINChannel.channelName
        nm = bytes(name, 'utf-8')
        v = 1 if enable else 0
        resp = self.__LINChannel.dll.wbEnableDoLin(c_char_p(nm), c_uint8(v))
        return RESULT(resp)
    # 设置Dolin的工作参数
    # 参数:mode:见DoLINWorkMode(Master:0, Slave:1)  nad:诊断设备与Ecu要有相同的Nad
    # 返回值:RespResult.py见
    def setDolinMode(self, mode: DoLINWorkMode, nad:c_uint8):
        print('workMode',mode.value)
        name = self.__LINChannel.channelName
        nm = bytes(name, 'utf-8')
        ret = self.__LINChannel.dll.wbSetDoLinMode(c_char_p(nm), c_uint8(mode.value))
        print ('wbSetDoLinMode', ret)
        if (ret != RESULT.SUCCESS.value):
            return RESULT(ret)
        if (mode.value == 0):
            ret = self.__LINChannel.dll.wbSetDoLinMasterNad(c_char_p(nm), nad)
        else:
            ret= self.__LINChannel.dll.wbSetDoLinSlaveNad(c_char_p(nm), nad)
        return RESULT(ret)
    
    # 设置Dolin的帧填充
    # 参数:enable:True:启用帧填充, False:禁用帧填充 padding:填充的字节
    # 返回值:RespResult.py见
    def setDoLinPadding(self, enable: bool,padding: c_uint8):
        name = self.__LINChannel.channelName
        nm = bytes(name, 'utf-8')
        resp = self.__LINChannel.dll.wbSetDoLinPadding(c_char_p(nm), c_uint8(enable), c_uint8(padding))
        return RESULT(resp)
    
    # 设置帧间隔
    # stMin:帧间隔
    # 返回值:RespResult.py见
    def setDoLinStMin(self ,stMin:c_uint8):
        name = self.__LINChannel.channelName
        nm = bytes(name, 'utf-8')
        resp = self.__LINChannel.dll.wbSetDoLinStMin(c_char_p(nm),c_uint8(stMin))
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
    def recvDoLinData(self, linId: c_uint64, Nad: c_uint8, data: c_char_p, maxWaitTime: c_uint16):
        name = self.__LINChannel.channelName
        nm = bytes(name, 'utf-8')
        data_ptr = (c_char * 128)()
        length = c_uint16(128)
        # 调用 C 函数
        result = self.__LINChannel.dll.wbRecvDoLinData(c_char_p(nm), byref(linId), byref(Nad), cast(data_ptr, c_char_p), byref(length), maxWaitTime)
        data_ptr = bytes(data_ptr).decode('utf-8')
        memmove(data, data_ptr.encode('utf-8'), len(data_ptr) + 1)
        return RESULT(result)
    
    # 设置接收诊断数据的回调函数
    # 参数:func使用CFUNC封装好的函数
    # 函数定义示例:
    # def dolinCallBack(linId: c_uint8, Nad: c_uint8, data: bytes, datalen: c_uint16, error: int):
    #     extracted_data = []
    #     for i in range(datalen):
    #         extracted_data.append(data[i])
    #     data_str = "".join([hex(byte)[2:].zfill(2) for byte in extracted_data])
    #     result_str = f"linId: {linId}, Nad: {Nad}, data: {data_str}, datalen: {datalen}, error: {error}"
    #     print(result_str)
    # Rxmes  = CFUNCTYPE(None, c_byte, c_byte, POINTER(c_byte), c_ushort, c_int) 之后将Rxmes传入到这个函数中即可
    # 返回值:RespResult.py见
    def SetRecvDoLinDataCallBack(self, func):
        nm = bytes(self.__LINChannel.channelName, 'utf-8')
        resp = self.__LINChannel.dll.wbSetRecvDoLinDataCallBack(c_char_p(nm),func)
        return RESULT(resp)
    
    # 清除注册的回调函数
    # 参数:无
    # 返回值:RespResult.py见
    def ClearRecvDoLinDataCallBack(self):
        nm = bytes(self.__LINChannel.channelName, 'utf-8')
        resp = self.__LINChannel.dll.wbClearRecvDoLinDataCallBack(c_char_p(nm))
        return RESULT(resp)
