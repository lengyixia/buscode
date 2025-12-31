from .SDev_Type import *

class SDev_Global:
    def __init__(self):
        pass
    dll = None

    '''库初始化并启动SDeviceManager
    参数:
        dll_path: SDeviceLib.dll所在路径，如果没有更改SDK目录结构不需要填写
        sdevicemanager_path: SDeviceManager所在路径，如果没有更改SDK目录结构不需要填写
    示例:
        SDev_Global.LibInitAndStartSDeviceManager()
    '''
    @staticmethod
    def LibInitAndStartSDeviceManager(dll_path: str = 'SDK\Dll\Dll_x64\SDeviceLib.dll', sdevicemanager_path: str = 'SDK\Dll\Dll_x64\SDeviceManager\SDeviceManager.exe'):#可换成32位dll路径
        SDev_Global.dll = CDLL(dll_path)
        sdevicemanager_path = bytes(sdevicemanager_path, 'utf-8')
        ret = SDev_Global.dll.SDev_LibInitExt(sdevicemanager_path, True)
        return RESULT(ret)

    '''获取SDeviceLib版本号
    参数:
        libVersion: 传入传出参数，用户传入一个bytearray对象，函数调用成功传出当前版本号，可使用libVersion.decode()将其转为字符串使用
    示例:
        libversion = bytearray(b'')
        ret = SDev_Global.getLibVersion(libversion)
        print('libversion', libversion.decode())
    '''
    @staticmethod
    def getLibVersion(libVersion: bytearray):
        libVersion.clear()
        version = (c_char * 128)()
        length = c_uint16(128)
        ret = SDev_Global.dll.SDev_GetLibVersion(cast(version, c_char_p), length)
        if ret == RESULT.SUCCESS.value:
            result_str = 'wizbus版本号：' + bytes(version).decode('utf-8')
            result_str = result_str.encode('utf-8')
            libVersion.extend(result_str[: length.value].rstrip(b'\x00'))
        return RESULT(ret)
    
    '''根据接口类型获取所有可用的通信接口
    参数:
        type : 接口类型参考Protocol定义
        availchn_list: 传入传出参数，调用前可为空列表，调用成功后会被填充可用通道名称
        每个元素为字符串类型，代表一个可用通道的名称
    示例:
        # 获取所有可用CAN接口
        canchn_list = []
        ret = SDev_Global.getAvaliableChannel(Protocol.BusCAN, canchn_list)
        print('getAvaliableChannel', ret)
        print('canchn_list', canchn_list)
        # 获取所有可用LIN接口
        linchn_list = []
        ret = SDev_Global.getAvaliableChannel(Protocol.BusLIN, linchn_list)
        print('getAvaliableChannel', ret)
        print('linchn_list', linchn_list)
        # 获取所有可用flexray接口
        fxrchn_list = []
        ret = SDev_Global.getAvaliableChannel(Protocol.BusFLEXRAY, fxrchn_list)
        print('getAvaliableChannel', ret)
        print('fxrchn_list', fxrchn_list)
        # 获取所有可用Ethernet接口
        ethchn_list = []
        ret = SDev_Global.getAvaliableChannel(Protocol.BusETHERNET, ethchn_list)
        print('getAvaliableChannel', ret)
        print('ethchn_list', ethchn_list)
    '''
    @staticmethod
    def getAvaliableChannel(type: Protocol, availchn_list: list):
        availchn_list.clear()
        channel_length = 2048
        channels = b'0' * channel_length
        if type == Protocol.BusCAN:
            ret = SDev_Global.dll.SDev_GetCanChns(c_char_p(channels), channel_length)
        elif type == Protocol.BusLIN:
            ret = SDev_Global.dll.SDev_GetLinChns(c_char_p(channels), channel_length)
        elif type == Protocol.BusFLEXRAY:
            ret = SDev_Global.dll.SDev_GetFrChns(c_char_p(channels), channel_length)
        elif type == Protocol.BusETHERNET:
            ret = SDev_Global.dll.SDev_GetEthChns(c_char_p(channels), channel_length)
        else:
            return RESULT.NO_PORT_FOUND

        if ret == RESULT.SUCCESS.value:
            decoded_channels = channels.decode('utf-8').rstrip('\x00')
            availchn_list.extend(decoded_channels.split(','))
        return RESULT(ret)
    
    '''获取当前在线的设备名称列表
    参数:
        device_names (list[str]): 传入传出参数，调用前可为空列表，调用成功后会被填充在线设备名称
        每个元素为字符串类型，代表一个在线设备的名称
    示例:
        # 获取当前在线的设备名称列表
        activedevice_list = []
        ret = SDev_Global.getDeviceNames(activedevice_list)
        print('getDeviceNames', ret)
        print('activedevice_list', activedevice_list)
    '''
    @staticmethod
    def getDeviceNames(device_names: list):
        device_names.clear()
        length = 2048
        deviceNames = b'0' * length
        ret = SDev_Global.dll.SDev_GetDevNames(c_char_p(deviceNames), length)
        if ret == RESULT.SUCCESS.value:
            decoded_deviceNames = deviceNames.decode('utf-8').rstrip('\x00')
            # 将处理后的结果存储到 deviceList 列表中
            device_names.clear()
            device_names.extend(decoded_deviceNames.split(','))
            
        return RESULT(ret)
    
    '''重启指定名称的设备
    参数:
        device_name: 待重启的设备名称
    示例:
        # 重启指定名称的设备
        ret = SDev_Global.rebootDevice('WBE60101')
        print('rebootDevice', ret)
    '''
    @staticmethod
    def rebootDevice(device_name: str):
        nm = bytes(device_name, 'utf-8')
        ret = SDev_Global.dll.SDev_RebootDevice(c_char_p(nm))
        return RESULT(ret)
    
    '''在程序运行结束前调用此函数，以断开连接并终止后台线程
    示例:
        ret = SDev_Global.LibExit()
        print('LibExit', ret)
    '''
    @staticmethod
    def LibExit():
        ret = SDev_Global.dll.SDev_LibExit()
        return RESULT(ret)
    
    '''基于原始数据对消息数据进行编码
    参数:
        dest: 消息数据，基于原始数据在该消息数据中进行编码
        start_bit: 起始bit位（信号的起始bit）
        bit_size: 要编码的长度（信号的bit数）
        is_big_endian: 大端还是小端字节序
        raw_data: 信号值
    '''
    @staticmethod
    def encodeDataByRaw(dest: bytearray, start_bit: c_uint32, bit_size: c_uint8, is_big_endian: bool, raw_data: c_uint64):
        destBytes = bytes(dest)
        ret = SDev_Global.dll.encodeDataByRaw(c_char_p(destBytes), start_bit, bit_size, c_uint8(is_big_endian), raw_data)
        if(ret == RESULT.SUCCESS.value):
            dest.clear()
            dest.extend(destBytes)
        return RESULT(ret)
    
    '''基于物理数据对消息数据进行编码
    参数:
        dest: 消息数据，基于原始数据在该消息数据中进行编码
        start_bit: 起始bit位（信号的起始bit）
        bit_size: 要编码的长度（信号的bit数）
        is_big_endian: 大端还是小端字节序
        factor: 系数
        offset: 偏移
        phyvalue: 物理值
    '''
    @staticmethod
    def encodeDataByPhy(dest: bytearray, start_bit: c_uint32, bit_size: c_uint8, is_big_endian: bool, factor: c_double, offset: c_double, phyvalue: c_double):
        destBytes = bytes(dest)
        ret = SDev_Global.dll.encodeDataByPhy(c_char_p(destBytes), start_bit, bit_size, c_uint8(is_big_endian), c_double(factor), c_double(offset), c_double(phyvalue))
        if(ret == RESULT.SUCCESS.value):
            dest.clear()
            dest.extend(destBytes)
        return RESULT(ret)

    '''根据UDS（统一诊断服务）种子计算对应的密钥
    参数:
        
    '''
    @staticmethod
    def calcUdskeyFromseed(dll_path: str, seed: bytes, acc_type: c_uint32, variant_data: bytes, cal_ret: c_int32, key_buffer: bytearray):
        dll_bytes = bytes(dll_path, 'utf-8')
        buffer = b'0' * 4095
        bufffer_len = c_uint16(4095)
        ret = SDev_Global.dll.calcUdsKeyFromSeed(dll_bytes, c_char_p(seed), len(seed), acc_type, variant_data, byref(cal_ret), buffer, 4095, byref(bufffer_len))
        key_buffer.extend(buffer[:bufffer_len.value])
        return RESULT(ret)
    '''获取SDeviceLib.dll路径
    参数:
        path: 函数调用成功返回dll路径
    示例:
        # 获取SDeviceLib.dll路径
        lib_path = bytearray(b'')
        ret = SDev_Global.getLibPath(lib_path)
        print('getLibPath', ret)
        print('lib_path', lib_path.decode())
    '''
    @staticmethod
    def getLibPath(path: bytearray):
        path_bytes = b'\x00' * 4095
        ret = SDev_Global.dll.getDllPath(path_bytes, 4095)
        if ret is RESULT.SUCCESS.value:
            path.extend(path_bytes.rstrip(b'\x00'))
        return RESULT(ret)
    
    '''解析SDK函数返回值含义
    参数:
        ret: 调用SDK函数的返回值
        code_string: 传出参数，用于存储解析后的描述字符串（字节形式）调用成功后，可通过 `code_string.decode('utf-8')` 转换为Python字符串使用
    示例:
        # 解析SDK函数返回值含义
        ret = 0 # 调用SDK内的函数的返回值
        code_string = bytearray(b'')
        SDev_Global.parseReturnCodeToString(ret, code_string)
        print('code_string', code_string.decode())
    '''
    @staticmethod
    def parseReturnCodeToString(ret: c_int, code_string: bytearray):
        code_string.clear()
        code_bytes = b'\x00' * 1024
        SDev_Global.dll.parseReturnCodeToString(ret, code_bytes)
        code_string.extend(code_bytes.rstrip(b'\x00'))
        
    '''解析error_code的含义
    参数:
        code: 调用某些函数返回的error_code
        code_string: 传出参数，用于存储解析后的描述字符串（字节形式）调用成功后，可通过 `code_string.decode('utf-8')` 转换为Python字符串使用
    示例:
        # 解析error_code的含义
        error_code = 0x00
        code_string = bytearray(b'')
        SDev_Global.parseErrorCodeToString(error_code, code_string)
        print('code_string', code_string.decode())
    '''
    @staticmethod
    def parseErrorCodeToString(code: emErrorCode, code_string: bytearray):
        code_string.clear()
        code_bytes = b'\x00' * 1024
        SDev_Global.dll.parseErrorCodeToString(code, code_bytes)
        code_string.extend(code_bytes.rstrip(b'\x00'))
        
    '''保存用户设置到下位机
    参数: 
        device_name: 设备名称
    示例:
        # 保存用户设置到下位机
        ret = SDev_Global.saveUserConfig('WB5A2606')
        print('saveUserConfig', ret)
    '''
    @staticmethod
    def saveUserConfig(device_name: str):
        device_bytes = bytes(device_name, 'utf-8')
        ret = SDev_Global.dll.SDev_SaveUserConfig(device_bytes)
        return RESULT(ret)
    
    '''创建用于接收消息的handle
    参数:
        recv_handle: 接收消息的handle
        rxqueue_size: 接收缓冲区大小，最多缓冲多少帧数据
    示例:
        # 保存用户设置到下位机
        ret = SDev_Global.saveUserConfig('WB5A2606')
        print('saveUserConfig', ret)
    '''
    @staticmethod
    def createRecvHandle(recv_handle: c_void_p, rxqueue_size: c_uint16):
        ret = SDev_Global.dll.SDev_CreateRecvHandle(byref(recv_handle), rxqueue_size)
        return RESULT(ret)
    
    '''销毁用于接收消息的handle
    参数:
        recv_handle: 接收消息的handle
    示例:
    '''
    @staticmethod
    def destroyRecvHandle(recv_handle: c_void_p):
        ret = SDev_Global.dll.SDev_DestroyRecvHandle(recv_handle)
        return RESULT(ret)
    
    '''清除所有接收消息的handle
    示例:

    '''
    @staticmethod
    def destroyAllRecvHandle():
        ret = SDev_Global.dll.SDev_DestroyAllRecvHandle()
        return RESULT(ret)
    
    '''将一个通道绑定到recv_handle上，绑定后才可以通过recv_handle接收被绑定通道的消息
    参数:
        recv_handle: 接收消息的handle
        chn_name: 通道名称
    示例:
    
    '''
    @staticmethod
    def bindChnToHandle(recv_handle: c_void_p, chn_name: str):
        chn_bytes = bytes(chn_name, 'utf-8')
        ret = SDev_Global.dll.SDev_BindChnToHandle(recv_handle, chn_bytes)
        return RESULT(ret)
    
    '''解绑recv_handle对某个通道的绑定，解绑后不可以通过recv_handle接收该通道消息
    参数:
        recv_handle: 接收消息的handle
        chn_name: 通道名称
    示例:
    
    '''
    @staticmethod
    def unbindChnFromHandle(recv_handle: c_void_p, chn_name: str):
        chn_bytes = bytes(chn_name, 'utf-8')
        ret = SDev_Global.dll.SDev_UnbindChnFromHandle(recv_handle, chn_bytes)
        return RESULT(ret)
    
    '''为recv_handle设置过滤器，设置成功将按照过滤器规则对消息进行过滤，每个recv_handle仅可设置一个过滤器，后设置的过滤器会覆盖之前的过滤器
    参数:
        recv_handle: 接收消息的句柄
        protocol: 通道类型，详见Protocol
        filter: 过滤器，详见MessageFilter
    示例:
    
    '''
    @staticmethod
    def bindFilterToHandle(recv_handle: c_void_p, protocol: Protocol, filter: MessageFilter):
        ret = SDev_Global.dll.SDev_BindFilterToHandle(recv_handle, protocol, filter)
        return RESULT(ret)
    
    '''为recv_handle设置过滤器，设置成功将按照过滤器规则对消息进行过滤，每个recv_handle仅可设置一个过滤器，后设置的过滤器会覆盖之前的过滤器
    参数:
        recv_handle: 接收消息的句柄
        protocol: 协议类型，详见SDev_Type.py中Protocol定义
        direction: 方向，详见SDev_Type.py中FilterDirection定义
        filter_type: 过滤类型，详见SDev_Type.py中FilterDirection定义
        filter_mode: 过滤模式，详见SDev_Type.py中FilterDirection定义
        id_list: id列表，列表中元素类型为，详见SDev_Type.py中FilterDirection定义
        id_len: id列表大小，详见SDev_Type.py中FilterDirection定义
        proto: 
    示例:
    
    '''
    @staticmethod
    def setFilterParaOfHandle(recv_handle: c_void_p, protocol: Protocol, direction: c_uint8, filter_type: c_uint8, filter_mode: c_uint8, id_list: list, id_len: c_uint32, proto: c_uint8):
        ret = SDev_Global.dll.SDdev_SetFilterParaOfHandle(recv_handle, protocol, direction, filter_type, filter_mode, id_list, id_len, proto)
        return RESULT(ret)
    
    @staticmethod
    def unbindFilterFromHandle(recv_handle: c_void_p):
        ret = SDev_Global.dll.SDev_UnbindFilterFromHandle(recv_handle)
        return RESULT(ret)
    
    @staticmethod
    def getMsgNumInRecvQueueByHandle(recv_handle: c_void_p, num: c_uint32):
        ret = SDev_Global.dll.SDev_GetMsgNumInRecvQueueByHandle(recv_handle, byref(num))
        return RESULT(ret)
    
    @staticmethod
    def clearRecvQueueByHandle(recv_handle: c_void_p):
        ret = SDev_Global.dll.SDev_ClearRecvQueueByHandle(recv_handle)
        return RESULT(ret)
    
    @staticmethod
    def setRecvCallBackToHandle(recv_handle: c_void_p, callback):
        ret = SDev_Global.dll.SDev_SetRecvCallBackToHandle(recv_handle)
        return RESULT(ret)
    
    @staticmethod
    def clearRecvCallBackFromHandle(recv_handle: c_void_p):
        ret = SDev_Global.dll.SDev_ClearRecvCallBackFromHandle(recv_handle)
        return RESULT(ret)
    
    @staticmethod
    def recvMsgBlockedByHandle(recv_handle: c_void_p, msg_list: list, max_waittime):
        rxdatamsg_array = (RxDataMessage * 8192)()
        rxdatamsg_len = c_uint32(8192)
        ret = SDev_Global.dll.SDev_RecvMsgBlockedByHandle(recv_handle, rxdatamsg_array, byref(rxdatamsg_len), max_waittime)
        if ret == RESULT.SUCCESS.value:
            for index in range(rxdatamsg_len.value):
                msg_list.append(rxdatamsg_array[index])
        return RESULT(ret)
    
    @staticmethod
    def recvMsgByHandle(recv_handle: c_void_p, rxmsg_list: list, max_waittime: c_uint32):
        rxdatamsg_array = (RxDataMessage * 8192)()
        rxdatamsg_len = c_uint32(8192)
        ret = SDev_Global.dll.SDev_RecvMsgByHandle(recv_handle, rxdatamsg_array, byref(rxdatamsg_len), max_waittime)
        if ret == RESULT.SUCCESS.value:
            for index in range(rxdatamsg_len.value):
                rxmsg_list.append(rxdatamsg_array[index])   
        return RESULT(ret)
    
    
    