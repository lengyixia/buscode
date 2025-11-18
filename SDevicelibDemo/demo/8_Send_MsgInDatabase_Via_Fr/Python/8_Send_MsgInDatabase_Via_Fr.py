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

g_sendFinished = threading.Event()

def change_firstsignal_in_frame(fxr_chn: WizbusFR, frame_name: str):
    signame_list = []
    ret = fxr_chn.getFrSignalsInFrame(frame_name, signame_list)
    if ret != RESULT.SUCCESS:
        print('getFrSignalsInFrame', ret)
        return ret
    if len(signame_list) > 0:
        new_rawvalue = 10
        ret = fxr_chn.changeFrSignalRawValue(frame_name, signame_list[0], new_rawvalue)
        if ret != RESULT.SUCCESS:
            print('changeFrSignalRawValue', ret)
            return ret
        
    return RESULT.SUCCESS

def send_data(fxr_chn: WizbusFR):
    option = 1 # bit0标记是否是启动帧
    slotid = 0x13
    offset = 4 # base cycle
    repetition = 16
    data = b'\x11\x12\x13\x14'
    frame_name = 'CemBackBoneFr02'
    send_coldstartframe = True
    ret = fxr_chn.startSendFrFrame(frame_name)
    if ret == RESULT.SUCCESS:
        time.sleep(1) # 线程休眠两秒
        change_firstsignal_in_frame(fxr_chn, frame_name)
        time.sleep(1) # 线程休眠两秒
        ret = fxr_chn.stopSendFrFrame(frame_name)
        if ret != RESULT.SUCCESS:
            print('stopSendFrFrame', ret)
    else:
        print('startSendFrFrame', ret)
    g_sendFinished.set()
    
def recv_data(fxr_chn: WizbusFR):
    flag = c_uint8(0) # bit0: 为1表示发送，为0表示接收
    id = c_uint16(0)
    offset = c_uint8(0)
    repetition = c_uint8(0)
    cycle_count = c_uint8(0)
    data = bytearray(b'')
    time_stamp = c_uint64(0) # 接收到消息时的时间戳
    error_code = c_uint16(0) # 如果发生错误，则用于传出错误码
    msg_name = bytearray(b'') # 接收到的消息在数据库中的名称
    max_waittime = 1000 # 接收消息时最长的等待时间
    while True:
        # 主动接收消息
        ret = fxr_chn.recvFrMsg(flag, id, offset, repetition, cycle_count, data, time_stamp, error_code, msg_name, max_waittime)