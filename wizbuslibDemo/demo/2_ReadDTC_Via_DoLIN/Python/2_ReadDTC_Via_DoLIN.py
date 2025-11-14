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
1. 初始化设备：打开CAN通道，设定通信参数。
2. 请求进入扩展会话，请求密钥，计算key并发送，解锁扩展会话。
3. 启动子线程：在诊断空闲时周期性发送保持会话命令（3E 00）。
4. 读取一百次DTC数据（19服务）。
5. 结束诊断，退出程序。

Demo运行条件：
1. 连接上鼎煜汽车Wizbus设备。
2. 其中一个端口的名称为CAN1。
3. CAN1端口连接着被诊断ECU（如无实际ECU可使用鼎煜汽车模拟ECU代替）。
4. 运行环境：Python 3.x（需兼容Wizbus SDK的Python绑定）。
"""

from PythonLib.WizbusGlobal import *
from PythonLib.WizbusDoLIN import *

import threading
import time

# 诊断结束标志位
g_diag_finished = threading.Event()
g_diag_finished.clear()

# 是否使能发送Tester present 命令
g_enable_tester_present = threading.Event()
g_enable_tester_present.clear()

g_last_tester_present_time_point = time.monotonic()
g_time_point_mutex = threading.Lock()

"""
 * @brief sendDoLinData 发送诊断数据
 * @param channelName LIN 通道名
 * @param data 诊断数据指针
 * @param dataLen 诊断数据长度，即字节数
 * @return 接收到的诊断回复数据
"""
def send_dolin_data(dolin: WizbusDoLIN, request_data: bytes):
    global g_time_point_mutex
    global g_last_tester_present_time_point
    
    with g_time_point_mutex:
        g_last_tester_present_time_point = time.monotonic()
        
    enable_nad7f = True # 使用CAN FD时是否使用可变波特率
    max_sendreq_time = 1000
    need_resp = True # 需要ECU回复切换成功的消息
    recvresp_delay = 200 # ms，发送完3C数据到发送3D等待的时间
    max_recvresp_time = 3000
    maxtime_if_nrc78 = 5000
    recv_nrc78_times = c_uint8(0)
    resp_nad = c_uint8(0)
    resp_data = bytearray(b'')
    # 请求进入扩展会话
    result = dolin.send_dolindata_waitresp(request_data, enable_nad7f, max_sendreq_time, need_resp, recvresp_delay, max_recvresp_time, 
                                           maxtime_if_nrc78, byref(recv_nrc78_times), byref(resp_nad), resp_data)
    if result != RESULT.SUCCESS:
        print('DoLin error.error code=', result)
        return ''
    else:
        return resp_data
    
"""
    @brief getLastTime 加锁获取上一次发送CAN 消息时间
    @return 取上一次发送CAN 消息时间
"""
def get_last_time():
    global g_time_point_mutex
    global g_last_tester_present_time_point
    
    with g_time_point_mutex:
        return g_last_tester_present_time_point

"""
    @brief setLastTime 加锁更新时间
"""
def set_last_time():
    global g_time_point_mutex
    global g_last_tester_present_time_point
    
    with g_time_point_mutex:
        g_last_tester_present_time_point = time.monotonic()

"""
    @brief testerPresent 保持扩展会话，间隔一秒钟发送一次保持数据
    @param channel CAN 通道名
    @param enableDoCanFdBrs 是否使能CAN FD可变波特率
"""
def tester_present(dolin: WizbusDoLIN):
    data = b'\x3e\x00'
    enable_nad7f = True # 
    max_sendreq_time = 1000 # 如果超过这个时间上位机没收到下位机发送成功的命令，则判定这次诊断请求发送失败
    need_resp = True # 需要ECU回复切换成功的消息
    recvresp_delay = 200 # ms，发送万3C数据到发送3D等待的时间
    max_recvresp_time = 3000 # 等待诊断响应的最长时间
    maxtime_if_nrc78 = 5000 # 收到78命令后最长的等待时间，超时则判定为诊断失败
    recv_nrc78 = c_uint8(0) # 在函数内部收到0x78的次数，即等待响应的次数
    resp_nad = c_uint8(0)
    resp_data = bytearray(b'') # 响应数据缓冲区
    while not g_diag_finished.is_set(): # 读取完DTC后退出会话保持
        current_time = time.monotonic()
        last_time = get_last_time()
        if (current_time - last_time) * 1000 > 3800:
            result = dolin.send_dolindata_waitresp(data, enable_nad7f, max_sendreq_time, need_resp, recvresp_delay, max_recvresp_time, maxtime_if_nrc78, recv_nrc78, resp_nad, resp_data)
            
            if result != RESULT.SUCCESS:
                print('Send tester present failed.error code=', result)
            else:
                set_last_time()
        else:
            time.sleep(0.1) # 线程休眠100ms

"""
 * @brief openAndConfigureLinChannel 打开LIN通道并配置参数
 * @param channelName LIN通道名称
 * @return 成功返回0，失败返回1
"""
def open_and_configure_can_channel(chn_name: str):
    buffer_size = 1000  # 通道可缓存1000帧消息
    # 打开CAN通道
    chn_lin1 = WizbusLIN(chn_name, buffer_size)
    result = chn_lin1.open()
    if result != RESULT.SUCCESS:
        print('open', result)
        return result, chn_lin1
    
    # 设置LIN总线波特率：范围1K-20Kbps,出厂默认19.2Kbps
    result = chn_lin1.setLinBaudRate(19200) # 设置LIN总线波特率为19200bps
    if result != RESULT.SUCCESS:
        print('setLinBaudRate', result)
        return result, chn_lin1
    
    # 设置LIN总线协议版本，支持1.3和2.x版本，出厂默认版本是2.0
    lin_version = LinVersion.Version2_0
    result = chn_lin1.setLinVersion(lin_version)
    if result != RESULT.SUCCESS:
        print('setLinVersion', result)
        return result, chn_lin1
    
    return result, chn_lin1

def exit_demo(dolin: WizbusDoLIN, lin_chn: WizbusLIN):
    if dolin is not None:
        enable_dolin = False
        result = dolin.enableDoLin(enable_dolin)
        print('enableDoLin', result)
    if lin_chn is not None:
        result = lin_chn.close() # 关闭通道
        print('close', result)
    
    result = WizbusGlobal.LibExit() # 清除连接、结束后台线程等
    print('LibExit', result)
    
"""
    @brief checkBusState 检查总线是否通路，发送一千帧消息，然后检测是否有错误帧，如果没有错误帧则总线连接正常
    @param channelName 通道名，比如CAN1
    @param isCanfd 是否检验CAN FD
    @return 0=总线连接正常，1=总线连接异常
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
        result = can_chn.sendCanMsg(msg_id, data1, send_canfd)
        if result != RESULT.SUCCESS:
            print('sendCanMsg', result)
            isSuccess = result
            break
        result = can_chn.recvCanMsg(flag, id, data0, error_code, time_stamp, max_wait_time)
        if result != RESULT.SUCCESS:
            print('recvCanMsg', result)
            isSuccess = result
            break
        
        if id.value != msg_id or error_code.value != 0 or data0[0] != 0x11:
            print('send can frame errCode=', error_code.value)
            print('Check hardware connection and bus parameter please.')
            isSuccess = result
            break
        
    result = can_chn.clearFilter()
    if result != RESULT.SUCCESS:
        print('clearFilter', result)
        return result
    return isSuccess

"""
    @brief unlock 解锁ECU
    @param channelName 通信CAN通道名称
    @param dllPath 计算Key的dll路径
    @param enableCanFdBrs 是否使用CAN FD可变波特率
    @return true=解锁成功，false=解锁失败
"""
def unlock(dolin: WizbusDoLIN, dll_path: str):
    data = b'\x27\x01'
    enable_nad7f = True # 
    max_sendreq_time = 1000 # 如果超过这个时间上位机没收到下位机发送成功的命令，则判定这次诊断请求发送失败
    need_resp = True # 需要ECU回复切换成功的消息
    recvresp_delay = 200 # ms，发送万3C数据到发送3D等待的时间
    max_recvresp_time = 3000 # 等待诊断响应的最长时间
    maxtime_if_nrc78 = 5000 # 收到78命令后最长的等待时间，超时则判定为诊断失败
    recv_nrc78 = c_uint8(0) # 在函数内部收到0x78的次数，即等待响应的次数
    resp_nad = c_uint8(0)
    resp_data = bytearray(b'') # 响应数据缓冲区
    # 发送请求种子请求
    result = dolin.send_dolindata_waitresp(data, enable_nad7f, max_sendreq_time, need_resp, recvresp_delay, 
                                           max_recvresp_time, maxtime_if_nrc78, recv_nrc78, resp_nad, resp_data)
    if result != RESULT.SUCCESS:
        print('Request seed failed.error code=', result)
        return False
    elif len(resp_data) > 2: # 处理请求种子结果
        if resp_data[0] == 0x67: # 正响应，获取种子成功
            seed = resp_data[2:]
            print('Seed:', seed) #打印种子
            
            # 调用dll计算key
            key_buffer = bytearray(b'')
            cal_ret = c_int32(0)
            acc_type = 0
            result = WizbusGlobal.calc_udskey_fromseed(dll_path, seed, acc_type, b'', cal_ret, key_buffer)
            if result.value != 0:
                print('calc_udskey_fromseed', result)
                return False
            if len(key_buffer) <= 0 or cal_ret.value != 0:
                print('keyLen<=0')
                return False
            print('Key:', key_buffer)
            
            send_key_data = b'\x27\x02' + key_buffer
            
            result = dolin.send_dolindata_waitresp(key_buffer, enable_nad7f, max_sendreq_time, need_resp, recvresp_delay, 
                                           max_recvresp_time, maxtime_if_nrc78, recv_nrc78, resp_nad, resp_data)
            if result != RESULT.SUCCESS:
                print('Send key failed.error code=', result)
                return False
            elif len(resp_data) > 1:
                if resp_data[0] == 0x67 and resp_data[1] == 0x02:
                    return True
                else:
                    return False
    else:
        return False
    return False
            

"""
    @brief enterExtendedDiagnosticSession 进入扩展会话，解锁
    @param channelName 通道名称
    @param enableCanFdBrs 是否使能CAN FD可变波特率
    @return
"""
def enter_extended_diagnostic_session(dolin: WizbusDoLIN):
    data = b'\x10\x03'
    enable_nad7f = False 
    max_sendreq_time = 1000
    need_resp = True
    recvresp_delay = 200
    max_recvresp_time = 3000
    maxtime_if_nrc78 = 5000
    recv_nrc78 = c_uint8(0)
    resp_nad = c_uint8(0)
    resp_data = bytearray(b'')
    # 请求进入扩展会话
    result = dolin.send_dolindata_waitresp(data, enable_nad7f, max_sendreq_time, need_resp, recvresp_delay, max_recvresp_time, maxtime_if_nrc78, recv_nrc78, resp_nad, resp_data)
    if result != RESULT.SUCCESS:
        # 处理诊断错误
        print('Enter extended diagnostic session failed.error code=', result)
        return False
    else:
        # 判断肯定或者否定响应
        if len(resp_data) > 0 and resp_data[0] == 0x50: # 肯定响应
            return True # 进入扩展会话成功
        elif len(resp_data) > 2 and (resp_data[0] == 0x7f and resp_data[1] == 0x10 and resp_data[2] == 0x33):
            dll_path_buffer = bytearray(b'')
            result = WizbusGlobal.get_dll_path(dll_path_buffer) # 获取wizbus_lib.dll路径
            if result != RESULT.SUCCESS:
                print('get_dll_path', result)
                return False
            seed_and_key_path = str(dll_path_buffer)
            # 根据wizbus_lib.dll和GenerateKey.dll相对路径获取GenerateKey.dll的绝对路径
            seedAndKeyDllPath += "\\..\\GenerateKey.dll"
            return unlock(dolin, seed_and_key_path)
        else:
            return False

"""
    @brief setDoCanParameters 设置诊断数据
    @param channelName 通道名称
    @return WB_SUCCESS=都设置成功，WB_FAIL=设置失败
"""
def set_dolin_parameters(lin_chn: WizbusLIN):
    # 实例化dolin对象，并使能LIN1通道DoLIN功能
    dolin = WizbusDoLIN(lin_chn)
    
    enable_padding = True # 使能诊断帧填充
    padding_data = 0xcc # 填充值
    result = dolin.setDoLinPadding(enable_padding, padding_data) # 帧填充=cc，可选
    if result != RESULT.SUCCESS:
        print('setDoLinPadding', result)
        return result, dolin
    # 设定LIN诊断模式，默认运行在Master模式，除非有Slave模式需求，否则不需要设置
    mode = 0 # 1:slave 0:master
    nad_value = 0x2 # 设置发送DoLin数据使用的NAD
    result = dolin.setDolinParameters(mode, nad_value)
    if result != RESULT.SUCCESS:
        print('setDolinParameters', result)
        return result, dolin
    return result, dolin
    
"""
    @brief exitDemo 退出应用
    @param channelName CAN通道名称
"""
def exit_demo(dolin: WizbusDoLIN, lin_chn: WizbusLIN):
    if dolin is not None:
        result = dolin.enableDoLin(False)
        print('enableDoLin', result)
    if lin_chn is None:
        result = lin_chn.close()
        print('close', result)
    result = WizbusGlobal.LibExit()
    print('LibExit', result)

"""
    @brief startTesterPresent 启动会话保持子线程
    @param channelName 会话保持命令发送CAN通道
    @param enableDoCanFdBrs 是否使能CAN FD可变波特率
    @return
"""
def start_tester_present(chn_name: str, ena_docan_fdbrs):
    tester_thread = threading.Thread(
        target=tester_present,
        args=(chn_name, ena_docan_fdbrs)
    )
    # 启动线程（对应 C++ 中 thread 的自动启动）
    tester_thread.start()
    # 返回线程对象（Python 中直接引用线程对象即可，无需智能指针包装）
    return tester_thread

"""
    @brief startReadDtc 读取DTC
    @param channelName 通道名称
    @param enableDoCanFdBrs 是否启用CAN FD可变波特率
"""
def start_read_dtc(dolin: WizbusDoLIN):
    cycle_count = 100 # 读取100次DTC
    read_dtc_cmd = b'\x19\x03\x08' # 诊断数据,读取DTC
    while cycle_count > 0:
        result = send_dolin_data(dolin, read_dtc_cmd)
        if result == b'':
            print('Read DTC Failed.')
        else:
            if result[0] == 0x59:
                print('Read DTC success.DTC=', result[2:])
            else:
                print('Read DTC failed.response=', result)
        cycle_count = cycle_count - 1
    # 如果还要继续诊断则继续调用 send_docan_data_waitresp
    
"""
    @brief runDiagnosticWork 开始诊断部分
    @param channelName 进行诊断的CAN 通道
"""
def run_diagnostic_work(lin_chn: WizbusLIN, dolin: WizbusDoLIN):
    result = lin_chn.setRecieveEanbled() # 使能通道接收数据
    if result != RESULT.SUCCESS:
        print('setRecieveEanbled', result)
        return
    enable_docan_fdbrs = True 
    if enter_extended_diagnostic_session(dolin): # 进入扩展会话
        print('Enter extended diagnostics session success.')
        tester_present_thread = start_tester_present(lin_chn.channelName, enable_docan_fdbrs)
        start_read_dtc(dolin)
        global g_diag_finished
        g_diag_finished.set()# 设置标志位，结束会话保持子线程
        tester_present_thread.join() # 等待子线程执行完成
    else:
        print('Enter extended diagnostics session failed.')
        
def main():
    # 1.初始化库并启动驱动程序
    result = WizbusGlobal.LibInit('lib\lib\Dll_x64\wizbus_lib.dll')
    if result != RESULT.SUCCESS:
        exit_demo(None, None)
        print("启动iEngine_Pro失败，请检查路径是否有误")
    
    chn_list = []
    WizbusGlobal.getAvaliableChannel(Protocol.BusCAN, chn_list)
        
    # 2.使用通道名称为“CAN1”的通道进行诊断,打开将用于诊断的通道并设置通信参数
    result, lin_chn = open_and_configure_can_channel('CAN1')
    if result != RESULT.SUCCESS:
        exit_demo(None, None)
        print("打开端口失败，请检查端口是否存在")
        return 2
    
    # # 3.检查总线通信状态（如果用户通过其他途径确认总线正常，此步可忽略）
    # if_use_canfd_todiag = False
    # result = check_canbus_state(can_chn, if_use_canfd_todiag)
    # if result != RESULT.SUCCESS:
    #     print("检测到通信不正常，请确认总线参数是否和被诊断设备一致")
    #     return 3
    
    # 4.设定诊断传输层ISO15765-2相关的参数
    result, dolin = set_dolin_parameters(lin_chn)
    if result != RESULT.SUCCESS:
        exit_demo(None, lin_chn)
        print("设置诊断参数失败，请检查设备连接状态")
        return 4
    
    # 5.开始诊断
    run_diagnostic_work(lin_chn, dolin)
    
    # 6.诊断任务结束，清理资源，退出
    exit_demo(dolin, lin_chn)
    return 0

# 定义程序入口
if __name__ == "__main__":
    # 调用主函数，启动程序
    main()