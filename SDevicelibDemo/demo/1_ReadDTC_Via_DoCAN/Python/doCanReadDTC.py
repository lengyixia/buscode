import sys
import os
from pathlib import Path
current_dir = os.path.dirname(os.path.abspath(__file__))
current_dir_path = Path(current_dir)
module_dir = current_dir_path.parent.parent.parent
print(str(module_dir))
sys.path.append(str(module_dir))
sys.path.append(str(module_dir) + "/" + "PythonLib")

"""
Demo实现的功能：展示使用Wizbus SDK的API开发CAN诊断的流程。
用户可基于此DEMO流程，开发自己的业务逻辑。

具体实现：
1. 初始化库并启动驱动程序
2. 初始化设备：打开CAN通道，设定通信参数
3. 检查总线通信状态（如果用户通过其他途径确认总线正常，此步可忽略）
4. 设定诊断传输层ISO15765-2相关的参数
5. 请求进入扩展会话.请求密钥，计算key并发送，解锁扩展会话
6. 启动子线程：在诊断空闲时周期性发送保持会话命令（3E 00）
7. 读取一百次DTC数据(19服务)
8. 结束诊断，退出程序

Demo运行条件：
1. 连接上鼎煜汽车Wizbus设备。
2. 其中一个端口的名称为CAN1。
3. CAN1端口连接着被诊断ECU（如无实际ECU可使用鼎煜汽车模拟ECU代替）。
4. 运行环境：Python 3.x（需兼容Wizbus SDK的Python绑定）。
"""

from PythonLib.WizbusGlobal import *
from PythonLib.WizbusDoCAN import *

import threading
import time
import os

# 诊断结束标志位
g_diag_finished = threading.Event()
g_diag_finished.clear()

# 是否使能发送Tester present 命令
g_enable_tester_present = threading.Event()
g_enable_tester_present.clear()

g_last_tester_present_time_point = time.monotonic()
g_time_point_mutex = threading.Lock()

"""
    @brief send_docan_data 发送诊断数据
    @param docan WizbusDoCAN实例对象
    @param request_data 请求数据
    @param ena_docan_fd_brs 使用CAN FD诊断时是否使能可变波特率
    @return 诊断响应数据，诊断失败时返回空内容
"""
def send_docan_data(docan: WizbusDoCAN, request_data: bytes, ena_docan_fd_brs: c_bool):
    global g_time_point_mutex
    global g_last_tester_present_time_point
    
    with g_time_point_mutex:
        g_last_tester_present_time_point = time.monotonic()
        
    enable_brs = ena_docan_fd_brs # 使用CAN FD时是否使用可变波特率
    max_send_req_time = 1000      # 如果超过这个时间上位机没收到下位机发送成功的命令，则判定这次诊断请求发送失败
    need_resp = True              # 需要ECU回复响应时设为true，不需要响应时设为false（如抑制正响应）。
    max_recv_resp_time = 3000     # 等待收到第一个诊断响应的最长时间
    max_time_if_nrc78 = 5000      # 如果收到ECU第一个响应是否定响应0x78后继续等待的时间，超时则判定为诊断失败
    recv_nrc78 = c_uint8(0)       # 在函数内部收到0x78的次数，即等待响应的次数
    resp_data = bytearray(b'')    # 响应数据缓冲区
    
    result = docan.sendDoCanDataWaitResp(request_data, enable_brs, max_send_req_time, need_resp, max_recv_resp_time, max_time_if_nrc78, recv_nrc78, resp_data)
    if result != RESULT.SUCCESS:
        code_string = bytearray(b'')
        WizbusGlobal.parse_returncode_to_string(result.value, code_string)
        print('Send and recive DoCan data failed.error code=', code_string)
        return ''
    else:
        return resp_data
    
"""
    @brief get_last_time 加锁获取上一次发送CAN 消息时间
    @return 取上一次发送CAN 消息时间
"""
def get_last_time():
    global g_time_point_mutex
    global g_last_tester_present_time_point
    
    with g_time_point_mutex:
        return g_last_tester_present_time_point

"""
    @brief set_last_time 加锁更新时间
"""
def set_last_time():
    global g_time_point_mutex
    global g_last_tester_present_time_point
    
    with g_time_point_mutex:
        g_last_tester_present_time_point = time.monotonic()

"""
    @brief tester_present 保持扩展会话，间隔一秒钟发送一次保持数据
    @param docan WizbusDoCAN实例对象
    @param ena_docan_fd_brs 是否使能CAN FD可变波特率
"""
def tester_present(docan: WizbusDoCAN, ena_docan_fd_brs: c_bool):
    request_data = b'\x3e\x00'          # 诊断数据,保持会话
    enable_brs = ena_docan_fd_brs       # 使用CAN FD时是否使用可变波特率
    max_send_req_time = 1000            # 如果超过这个时间上位机没收到下位机发送成功的命令，则判定这次诊断请求发送失败
    need_resp = True                    # 需要ECU回复响应时设为true，不需要响应时设为false（如抑制正响应）。
    max_recv_resp_time = 3000           # 等待收到第一个诊断响应的最长时间
    max_time_if_nrc78 = 5000            # 如果收到ECU第一个响应是否定响应0x78后继续等待的时间，超时则判定为诊断失败
    recv_nrc78 = c_uint8(0)             # 在函数内部收到0x78的次数，即等待响应的次数
    resp_data = bytearray(b'')          # 响应数据缓冲区
    while not g_diag_finished.is_set(): # 读取完DTC后退出会话保持
        current_time = time.monotonic()
        last_time = get_last_time()
        if (current_time - last_time) * 1000 > 3800:
            result = docan.sendDoCanDataWaitResp(request_data, enable_brs, max_send_req_time, need_resp, max_recv_resp_time, max_time_if_nrc78, recv_nrc78, resp_data)
            if result != RESULT.SUCCESS:
                print('Send tester present failed.error code=', result)
            else:
                set_last_time()
        else:
            time.sleep(0.1) # 线程休眠100ms

"""
    @brief open_and_configure_can_channel 打开用于诊断的端口并设置总线参数，返回WizbusCAN实例对象
    @param chn_name 通道名
    @return 成功/失败返回：函数返回值, WizbusCAN实例对象 配置是否成功通过函数返回值判断
"""
def open_and_configure_can_channel(chn_name: str):
    buffer_size = 2000  # CAN1通道可缓存2000帧消息
    # 打开CAN通道
    chn_can1 = WizbusCAN(chn_name, buffer_size)
    result = chn_can1.open()
    if result != RESULT.SUCCESS:
        print('open', result)
        return result, chn_can1
    
    # 设定是否启用CAN FD和BRS.设备出厂时默认启动CANFD和BRS
    enable_canfd = True # 启用CAN FD功能
    enable_canfd_brs = True # 启用可变波特率功能
    result = chn_can1.set_canfd_option(enable_canfd, enable_canfd_brs) # 使能CAN1 CANFD功能，启用数据域可变波特率
    if result != RESULT.SUCCESS:
        print('set_canfd_option', result)
        return result, chn_can1
    
    # 设置CAN总线仲裁段波特率,设备出厂时默认值500Kbps，如果波特率与ECU不匹配将导致通信失败可选
    result = chn_can1.setCanBaudrate(CanBaudrate.BAUDRATE_500000)
    if result != RESULT.SUCCESS:
        print('setCanBaudrate', result)
        return result, chn_can1
    
    # 设置CAN FD数据段波特率，默认2Mbps
    result = chn_can1.setCanDataBaudrate(CanBaudrate.BAUDRATE_2000000)
    if result != RESULT.SUCCESS:
        print('setCanDataBaudrate', result)
        return result, chn_can1
    
    '''
    设置采样点的过程为可选，如被诊断ECU和WIZBUS总线已经可正常通信，可跳过这一步，
    也可使用BusInsight_Pro设置采样点,如采样点设置错误可能会无法通信或者通信不稳定
    如默认值不符合需求，到BusInsight_Pro->Hardware Setting->CAN Settings获取相应参数
    设备出厂时仲裁段默认采样点85%，数据段默认采样点85%
    '''
    
    # 设置仲裁段采样点为80%
    samplePoint = SamplePoint()
    samplePoint.baudrate = CanBaudrate.BAUDRATE_500000 # 按自己的需求修改仲裁段波特率和采样点
    samplePoint.sample = 80.0
    samplePoint.pro_seg = 0
    samplePoint.phase_seg1 = 14
    samplePoint.phase_seg2 = 3
    samplePoint.preDivider = 3
    samplePoint.rJumpwidth = 1
    user_custom_sample_point = True # 使用用户自定义的采样点
    is_data_field = False # 设置仲裁段
    result = chn_can1.setCanSamplePoint(samplePoint, user_custom_sample_point, is_data_field) # 2，设置总线仲裁段波特率和采样点
    if result != RESULT.SUCCESS:
        print('setCanSamplePoint', result)
        return result, chn_can1
    
    # 设置数据段采样点为80%
    is_data_field = True
    samplePoint.baudrate = CanBaudrate.BAUDRATE_2000000 # 1，按自己的需求修改数据域波特率和采样点
    samplePoint.sample = 80.0
    samplePoint.pro_seg = 0
    samplePoint.phase_seg1 = 14
    samplePoint.phase_seg2 = 3
    samplePoint.preDivider = 0
    samplePoint.rJumpwidth = 1
    result = chn_can1.setCanSamplePoint(samplePoint, user_custom_sample_point, is_data_field) # 2，设置总线仲裁段波特率和采样点
    if result != RESULT.SUCCESS:
        print('setCanSamplePoint', result)
        return result, chn_can1
    return result, chn_can1

"""
    @brief check_canbus_state 检查总线是否通路，发送一千帧消息，然后检测是否有错误帧，如果没有错误帧则总线连接正常
    @param can_chn WizbusCAN实例对象
    @param is_canfd 是否检验CAN FD
    @return 参见RespResult.py定义
"""
def check_canbus_state(can_chn: WizbusCAN, is_canfd: c_bool):
    filter = MessageFilter()
    msg_id = 0x11
    filter.filtermode = FilterMode.White # 白名单模式
    id_white_list = (RxMessageID * 1)()
    id_white_list[0].canid.canid = msg_id
    filter.protocol = FilterProtocol.CanAndCanfd
    filter.directionfilter = FilterDirection.OnlyTx
    filter.filtertype = FilterType.IdList
    filter.idLeng = 1
    filter.idList = id_white_list
    result = can_chn.setFilter(filter) # 总线添加过滤器，使其只接收到id为0x11的帧
    if result != RESULT.SUCCESS:
        print('setFilter', result)
        return result
    result = can_chn.clearRecvQueue() # 清空通道原有消息
    if result != RESULT.SUCCESS:
        print('clearRecvQueue', result)
        return result
    data1 = b'\x11\x22\x33'
    send_canfd = is_canfd # 是否发送CAN FD消息
    flag = c_uint8(0)
    id = c_uint32(0)
    data0 = bytearray(b'')
    time_stamp = TIMESTAMP()
    error_code = c_uint16(0)
    max_wait_time = 3000
    isSuccess = RESULT.SUCCESS
    for i in range(0, 1000):
        result = can_chn.sendCanMsg(msg_id, data1, send_canfd) # /发送一个消息，send_canfd=1，发送CAN FD，send_canfd=0发送CAN
        if result != RESULT.SUCCESS:
            print('sendCanMsg', result)
            isSuccess = result
            break
        
        result = can_chn.recvCanMsg(flag, id, data0, time_stamp, error_code, max_wait_time)
        if result != RESULT.SUCCESS:
            print('recvCanMsg', result)
            isSuccess = result
            break
        
        if id.value != msg_id or error_code.value != 0 or data0[0] != 0x11: # 检测是否发生错误
            print('send can frame errCode=', error_code.value)
            print('Check hardware connection and bus parameter please.')
            isSuccess = result
            break
        
    result = can_chn.clearFilter() # 检验完成后清空总线过滤器
    if result != RESULT.SUCCESS:
        print('clearFilter', result)
        return result
    return isSuccess

"""
    @brief unlock 解锁ECU
    @param docan WizbusDoCAN实例对象
    @param dll_path 计算Key的dll路径
    @param ena_canfd_brs 是否使用CAN FD可变波特率
    @return true=解锁成功，false=解锁失败
"""
def unlock(docan: WizbusDoCAN, dll_path: str, ena_canfd_brs: c_bool):
    enable_brs = ena_canfd_brs # 使用CAN FD时是否使用可变波特率
    max_sendreq_time = 1000 # 如果超过这个时间上位机没收到下位机发送成功的命令，则判定这次诊断请求发送失败
    need_resp = True # 需要ECU回复切换成功的消息
    max_recvresp_time = 3000 # 等待诊断响应的最长时间
    maxtime_if_nrc78 = 5000 # 收到78命令后最长的等待时间，超时则判定为诊断失败
    recv_nrc78 = c_uint8(0) # 在函数内部收到0x78的次数，即等待响应的次数
    resp_data = bytearray(b'') # 响应数据缓冲区
    
    request_data = b'\x27\x01' # 请求种子
    # 发送请求种子请求
    result = docan.sendDoCanDataWaitResp(request_data, enable_brs, max_sendreq_time, need_resp, max_recvresp_time, maxtime_if_nrc78, recv_nrc78, resp_data)
    if result.value != 0:
        print('Request seed failed.error code=', result)
        return False
    elif len(resp_data) > 2: # 处理请求种子结果
        if resp_data[0] == 0x67: # 正响应，获取种子成功
            seed = resp_data[2:]
            print('Seed:', seed.hex()) #打印种子
            
            # 调用dll计算key
            key_buffer = bytearray(b'')
            cal_ret = c_int32(0)
            acc_type = 0
            result = WizbusGlobal.calc_udskey_fromseed(dll_path, bytes(seed), acc_type, None, cal_ret, key_buffer)
            if result.value != 0:
                print('calc_udskey_fromseed', result)
                return False
            if len(key_buffer) <= 0 or cal_ret.value != 0:
                print('keyLen<=0')
                return False
            
            send_key_data = b'\x27\x02' + bytes(key_buffer)
            print('send_key_data', send_key_data)
            
            # 发送Key
            result = docan.sendDoCanDataWaitResp(send_key_data, enable_brs, max_sendreq_time, need_resp, max_recvresp_time, maxtime_if_nrc78, recv_nrc78, resp_data)
            if result.value != 0:
                print('Send key failed.error code=', result)
                return False
            elif len(resp_data) > 1: # 发送Key有响应数据
                print('resp_data', resp_data)
                if resp_data[0] == 0x67 and resp_data[1] == 0x02: # 正响应，解锁成功
                    return True
                else:
                    return False # 解锁失败
    else: # 请求种子负响应，请求种子失败
        return False
    return False
            

"""
    @brief enter_extended_diagnostic_session 进入扩展会话，解锁
    @param docan WizbusDoCAN实例对象
    @param ena_canfd_brs 是否使能CAN FD可变波特率
    @return
"""
def enter_extended_diagnostic_session(docan: WizbusDoCAN, ena_canfd_brs: c_bool):
    data = b'\x10\x03' # 诊断数据,切换到扩展会话
    enable_brs = ena_canfd_brs # 使用CAN FD时是否使用可变波特率
    max_sendreq_time = 1000 # 如果超过这个时间上位机没收到下位机发送成功的命令，则判定这次诊断请求发送失败
    need_resp = True # 需要ECU回复切换成功的消息
    max_recvresp_time = 3000 # 等待诊断响应的最长时间
    maxtime_if_nrc78 = 5000 # 收到78命令后最长的等待时间，超时则判定为诊断失败
    recv_nrc78 = c_uint8(0) # 在函数内部收到0x78的次数，即等待响应的次数
    resp_data = bytearray(b'') # 响应数据缓冲区
    # 请求进入扩展会话
    result = docan.sendDoCanDataWaitResp(data, enable_brs, max_sendreq_time, need_resp, max_recvresp_time, maxtime_if_nrc78, recv_nrc78, resp_data)
    if result != RESULT.SUCCESS:
        # 处理诊断错误
        print('Enter extended diagnostic session failed.error code=', result)
        return False
    else:
        # 判断肯定或者否定响应
        if len(resp_data) > 0 and resp_data[0] == 0x50: # 肯定响应
            return True
        elif len(resp_data) > 2 and (resp_data[0] == 0x7f and resp_data[1] == 0x10 and resp_data[2] == 0x33):
            # ----------在demo程序中计算密钥的DemoGenerateKey.dll放在SDL路径的上一层，
            # 在demo中使用的相对路径去查找dll，用户在使用时,需替换成自己的密钥dll，
            # 也可以直接指定绝对路径
            dll_path_buffer = bytearray(b'')
            result = WizbusGlobal.get_dll_path(dll_path_buffer) # 获取wizbus_lib.dll路径
            if result != RESULT.SUCCESS:
                print('get_dll_path', result)
                return False
            seed_and_key_path = dll_path_buffer.decode()
            # 根据wizbus_lib.dll和GenerateKey.dll相对路径获取GenerateKey.dll的绝对路径
            seedAndKeyDllPath = seed_and_key_path + "\\..\\GenerateKey.dll"
            normalized_path = os.path.abspath(seedAndKeyDllPath)
            print('seedAndKeyDllPath', normalized_path)
            return unlock(docan, normalized_path, enable_brs)
        else: # 只是返回普通否定响应则判断为进入扩展会话失败
            return False

"""
    @brief set_docan_parameters 实例化docan对象设置诊断参数
    @param can_chn WizbusCAN实例对象
    @return result参见RespResult，docan WizbusDocan类型对象
"""
def set_docan_parameters(can_chn: WizbusCAN):
    docan = WizbusDoCAN(can_chn)
    # 使能端口诊断功能并设置是否使用CANFD诊断
    enable_docan = True
    enable_docanfd = True
    # DLC:设定在发送诊断帧时每帧帧的DLC，CAN通常为8，CAN FD时设定需符合CAN FD帧长度规则
    data_length_code = 64
    result = docan.enableDoCan(enable_docan)
    if result != RESULT.SUCCESS:
        print('enableDoCan', result)
        return result, docan
    
    result = docan.enableCanfdForDoCAN(enable_docanfd, data_length_code)
    if result != RESULT.SUCCESS:
        print('enableCanfdForDoCAN', result)
        return result, docan
    
    # 设置诊断通信的CAN ID
    req_id = 0x1
    res_id = 0x2
    result = docan.setDoCanIds(req_id, res_id) # 设置ID,必须与ECU对应
    if result != RESULT.SUCCESS:
        print('setDoCanIds', result)
        return result, docan
    
    # 设置诊断通信中的padding
    request_frame_padding_data = 0xcc
    enable_request_frame_padding = False
    flowcontrol_paddingdata = 0xcc
    enable_flowcontrol_padding = False
    result = docan.setDoCanReqPaddingData(request_frame_padding_data, enable_request_frame_padding) # 设定req padding
    if result != RESULT.SUCCESS:
        print('setDoCanReqPaddingData', result)
        return result, docan
    
    result = docan.setDoCanFlowControlPaddingData(flowcontrol_paddingdata, enable_flowcontrol_padding) # 设定flowcontrol padding
    if result != RESULT.SUCCESS:
        print('setDoCanFlowControlPaddingData', result)
        return result, docan
    
    # # 如需设置扩展ID
    # req_extid = 0x11 # 请求扩展ID
    # enable_req_extid = False # 不使能
    # result = docan.setDoCanReqExtId(req_extid, enable_req_extid) # 设置请求扩展ID，可选
    # if result != RESULT.SUCCESS:
    #     print('setDoCanReqExtId', result)
    #     return result, docan
    
    # resp_extid = 0x22 # 回复扩展ID
    # enable_resp_extid = False # 不使能
    # result = docan.setDoCanRespExtId(resp_extid, enable_resp_extid) # 设置回复扩展ID，可选
    # if result != RESULT.SUCCESS:
    #     print('setDoCanRespExtId', result)
    #     return result, docan
    return result, docan

"""
    @brief exit_demo 退出应用
    @param docan WizbusDoCAN类型对象
    @param can_chn WizbusCAN类型对象
"""
def exit_demo(docan: WizbusDoCAN, can_chn: WizbusCAN):
    # 结束诊断流程
    if docan is not None:
        data_length_code = 64
        open_docan_fd = False
        result = docan.enableCanfdForDoCAN(open_docan_fd, data_length_code)
        print('enableCanfdForDoCAN', result)
        enable_docan = False
        result = docan.enableDoCan(enable_docan)
        print('enableDoCan', result)
    if can_chn is not None:
        result = can_chn.close()
        print('close', result)
    
    result = WizbusGlobal.LibExit()
    print('LibExit', result)
    
    

"""
    @brief start_tester_present 启动会话保持子线程
    @param chn_name 会话保持命令发送CAN通道
    @param ena_docan_fdbrs 是否使能CAN FD可变波特率
    @return
"""
def start_tester_present(docan: WizbusDoCAN, ena_docan_fdbrs):
    tester_thread = threading.Thread(
        target=tester_present,
        args=(docan, ena_docan_fdbrs)
    )
    # 启动线程（对应 C++ 中 thread 的自动启动）
    tester_thread.start()
    # 返回线程对象（Python 中直接引用线程对象即可，无需智能指针包装）
    return tester_thread

"""
    @brief start_read_dtc 读取DTC
    @param docan WizbusDoCAN 类型对象
    @param ena_docan_fdbrs 是否启用CAN FD可变波特率
"""
def start_read_dtc(docan: WizbusDoCAN, ena_docan_fdbrs):
    cycle_count = 100 # 读取100次DTC
    read_dtc_cmd = b'\x19\x03\x08' # 诊断数据,读取DTC
    while cycle_count > 0:
        result = send_docan_data(docan, read_dtc_cmd, ena_docan_fdbrs)
        if result == b'':
            print('Read DTC Failed.')
        else:
            if result[0] == 0x59:
                print('Read DTC success.DTC=', result[2:].hex())
            else:
                print('Read DTC failed.response=', result.hex())
        cycle_count = cycle_count - 1
    # 如果还要继续诊断则继续调用 send_docan_data_waitresp
    
"""
    @brief run_diagnostic_work 开始诊断部分
    @param can_chn WizbusCAN 类型实例对象
    @param docan WizbusDoCAN 类型实例对象
"""
def run_diagnostic_work(can_chn: WizbusCAN, docan: WizbusDoCAN):
    result = can_chn.setRecieveEanbled()
    if result != RESULT.SUCCESS:
        print('setRecieveEanbled', result)
        return
    enable_docan_fdbrs = True # 针对CAN FD诊断时是否启用可变波特率
    if enter_extended_diagnostic_session(docan, enable_docan_fdbrs): # 进入扩展会话
        print('Enter extended diagnostics session success.')
        tester_present_thread = start_tester_present(docan, enable_docan_fdbrs)
        start_read_dtc(docan, enable_docan_fdbrs)
        global g_diag_finished
        time.sleep(20)
        g_diag_finished.set()# 设置标志位，结束会话保持子线程
        tester_present_thread.join() # 等待子线程执行完成
    else:
        print('Enter extended diagnostics session failed.')
        
def main():
    # 1.初始化库并启动驱动程序
    result = WizbusGlobal.LibInitAndStartIEngineAsWinService()
    if result != RESULT.SUCCESS:
        exit_demo(None, None)
        print("启动iEngine_Pro失败，请检查路径是否有误")
    
    chn_list = []
    WizbusGlobal.getAvaliableChannel(Protocol.BusCAN, chn_list)
        
    # 2.使用通道名称为“CAN1”的通道进行诊断,打开将用于诊断的通道并设置通信参数
    result, can_chn = open_and_configure_can_channel('CAN1')
    if result != RESULT.SUCCESS:
        exit_demo(None, None)
        print("打开端口失败，请检查端口是否存在")
        return 2
    
    # 3.检查总线通信状态（如果用户通过其他途径确认总线正常，此步可忽略）
    # if_use_canfd_todiag = False
    # result = check_canbus_state(can_chn, if_use_canfd_todiag)
    # if result != RESULT.SUCCESS:
    #     print("检测到通信不正常，请确认总线参数是否和被诊断设备一致")
    #     return 3
    
    # 4.设定诊断传输层ISO15765-2相关的参数
    result, docan = set_docan_parameters(can_chn)
    if result != RESULT.SUCCESS:
        exit_demo(None, can_chn)
        print("设置诊断参数失败，请检查设备连接状态")
        return 4
    
    # 5.开始诊断
    run_diagnostic_work(can_chn, docan)
    
    # 6.诊断任务结束，清理资源，退出
    
    tester_present(docan, False)
    
    exit_demo(docan, can_chn)
    return 0

# 定义程序入口
if __name__ == "__main__":
    # 调用主函数，启动程序
    main()