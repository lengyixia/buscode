from RespError import *
from WizbusMessage import*
import time

class WizbusGlobal:
    def __init__(self):
        pass
    startIengineAsSevice = True
    dll = None
    # 设置dll路径
    @staticmethod
    def setDllPath(path):
        print('path',path)
        WizbusGlobal.dll = ctypes.CDLL(path)
    # 
    @staticmethod
    def LibInit():
        dllpath = (ctypes.c_char * 512)()
        WizbusGlobal.dll.getDllPath(ctypes.cast(dllpath, ctypes.c_char_p))
        dllpathstr = bytes(dllpath).decode('utf-8')
        iEnginePath = dllpathstr + "\\iEngine_Pro.exe"
        enginePath = iEnginePath.encode('utf-8')
        ret = WizbusGlobal.dll.wbLibInitAndStartIengine(ctypes.c_char_p(enginePath),ctypes.c_bool(WizbusGlobal.startIengineAsSevice))
        return ret
    # 获取dll的版本
    @staticmethod
    def getLibVersion():
        version = (ctypes.c_char * 128)()
        resp = WizbusGlobal.dll.wbGetLibVersion(ctypes.cast(version, ctypes.c_char_p),128)
        if resp == 0:
            str = 'wizbus版本号：' + bytes(version).decode('utf-8')
        return str
    # 根据接口类型获取可用接口
    @staticmethod
    def getAvaliableChannel(type,chns):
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
    @staticmethod
    def getDeviceNames(deviceList):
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
    
    @staticmethod
    def getDeviceName(devcieName, channel):
        str = channel.getChannelName()
        nm = bytes(str, 'utf-8')
        length = 20
        devName = b'0' * len
        ret = WizbusGlobal.dll.wbGetDeviceNameByChn(ctypes.c_char_p(nm), ctypes.c_char_p(devName.encode('utf-8')), length)
        if ret == Error.SUCCESS.value:
            devcieName = devName.decode('utf-8')
        
        return ret
    
    @staticmethod
    def rebootDevice(name):
        nm = bytes(name, 'utf-8')
        ret = WizbusGlobal.dll.wbRebootDevice(ctypes.c_char_p(nm))
        return ret
    
    @staticmethod
    def LibExit():
        WizbusGlobal.dll.wbLibExit()


    

    