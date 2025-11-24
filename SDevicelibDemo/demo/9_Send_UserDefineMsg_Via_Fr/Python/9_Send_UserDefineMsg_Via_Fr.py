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
Demo功能：
1. 展示使用SDeviceLib发送自定义的FlexRay消息
2. 初始化库并启动驱动程序
3. 使能通道fr1
4. 启动接收线程
5. 启动发送线程发送自定义消息
6. 发送完成后结束线程
7. 关闭端口，退出库

运行条件：
1. 连接上鼎煜汽车仿真设备并打开SDeviceManager
2. 有可用的fr1通道（需能自组网的5282盒子）
3. 运行环境：Python 3.x（需安装对应依赖库）
"""

from PythonLib.SDev_Flexray import *
import threading
import time

g_sendfinished = threading.Event() # 用于结束接收线程

'''
 * @brief send_data 发送消息线程,发送20帧自定义消息和数据库中的消息
 * @param fr_chn SDev_FR实例对象
'''
def send_data(fr_chn: SDev_FR):
    option = 1 # bit0标记是否是启动帧
    slotid = 0x13
    offset = 4 # base cycle
    repetition = 16
    data = b'\x11\x12\x13\x14'
    # 发送自定义消息
    for i in range(20):
        ret = fr_chn.sendFrMsg(option, slotid, offset, repetition, data)
        if ret != RESULT.SUCCESS:
            print('sendFrMsg', ret)
            break # 如果发送发生错误，结束发送自定义帧
        time.sleep(0.1) # 每发送完一帧休眠100毫秒
    time.sleep(2) # 线程休眠两秒
    g_sendfinished.set()
    
'''
 * @brief recv_data 接收消息线程（单个通道接收消息）
 * @param fxr_chn SDev_FR实例对象
'''
def recv_data(fxr_chn: SDev_FR):
    flag = c_uint8(0) # bit0: 为1表示发送，为0表示接收
    id = c_uint16(0)
    offset = c_uint8(0)
    repetition = c_uint8(0)
    cycle_count = c_uint8(0)
    data = bytearray(b'') # 接收数据的缓冲区
    time_stamp = c_uint64(0) # 接收到消息时的时间戳
    error_code = c_uint16(0) # 如果发生错误，则用于传出错误码
    msg_name = bytearray(b'') # 接收到的消息在数据库中的名称
    max_waittime = 1000 # 接收消息时最长的等待时间
    while True:
        # 主动接收消息
        ret = fxr_chn.recvFrMsg(flag, id, offset, repetition, cycle_count, data, time_stamp, error_code, msg_name, max_waittime)
        if ret == RESULT.NO_MESSAGE_RECIEVED:
            global g_sendfinished
            if g_sendfinished.is_set(): # 如果已经发送完成，结束接收
                break
            continue # 未收到消息，则继续循环接收
        if ret != RESULT.SUCCESS:
            print('recvFrMsg', ret)
            break # 如果接收发生错误，结束接收
        # 打印接收到的消息
        print('recv message:', data.hex())

'''
 * @brief open_frchannel 配置
 * @param channel_name 通道名称
 * @return result 见RESULT定义，frchn: SDev_FR
'''
def open_frchannel(channel_name: str):
    buffer_size = 1000 # 通道可缓存1000帧消息
    # 实例化"fr1"通道
    frchn = SDev_FR(channel_name, buffer_size)
    ret = frchn.open()
    if ret != RESULT.SUCCESS:
        print('open', ret)
        return ret, None
    return RESULT.SUCCESS, frchn

'''
 * @brief exit_demo 退出应用
 * @param frchn SDev_FR实例对象
'''
def exit_demo(frchn: SDev_FR):
    if frchn is None:
        ret = frchn.close() # 关闭通道
        print('close', ret)
    ret = SDev_Global.LibExit() # 清除连接、结束后台线程
    print('LibExit', ret)

def transmission_frdb_message(frchn: SDev_FR):
    # 4.启动接收线程
    # 启用读写线程进行消息的收发
    recv_thread = threading.Thread(target=recv_data, args=frchn)
    # 5.启动发送线程发送自定义消息
    send_thread = threading.Thread(target=send_data, args=frchn)
    # 6.发送完成后结束线程
    recv_thread.join()
    send_thread.join()

# 1.展示使用SDeviceLib发送自定义的FlexRay消息
def main():
    # 2.初始化库并启动驱动程序
    ret = SDev_Global.LibInitAndStartIEngineAsWinService()
    if ret != RESULT.SUCCESS:
        print('启动SDeviceManager失败，请检查路径是否有误')
        return 1
    fr1_name = 'fr1' # 假设有fr1通道名
    # 3.使能通道fr1
    ret, fr1_chn = open_frchannel(fr1_name)
    if ret != RESULT.SUCCESS:
        print('open_frchannel', ret)
        exit_demo(None)
        return 2
    # 收发数据
    transmission_frdb_message(fr1_chn)
    # 7.关闭端口，退出库
    exit_demo(fr1_chn)
    return 0