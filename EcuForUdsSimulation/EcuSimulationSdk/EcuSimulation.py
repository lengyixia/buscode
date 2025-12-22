import ctypes
import time
from ctypes import c_char_p, c_uint32, c_uint16, c_uint8, c_int, c_int64, CFUNCTYPE, c_int32, c_uint64, POINTER, c_void_p,byref

from TimerThread import TimerThread
from Global import EcuReturn

# TCP诊断请求回调函数类型定义
doipRequestCallBack = CFUNCTYPE(None, c_void_p, c_int64)
# UDP请求回调函数类型定义
udpRequestCallBack = CFUNCTYPE(None, c_char_p, c_int32, c_uint16, c_void_p, c_uint64)

# EcuSimulation 类用于模拟ECU的功能，不建议用户自行修改文件内容

class EcuSimulation:
    _dll = None  # 存储 DLL 实例
    _timer_thread = None
    _timer_thread_list = []

    @staticmethod
    def load_dll(dll_path: str):
        if EcuSimulation._dll is not None:
            return  # 避免重复加载

        EcuSimulation._dll = ctypes.CDLL(dll_path)
        if EcuSimulation._dll is None:
            raise FileNotFoundError(f"load {dll_path} file failed.")

        EcuSimulation._setup_function_prototypes()

    @staticmethod
    def _setup_function_prototypes():
        dll = EcuSimulation._dll

        # Basic initialization and control
        dll.ecuInit.restype = EcuReturn
        dll.ecuInit.argtypes = []

        dll.ecuExit.restype = EcuReturn
        dll.ecuExit.argtypes = []

        # Network configuration
        dll.setTcpBind.restype = EcuReturn
        dll.setTcpBind.argtypes = [c_char_p, c_uint32]

        dll.setUdpBind.restype = EcuReturn
        dll.setUdpBind.argtypes = [c_char_p, c_uint32]

        dll.connectToHost.restype = EcuReturn
        dll.connectToHost.argtypes = [c_char_p, c_uint32]

        dll.setUdpHost.restype = EcuReturn
        dll.setUdpHost.argtypes = [c_char_p, c_uint32]

        dll.disconnectFromHost.restype = EcuReturn
        dll.disconnectFromHost.argtypes = []

        # Addressing
        dll.setLogicSourceAddress.restype = EcuReturn
        dll.setLogicSourceAddress.argtypes = [c_uint16]

        dll.logicSourceAddress.restype = c_uint16
        dll.logicSourceAddress.argtypes = []

        dll.setLogicTargetAddress.restype = EcuReturn
        dll.setLogicTargetAddress.argtypes = [c_uint16]

        dll.logicTargetAddress.restype = c_uint16
        dll.logicTargetAddress.argtypes = []

        # Configuration
        dll.setFurtherAction.restype = EcuReturn
        dll.setFurtherAction.argtypes = [c_uint8]

        dll.furtherAction.restype = c_uint8
        dll.furtherAction.argtypes = []

        # Identification data
        dll.setEid.restype = EcuReturn
        dll.setEid.argtypes = [c_char_p, c_int]

        dll.eid.restype = EcuReturn
        dll.eid.argtypes = [c_char_p, c_int]

        dll.setGid.restype = EcuReturn
        dll.setGid.argtypes = [c_char_p, c_int]

        dll.gid.restype = EcuReturn
        dll.gid.argtypes = [c_char_p, c_int]

        dll.setVin.restype = EcuReturn
        dll.setVin.argtypes = [c_char_p, c_int]

        dll.vin.restype = EcuReturn
        dll.vin.argtypes = [c_char_p, c_int]

        # Callbacks
        dll.setTcpRequestCallback.restype = EcuReturn
        dll.setTcpRequestCallback.argtypes = [doipRequestCallBack]

        dll.setUdpRequestCallback.restype = EcuReturn
        dll.setUdpRequestCallback.argtypes = [udpRequestCallBack]

        # Data setting
        dll.sendResponse.restype = EcuReturn
        dll.sendResponse.argtypes = [c_char_p, c_int64]

        dll.sendVehicleAnnounce.restype = EcuReturn
        dll.sendVehicleAnnounce.argtypes = []

        dll.sendUdpRawData.restype = EcuReturn
        dll.sendUdpRawData.argtypes = [c_char_p, c_int64]

        dll.sendTcpRawData.restype = EcuReturn
        dll.sendTcpRawData.argtypes = [c_char_p, c_int64]

        dll.hasAutoResponse.restype = ctypes.c_bool
        dll.hasAutoResponse.argtypes = [c_void_p, c_int64]
        
        dll.getAutoResponse.restype = EcuReturn
        dll.getAutoResponse.argtypes = [c_char_p, c_int64, c_char_p, POINTER(c_int64)]

    # 加载dll和创建模拟ECU对象，在使用前必须调用
    # 成功返回ECU_SUCCECUS，否则返回错误码
    @staticmethod
    def ecu_init():
        return EcuSimulation._dll.ecuInit()

    # 释放内存，退出模拟ECU对象，在使用结束后必须调用
    # 成功返回ECU_SUCCECUS，否则返回错误码
    @staticmethod
    def ecu_exit():
        EcuSimulation.clear_all_timers()
        return EcuSimulation._dll.ecuExit()

    # 设置TCP本地绑定地址和端口，如有多个网口，可按需指定具体的IP地址和端口号,如果端口号为0，则表示使用系统分配的端口号
    # ip: 字符串类型，表示IP地址
    # port: 整数类型，表示端口号
    # 成功返回ECU_SUCCECUS，否则返回错误码
    @staticmethod
    def set_tcp_bind(ip, port):
        return EcuSimulation._dll.setTcpBind(ip.encode('utf-8'), port)

    # 设置UDP监听IP地址和端口，如有多个网口，可按需指定具体的IP地址和端口号,如果端口号为0，则表示使用系统分配的端口号
    # ip: 字符串类型，表示IP地址
    # port: 整数类型，表示端口号
    # 成功返回ECU_SUCCECUS，否则返回错误码
    @staticmethod
    def set_udp_bind(ip, port):
        return EcuSimulation._dll.setUdpBind(ip.encode('utf-8'), port)
    
    # TCP连接到远程主机的IP地址和端口号。
    # ip: 字符串类型，表示远程主机的IP地址
    # port: 整数类型，表示远程主机的端口号
    # 如果连接成功，返回ECU_SUCCECUS，否则返回错误码。
    @staticmethod
    def connect_to_host(ip, port):
        return EcuSimulation._dll.connectToHost(ip.encode('utf-8'), port)

    # 设置UDP远程主机的IP地址和端口号
    # ip: 字符串类型，表示远程主机的IP地址
    # port: 整数类型，表示远程主机的端口号
    # 如果设置成功，返回ECU_SUCCECUS，否则返回错误码。
    @staticmethod
    def set_udp_host(ip, port):
        return EcuSimulation._dll.setUdpHost(ip.encode('utf-8'), port)

    # 断开与远程主机的连接
    # 如果断开成功，返回ECU_SUCCECUS，否则返回错误码。
    @staticmethod
    def disconnect_from_host():
        return EcuSimulation._dll.disconnectFromHost()

    # 设置逻辑源地址（Source Address）
    # sa: 整数类型，表示逻辑源地址
    # 成功返回ECU_SUCCECUS，否则返回错误码
    @staticmethod
    def set_logic_source_address(sa):
        return EcuSimulation._dll.setLogicSourceAddress(sa)

    # 获取逻辑源地址（Source Address）
    # 返回值为整数类型，表示逻辑源地址
    @staticmethod
    def get_logic_source_address():
        return EcuSimulation._dll.logicSourceAddress()
    
    # 设置逻辑目标地址（Target Address）
    # ta: 整数类型，表示逻辑目标地址
    # 成功返回ECU_SUCCECUS，否则返回错误码
    @staticmethod
    def set_logic_target_address(ta):
        return EcuSimulation._dll.setLogicTargetAddress(ta)
    
    # 获取逻辑目标地址（Target Address）
    # 返回值为整数类型，表示逻辑目标地址
    @staticmethod
    def get_logic_target_address():
        return EcuSimulation._dll.logicTargetAddress()

    # 设置进一步操作（Further Action）
    # fa: 一字节整数类型，表示进一步操作的代码，一般设置为0x00表示不进行进一步操作
    # 成功返回ECU_SUCCECUS，否则返回错误码
    @staticmethod
    def set_further_action(fa):
        return EcuSimulation._dll.setFurtherAction(fa)

    # 获取进一步操作（Further Action）
    # 返回值为一字节整数类型，表示进一步操作的代码
    @staticmethod
    def get_further_action():
        return EcuSimulation._dll.furtherAction()

    # 设置ECU标识符（EID）
    # eid_data: 字符串类型，表示ECU标识符数据
    # 成功返回ECU_SUCCECUS，否则返回错误码
    @staticmethod
    def set_eid(eid_data):
        return EcuSimulation._dll.setEid(eid_data.encode('utf-8'), len(eid_data))

    # 获取ECU标识符（EID）
    # buffer_len: 整数类型，表示缓冲区长度，默认为256
    # 返回值为字符串类型，表示ECU标识符数据
    @staticmethod
    def get_eid(buffer_len=256):
        buffer = ctypes.create_string_buffer(buffer_len)
        result = EcuSimulation._dll.eid(buffer, buffer_len)
        if( result != EcuReturn.ECU_SUCCECUS):
            return None
        return buffer.value.decode('utf-8')

    # 设置ECU组标识符（GID）
    # gid_data: 字符串类型，表示ECU组标识符数据
    # 成功返回ECU_SUCCECUS，否则返回错误码
    @staticmethod
    def set_gid(gid_data):
        return EcuSimulation._dll.setGid(gid_data.encode('utf-8'), len(gid_data))

    # 获取ECU组标识符（GID）
    # buffer_len: 整数类型，表示缓冲区长度，默认为256
        # 返回值为字符串类型，表示ECU组标识符数据，如果获取失败，返回None
    @staticmethod
    def get_gid(buffer_len=256):
        buffer = ctypes.create_string_buffer(buffer_len)
        result = EcuSimulation._dll.gid(buffer, buffer_len)
        if( result != EcuReturn.ECU_SUCCECUS):
            return None
        return buffer.value.decode('utf-8')

    # 设置车辆识别码（VIN）
    # vin_data: 字符串类型，表示车辆识别码数据
    # 成功返回ECU_SUCCECUS，否则返回错误码
    @staticmethod
    def set_vin(vin_data):
        return EcuSimulation._dll.setVin(vin_data.encode('utf-8'), len(vin_data))

    # 获取车辆识别码（VIN）
    # buffer_len: 整数类型，表示缓冲区长度，默认为256
    # 返回值为字符串类型，表示车辆识别码数据，如果获取失败，返回None
    @staticmethod
    def get_vin(buffer_len=256):
        buffer = ctypes.create_string_buffer(buffer_len)
        result = EcuSimulation._dll.vin(buffer, buffer_len)
        if( result != EcuReturn.ECU_SUCCECUS):
            return None
        return buffer.value.decode('utf-8')

    # 注册发生TCP请求时调用的回调函数
    # callback: 回调函数，是用户定义的函数，当接收到TCP请求时会被调用，在回调函数中可以处理请求数据和返回响应数据，详情见TcpRequestCallback.py
    # 成功返回ECU_SUCCECUS，否则返回错误码
    @staticmethod
    def set_tcp_request_callback(callback):
        EcuSimulation.tcp_callback = doipRequestCallBack(callback)
        return EcuSimulation._dll.setTcpRequestCallback(EcuSimulation.tcp_callback)

    # 注册发生UDP请求时调用的回调函数
    # callback: 回调函数，是用户定义的函数，当接收到UDP请求时会被调用，在回调函数中可以处理请求数据和返回响应数据，详情见UdpRequestCallback.py
    # 成功返回ECU_SUCCECUS，否则返回错误码
    @staticmethod
    def set_udp_request_callback(callback):
        EcuSimulation.udp_callback = udpRequestCallBack(callback)
        return EcuSimulation._dll.setUdpRequestCallback(EcuSimulation.udp_callback)

    # 发送TCP诊断响应数据
    # response_data: 字节序列类型，表示要发送的响应数据
    # # 成功返回ECU_SUCCECUS，否则返回错误码
    @staticmethod
    def send_response(response_data):
        return EcuSimulation._dll.sendResponse(response_data, len(response_data))

    # 发送UDP车辆信息数据，使用前需先设置UDP远程主机地址和端口
    # 成功返回ECU_SUCCECUS，否则返回错误码
    @staticmethod
    def send_vehicle_announce():
        return EcuSimulation._dll.sendVehicleAnnounce()

    # 发送UDP原始数据
    # raw_data: 字节序列类型，表示要发送的原始数据
    # 成功返回ECU_SUCCECUS，否则返回错误码
    @staticmethod
    def send_udp_raw_data(raw_data):
        return EcuSimulation._dll.sendUdpRawData(raw_data, len(raw_data))

    # 发送TCP原始数据
    # raw_data: 字节序列类型，表示要发送的原始数据
    # 成功返回ECU_SUCCECUS，否则返回错误码
    @staticmethod
    def send_tcp_raw_data(raw_data):
        return EcuSimulation._dll.sendTcpRawData(raw_data, len(raw_data))
    
    # 检查是否有自动响应数据
    # diagnostic_data: 字节序列类型，表示诊断数据，需去掉协议头，只留UDS层数据
    # 返回True表示有自动响应数据，False表示没有
    @staticmethod
    def has_auto_response(diagnostic_data) -> bool:
        return EcuSimulation._dll.hasAutoResponse(diagnostic_data, len(diagnostic_data))
    
    # 根据UDS层诊断数据（获取到的诊断报文中第十二字节（包含，下标从零开始））获取自动响应数据
    # 如有响应数据，均返回正响应报文，如请求数据为\x10\x01,则返回响应报文为\x50\x01，调用前可先用has_auto_response()方法检查是否有自动响应数据
    # diagnostic_data: 字节序列类型，表示诊断数据，需去掉协议头，只留UDS层数据
    # 返回值为字节序列类型，表示自动响应数据，如果没有响应数据，则返回空字节序列
    @staticmethod
    def get_auto_response(diagnostic_data):
        max_response_len = c_int64(4096)
        response_buffer = ctypes.create_string_buffer(max_response_len.value)  # 4096 bytes buffer
        result = EcuSimulation._dll.getAutoResponse(diagnostic_data,len(diagnostic_data),response_buffer,byref(max_response_len))
        print("max_response_len:", max_response_len.value)
        return response_buffer.raw[:max_response_len.value]

    # 连接到远程主机的IP地址和端口号，使用定时器进行重试
    # ip: 字符串类型，表示远程主机的IP地址
    # port: 整数类型，表示远程主机的端口号
    # time_s: 整数类型，表示每次重试的间隔时间（秒），默认为5秒
    # retry_count: 整数类型，表示重试次数，默认为3次
    # 如果连接成功，返回True，否则返回False
    # 注意：此方法会阻塞当前线程，直到连接成功或重试次数用完
    @staticmethod
    def connect_to_host_by_timer(ip, port, time_s=5, retry_count=3):
        for i in range(retry_count):
            ret = EcuSimulation.connect_to_host(ip, port)
            if ret==EcuReturn.ECU_SUCCECUS:
                print(f"Connected to host {ip}:{port} successfully.")
                return True
            else:
                print(f"Failed to connect to host {ip}:{port}, retrying in {time_s} seconds...")
                time.sleep(time_s)
        return False
    
    # 启动一个定时器线程，定时执行指定的函数
    # function_name: 要执行的函数对象，是一个无参函数，在函数内编写自己的逻辑，见EcuSimulationDemo.py中的example_function
    # excution_time: 整数类型，表示函数执行的次数，默认为0，表示无限次执行
    # period: 整数类型，表示定时器的周期（秒），默认为4秒
    # 返回值为TimerThread对象，表示定时器线程，用户需保存该对象，以用于停止定时器
    # 注意：定时器线程会在后台运行，直到调用stop_timer()方法停止它
    @staticmethod
    def start_timer(function_name,excution_time=0, period=4):
        timer_thread = TimerThread(function_name, excution_time, period)
        EcuSimulation._timer_thread_list.append(timer_thread)
        timer_thread.start()
        return timer_thread

    # 停止指定的定时器线程
    # timer_thread: TimerThread对象，表示要停止的定时器线程
    @staticmethod
    def stop_timer(timer_thread):
        if timer_thread in EcuSimulation._timer_thread_list:
            timer_thread.stop()
            timer_thread.join()
            EcuSimulation._timer_thread_list.remove(timer_thread)
        else:
            print("No timer thread to stop.")

    # 停止所有定时器线程并清理内存
    @staticmethod
    def clear_all_timers():
        for timer in EcuSimulation._timer_thread_list:
            timer.stop()
            timer.join()
        EcuSimulation._timer_thread_list.clear()

    # 分割请求帧，将请求帧分解为协议版本、帧类型、负载长度、源地址、目标地址和负载，与combine_request_frame()方法结合使用，用于快捷修改某个请求帧
    # request_frame: 字节序列类型，表示一帧完整请求帧
    # 返回值为元组，包含协议版本、帧类型、负载长度、源地址、目标地址和负载，如果请求帧长度小于8字节，则返回None
    @staticmethod
    def split_request_frame(request_frame:bytes) -> tuple:
        if len(request_frame) < 8:
            return None
        protocol_version = request_frame[0:2]
        frame_type = request_frame[2:4]
        payload_length = request_frame[4:8]
        source_address = request_frame[8:10]
        target_address = request_frame[10:12]
        payload = request_frame[12:]
        return protocol_version, frame_type, payload_length, source_address, target_address, payload
    
    # 将请求帧的各个部分组合成一个完整的请求帧，即将tuple类型转换成bytes类型，与split_request_frame()方法结合使用，用于快捷修改某个请求帧
    # request_frame_tuple: 元组类型，包含协议版本、帧类型、负载长度、源地址、目标地址和负载
    # 返回值为字节序列类型，表示完整的请求帧
    @staticmethod
    def combine_request_frame(request_frame_tuple:tuple) -> bytes:
        protocol_version, frame_type, payload_length, source_address, target_address, payload = request_frame_tuple
        if len(payload)+4 != int.from_bytes(payload_length, byteorder='big'):
            raise ValueError("Payload length does not match the actual payload size.")
        return (protocol_version + frame_type + payload_length + source_address + target_address + payload)


