import sys
import os
from pathlib import Path
current_dir = os.path.dirname(os.path.abspath(__file__))
current_dir_path = Path(current_dir)
module_dir = current_dir_path.parent.parent.parent
print(str(module_dir))
sys.path.append(str(module_dir))
sys.path.append(str(module_dir) + "/" + "PythonLib")

# Demo功能：
# 1. 展示发送CAN消息，并使用通道名或者句柄方式接收消息。使用一个句柄可以同时接收多个通道的消息，
#    用户可以根据实际需求选择使用哪种方式。
# 2. 初始化库并启动驱动程序
# 3. 打开CAN1、CAN2两个通道，并设置通信参数
# 4. 将CAN1、CAN2绑定到一个句柄上
# 5. 启动使用句柄接收消息的子线程
# 6. 启动发送消息的子线程
# 7. 启动使用通道名接收消息的子线程
# 8. 等待发送和接收完成
# 9. 等待子线程结束
# 10. 关闭CAN1、CAN2，退出库
#
# 运行条件：
# 1. 连接上鼎煜汽车Wizbus盒子并打开iEngine
# 2. 有名称为CAN1和CAN2的两个通道，且可互相通信
# 3. 运行环境：Python 3.x

import threading

from PythonLib.WizbusGlobal import *
from PythonLib.WizbusCAN import *

stop_flag = threading.Event() # 线程安全的标志位

'''
 * @brief handleRecv 使用句柄接收消息
 * @param handle 绑定了通道的句柄
'''
def handle_recv(handle: c_void_p):
    rxmsg_list = [] # 接收消息缓冲列表
    max_waittime = 2000 # 接收消息最长等待时间为2000ms，若为0则默认为10ms
    while True:
        if stop_flag.is_set():
            ret = WizbusGlobal.recvMsgByHandle(handle, rxmsg_list, max_waittime)
            if ret == RESULT.NO_MESSAGE_RECIEVED:
                continue
            if ret != RESULT.SUCCESS:
                print('recvMsgByHandle', ret)
                return
            for recv_msg in rxmsg_list:
                print('handle receive message : ', recv_msg.data[recv_msg.dataLeng.value])
                
def send_data(can_chn: WizbusCAN):
    message = TxDataMessage()
    msg_id = TXMessageID()
    msg_id.canid.canid = 10 # 发送ID=0x0a的CAN消息
    data = b'\x12\x13\x11\x01\x01\xe2\xf3'
    option = OPTION()
    option.CanOption.option = 0 # 不启用CAN FD
    option.CanOption.frameType = 0 # 发送数据帧
    message.messageID = msg_id
    message.dataLeng = len(data)
    message.option = option
    for i in range(50):
        ret = can_chn.sendMsg(message)
        if ret != RESULT.SUCCESS:
            print('sendMsg', ret)
            return
    time.sleep(2) # 发送完5帧消息后线程休眠2秒
    stop_flag.set() # 原子操作，设置发送完标志，结束接收线程
    
'''
 * @brief recvData 从某个通道接收消息,在子线程中执行
'''
def recv_data(can_chn: WizbusCAN):
    max_waittime = 0 # 最大等待时间，0默认为10ms
    while True:
        if stop_flag.is_set():
            break
        rxdata_list = []
        ret = can_chn.recvMsg(rxdata_list, max_waittime)
        if ret == RESULT.SUCCESS:
            continue
        if ret != RESULT.SUCCESS:
            print('recvMsg', ret)
            return
        
        for rxdata in rxdata_list:
            print('channel receive message : ', rxdata.data)
            
'''
 * @brief openCanChannel 打开用于诊断的端口并设置总线参数
 * @param channelNames 通道名
 * @return 成功返回0，失败返回其他
'''
def open_and_configure_canchannel(name_list: list):
    chn_list = [] # 实例化后的通道存储在这个列表当中
    buffer_size = 2000 # CAN1通道可缓存2000帧消息
    for chn_name in name_list:
        # 实例化通道
        can_chn = WizbusCAN(chn_name, buffer_size)
        chn_list.append(can_chn)
        # 打开CAN通道
        ret = can_chn.open()
        if ret != RESULT.SUCCESS:
            print('open', ret)
            return ret, []
        # 设定是否启用CAN FD和BRS.设备出厂时默认启动CANFD和BRS
        enable_canfd = True # 启用CAN FD功能
        enable_canfd_brs = True # 启用可变波特率功能
        ret = can_chn.set_canfd_option(enable_canfd, enable_canfd_brs)
        if ret != RESULT.SUCCESS:
            print('set_canfd_option', ret)
            return ret, []
        # 设置CAN总线仲裁段波特率,设备出厂时默认值500Kbps，如果波特率与ECU不匹配将导致通信失败可选
        ret = can_chn.setCanBaudrate(CanBaudrate.BAUDRATE_500000)
        if ret != RESULT.SUCCESS:
            print('setCanBaudrate', ret)
            return ret, []
        # 设置CAN FD数据段波特率，默认2Mbps
        ret = can_chn.setCanDataBaudrate(CanBaudrate.BAUDRATE_2000000)
        if ret != RESULT.SUCCESS:
            print('setCanDataBaudrate', ret)
            return ret, []
        
        # 设置采样点的过程为可选，如被诊断ECU和WIZBUS总线已经可正常通信，可跳过这一步，
        # 也可使用BusInsight_Pro设置采样点,如采样点设置错误可能会无法通信或者通信不稳定
        # 如默认值不符合需求，到BusInsight_Pro->Hardware Setting->CAN Settings获取相应参数
        # 设备出厂时仲裁段默认采样点85%，数据段默认采样点85%

        # 设置仲裁段采样点为80%
        sample_point = SamplePoint()
        sample_point.baudrate = CanBaudrate.BAUDRATE_500000 # 1，按自己的需求修改仲裁段波特率和采样点
        sample_point.sample = 80.0
        sample_point.pro_seg = 0
        sample_point.phase_seg1 = 14
        sample_point.phase_seg2 = 3
        sample_point.preDivider = 3
        sample_point.rJumpwidth = 1
        usercustom_samplepoint = True # 使用用户自定义的采样点
        is_datafield = False # 设置仲裁段
        ret = can_chn.setCanSamplePoint(sample_point, usercustom_samplepoint, is_datafield)
        if ret != RESULT.SUCCESS:
            print('setCanSamplePoint', ret)
            return ret, []
        # 设置数据段采样点为80%
        is_datafield = True # 设置仲裁段
        sample_point.baudrate = CanBaudrate.BAUDRATE_2000000 # 1，按自己的需求修改仲裁段波特率和采样点
        sample_point.sample = 80.0
        sample_point.pro_seg = 0
        sample_point.phase_seg1 = 14
        sample_point.phase_seg2 = 3
        sample_point.preDivider = 0
        sample_point.rJumpwidth = 1
        ret = can_chn.setCanSamplePoint(sample_point, usercustom_samplepoint, is_datafield)
        if ret != RESULT.SUCCESS:
            print('setCanSamplePoint', ret)
            return ret, []
    return RESULT.SUCCESS, chn_list

def exit_demo(chn_list: list):
    for can_chn in chn_list:
        ret = can_chn.close()
        print('close', ret)
    ret = WizbusGlobal.LibExit()
    print('LibExit', ret)
        
def send_and_recvrawmsg(can_chn1: WizbusCAN, can_chn2: WizbusCAN):
    # 4.将CAN1 CAN2绑定到一个句柄上
    handle = None
    max
def unload_dbc(can_chn1: WizbusCAN, can_chn2: WizbusCAN):
    result = can_chn1.unloadDbcFile()
    print('unloadDbcFile', result)
    result = can_chn2.unloadDbcFile()
    print('unloadDbcFile', result)
    
'''
 * @brief sendAndRecvDbcMsg 收发数据中的消息
 * @param channel1 发送数据的通道名称
 * @param channel2 接收数据的通道名
'''
def send_and_recv_dbcMsg(can_chn1: WizbusCAN, can_chn2: WizbusCAN):
    msgname_list = []
    result = can_chn1.getAllCanFrameNames(msgname_list)
    if result != RESULT.SUCCESS:
        print('getAllCanFrameNames', result)
        return
    result = can_chn1.clearRecvQueue()
    if result != RESULT.SUCCESS:
        print('clearRecvQueue', result)
        return
    flag = c_uint8(0) # 用于获取接收到的消息标志，bit7: =1表示使用了canfd传输, bit6: =1 表示使用了可变波特率, bit0: =1传输方向为发送)
    id = c_uint32(0)
    data = bytearray(b'')
    time_stamp = c_uint64(0) # 时间戳
    error_code = c_uint16(0) # 用于获取接收消息时是否发生错误，0没有发生，其他见wizbus_error.h tagErrCode
    msgname_buffer = bytearray(b'')
    max_waittime = 5000 # 当接收缓冲区没有数据时最长等待5秒然后返回
    for msgname in msgname_list:
        enable_canfd_and_brs = 0xc0 # 发送消息时使用CAN FD并启用可变波特率
        result = can_chn1.sendCanFrame(msgname, enable_canfd_and_brs)
        if result != RESULT.SUCCESS:
            print('sendCanFrame', result)
            return
        result = can_chn2.recvCanMsgExt(flag, id, data, time_stamp, error_code, msgname_buffer, max_waittime)
        if result != RESULT.SUCCESS:
            print('recvCanMsgExt', result)
            return
        # 打印接收到的帧名和数据
        print('Received msgName:', str(msgname_buffer))
        print('data: ', data.hex)
        
'''
 * @brief loadDbc 两个通道加载数据库
 * @param channel1 被加载数据的通道1名称
 * @param channel2 被加载数据的通道2名称
 * @return 成功返回0，失败返回其他
'''
def load_dbc(can_chn1: WizbusCAN, can_chn2: WizbusCAN):
    dllpath_buffer = bytearray(b'')
    result = WizbusGlobal.get_dll_path(dllpath_buffer)
    if result != RESULT.SUCCESS:
        print('get_dll_path', result)
        return result
    
    dbc_path = str(dllpath_buffer) + '\\..\\db\\demoDBC.dbc'
    result = can_chn1.loadDbcFile(dbc_path)
    if result != RESULT.SUCCESS:
        print('loadDbcFile', result)
        return result
    
    result = can_chn2.loadDbcFile(dbc_path)
    if result != RESULT.SUCCESS:
        print('loadDbcFile', result)
        return result
    return RESULT.SUCCESS

# 1.展示发送和接收dbc数据库中的CAN消息
def main():
    # 2.初始化库并启动驱动程序
    result = WizbusGlobal.LibInit()
    if result != RESULT.SUCCESS:
        print('启动iEngine_Pro失败，请检查路径是否有误')
        return 1
    
    # 3.打开CAN1 CAN2两个通道,并设置通信参数
    # 假设收发的两个通道名称为CAN1 CAN2，实际使用时需改为实际通道名称，
    # 实际通道名称见iEngine_Pro界面，也可右击名称修改通道名
    can1_name = 'CAN1'
    can2_name = 'CAN2'
    can_name_list = [can1_name, can2_name]
    result, chninstance_list = open_and_configure_can_channel(can_name_list)
    if result != RESULT.SUCCESS:
        print('打开端口失败，请检查端口是否存在')
        exit_demo(chninstance_list)
        return 2
    
    # 4.使能两个通道接收消息
    result = enable_channel_receive(chninstance_list)
    if result != RESULT.SUCCESS:
        print('enable_channel_receive', result)
        exit_demo(chninstance_list)
        return 3
    
    # 5.加载数据库到两个通道
    result = load_dbc(chninstance_list[0], chninstance_list[1])
    if result != RESULT.SUCCESS:
        print('load_dbc', result)
        exit_demo(chninstance_list)
        return 4
    
    # 6.将数据库中的消息边发边收，循环发送一遍数据库中所有消息
    send_and_recv_dbcMsg(chninstance_list[0], chninstance_list[1])
    
    # 7.卸载通道上加载好的数据库
    unload_dbc(chninstance_list[0], chninstance_list[1])
    
    # 8.关闭CAN1 CAN2,退出库
    exit_demo(chninstance_list)
    return 0