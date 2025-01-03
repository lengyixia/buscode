from RespResult import *
from WizbusMessage import*
import time

class WizbusGlobal:
    def __init__(self):
        pass
    startIengineAsSevice = True
    dll = None
    # 设置dll路径
    # 参数:str，代表一个dll文件的路径
    # 返回值:无
    @staticmethod
    def setDllPath(path:str):
        WizbusGlobal.dll = ctypes.CDLL(path)
    # Lib初始化
    # 参数:无
    # 返回值:successful:0，fail:见RespError.py
    @staticmethod
    def LibInit():
        dllpath = (ctypes.c_char * 512)()
        length = ctypes.c_uint16(512)
        WizbusGlobal.dll.getDllPath(ctypes.byref(dllpath), length)
        dllpathstr = bytes(dllpath).decode('utf-8')
        iEnginePath = dllpathstr + "\\iEngine_Pro.exe"
        enginePath = iEnginePath.encode('utf-8')
        ret = WizbusGlobal.dll.wbLibInitAndStartIengine(ctypes.c_char_p(enginePath),ctypes.c_bool(WizbusGlobal.startIengineAsSevice))
        return ret
    # 获取dll的版本
    # 参数:无
    # 返回值1: int:successful:0，fail:见RespError.py
    # 返回值2: str:'wizbus版本号：xxxx'
    @staticmethod
    def getLibVersion():
        version = (ctypes.c_char * 128)()
        length = ctypes.c_uint16(128)
        resp = WizbusGlobal.dll.wbGetLibVersion(ctypes.cast(version, ctypes.c_char_p), length)
        if resp == 0:
            str = 'wizbus版本号：' + bytes(version).decode('utf-8')
        else:
            str = ''
        return resp, str
    # 根据接口类型获取可用接口
    # 参数1:Protocol代表基于何种协议
    # 参数2:传入传出参数,list类型
    # 返回值:int:successful:0，fail:见RespError.py
    @staticmethod
    def getAvaliableChannel(type:Protocol,chns:list):
        time.sleep(1)
        channel_length = 1024
        channels = b'0' * channel_length
        if type == Protocol.BusCAN:
            ret = WizbusGlobal.dll.wbGetAvaliableCanChns(ctypes.c_char_p(channels), channel_length)
        else:
            ret = WizbusGlobal.dll.wbGetAvaliableLinChns(ctypes.c_char_p(channels), channel_length)
        if ret == Error.SUCCESS.value:
            # 尝试解码并处理可能的异常
            try:
                decoded_channels = channels.decode('utf-8').rstrip('\x00')
            except UnicodeDecodeError:
                print("Error decoding channels as UTF-8")
                decoded_channels = ""
            # 将处理后的结果存储到 chns 列表中
            chns.clear()
            chns.extend(decoded_channels.split(','))
        return ret
    # 获取当前在线的设备名称
    # 参数:传入传出参数,list类型
    # 返回值:int:successful:0，fail:见RespError.py
    @staticmethod
    def getDeviceNames(deviceList:list):
        length = 2048
        deviceNames = b'0' * 2048
        ret = WizbusGlobal.dll.wbGetDevNames(ctypes.c_char_p(deviceNames), length)
        print ('ret', ret)
        if ret == Error.SUCCESS.value:
            # 尝试解码并处理可能的异常
            try:
                decoded_deviceNames = deviceNames.decode('utf-8').rstrip('\x00')
            except UnicodeDecodeError:
                print("Error decoding channels as UTF-8")
                decoded_deviceNames = ""
            # 将处理后的结果存储到 deviceList 列表中
            deviceList.clear()
            deviceList.extend(decoded_deviceNames.split(','))
            
        return ret
    # 获取一个channel关联的设备名称
    # 参数:WizBusChannel
    # 返回值1:int:successful:0，fail:见RespError.py
    # 返回值2:str 设备名称
    @staticmethod
    def getDeviceName(channel):
        channelName = channel.getChannelName()
        nm = bytes(channelName, 'utf-8')
        length = 20
        devName = b'0' * length
        ret = WizbusGlobal.dll.wbGetDeviceNameByChn(ctypes.c_char_p(nm), ctypes.c_char_p(devName), length)
        if ret == Error.SUCCESS.value:
            print('devName[0:5]', devName.decode('utf-8').rstrip('0'))
            print('length', length)
            return ret, devName.decode('utf-8').rstrip('0')
        
        return ret
    # 设备重启
    # 参数:str 设备名称
    # 返回值:int:successful:0，fail:见RespError.py
    @staticmethod
    def rebootDevice(name):
        nm = bytes(name, 'utf-8')
        ret = WizbusGlobal.dll.wbRebootDevice(ctypes.c_char_p(nm))
        return ret
    # 退出
    # 返回值:successful:0，fail:-1
    @staticmethod
    def LibExit():
        WizbusGlobal.dll.wbLibExit()


    

    