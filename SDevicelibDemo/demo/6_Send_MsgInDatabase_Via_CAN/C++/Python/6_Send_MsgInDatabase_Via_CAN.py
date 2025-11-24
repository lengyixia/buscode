import sys
import os
from pathlib import Path
current_dir = os.path.dirname(os.path.abspath(__file__))
current_dir_path = Path(current_dir)
module_dir = current_dir_path.parent.parent.parent.parent
sys.path.append(str(module_dir))
print(str(module_dir))
sys.path.append(str(module_dir) + "/" + "PythonLib")

# Demo功能：
# 1. 展示发送和接收dbc数据库中的CAN消息
# 2. 初始化库并启动驱动程序
# 3. 打开CAN1、CAN2两个通道，并设置通信参数
# 4. 使能两个通道接收消息
# 5. 加载数据库到两个通道
# 6. 将数据库中的消息边发边收，循环发送一遍数据库中所有消息
# 7. 卸载通道上加载好的数据库
# 8. 关闭CAN1、CAN2，退出库

# 运行条件：
# 1. 连接上鼎煜汽车仿真设备并打开SDeviceManager
# 2. 有名称为CAN1和CAN2的两个通道，且可互相通信
# 3. 运行环境：Python 3.x（需安装对应依赖库）

from PythonLib.SDev_CAN import *

'''
 * @brief open_and_configure_canchannel 实例化并使能CAN端口，启用端口接收功能，函数调用成功实例对象存储在列表中，通过返回第二个返回值进行返回
 * @param name_list 通道名
 * @return 成功返回0，失败返回其他
'''
def open_and_configure_canchannel(name_list: list):
    channel_list = [] # 存储配置成功的WizbusCAN实例对象
    buffer_size = 2000 # CAN通道接收缓冲区大小为2000帧消息
    for chn_name in name_list:
        # 实例化CAN通道
        can_chn = SDev_CAN(chn_name, buffer_size)
        channel_list.append(can_chn)
        ret = can_chn.open()
        if ret != RESULT.SUCCESS:
            print('open', ret)
            return ret, []
        # 设定是否启用CAN FD和BRS.设备出厂时默认启动CANFD和BRS
        enable_canfd = True # 启用CAN FD功能
        enable_canfd_brs = True # 启用可变波特率功能
        ret = can_chn.setCanfdOption(enable_canfd, enable_canfd_brs)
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
        # 也可使用BusSimulyzer设置采样点,如采样点设置错误可能会无法通信或者通信不稳定
        # 如默认值不符合需求，到BusSimulyzer->Hardware Setting->CAN Settings获取相应参数
        # 设备出厂时仲裁段默认采样点85%，数据段默认采样点85%

        # 设置仲裁段采样点为80%
        sample_point = SamplePoint()
        sample_point.baudrate = CanBaudrate.BAUDRATE_500000 # 1，按自己的需求修改仲裁段波特率和采样点
        sample_point.sample = 80.0 # 采样点
        sample_point.pro_seg = 0
        sample_point.phase_seg1 = 14
        sample_point.phase_seg2 = 3
        sample_point.preDivider = 3
        sample_point.rJumpwidth = 1
        usercuston_samplepoint = True # 使用用户自定义的采样点
        is_datafield = False # 设置仲裁段
        ret = can_chn.setCanSamplePoint(sample_point, usercuston_samplepoint, is_datafield)
        if ret != RESULT.SUCCESS:
            print('setCanSamplePoint', ret)
            return ret, []
        # 设置数据段采样点为80%
        is_datafield = True # 设置仲裁段
        sample_point.baudrate = CanBaudrate.BAUDRATE_2000000 # 1，按自己的需求修改仲裁段波特率和采样点
        sample_point.sample = 80.0 # 采样点
        sample_point.pro_seg = 0
        sample_point.phase_seg1 = 14
        sample_point.phase_seg2 = 3
        sample_point.preDivider = 0
        sample_point.rJumpwidth = 1
        ret = can_chn.setCanSamplePoint(sample_point, usercuston_samplepoint, is_datafield)
        if ret != RESULT.SUCCESS:
            print('setCanSamplePoint', ret)
            return ret, []
    return RESULT.SUCCESS, channel_list
        
'''
 * @brief exit_demo 退出应用
 * @param channel_list CAN通道名称
'''
def exit_demo(channel_list: list):
    for can_chn in channel_list:
        ret = can_chn.close()
        print('close', ret)
    ret = SDev_Global.LibExit() # 清除连接、结束后台线程等
    print('LibExit', ret)

'''
 * @brief unload_dbc 卸载已经加载的数据库
 * @param channel_list 存储所有CAN通道实例对象
'''
def unload_dbc(channel_list: list):
    for can_chn in channel_list:
        ret = can_chn.unloadDbcFile()
        print('unloadDbcFile', ret)
        
'''
 * @brief send_and_receiveframe 从一个通道发送消息并从另一个通道接收消息并显示消息数据
 * @param channel1 CAN1通道实例对象
 * @param channel2 CAN2通道实例对象
 * @param frameName 帧消息
 * @return 0=成功，其他=失败
'''
def send_and_receiveframe(channel1: SDev_CAN, channel2: SDev_CAN, frame_name: str):
    enable_canfd_andbrs = 0xc0 # bit7: =1表示使用了canfd传输, bit6: =1 表示使用了可变波特率
    ret = channel1.sendCanFrame(frame_name, enable_canfd_andbrs) # 使用消息在数据库中的名称发送一帧消息
    if ret != RESULT.SUCCESS:
        print('sendCanFrame', ret)
        return ret
    
    flag = c_uint8(0) # 用于获取接收到的消息标志，bit7: =1表示使用了canfd传输, bit6: =1 表示使用了可变波特率, bit0: =1传输方向为发送)
    id = c_uint8(0) # 
    data = bytearray(b'')
    time_stamp = c_uint64() # 时间戳
    error_code = c_uint16(0) # 用于获取接收消息时是否发生错误，0没有发生
    msgname_buffer = bytearray(b'') # 
    max_waittime = 5000 # 当接收缓冲区没有数据时最长等待5秒然后返回
    ret = channel2.recvCanMsgExt(flag, id, data, time_stamp, error_code, msgname_buffer, max_waittime)
    if ret != RESULT.SUCCESS:
        print('recvCanMsgExt', ret)
        return ret
    # 打印接收到的帧名和数据
    msgname = bytes(msgname_buffer).decode()
    print('Received msgName:', msgname)
    print('data: ', bytes(data).hex())
    return RESULT.SUCCESS

'''
 * @brief change_firstsignal_inframe 修改帧的第一个信号值
 * @param channel1 SDev_CAN实例对象
 * @param frameName 帧名
 * @return 0=成功，其他=失败
'''
def change_firstsignal_inframe(channel1: SDev_CAN, frame_name: str):
    signal_list = [] # 该列表用于存储dbc数据库中的所有信号名称
    ret = channel1.getCanSignalsInFrame(frame_name, signal_list)
    if ret != RESULT.SUCCESS:
        print('getCanSignalsInFrame', ret)
        return ret
    if len(signal_list) != 0:
        signal_new_rawValue = 1
        ret = channel1.changeCanSignalRawValue(frame_name, signal_list[0], signal_new_rawValue)
        if ret != RESULT.SUCCESS:
            print('changeCanSignalRawValue', ret)
            return ret
    else:
        print('Empty frame:', frame_name)
    return RESULT.SUCCESS

'''
 * @brief send_and_recvdbcmsg 收发数据中的消息
 * @param channel1 SDev_CAN实例对象
 * @param channel2 SDev_CAN实例对象
'''
def send_and_recvdbcmsg(channel1: SDev_CAN, channel2: SDev_CAN):
    msg_list = [] # 该列表用于存储所有消息帧名称
    ret = channel1.getAllCanFrameNames(msg_list)
    if ret != RESULT.SUCCESS:
        print('getAllCanFrameNames', ret)
        return
    ret = channel2.clearRecvQueue() # 收发前清空通道2，即接收通道的接收缓冲区
    if ret != RESULT.SUCCESS:
        print('clearRecvQueue', ret)
        return
    for msg_name in msg_list:
        ret = send_and_receiveframe(channel1, channel2, msg_name)
        if ret != RESULT.SUCCESS:
            print('send_and_receiveframe', ret)
            return
        ret = change_firstsignal_inframe(channel1, msg_name)
        if ret != RESULT.SUCCESS:
            print('change_firstsignal_inframe', ret)
            return
        ret = send_and_receiveframe(channel1, channel2, msg_name)
        if ret != RESULT.SUCCESS:
            print('send_and_receiveframe', ret)
            return
        
'''
 * @brief loadDbc 两个通道加载数据库
 * @param channel1 SDev_CAN实例对象
 * @param channel2 SDev_CAN实例对象
 * @return 成功返回0，失败返回其他
'''
def load_dbc(channel1: SDev_CAN, channel2: SDev_CAN):
    dllpath_buffer = bytearray(b'')
    ret = SDev_Global.getLibPath(dllpath_buffer)
    if ret != RESULT.SUCCESS:
        print('get_dll_path', ret)
        return ret
    
    dbc_path = dllpath_buffer.decode() + '\\..\\..\\..\\demodatabase\\demoDBC.dbc' # 使用SDeviceLib.dll路径获取dbc数据库路径
    ret = channel1.loadDbcFile(dbc_path)
    if ret != RESULT.SUCCESS:
        print('loadDbcFile1', ret)
        return ret
    ret = channel2.loadDbcFile(dbc_path)
    if ret != RESULT.SUCCESS:
        print('loadDbcFile2', ret)
        return ret
    return RESULT.SUCCESS

# 1.展示发送和接收dbc数据库中的CAN消息
def main():
    # 2.初始化库并启动驱动程序
    ret = SDev_Global.LibInitAndStartSDeviceManager()
    if ret != RESULT.SUCCESS:
        print('LibInitAndStartIEngineAsWinService', ret)
        return 1
    SDev_Global.getAvaliableChannel(Protocol.BusCAN, [])
    # 3.打开CAN1 CAN2两个通道,并设置通信参数
    # 假设收发的两个通道名称为CAN1 CAN2，实际使用时需改为实际通道名称，
    # 实际通道名称见SDeviceManager界面，也可右击名称修改通道名
    can1 = 'CAN1'
    can2 = 'CAN2'
    name_list = [can1, can2]
    ret, chn_list = open_and_configure_canchannel(name_list)
    if ret != RESULT.SUCCESS:
        print('打开端口失败，请检查端口是否存在')
        exit_demo([])
        return 2
    # 4.加载数据库到两个通道
    ret = load_dbc(chn_list[0], chn_list[1])
    if ret != RESULT.SUCCESS:
        print('load_dbc', ret)
        exit_demo(chn_list)
        return 3
    # 5.将数据库中的消息边发边收，循环发送一遍数据库中所有消息
    send_and_recvdbcmsg(chn_list[0], chn_list[1])
    # 6.卸载通道上加载好的数据库
    unload_dbc(chn_list)
    # 7.关闭CAN1 CAN2,退出库
    exit_demo(chn_list)
    return 0

# 定义程序入口
if __name__ == "__main__":
    # 调用主函数，启动程序
    main()