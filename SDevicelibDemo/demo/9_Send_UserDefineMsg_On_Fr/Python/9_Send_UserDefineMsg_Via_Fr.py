import sys
import os
from pathlib import Path
current_dir = os.path.dirname(os.path.abspath(__file__))
current_dir_path = Path(current_dir)
module_dir = current_dir_path.parent.parent.parent
print(str(module_dir))
sys.path.append(str(module_dir))
sys.path.append(str(module_dir) + "/" + "SDK")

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

from SDK.PythonLib.SDev_Flexray import *
import threading
import time

g_demofinished = threading.Event() # 用于结束接收线程

'''
 * @brief send_data 发送消息线程,发送20帧自定义消息和数据库中的消息
 * @param fr_chn SDev_FR实例对象
'''
def send_data(fr_chn: SDev_FR, slotid: c_uint16, offset: c_uint8, repetition: c_uint8, data: bytes):
    ret = fr_chn.setFrTimeTriggerMsg(0, slotid, offset, repetition, data)
    print('setFrTimeTriggerMsg', ret)
    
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
        print('asasasa')
        if g_demofinished.is_set():
            break
        # 主动接收消息
        ret = fxr_chn.recvFrMsg(flag, id, offset, repetition, cycle_count, data, time_stamp, error_code, msg_name, max_waittime)
        if ret == RESULT.NO_MESSAGE_RECIEVED:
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
    # 使能fr1通道并打开通道接收功能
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
    
def recvfrmsg_thread(frchn: SDev_FR):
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
    # 2.打开FR通道，不使用数据库时，请在我司的仿真软件中设置FR通信参数，确保5号指示灯灭
    ret, fr1_chn = open_frchannel(fr1_name)
    if ret != RESULT.SUCCESS:
        print('open_frchannel', ret)
        exit_demo(None)
        return 2
    # 3.启动接收线程
    rxthread = recvfrmsg_thread(fr1_chn)
    rxthread.start()
    # 4.发送用户自定义数据
    data = b'\x00\x01\x02\x03\x04\x05\x06\x07\x08\x09\x0a\x0b\x0c\x0d\x0e\x0f\x10\x11\x12\x13\x14\x15\x16\x17\x18\x19\x1a\x1b\x1c\x1d\x1e\x1f'
    # 当发送自定义数据时，请确保熟悉FR通信协议，参数错误可能导致发送失败
    send_data(fr1_chn, 0x10, 0, 16, data)
    send_data(fr1_chn, 0x16, 4, 16, data)
    send_data(fr1_chn, 0x20, 0, 64, data)
    send_data(fr1_chn, 0x30, 1, 2, data)
    # 5.等待用户控制程序结束
    while True:
        user_input = input().strip()  # 阻塞等待用户输入
        print('user_input', user_input.encode())
        if user_input.lower() == 'q':
           break
    g_demofinished.set()
    rxthread.join()
    # 6.停止发送fr消息
    fr1_chn.delAllFrTimeTriggerMsg()
    # 7.关闭端口，退出库
    exit_demo(fr1_chn)
    return 0

main()