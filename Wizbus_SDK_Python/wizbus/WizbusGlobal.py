from RespResult import *
from WizbusMessage import*
import time

class WizbusGlobal:
    def __init__(self):
        pass
    startIengineAsSevice = False
    dll = None

    # Lib初始化并启动iEngine_Pro
    # 参数:path:填入时按传入路径加载 为空时按'当前项目位置\dll\wizbus_lib.dll'加载
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    @staticmethod
    def LibInit(path = ".\dll\wizbus_lib.dll"):
        if not isinstance(path, str):
            raise TypeError("path must be a str")

        WizbusGlobal.dll = ctypes.CDLL(path)
        dllpath = (ctypes.c_char * 512)()
        length = ctypes.c_uint16(512)
        WizbusGlobal.dll.getDllPath(ctypes.byref(dllpath), length)
        dllpathstr = bytes(dllpath).decode('utf-8').rstrip('\x00')
        iEnginePath = dllpathstr + "\\iEngine_Pro\\iEngine_Pro.exe"
        enginePath = iEnginePath.encode('utf-8')
        ret = WizbusGlobal.dll.wbLibInitAndStartIengine(ctypes.c_char_p(enginePath),ctypes.c_bool(WizbusGlobal.startIengineAsSevice))
        print(enginePath, WizbusGlobal.startIengineAsSevice)
        if(ret == -7):
            print('No iengine running')
            return ret
        return RESULT(ret)
    
    # 获取dll的版本
    # 参数: bytearray(传出参数): 传出返回的DLL版本, 'wizbus版本号：xxxx'
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    @staticmethod
    def getLibVersion(libVersion: bytearray):
        if not isinstance(libVersion, bytearray):
            raise TypeError("libVersion must be a bytearray, ch = bytearray(b'')")
        libVersion.clear()
        version = (ctypes.c_char * 128)()
        length = ctypes.c_uint16(128)
        resp = WizbusGlobal.dll.wbGetLibVersion(ctypes.cast(version, ctypes.c_char_p), length)
        if resp == 0:
            result_str = 'wizbus版本号：' + bytes(version).decode('utf-8')
            # 使用 ctypes.memmove 修改 libVersion 指向的内容
            result_str = result_str.encode('utf-8')
            libVersion.extend(result_str[: length.value].rstrip(b'\x00'))
        return RESULT(resp)
    
    # 根据接口类型获取可用接口
    # 参数: type: 接口类型  chns: 传出指定类型的所有可用接口
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    @staticmethod
    def getAvaliableChannel(type: Protocol, chns: list):
        chns.clear()
        if not isinstance(type, Protocol):
            raise TypeError("type must be a Protocol")
        if not isinstance(chns, list):
            raise TypeError("chns must be a list")
        
        time.sleep(1)
        channel_length = 2048
        channels = b'0' * channel_length
        if type == Protocol.BusCAN:
            ret = WizbusGlobal.dll.wbGetAvaliableCanChns(ctypes.c_char_p(channels), channel_length)
        elif type == Protocol.BusLIN:
            ret = WizbusGlobal.dll.wbGetAvaliableLinChns(ctypes.c_char_p(channels), channel_length)
        elif type == Protocol.BusFLEXRAY:
            ret = WizbusGlobal.dll.wbGetAvaliableFrChns(ctypes.c_char_p(channels), channel_length)
        else:
            return RESULT(-1)

        if ret == RESULT.SUCCESS.value:
            # 尝试解码并处理可能的异常
            try:
                decoded_channels = channels.decode('utf-8').rstrip('\x00')
            except UnicodeDecodeError:
                print("Error decoding channels as UTF-8")
                decoded_channels = ""
            # 将处理后的结果存储到 chns 列表中
            chns.clear()
            chns.extend(decoded_channels.split(','))
        return RESULT(ret)
    
    # 获取当前在线的设备名称
    # 参数:传入传出参数,list类型
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    @staticmethod
    def getDeviceNames(deviceList: list):
        deviceList.clear()
        if not isinstance(deviceList, list):
            raise TypeError("deviceList must be a list")
        
        length = 2048
        deviceNames = b'0' * length
        ret = WizbusGlobal.dll.wbGetDevNames(ctypes.c_char_p(deviceNames), length)
        if ret == RESULT.SUCCESS.value:
            # 尝试解码并处理可能的异常
            try:
                decoded_deviceNames = deviceNames.decode('utf-8').rstrip('\x00')
            except UnicodeDecodeError:
                print("Error decoding channels as UTF-8")
                decoded_deviceNames = ""
            # 将处理后的结果存储到 deviceList 列表中
            deviceList.clear()
            deviceList.extend(decoded_deviceNames.split(','))
            
        return RESULT(ret)
    
    # 设备重启
    # 参数:str 设备名称
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    @staticmethod
    def rebootDevice(name: str):
        if not isinstance(name, str):
            raise TypeError("name must be a string")
        
        nm = bytes(name, 'utf-8')
        ret = WizbusGlobal.dll.wbRebootDevice(ctypes.c_char_p(nm))
        return RESULT(ret)
    
    # 在程序结束时调用，释放 SDK 中申请的资源
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    @staticmethod
    def LibExit():
        ret = WizbusGlobal.dll.wbLibExit()
        return RESULT(ret)
    
    @staticmethod
    def encodeDataByRaw(dest: bytearray, startBit: c_uint32, bitSize: c_uint8, isBigEndian: bool, rawValue: c_uint64):
        length = len(dest)
        destBytes = bytes(dest)
        ret = WizbusGlobal.dll.encodeDataByRaw(c_char_p(destBytes), startBit, bitSize, c_uint8(isBigEndian), rawValue)
        if(ret == RESULT.SUCCESS.value):
            dest.clear()
            dest.extend(destBytes)
        return RESULT(ret)
    
    @staticmethod
    def encodeDataByPhy(dest: bytearray, startBit: c_uint32, bitSize: c_uint8, isBigEndian: bool, factor: c_double, offset: c_double, phyValue: c_double):
        length = len(dest)
        destBytes = bytes(dest)
        ret = WizbusGlobal.dll.encodeDataByPhy(c_char_p(destBytes), startBit, bitSize, c_uint8(isBigEndian), c_double(factor), c_double(offset), c_double(phyValue))
        if(ret == RESULT.SUCCESS.value):
            dest.clear()
            dest.extend(destBytes)
        return RESULT(ret)


    