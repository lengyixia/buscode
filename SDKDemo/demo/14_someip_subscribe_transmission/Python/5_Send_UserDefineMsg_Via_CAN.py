import sys
import os
from pathlib import Path
current_dir = os.path.dirname(os.path.abspath(__file__))
current_dir_path = Path(current_dir)
module_dir = current_dir_path.parent.parent.parent
print(str(module_dir))
sys.path.append(str(module_dir))
sys.path.append(str(module_dir) + '/SDK')
sys.path.append(str(module_dir) + '/SDK/PythonLib')

# Demo功能：
# 1. 展示一个线程发送CAN消息，并在另一个线程使用通道名或者句柄方式接收消息。两个线程并行执行。
#    使用一个句柄可以同时接收多个通道的消息
#    用户可以根据实际需求选择使用哪种方式，本例中通过RECVMSG_BY_HANDLE变量控制使用哪种方式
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
# 1. 连接上鼎煜汽车仿真设备并打开SDeviceManager
# 2. 有名称为CAN1和CAN2的两个通道，且可互相通信
# 3. 运行环境：Python 3.x

from SDev_CAN import *
import threading
import time

recv_byhandle = True # 控制接收消息方式为通过句柄接收
stop_flag = threading.Event() # 线程安全的标志位

'''
 * @brief send_data 在子线程中执行发送消息的功能
 * @param can_chn SDev_CAN实例对象
'''   
def send_data(can_chn: SDev_CAN):
    # 用户自定义的消息
    message = TxDataMessage()
    msg_id = TXMessageID() # CAN消息的ID
    msg_id.canid.canid = 10 # 发送ID=0x0a的CAN消息
    data = b'\x12\x13\x11\x01\x01\xe2\xf3'
    option = OPTION()
    # option:bit7:是否使用CANFD，为1时使用，bit6：当使用CANFD时是否使用brs
    option.can_option.option = 0 # 不启用CAN FD
    # 帧类型：一般保持为0
    option.can_option.frame_type = 0 # 发送数据帧
    message.messageID = msg_id
    message.dataLeng = len(data)
    message.data = data
    message.option = option
    for i in range(50):
        ret = can_chn.sendMsg(message) # 发送数据
        if ret != RESULT.SUCCESS:
            print('sendMsg', ret)
            return
        # 每次发送间隔1ms
        time.sleep(1e-6)
    
    # 等待接收线程接受完数据
    time.sleep(1)
    stop_flag.set() # 设置发送完标志，结束接收线程
 
'''
 * @brief open_and_configure_canchannel 实例化并使能CAN端口，启用端口接收功能，函数调用成功实例对象存储在列表中，通过返回第二个返回值进行返回
 * @param name_list 通道名称列表
 * @return 成功返回0，失败返回其他
'''
def open_and_configure_canchannel(name_list: list):
    chn_list = [] # 实例化后的通道存储在这个列表当中
    buffer_size = 2000 # CAN1通道可缓存2000帧消息
    for chn_name in name_list:
        # 实例化通道
        can_chn = SDev_CAN(chn_name, buffer_size)
        chn_list.append(can_chn)
        # 打开CAN通道，同时使能通道接收功能
        ret = can_chn.open()
        if ret != RESULT.SUCCESS:
            print('open', ret)
            return ret, []
        
        # 设定是否启用CAN FD和BRS.设备出厂时默认启动CANFD和BRS
        enable_canfd = True # 启用CAN FD功能
        enable_canfd_brs = True # 启用可变波特率功能
        ret = can_chn.setCanfdOption(enable_canfd, enable_canfd_brs) # 使能CAN1 CANFD功能，启用数据域可变波特率
        if ret != RESULT.SUCCESS:
            print('setCanfdOption', ret)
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
        # 也可使用BusSimulyzer设置采样点,如采样点设置错误可能会无法通信或者通信不稳定
        # 如默认值不符合需求，到BusSimulyzer->Hardware Setting->CAN Settings获取相应参数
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
        ret = can_chn.setCanSamplePoint(sample_point, usercustom_samplepoint, is_datafield) # 2.设置总线仲裁段波特率和采样点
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
        ret = can_chn.setCanSamplePoint(sample_point, usercustom_samplepoint, is_datafield) # 2.设置总线数据段波特率和采样点
        if ret != RESULT.SUCCESS:
            print('setCanSamplePoint', ret)
            return ret, []
    return RESULT.SUCCESS, chn_list
'''
 * @brief exit_demo 退出应用
 * @param chn_list CAN通道名称
'''
def exit_demo(chn_list: list):
    for can_chn in chn_list:
        ret = can_chn.close() # 关闭通道
        print('close', ret)
    ret = SDev_Global.LibExit() # 清楚连接、结束后台线程等
    print('LibExit', ret)
 
def start_recvbyhandle(chn_list: list):
    def recv_task():
        # 1.创建接收句柄
        handle = c_void_p() # 初始化句柄，对应C++中的void*
        maxbuffer = 1000 # 缓冲区大小
        ret = SDev_Global.createRecvHandle(handle, maxbuffer)
        if ret != RESULT.SUCCESS:
            print('createRecvHandle', ret)
            return
        for canchn in chn_list:
            ret = SDev_Global.bindChnToHandle(handle, canchn.getChannelName())
            if ret != RESULT.SUCCESS:
                print('bindChnToHandle', ret)
                return
        recvmsg_list = [] # 存储接收到的消息，元素是RxDataMessage类型
        max_waittime = 2000 # 接收消息最长等待时间为2000ms，若为0则默认为10ms
        while True:
            if stop_flag.is_set():
                break
            ret = SDev_Global.recvMsgByHandle(handle, recvmsg_list, max_waittime)
            if ret == RESULT.NO_MESSAGE_RECIEVED:
                continue
            if ret != RESULT.SUCCESS:
                print('recvMsgByHandle', ret)
                return
            # 打印接受到的消息
            for recvmsg in recvmsg_list:
                print(f'handle receive message, chn: {bytes(recvmsg.chnname).decode()}, data: {bytes(recvmsg.data[:recvmsg.dataLeng])}')
    return threading.Thread(target=recv_task)
    
def start_recvbychn(canchn: SDev_CAN):
    def recvbychn():
        max_waittime = 0 # 最大等待时间，0默认为10ms
        while True:
            if stop_flag.is_set(): # 一直循环接收，直到标志位被置位
                break
            rxmsg_list = [] # 用于存储接收到的帧，元素为RxDataMessage
            # max_waittime: 如果接收缓冲区没数据，最长等待的时间
            ret = canchn.recvMsg(rxmsg_list, 100, max_waittime)
            if ret == RESULT.NO_MESSAGE_RECIEVED:
                continue # 未接受到消息则继续循环，使用枚举
            if ret != RESULT.SUCCESS:
                print('recvMsg', ret)
                return
            for rxmsg in rxmsg_list:
                print(f'channel receive message : {bytes(rxmsg.data[rxmsg.dataLeng])}')
    return threading.Thread(target=recvbychn)

def start_sendthread(canchn: SDev_CAN):
    return threading.Thread(target=send_data, args=(canchn, ))
    
'''
 * 1.展示发送CAN消息，并使用通道名或者句柄方式接收消息。使用一个句柄可以同时接收多个通道的消息，
  用户可以根据实际需求选择使用哪种方式。
'''
def main():
    # 2.初始化库并启动驱动程序
    ret = SDev_Global.LibInitAndStartSDeviceManager()
    if ret != RESULT.SUCCESS:
        print('启动SDeviceManager失败，请检查路径是否有误')
        return 1
    # 3.打开CAN1 CAN2两个通道,并设置通信参数
    # 假设有CAN1和CAN2两个通道名
    can1_name = 'CAN1'
    can2_name = 'CAN2'
    name_list = [can1_name, can2_name]
    recvthread = threading.Thread()
    sendthread = threading.Thread()
    ret, chn_list = open_and_configure_canchannel(name_list)
    if ret != RESULT.SUCCESS:
        print('打开端口失败，请检查端口是否存在')
        exit_demo(chn_list)
        return 2
    if recv_byhandle: # 使用变量控制是否使用端口接收消息
        recvthread = start_recvbyhandle(chn_list)
    else:
        # 开始接收CAN2上的数据
        recvthread = start_recvbychn(chn_list[1])
        # 如果有需要，用户还可以创建一个线程接收CAN1上的数据
        can1recvthread = start_recvbychn(chn_list[0])
    sendthread = start_sendthread(chn_list[0])
    sendthread.start()
    recvthread.start()
    # 等待发送和接收完毕
    sendthread.join()
    recvthread.join()

    # 10.关闭 CAN1、CAN2，退出库
    exit_demo(chn_list)
    exit(0)
    
# 定义程序入口
if __name__ == "__main__":
    # 调用主函数，启动程序
    main()