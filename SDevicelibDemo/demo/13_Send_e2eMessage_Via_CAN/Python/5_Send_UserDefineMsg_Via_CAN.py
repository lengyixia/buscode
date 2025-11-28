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

'''
Demo功能:
    1.展示发送数据库中带e2e的CAN消息
    2.初始化库并启动驱动程序
    3.打开CAN1 CAN2两个通道，并设置通信参数
    4.加载数据库到两个通道
    5.通过CAN1发送数据库中的帧，每帧发送两次，第二次发送前修改其中的信号值
    6.卸载通道上加载的数据库
    7.关闭CAN1 CAN2，退出库
运行条件:
    1.连接上鼎煜汽车仿真设备并打开SDeviceManager
    2.有名称为CAN1和CAN2的两个通道，且可互相通信
    3.编译条件：Python3.x
'''
import threading
from SDK.PythonLib.SDev_CAN import *
from SDK.PythonLib.SDev_CalE2e import *

stop_flag = threading.Event() # 线程退出标志位

'''
 * @brief openCanChannel 打开用于诊断的端口并设置总线参数
 * @param channelNames 通道名
 * @return 成功返回0，失败返回其他
'''
def open_canchannel(channel_namelist: list):
    channel_instancelist = []
    buffersize = 2000 # CAN通道接收缓冲区大小为2000帧消息
    for channelname in channel_namelist:
        # 实例化SDev_CAN
        channel_instance = SDev_CAN(channelname, buffersize)
        # 打开CAN通道，设置缓冲区大小，自动使能通道接收功能
        ret = channel_instance.open()
        if ret != RESULT.SUCCESS:
            print('open', ret)
            return ret
        # 设定是否启用CANFD和BRS。设备出场时默认启动CANFD和BRS
        enable_canfd = True # 启用CANFD功能
        enable_canfd_brs = True # 启用可变波特率功能
        ret = channel_instance.setCanfdOption(enable_canfd, enable_canfd_brs) # 使能CAN1 CANFD功能，启用数据域可变波特率
        if ret != RESULT.SUCCESS:
            print('setCanfdOption', ret)
            return ret
        # 设置CAN总线仲裁段波特率,设备出厂时默认值500Kbps，如果波特率与ECU不匹配将导致通信失败可选
        ret = channel_instance.setCanBaudrate(CanBaudrate.BAUDRATE_500000)
        if ret != RESULT.SUCCESS:
            print('setCanBaudrate', ret)
            return ret
        
        # 设置CAN FD数据段波特率，默认2Mbps
        ret = channel_instance.setCanDataBaudrate(CanBaudrate.BAUDRATE_2000000)
        if ret != RESULT.SUCCESS:
            print('setCanDataBaudrate', ret)
            return ret
        
        # 设置采样点的过程为可选，如被诊断ECU和WIZBUS总线已经可正常通信，可跳过这一步，
        # 也可使用BusSimulyzer设置采样点,如采样点设置错误可能会无法通信或者通信不稳定
        # 如默认值不符合需求，到BusSimulyzer->Hardware Setting->CAN Settings获取相应参数
        # 设备出厂时仲裁段默认采样点85%，数据段默认采样点85%

        # 设置仲裁段采样点为80%
        samplepoint = SamplePoint()
        samplepoint.baudrate = CanBaudrate.BAUDRATE_500000 # 1，按自己的需求修改仲裁段波特率和采样点
        samplepoint.sample = 80.0 # 采样点
        samplepoint.pro_seg = 0
        samplepoint.phase_seg1 = 14
        samplepoint.phase_seg2 = 3
        samplepoint.preDivider = 3
        samplepoint.rJumpwidth = 1
        usercustom_samplepoint = True # 使用用户自定义的采样点
        is_datafield = False # 设置仲裁段
        samplepoint.baudrate = CanBaudrate.BAUDRATE_5000000
        ret = channel_instance.setCanSamplePoint(samplepoint, usercustom_samplepoint, is_datafield)
        if ret != RESULT.SUCCESS:
            print('setCanSamplePoint', ret)
            return ret
        # 设置数据段采样点为80%
        is_datafield = True # 设置CANFD数据与采样点
        samplepoint.baudrate = CanBaudrate.BAUDRATE_2000000
        samplepoint.sample = 80.0 # 采样点
        samplepoint.pro_seg = 0
        samplepoint.phase_seg1 = 14
        samplepoint.phase_seg2 = 3
        samplepoint.preDivider = 0
        samplepoint.rJumpwidth = 1
        ret = channel_instance.setCanSamplePoint(samplepoint, usercustom_samplepoint, is_datafield)
        if ret != RESULT.SUCCESS:
            print('setCanSamplePoint', ret)
            return ret
    return RESULT.SUCCESS

'''
 * @brief exitDemo 退出应用
 * @param channelNames CAN通道名称
'''
def exit_demo(channel_instancelist: list):
    for channelinstance in channel_instancelist:
        ret = channelinstance.close() # 关闭通道
        print('close', ret)
    ret = SDev_Global.LibExit() # 清除连接、结束后台线程等
    print('LibExit', ret)
    
'''
 * @brief unloadDbc 卸载已经加载的数据库
 * @param channel1 被卸载通道1名称
 * @param channel2 被卸载通道2名称
'''
def unload_dbc(channel_instancelist: list[SDev_CAN]):
    for channelinstance in channel_instancelist:
        ret = channelinstance.unloadDbcFile()
        print('unloadDbcFile', ret)
        
