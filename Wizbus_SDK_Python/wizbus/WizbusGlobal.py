from RespResult import *
from WizbusMessage import*
import time

class WizbusGlobal:
    def __init__(self):
        pass
    startIengineAsSevice = True
    dll = None
    dllPath = '.\dll\wizbus_lib.dll'
    # Lib初始化
    # 参数:path:填入时按传入路径加载 为空时按'当前项目位置\dll\wizbus_lib.dll'加载
    # 返回值:successful:0，fail:见RespError.py
    @staticmethod
    def LibInit(path = ""):
        if not isinstance(path, str):
            raise TypeError("path must be a str")
        if path:
            WizbusGlobal.dll = ctypes.CDLL(path)
        else:
            WizbusGlobal.dll = ctypes.CDLL(WizbusGlobal.dllPath)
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
    # 参数:无
    # 返回值1: int:successful:0，fail:见RespError.py
    # 返回值2: str:'wizbus版本号：xxxx'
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
    # 参数1:Protocol代表基于何种协议
    # 参数2:传入传出参数,list类型
    # 返回值:int:successful:0，fail:见RespError.py
    @staticmethod
    def getAvaliableChannel(type:Protocol,chns:list):
        chns.clear()
        if not isinstance(type, Protocol):
            raise TypeError("type must be a Protocol")
        if not isinstance(chns, list):
            raise TypeError("chns must be a list")
        
        time.sleep(1)
        channel_length = 1024
        channels = b'0' * channel_length
        if type == Protocol.BusCAN:
            ret = WizbusGlobal.dll.wbGetAvaliableCanChns(ctypes.c_char_p(channels), channel_length)
        elif type == Protocol.BusLIN:
            ret = WizbusGlobal.dll.wbGetAvaliableLinChns(ctypes.c_char_p(channels), channel_length)
        elif type == Protocol.BusFLEXRAY:
            ret = WizbusGlobal.dll.wbGetAvaliableFrChns(ctypes.c_char_p(channels), channel_length)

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
    # 返回值:int:successful:0，fail:见RespError.py
    @staticmethod
    def getDeviceNames(deviceList:list):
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
    # 返回值:int:successful:0，fail:见RespError.py
    @staticmethod
    def rebootDevice(name: str):
        if not isinstance(name, str):
            raise TypeError("name must be a string")
        
        nm = bytes(name, 'utf-8')
        ret = WizbusGlobal.dll.wbRebootDevice(ctypes.c_char_p(nm))
        return RESULT(ret)
    
    # 退出
    # 返回值:successful:0，fail:-1
    @staticmethod
    def LibExit():
        ret = WizbusGlobal.dll.wbLibExit()
        return RESULT(ret)


    