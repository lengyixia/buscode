import sys
import os
from pathlib import Path
current_dir = os.path.dirname(os.path.abspath(__file__))
current_dir_path = Path(current_dir)
module_dir = current_dir_path.parent.parent.parent
print(str(module_dir))
sys.path.append(str(module_dir))
sys.path.append(str(module_dir) + "/" + "SDK")

# Demo功能说明：
# 1. 演示如何使用SDeviceLib发送数据库中定义的FlexRay消息和自定义FlexRay消息
# 2. 初始化SDK库并启动底层驱动程序
# 3. 使能FlexRay的fr1通道
# 4. 为fr1通道加载FlexRay数据库（如FIBEX文件）
# 5. 配置FlexRay网络的主机节点与从机节点
# 6. 启动消息接收线程，用于监听和处理接收到的FlexRay消息
# 7. 启动消息发送线程，循环发送自定义消息和数据库中定义的标准消息
# 8. 消息发送完成后，终止发送线程和接收线程
# 9. 关闭FlexRay端口，释放资源并退出SDK库
#
# 运行条件：
# 1. 需连接鼎煜汽车Wizbus硬件盒子，且SDeviceManager软件已启动
# 2. 硬件需支持fr1通道（推荐使用支持自组网的5282型号盒子）
# 3. Python环境需满足：Python 3.x

from SDK.PythonLib.SDev_Flexray import *

import threading
import time

g_demofinished = threading.Event() # 用于结束接收线程

'''
 * @brief change_frame_allsignals 修改某一帧消息中的所有信号值
 * @param fxr_chn SDev_FR实例对象
 * @param frameName 帧名称
 * @return 0=成功，其他=失败
'''
def change_frame_allsignals(fxr_chn: SDev_FR, frame_name: str):
    signal_list = [] # 该列表用于存储获取到的所有信号名称
    ret = fxr_chn.getFrSignalsInFrame(frame_name, signal_list)
    if ret != RESULT.SUCCESS:
        print('getFrSignalsInFrame', ret)
        return ret
    if len(signal_list) > 0:
        new_rawvalue = 1
        for signal in signal_list:
            print(signal, '++++++++++++++++++++++++++++++++++++++++')
            ret = fxr_chn.changeFrSignalRawValue(frame_name, signal, new_rawvalue)
            if ret != RESULT.SUCCESS:
                print(signal, ':', ret)
    return RESULT.SUCCESS

'''
 * @brief print_frame_all_signals_rawvalue 打印某一帧消息里所有信号的原始值
 * @param channel SDev_FR实例对象
 * @param frame_name 帧名称
 * @return 0=成功，其他=失败
'''
def print_frame_all_signals_rawvalue(channel: SDev_FR, frame_name: str):
    signal_names = [] # 该列表用于存储获取到的所有信号名称
    ret = channel.getFrSignalsInFrame(frame_name, signal_names)
    if ret != RESULT.SUCCESS:
        print('frame_name', frame_name)
        print('getFrSignalsInFrame', ret)
        return ret
    if len(signal_names) > 0:
        signal_rawvalue = c_uint64(0)
        for signal_name in signal_names:
            ret = channel.getFrSignalRawValue(frame_name, signal_name, signal_rawvalue)
            if ret != RESULT.SUCCESS:
                print('getFrSignalRawValue', ret)
                continue
            print(signal_name, ':', signal_rawvalue.value)
    return RESULT.SUCCESS

'''
 * @brief recv_data 接收消息线程（单个通道接收消息）
 * @param fxr_chn SDev_FR实例对象
'''
def recv_data(fxr_chn: SDev_FR):
    # 此处演示通过通道实例对象接收FR数据，当有多个通道时，也可以通过handle接收多个通道的数据
    flag = c_uint8(0) # bit0: 为1表示发送，为0表示接收
    id = c_uint16(0)
    offset = c_uint8(0)
    repetition = c_uint8(0)
    cycle_count = c_uint8(0)
    data = bytearray(b'') # 接收数据的缓冲区
    time_stamp = c_uint64(0) # 接收到消息时的时间戳
    error_code = c_uint16(0) # 如果发生错误则用于传出错误码，可转为TagErrorCode看错误码名称
    msg_name = bytearray(b'') # 接收到的消息在数据库中的名称
    maw_waittime = 1000 # 接收消息时最长的等待时间
    while True:
        if g_demofinished.is_set(): # 如果已经发送完成，结束接收
            break
        # 主动接收消息
        ret = fxr_chn.recvFrMsg(flag, id, offset, repetition, cycle_count, data, time_stamp, error_code, msg_name, maw_waittime)
        if ret == RESULT.NO_MESSAGE_RECIEVED:
            continue # 未收到消息，则继续循环接收
        if ret != RESULT.SUCCESS:
            print('recvFrMsg', ret)
            break # 如果接收发生错误，结束接收
        print_frame_all_signals_rawvalue(fxr_chn, msg_name.decode())
        
'''

'''
def open_and_configure_frchannel(channel_name: str):
    buffer_size = 1000 # 通道可缓存1000帧消息
    # 实例化通道fr1
    frchn = SDev_FR(channel_name, buffer_size)
    # 打开通道fr1,并使能通道接收功能
    ret = frchn.open()
    if ret != RESULT.SUCCESS:
        print('open', ret)
        return ret, None
    # 通道加载数据库
    # 实际运行时需要替换路径，数据库在样例路径下
    dllpath_buffer = bytearray(b'')
    ret = SDev_Global.getLibPath(dllpath_buffer)
    if ret != RESULT.SUCCESS:
        print('getLibPath', ret)
        return ret, None
    
    fibex_path = dllpath_buffer.decode() + '\..\..\..\demodatabase\FlexRayDataBase.xml' # 使用SDeviceLib.dll路径获取数据库路径
    print('fibex_path', fibex_path)
    ret = frchn.loadFibexFile(fibex_path) # 加载数据库
    if ret != RESULT.SUCCESS:
        print('loadFibexFile', ret)
        return ret, None
    
    # 设置主机节点和从机节点参数
    ecuname_list = []
    ret = frchn.getFibexEcuList(ecuname_list)
    if ret != RESULT.SUCCESS:
        print('getFibexEcuList', ret)
        return ret, None
    print('ecusNames: ', ecuname_list) # 向控制台打印ECU名称
    ecuname0 = 'CEM' # 假设解析出的数据库节点中有CEM和VGM两个冷启动节点
    ecuname1 = 'VGM'
    setto_masternode = 0 # 0：设定主机参数，1：设定从机参数
    # 设定主从节点，唤醒flexray通道
    ret = frchn.setFrProtocolPara(ecuname0, setto_masternode)
    if ret != RESULT.SUCCESS:
        print('setFrProtocolPara', ret)
        return ret, None
    setto_slavenode = 1 # 0：设定主机参数，1：设定从机参数
    ret = frchn.setFrProtocolPara(ecuname1, setto_slavenode)
    if ret != RESULT.SUCCESS:
        print('setFrProtocolPara', ret)
        return ret, None
    frame_list = []
    only_output_frame = True # 只获取发送帧名
    ret = frchn.getAllFrFrameNamesInEcu(ecuname1, frame_list, only_output_frame)
    if ret != RESULT.SUCCESS:
        print('getAllFrFrameNamesInEcu', ret)
        return ret, None
    print('frame:', frame_list)
    return RESULT.SUCCESS, frchn
'''
 * @brief exit_demo 退出应用
 * @param fxr_chn SDev_FR实例对象
'''
def exit_demo(fxr_chn: SDev_FR):
    if fxr_chn is not None:
        ret = fxr_chn.close()
        print('close', ret)
    ret = SDev_Global.LibExit()
    print('LibExit', ret)
    
def transmission_frdb_message(frchn: SDev_FR, framename: str):
    # 修改帧中信号值
    ret = change_frame_allsignals(frchn, framename)
    # 开始发送此帧数据，Fr设备会根据帧参数（slotid，base，repetition）周期性的发送此帧数据
    ret = frchn.startSendFrFrame(framename, 0)
    print('startSendFrFrame', ret)
    # 如果用户只想发送一次消息，调用下面的函数
    ret = frchn.sendFrFrameOnce(framename, 0)
    print('sendFrFrameOnce', ret)
    
def start_recvfrmsg_thread(frchn: SDev_FR):
    def recvfrmsg():
        recv_data(frchn)
    return threading.Thread(target=recvfrmsg)

      
def main():
    # 1.初始化库并启动驱动程序
    ret = SDev_Global.LibInitAndStartSDeviceManager()
    if ret != RESULT.SUCCESS:
        print('启动SDeviceManager失败，请检查路径是否有误')
        return 1
    fr1_name = 'fr1' # 假设有fr1通道名
    # 2.打开通道，打开数据库并根据数据库中的参数配置通道
    # 数据库可以是xml文件或 arxml文件，
    # 当使用arxml文件时，可能缺少一些必要的参数，导致fr配置失败，此时可以使用我司的仿真软件配置
    ret, fr1_chn = open_and_configure_frchannel(fr1_name)
    if ret != RESULT.SUCCESS:
        print('open_and_configure_frchannel', ret)
        exit_demo(None)
        return 2
    # 3.启动线程接收fr数据
    recvfrmsg_thread = start_recvfrmsg_thread(fr1_chn)
    recvfrmsg_thread.start()
    # 4.修改数据库中信号值，并发送数据库中的消息。最多支持同时发送127条FR消息。
    framename = 'CemBackBoneFr02' # 数据库中消息名称
    transmission_frdb_message(fr1_chn, framename)
    framename = 'CemBackBoneFr03' # 数据库中消息名称
    transmission_frdb_message(fr1_chn, framename)
    framename = 'CemBackBoneFr04' # 数据库中消息名称
    transmission_frdb_message(fr1_chn, framename)
    framename = 'CemBackBoneFr05' # 数据库中消息名称
    transmission_frdb_message(fr1_chn, framename)
    framename = 'CemBackBoneFr06' # 数据库中消息名称
    transmission_frdb_message(fr1_chn, framename)
    framename = 'CemBackBoneFr07' # 数据库中消息名称
    transmission_frdb_message(fr1_chn, framename)
    
    print('---------------------------------------------------------------------------------------------------------------------------------')
    # 等待用户按下q按键结束程序
    while True:
        user_input = input().strip()  # 阻塞等待用户输入
        print('user_input', user_input.encode())
        if user_input.lower() == 'q':
           break
    g_demofinished.set()
    recvfrmsg_thread.join()
    # 5.停止发送FR MSG
    fr1_chn.delAllFrTimeTriggerMsg()
    # 6.关闭端口，退出库
    exit_demo(fr1_chn)
    return 0

main()