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
    def LibInit(path = "lib/Dll_x64/wizbus_lib.dll"):#可换成32位dll路径
        if not isinstance(path, str):
            raise TypeError("path must be a str")

        WizbusGlobal.dll = CDLL(path)
        dllpath = (c_char * 512)()
        length = c_uint16(512)
        WizbusGlobal.dll.getDllPath(byref(dllpath), length)
        dllpathstr = bytes(dllpath).decode('utf-8').rstrip('\x00')
        iEnginePath = dllpathstr + "\\..\\iEngine_Pro\\iEngine_Pro.exe"
        enginePath = iEnginePath.encode('utf-8')
        ret = WizbusGlobal.dll.wbLibInitAndStartIengine(c_char_p(enginePath),c_bool(WizbusGlobal.startIengineAsSevice))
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
        version = (c_char * 128)()
        length = c_uint16(128)
        resp = WizbusGlobal.dll.wbGetLibVersion(cast(version, c_char_p), length)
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
        
        time.sleep(1)
        channel_length = 2048
        channels = b'0' * channel_length
        if type == Protocol.BusCAN:
            ret = WizbusGlobal.dll.wbGetAvaliableCanChns(c_char_p(channels), channel_length)
        elif type == Protocol.BusLIN:
            ret = WizbusGlobal.dll.wbGetAvaliableLinChns(c_char_p(channels), channel_length)
        elif type == Protocol.BusFLEXRAY:
            ret = WizbusGlobal.dll.wbGetAvaliableFrChns(c_char_p(channels), channel_length)
        elif type == Protocol.BusETHERNET:
            ret = WizbusGlobal.dll.wbGetAvaliableEthChns(c_char_p(channels), channel_length)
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
        ret = WizbusGlobal.dll.wbGetDevNames(c_char_p(deviceNames), length)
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
        ret = WizbusGlobal.dll.wbRebootDevice(c_char_p(nm))
        return RESULT(ret)
    
    # 在程序结束时调用，释放 SDK 中申请的资源
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    @staticmethod
    def LibExit():
        ret = WizbusGlobal.dll.wbLibExit()
        return RESULT(ret)
    
    @staticmethod
    def encodeDataByRaw(dest: bytearray, startBit: c_uint32, bitSize: c_uint8, isBigEndian: bool, rawValue: c_uint64):
        destBytes = bytes(dest)
        ret = WizbusGlobal.dll.encodeDataByRaw(c_char_p(destBytes), startBit, bitSize, c_uint8(isBigEndian), rawValue)
        if(ret == RESULT.SUCCESS.value):
            dest.clear()
            dest.extend(destBytes)
        return RESULT(ret)
    
    @staticmethod
    def encodeDataByPhy(dest: bytearray, startBit: c_uint32, bitSize: c_uint8, isBigEndian: bool, factor: c_double, offset: c_double, phyValue: c_double):
        destBytes = bytes(dest)
        ret = WizbusGlobal.dll.encodeDataByPhy(c_char_p(destBytes), startBit, bitSize, c_uint8(isBigEndian), c_double(factor), c_double(offset), c_double(phyValue))
        if(ret == RESULT.SUCCESS.value):
            dest.clear()
            dest.extend(destBytes)
        return RESULT(ret)

    @staticmethod
    def calc_udskey_fromseed(dll_path: str, seed: bytes, acc_type: c_uint32, variant_data: bytes, cal_ret: c_int32, key_buffer: bytearray):
        dll_bytes = bytes(dll_path, 'utf-8')
        buffer = b'0' * 4095
        bufffer_len = c_uint16(4095)
        ret = WizbusGlobal.dll.calcUdsKeyFromSeed(dll_bytes, seed, len(seed), acc_type, variant_data, byref(cal_ret), buffer, 4095, byref(bufffer_len))
        key_buffer.extend(buffer[:bufffer_len.value])
        return RESULT(ret)
    
    @staticmethod
    def get_dll_path(path: bytearray):
        path_bytes = b'\x00' * 4095
        ret = WizbusGlobal.dll.getDllPath(path_bytes, 4095)
        if ret is RESULT.SUCCESS.value:
            path.extend(path_bytes.rstrip(b'\x00'))
        return RESULT(ret)
    
    @staticmethod
    def parse_returncode_to_string(ret: c_int, code_string: bytearray):
        code_string.clear()
        code_bytes = b'\x00' * 1024
        WizbusGlobal.dll.parseReturnCodeToString(ret, code_bytes)
        code_string.extend(code_bytes.rstrip(b'\x00'))
        
    @staticmethod
    def parse_errorcode_to_string(code: emErrorCode, code_string: bytearray):
        code_string.clear()
        code_bytes = b'\x00' * 1024
        WizbusGlobal.dll.parseErrorCodeToString(code, code_bytes)
        code_string.extend(code_bytes.rstrip(b'\x00'))
        
    @staticmethod
    def save_user_config(device_name: str):
        device_bytes = bytes(device_name, 'utf-8')
        ret = WizbusGlobal.dll.wbSaveUserConfig(device_bytes)
        return RESULT(ret)