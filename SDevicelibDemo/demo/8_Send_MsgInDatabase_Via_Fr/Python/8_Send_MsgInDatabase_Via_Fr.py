import sys
import os
from pathlib import Path
current_dir = os.path.dirname(os.path.abspath(__file__))
current_dir_path = Path(current_dir)
module_dir = current_dir_path.parent.parent.parent
print(str(module_dir))
sys.path.append(str(module_dir))
sys.path.append(str(module_dir) + "/" + "PythonLib")

# ==============================================================================
# Demo功能说明：
# 1. 演示如何使用Wizbus SDK发送数据库中定义的FlexRay消息和自定义FlexRay消息
# 2. 初始化SDK库并启动底层驱动程序
# 3. 使能FlexRay的fr1通道
# 4. 为fr1通道加载FlexRay数据库（如FIBEX/DBC文件）
# 5. 配置FlexRay网络的主机节点与从机节点
# 6. 启动消息接收线程，用于监听和处理接收到的FlexRay消息
# 7. 启动消息发送线程，循环发送自定义消息和数据库中定义的标准消息
# 8. 消息发送完成后，终止发送线程和接收线程
# 9. 关闭FlexRay端口，释放资源并退出SDK库
#
# 运行条件：
# 1. 需连接鼎煜汽车Wizbus硬件盒子，且iEngine软件已启动
# 2. 硬件需支持fr1通道（推荐使用支持自组网的5282型号盒子）
# 3. Python环境需满足：匹配SDK架构（64位系统建议使用64位Python）
# ==============================================================================

from PythonLib.WizbusGlobal import *
from PythonLib.WizbusFlexray import *

import threading
import time

g_sendFinished = threading.Event() # 用于结束接收线程

'''
 * @brief changeFrameAllSignals 修改某一帧消息中的所有信号值
 * @param channelName FR通道名
 * @param frameName 帧名称
 * @return 0=成功，其他=失败
'''
def change_frame_allsignals(fxr_chn: WizbusFR, frame_name: str):
    signal_list = []
    ret = fxr_chn.getFrSignalsInFrame(frame_name, signal_list)
    if ret != RESULT.SUCCESS:
        print('getFrSignalsInFrame', ret)
        return ret
    if signal_list.count() > 0:
        new_rawvalue = 1
        for signal in signal_list:
            print(signal, '++++++++++++++++++++++++++++++++++++++++')
            ret = fxr_chn.changeFrSignalRawValue(frame_name, signal, new_rawvalue)
            if ret != RESULT.SUCCESS:
                print(signal, ':', ret)
    return RESULT.SUCCESS

'''
 * @brief printFrameAllSignalsRawValue 打印某一帧消息里所有信号的原始值
 * @param channelName FR通道名
 * @param frameName 帧名称
 * @return 0=成功，其他=失败
'''
def print_frame_all_signals_rawvalue(channel: WizbusFR, frame_name: str):
    signal_names = []
    ret = channel.getFrSignalsInFrame(frame_name, signal_names)
    if ret != RESULT.SUCCESS:
        print('getFrSignalsInFrame', ret)
        return ret
    if signal_names.count() > 0:
        signal_rawvalue = c_uint64(0)
        for signal_name in signal_names:
            ret = channel.getFrSignalRawValue(frame_name, signal_name, signal_rawvalue)
            if ret != RESULT.SUCCESS:
                print('getFrSignalRawValue', ret)
                continue
            print(signal_name, ':', signal_rawvalue)
    return RESULT.SUCCESS

'''
 * @brief sendData 发送消息线程,发送20帧自定义消息和数据库中的消息
 * @param channelName 通道名称
'''
def send_data(fxr_channel: WizbusFR):
    option = 1 # bit0标记是否是启动帧
    slot_id = 0x13
    offset = 4 # base cycle
    repetition = 16
    data = b'\x11\x12\x13\x14'
    # 发送数据库中的消息
    frame_name = 'CemBackBoneFr02' # 数据库中消息名称
    sendcold_startframe = True
    ret = fxr_channel.sendFrFrameOnce(frame_name)
    if ret == RESULT.SUCCESS:
        time.sleep(0.05) # 线程休眠50毫秒
        print('-----------------------------------------')
        change_frame_allsignals(fxr_channel, frame_name)
        time.sleep(0.05) # 线程休眠50毫秒
        ret = fxr_channel.sendFrFrameOnce(frame_name)
        if ret != RESULT.SUCCESS:
            print('sendFrFrameOnce', ret)
    else:
        print('sendFrFrameOnce', ret)
    
    g_sendFinished.set()
    
'''
 * @brief recvData 接收消息线程（单个通道接收消息）
 * @param channelName 通道名称
'''
def recv_data(fxr_chn: WizbusFR):
    flag = c_uint8(0)
    id = c_uint16(0)
    offset = c_uint8(0)
    repetition = c_uint8(0)
    cycle_count = c_uint8(0)
    data = bytearray(b'')
    time_stamp = c_uint64(0)
    error_code = c_uint16(0)
    msg_name = bytearray(b'') # 接收到的消息在数据库中的名称
    maw_waittime = 1000 # 接收消息时最长的等待时间
    while True:
        # 主动接收消息
        ret = fxr_chn.recvFrMsg(flag, id, offset, repetition, cycle_count, data, time_stamp, error_code, msg_name, maw_waittime)
        print('@@@@@@ret:', ret)
        if ret == RESULT.NO_MESSAGE_RECIEVED:
            if g_sendFinished.is_set():
                break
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
    frchn = WizbusFR(channel_name, buffer_size)
    # 打开通道fr1
    ret = frchn.open()
    if ret != RESULT.SUCCESS:
        print('open', ret)
        return ret, None
    # 4.fr1通道加载数据库
    # 实际运行时需要替换路径，数据库在样例路径下
    dllpath_buffer = bytearray(b'')
    ret = WizbusGlobal.get_dll_path(dllpath_buffer)
    if ret != RESULT.SUCCESS:
        print('get_dll_path', ret)
        return ret, None
    
    fibex_path = dllpath_buffer.decode() + '\\..\\..\\..\\demodatabase\\FlexRayDataBase.xml'
    ret = frchn.loadFibexFile(fibex_path)
    if ret != RESULT.SUCCESS:
        print('loadFibexFile', ret)
        return ret, None
    # 5.设置主机节点和从机节点
    ecuname_list = []
    ret = frchn.getFibexEcuList(ecuname_list)
    if ret != RESULT.SUCCESS:
        print('getFibexEcuList', ret)
        return ret, None
    print('ecusNames: ', ecuname_list)
    ecuname0 = 'CEM'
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
    return RESULT.SUCCESS

def exit_demo(fxr_chn: WizbusFR):
    if fxr_chn is not None:
        ret = fxr_chn.close()
        print('close', ret)
    ret = WizbusGlobal.LibExit()
    print('LibExit', ret)
    
def transmission_frdb_message(frchn: WizbusFR):
    # 启用根据该FLEXRAY通道名接收数据功能
    ret = frchn.setRecieveEanbled()
    if ret != RESULT.SUCCESS:
        print('setRecieveEanbled', ret)
        return
    # 6.启动接收线程
    # 启用读写线程进行消息的收发
    recv_thread = threading.Thread(target=recv_data, args=(frchn, ))
    recv_thread.start()
    # 7.启动发送线程发送自定义消息和数据库中的消息
    send_thread = threading.Thread(target=send_data, args=(frchn, ))
    send_thread.start()
    # 8.发送完成后结束线程
    recv_thread.join()
    send_thread.join()
    
# 1.展示使用SDeviceLib发送数据中和自定义的FlexRay消息  
def main():
    # 2.初始化库并启动驱动程序
    ret = WizbusGlobal.LibInitAndStartIEngineAsWinService()
    if ret != RESULT.SUCCESS:
        print('启动SDeviceManager失败，请检查路径是否有误')
        return 1
    fr1_name = 'fr1' # 假设有fr1通道名
    # 配置通道
    ret, fr1_chn = open_and_configure_frchannel(fr1_name)
    if ret != RESULT.SUCCESS:
        print('open_and_configure_frchannel', ret)
        exit_demo(None)
        return 2
    # 收发数据
    transmission_frdb_message(fr1_chn)
    # 9.关闭端口，退出库
    exit_demo(fr1_chn)
    return 0