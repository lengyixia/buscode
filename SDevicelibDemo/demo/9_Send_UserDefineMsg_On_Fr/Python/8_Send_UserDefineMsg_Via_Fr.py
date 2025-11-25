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
# 1. 展示如何使用Wizbus SDK发送数据库中定义的FlexRay消息和自定义FlexRay消息
# 2. 初始化SDK库并启动底层驱动程序
# 3. 使能FlexRay的fr1通道
# 4. 为fr1通道加载FlexRay数据库（如FIBEX或DBC文件）
# 5. 配置FlexRay网络的主机节点和从机节点
# 6. 启动消息接收线程，用于监听并处理接收到的FlexRay消息
# 7. 启动消息发送线程，循环发送自定义消息和数据库中定义的标准消息
# 8. 消息发送完成后，停止发送线程和接收线程
# 9. 关闭FlexRay端口，释放资源并退出SDK库
#
# 运行条件：
# 1. 需连接鼎煜汽车Wizbus硬件盒子，并确保iEngine软件已启动
# 2. 硬件需支持fr1通道（推荐使用支持自组网的5282型号盒子）
# 3. Python环境需匹配SDK架构（64位系统建议使用64位Python）
# ==============================================================================

from PythonLib.WizbusGlobal import *
from PythonLib.WizbusFlexray import *
import threading
import time

# 创建一个事件对象，用于标记发送是否完成（初始为未完成）
# 相当于 C++ 中的 atomic<bool> g_sendFinished{false};
g_send_finished = threading.Event()

def send_data(fxr_chn: WizbusFR):
    option = c_uint8(1) # bit0标记是否是启动帧
    slot_id = 0x13
    offset = c_uint8(4) # base cycle
    resptition = c_uint8(16)
    data = b'\x11\x12\x13\x14'
    # 发送自定义消息
    for i in range(10):
        ret = fxr_chn.sendFrMsg(slot_id, offset, resptition, data)
        if ret != RESULT.SUCCESS:
            print('sendFrMsg', ret)
            break # 如果发送发生错误，结束发送自定义帧
        time.sleep(0.1) # 每发送完一帧休眠100毫秒
    # 发送数据库中的消息
    frame_name = 'CemBackBoneFr02' # 数据库中消息名称
    send_coldstartframe = True
    ret = fxr_chn.startSendFrFrame(frame_name, send_coldstartframe)
    if ret == RESULT.SUCCESS:
        time.sleep(2)
        ret = fxr_chn.stopSendFrFrame(frame_name) # 发送冷启动帧
        if ret != RESULT.SUCCESS:
            print('stopSendFrFrame', ret)
    else:
        print('startSendFrFrame')
    g_send_finished.set()

def recv_data(fxr_chn: WizbusFR):
    flag = c_uint8(0) # bit0: 为1表示发送，为0表示接收
    id = c_uint16(0)
    offset = c_uint8(0)
    repetition = c_uint8(0)
    cycle_count = c_uint8(0)
    data = bytearray(b'') # 接收数据的缓冲区
    timeStamp = c_uint64(0) # 接收到消息时的时间戳
    error_code = c_uint16(0) # 如果发生错误，则用于传出错误码
    msg_name = bytearray(b'') # 接收到的消息在数据库中的名称
    max_waittime = c_uint32(1000) # 接收消息时最长的等待时间
    while True:
        # 主动接收消息
        ret = fxr_chn.recvFrMsg(flag, id, offset, repetition, cycle_count, data, timeStamp, error_code, msg_name, max_waittime)
        if ret == RESULT.NO_MESSAGE_RECIEVED:
            if g_send_finished.is_set(): # 如果已经发送完成，结束接收
                break
            continue # 未收到消息，则继续循环接收
        if ret != RESULT.SUCCESS:
            print('recvFrMsg', ret)
            break
        # 打印接收到的消息
        print('recv message:', data)
        
def open_and_configure_frchannel(channel_name: str):
    # 3.实例化并使能通道fr1
    buffer_size = 1000 # 通道可缓存1000帧消息
    fr_chn = WizbusFR(channel_name, buffer_size)
    ret = fr_chn.open()
    if ret != RESULT.SUCCESS:
        print('open', ret)
        return ret, fr_chn
    
    # 4.fr1通道加载数据库
    # 实际运行时需要替换路径，数据库在样例路径下
    dll_path_buffer = bytearray(b'')
    ret = WizbusGlobal.get_dll_path(dll_path_buffer)
    if ret != RESULT.SUCCESS:
        print('get_dll_path', ret)
        return ret, fr_chn
    fibexPath = str(dll_path_buffer) + '\\..\\db\\FlexRayDataBase.xml'
    ret = fr_chn.loadFibexFile(fibexPath)
    if ret != RESULT.SUCCESS:
        print('loadFibexFile', ret)
        return ret, fr_chn
    # 5.设置主机节点和从机节点
    ecusname_buffer = []
    ret = fr_chn.getFibexEcuList(ecusname_buffer) # 获取数据库中的ECU名称
    if ret != RESULT.SUCCESS:
        print('getFibexEcuList', ret)
        return ret, fr_chn
    
    print('ecusname_buffer') # 向控制台打印ECU名称
    ecu_name0 = 'CEM' # 假设解析出的数据库节点中有CEM和VGM两个冷启动节点
    ecu_name1 = 'VGM'
    
    setto_masternode = 0 # 0：设定主机参数，1：设定从机参数
    # 设定主从节点，唤醒flexray通道
    ret = fr_chn.setFrProtocolPara(ecu_name0, setto_masternode)
    if ret != RESULT.SUCCESS:
        print('setFrProtocolPara', ret)
        return ret, fr_chn
    
    setto_slavenode = 1 # 0：设定主机参数，1：设定从机参数
    ret = fr_chn.setFrProtocolPara(ecu_name1, setto_slavenode)
    if ret != RESULT.SUCCESS:
        print('setFrProtocolPara', ret)
        return ret, fr_chn
    frames_buffer = []
    only_output_frame = True  # 只获取发送帧名
    ret = fr_chn.getAllFrFrameNamesInEcu(ecu_name0, frames_buffer, only_output_frame)
    if ret != RESULT.SUCCESS:
        print('getAllFrFrameNamesInEcu', ret)
        return ret, fr_chn
    print(frames_buffer)
    return ret, fr_chn

def exit_demo(fxr_chn: WizbusFR):
    ret = fxr_chn.close()
    print('close', ret)
    ret = WizbusGlobal.LibExit()
    print('LibExit', ret)
    
def transmission_frdb_message(fxr_chn: WizbusFR):
    enable_receive = True
    ret = fxr_chn.setRecieveEanbled() # 启用根据该FLEXRAY通道名接收数据功能，默认为关闭，如果不启用，wbRecvMsg函数将读取不到该通道消息
    if ret != RESULT.SUCCESS:
        print('setRecieveEanbled', ret)
        return
    # 6.启动接收线程
    # 启用读写线程进行消息的收发
    recv_thread = threading.Thread(target=recv_data, args=(fxr_chn))
    recv_thread.start()
    # 7.启动发送线程发送自定义消息和数据库中的消息
    send_thread = threading.Thread(target=send_data, args=(fxr_chn))
    send_thread.start()
    # 8.发送完成后结束线程
    recv_thread.join()
    send_thread.join()

# 1.展示使用Wizbus SDK发送数据中和自定义的FlexRay消息  
def main():
    # 2.初始化库并启动驱动程序
    ret = WizbusGlobal.LibInitAndStartIEngineAsWinService()
    if ret != RESULT.SUCCESS:
        print('启动iEngine_Pro失败，请检查路径是否有误', ret)
        return 1
    fr1 = 'fr1' # 假设有fr1通道名
    # 配置通道
    ret, fxr_chn = open_and_configure_frchannel(fr1)
    if ret != RESULT.SUCCESS:
        print('open_and_configure_frchannel', ret)
        exit_demo(fxr_chn)
        return 2
    # 收发数据
    transmission_frdb_message(fxr_chn)
    
    # 9.关闭端口，退出库
    exit_demo(fxr_chn)
    return 0