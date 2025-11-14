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
# 1. 展示发送和接收dbc数据库中的CAN消息
# 2. 初始化库并启动驱动程序
# 3. 打开CAN1、CAN2两个通道，并设置通信参数
# 4. 使能两个通道接收消息
# 5. 加载数据库到两个通道
# 6. 将数据库中的消息边发边收，循环发送一遍数据库中所有消息
# 7. 卸载通道上加载好的数据库
# 8. 关闭CAN1、CAN2，退出库

# 运行条件：
# 1. 连接上鼎煜汽车Wizbus盒子并打开iEngine_Pro
# 2. 有名称为CAN1和CAN2的两个通道，且可互相通信
# 3. 运行环境：Python 3.x（需支持相应库的语法）

from PythonLib.WizbusGlobal import *
from PythonLib.WizbusCAN import *

def open_and_configure_can_channel(chn_list: list):
    config_chn_list = [] # 用作返回值
    
    buffer_size = 2000  # CAN1通道可缓存2000帧消息
    for chn_name in chn_list:
        can_chn = WizbusCAN(chn_name, buffer_size)
        result = can_chn.open() # 打开CAN通道
        config_chn_list.append(can_chn)
        if result != RESULT.SUCCESS:
            print('open', result)
            return result, config_chn_list
        
        # 设定是否启用CAN FD和BRS.设备出厂时默认启动CANFD和BRS
        enable_canfd = True # 启用CAN FD功能
        enable_canfd_brs = True # 启用可变波特率功能
        result = can_chn.set_canfd_option(enable_canfd, enable_canfd_brs) # 使能CAN1 CANFD功能，启用数据域可变波特率
        if result != RESULT.SUCCESS:
            print('set_canfd_option', result)
            return result, config_chn_list
        
        # 设置CAN总线仲裁段波特率,设备出厂时默认值500Kbps，如果波特率与ECU不匹配将导致通信失败可选
        result = can_chn.setCanBaudrate(CanBaudrate.BAUDRATE_500000)
        if result != RESULT.SUCCESS:
            print('setCanBaudrate', result)
            return result, config_chn_list
        
        # 设置CAN FD数据段波特率，默认2Mbps
        result = can_chn.setCanDataBaudrate(CanBaudrate.BAUDRATE_2000000)
        if result != RESULT.SUCCESS:
            print('setCanDataBaudrate', result)
            return result, config_chn_list
        
        # 设置采样点的过程为可选，如被诊断ECU和WIZBUS总线已经可正常通信，可跳过这一步，
        # 也可使用BusInsight_Pro设置采样点,如采样点设置错误可能会无法通信或者通信不稳定
        # 如默认值不符合需求，到BusInsight_Pro->Hardware Setting->CAN Settings获取相应参数
        # 设备出厂时仲裁段默认采样点85%，数据段默认采样点85%

        # 设置仲裁段采样点为80%
        sample_point = SamplePoint()
        sample_point.baudrate = CanBaudrate.BAUDRATE_500000 # 按自己的需求修改仲裁段波特率和采样点
        sample_point.sample = 80.0 # 采样点
        sample_point.pro_seg = 0
        sample_point.phase_seg1 = 14
        sample_point.phase_seg2 = 3
        sample_point.preDivider = 3
        sample_point.rJumpwidth = 1
        usercustom_sample_point = True # 使用用户自定义的采样点
        is_datafield = False # 设置仲裁段
        result = can_chn.setCanSamplePoint(sample_point, usercustom_sample_point, is_datafield)
        if result != RESULT.SUCCESS:
            print('setCanSamplePoint', result)
            return result, config_chn_list
        
        # 设置数据段采样点为80%
        is_datafield = True # 设置CAN FD数据域采样点
        sample_point.baudrate = CanBaudrate.BAUDRATE_2000000 # 按自己的需求修改仲裁段波特率和采样点
        sample_point.sample = 80.0 # 采样点
        sample_point.pro_seg = 0
        sample_point.phase_seg1 = 14
        sample_point.phase_seg2 = 3
        sample_point.preDivider = 0
        sample_point.rJumpwidth = 1
        result = can_chn.setCanSamplePoint(sample_point, usercustom_sample_point, is_datafield)
        if result != RESULT.SUCCESS:
            print('setCanSamplePoint', result)
            return result, config_chn_list
    return result, config_chn_list
'''
    @brief exitDemo 退出应用
    @param channelNames CAN通道名称
'''
def exit_demo(chn_list: list):
    for chn in chn_list:
        result = chn.close() # 关闭通道
        print('close', result)
    result = WizbusGlobal.LibExit() # 清除连接、结束后台线程等
    print('LibExit', result)
    
'''
 * @brief enableChannelReceive 使能通道接收消息
 * @param channelNames 通道名称
 * @return 成功返回0，失败返回其他
'''
def enable_channel_recvive(chn_list: list):
    for chn in chn_list:
        result = chn.setRecieveEanbled() # 使能通道接收数据
        if result != RESULT.SUCCESS:
            print('setRecieveEanbled', result)
            return result
    return RESULT.SUCCESS

'''
 * @brief unloadDbc 卸载已经加载的数据库
 * @param channel1 被卸载通道1名称
 * @param channel2 被卸载通道2名称
'''
def unload_dbc(can_chn1: WizbusCAN, can_chn2: WizbusCAN):
    result = can_chn1.unloadDbcFile()
    print('unloadDbcFile1', result)
    result = can_chn2.unloadDbcFile()
    print('unloadDbcFile', result)
    
'''
 * @brief sendAndRecvDbcMsg 收发数据中的消息
 * @param channel1 发送数据的通道名称
 * @param channel2 接收数据的通道名
'''
def send_and_recv_dbcMsg(can_chn1: WizbusCAN, can_chn2: WizbusCAN):
    msg_names = [] # 获取dbc中所有帧名称以字符串形式存储在列表中
    result = can_chn1.getAllCanFrameNames(msg_names) # 获取帧名
    if result != RESULT.SUCCESS:
        print('getAllCanFrameNames', result)
        return
    result = can_chn2.clearRecvQueue() # 收发前清空通道2，即接收通道的接收缓冲区
    if result != RESULT.SUCCESS:
        print('clearRecvQueue', result)
        return
    flag = c_uint8(0) # 用于获取接收到的消息标志，bit7: =1表示使用了canfd传输, bit6: =1 表示使用了可变波特率, bit0: =1传输方向为发送)
    id = c_uint8(0)
    data = bytearray(b'')
    time_stamp = c_uint64(0) # 时间戳
    error_code = c_uint16(0) # 用于获取接收消息时是否发生错误，0没有发生，其他见wizbus_error.h tagErrCode
    msgname_buffer = bytearray(b'')
    max_waittime = 5000 # 当接收缓冲区没有数据时最长等待5秒然后返回
    for msg in msg_names:
        enable_canfd_and_brs = 0xc0 # 发送消息时使用CAN FD并启用可变波特率
        result = can_chn1.sendCanFrame(msg, enable_canfd_and_brs)
        if result != RESULT.SUCCESS:
            print('sendCanFrame', result)
            return
        result = can_chn2.recvCanMsgExt(flag, id, data, time_stamp, error_code, msgname_buffer, max_waittime)
        if result != RESULT.SUCCESS:
            print('recvCanMsgExt', result)
            return
        # 打印接收到的帧名和数据
        print('Received msgName:', msgname_buffer)
        print('data', data.hex)
        
'''
 * @brief loadDbc 两个通道加载数据库
 * @param channel1 被加载数据的通道1名称
 * @param channel2 被加载数据的通道2名称
 * @return 成功返回0，失败返回其他
'''
def load_dbc(can_chn1: WizbusCAN, can_chn2: WizbusCAN):
    dllpath_buffer = bytearray(b'') # wizbus_lib.dll路径缓冲
    result = WizbusGlobal.get_dll_path(dllpath_buffer) # 获取路径
    if result != RESULT.SUCCESS:
        print('get_dll_path', result)
        return result
    dbc_path = str(dllpath_buffer) + '\\..\\db\\demoDBC.dbc' # 使用wizbus_lib.dll路径获取dbc数据库路径
    result = can_chn1.loadDbcFile(dbc_path) # 通道1加载数据库
    if result != RESULT.SUCCESS:
        print('loadDbcFile1', result)
        return result
    result = can_chn2.loadDbcFile(dbc_path) # 通道2加载数据库
    if result != RESULT.SUCCESS:
        print('loadDbcFile2', result)
        return result
    return result

# 1.展示发送和接收dbc数据库中的CAN消息
def main():
    # 2.初始化库并启动驱动程序
    result = WizbusGlobal.LibInit('lib\lib\Dll_x64\wizbus_lib.dll')
    chnname_list = []
    WizbusGlobal.getAvaliableChannel(Protocol.BusCAN, chnname_list)
    
    # 3.打开CAN1 CAN2两个通道,并设置通信参数
    # 假设收发的两个通道名称为CAN1 CAN2，实际使用时需改为实际通道名称，
    # 实际通道名称见iEngine_Pro界面，也可右击名称修改通道名
    can_name1 = 'CAN1'
    can_name2 = 'CAN2'
    chn_names = [can_name1, can_name2]
    result, chn_list = open_and_configure_can_channel(chn_names)
    if result != RESULT.SUCCESS:
        print('打开端口失败，请检查端口是否存在')
        exit_demo(chn_list)
        return 2
    print(len(chn_list))
    # 4.使能两个通道接收消息
    result = enable_channel_recvive(chn_list)
    if result != RESULT.SUCCESS:
        print('enable_channel_recvive', result)
        exit_demo(chn_list)
        return 3
    # 5.加载数据库到两个通道
    result = load_dbc(chn_list[0], chn_list[1])
    if result != RESULT.SUCCESS:
        print('load_dbc', result)
        exit_demo(chn_list)
        return 4
    # 6.将数据库中的消息边发边收，循环发送一遍数据库中所有消息
    send_and_recv_dbcMsg(chn_list[0], chn_list[1])
    # 7.卸载通道上加载好的数据库
    unload_dbc(chn_list[0], chn_list[1])
    # 8.关闭CAN1 CAN2,退出库
    exit_demo(chn_list)    
    return 0

# 定义程序入口
if __name__ == "__main__":
    # 调用主函数，启动程序
    main()