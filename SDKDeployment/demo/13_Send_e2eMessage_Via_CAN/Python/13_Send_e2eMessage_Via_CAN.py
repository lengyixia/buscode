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
import time
from SDK.PythonLib.SDev_CAN import *
from SDK.PythonLib.SDev_CalE2e import *

stop_flag = threading.Event() # 线程退出标志位
rolling_counter = 0

'''
 * @brief open_canchannel 打开用于诊断的端口并设置总线参数
 * @param channel_namelist 通道名称列表
 * @return 成功返回0，失败返回其他
'''
def open_canchannel(channel_namelist: list):
    channel_instancelist = []
    buffersize = 2000 # CAN通道接收缓冲区大小为2000帧消息
    for channelname in channel_namelist:
        # 实例化SDev_CAN
        channel_instance = SDev_CAN(channelname, buffersize)
        channel_instancelist.append(channel_instance)
        # 打开CAN通道，设置缓冲区大小，自动使能通道接收功能
        ret = channel_instance.open()
        if ret != RESULT.SUCCESS:
            print('open', ret)
            return ret, channel_instancelist
        # 设定是否启用CANFD和BRS。设备出场时默认启动CANFD和BRS
        enable_canfd = True # 启用CANFD功能
        enable_canfd_brs = True # 启用可变波特率功能
        ret = channel_instance.setCanfdOption(enable_canfd, enable_canfd_brs) # 使能CAN1 CANFD功能，启用数据域可变波特率
        if ret != RESULT.SUCCESS:
            print('setCanfdOption', ret)
            return ret, channel_instancelist
        # 设置CAN总线仲裁段波特率,设备出厂时默认值500Kbps，如果波特率与ECU不匹配将导致通信失败可选
        ret = channel_instance.setCanBaudrate(CanBaudrate.BAUDRATE_500000)
        if ret != RESULT.SUCCESS:
            print('setCanBaudrate', ret)
            return ret, channel_instancelist
        
        # 设置CAN FD数据段波特率，默认2Mbps
        ret = channel_instance.setCanDataBaudrate(CanBaudrate.BAUDRATE_2000000)
        if ret != RESULT.SUCCESS:
            print('setCanDataBaudrate', ret)
            return ret, channel_instancelist
        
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
            return ret, channel_instancelist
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
            return ret, channel_instancelist
    return ret, channel_instancelist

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
def unload_dbc(channel_instancelist: list):
    for channelinstance in channel_instancelist:
        ret = channelinstance.unloadDbcFile()
        print('unloadDbcFile', ret)
        
'''
 * @brief calc_crc8：计算CRC8
 * @param data：数据以列表形式存储，每个元素为c_uint8类型
 * @param poly：多项式参数
 * @return ：计算得到的CRC8值
'''
def calc_crc8(data: list, poly: c_uint8):
    crc = 0 # Initial value
    length = len(data)
    for i in range(length):
        crc ^= data[i]
        for j in range(8):
            if crc & 0x80:
                crc = (crc << 1) ^ poly
            else:
                crc <<= 1
    return crc
        
'''
 * @brief calcE2eCallback：计算e2e值的回调函数，用户可根据自己的实际情况修改这个回调函数计算自己的e2e值
 * @param frameName：数据库中的帧名
 * @param canID：要发送的帧ID
 * @param rollingCounter
 * @param data：数据库中的帧，尾部加了rollingCounter和校验和两个字节
 * @param dataLen：数据长度
'''   
def calcE2eCallback(framename: c_char_p, canid: RxMessageID, rollingcounter: c_int, data: POINTER(c_uint8), datalen: c_uint32):
    if datalen < 2:
        return 
    print(bytes(framename).decode(), data[:datalen])
    data[datalen - 2] = rollingcounter # 设置rooling counter
    tmpdata = []
    for i in range(datalen - 1): # 四位膨胀成一个字节
        onebyte = data[i]
        tmpdata.append((onebyte >> 4) & 0x0f)
        tmpdata.append(onebyte & 0x0f)
    print('datalength: ', datalen, 'tmpdatalength', len(tmpdata))
    crc8result = calc_crc8(tmpdata, 0x31) # 计算crc8
    print('crc8result:', hex(crc8result))
    data[datalen - 1] = crc8result
    print(bytes(framename).decode(), data[:datalen])
    
'''
 * @brief sendframe 从一个通道发送消息并从另一个通道接收消息并显示消息数据
 * @param channelinstance 发送通道名
 * @param framename 接收通道名
 * @return 0=成功，其他=失败
'''
def sendframe(channelinstance: SDev_CAN, framename: str):
    enable_canfd_andbrs = 0xc0 # bit7: =1表示使用了canfd传输， bit6: =1表示使用了可变波特率
    global rolling_counter
    functype = CFUNCTYPE(c_void_p, c_char_p, RxMessageID, c_int, POINTER(c_uint8), c_uint32)
    func_instance = functype(calcE2eCallback)
    ret = channelinstance.sendCanFrameHasE2E(framename, enable_canfd_andbrs, rolling_counter, func_instance)
    rolling_counter = rolling_counter + 1
    return ret

def loaddbc(channel_instancelist: list):
    dllpath_buffer = bytearray(b'')
    ret = SDev_Global.getLibPath(dllpath_buffer)
    if ret != RESULT.SUCCESS:
        print('getLibPath', ret)
        return ret
    dbcpath = dllpath_buffer.decode() + '\\..\\..\\..\\demodatabase\\demoDBC.dbc' # 使用SDeviceLib.dll路径获取dbc数据库路径
    for channelinstance in channel_instancelist:
        ret = channelinstance.loadDbcFile(dbcpath)
        if ret != RESULT.SUCCESS:
            print('loadDbcFile', ret)
            return ret
        
    return RESULT.SUCCESS

def startrecv_bychn(channelinstance: SDev_CAN):
    def recvbychn():
        max_waittime = 0 # 最大等待时间，0默认为10ms
        while True:
            if stop_flag.is_set(): # 一直循环接收，直到标志位被置位
                break
            rxmessage_list = [] # 该列表存储所有接收到的帧
            # max_waittime: 如果接收缓冲区没数据，最长等待的时间
            ret = channelinstance.recvMsg(rxmessage_list, 100, max_waittime)
            if ret == RESULT.NO_MESSAGE_RECIEVED: # 未接收到消息则继续循环
                continue
            if ret != RESULT.SUCCESS:
                print('recvMsg', ret)
                return
            for rxmsg in rxmessage_list:
                rxmsg = RxDataMessage()
                print('receive message,msg name:', bytes(rxmsg.frameName).decode(), 'data: ', rxmsg.data[:rxmsg.dataLeng])
    return threading.Thread(target=recvbychn)

def start_sendmsg_indatabase(channelinstance: SDev_CAN):
    def sendmsg_indatabase():
        message_namelist = [] # 该列表用于存储数据库中的所有帧名称
        ret = channelinstance.getAllCanFrameNames(message_namelist)
        if ret != RESULT.SUCCESS:
            print('getAllCanFrameNames', ret)
            return
        for msgname in message_namelist:
            ret = sendframe(channelinstance, msgname)
            if ret != RESULT.SUCCESS:
                print('send frame', msgname, 'fail:', ret)
                return
            time.sleep(1e-6)
    return threading.Thread(target=sendmsg_indatabase)

# 1.展示发送数据库中带e2e的CAN消息
def main():
    recvthread = None
    txthread = None
    # 2.初始化库并启动驱动程序
    ret = SDev_Global.LibInitAndStartSDeviceManager()
    if ret != RESULT.SUCCESS:
        print('启动SDeviceManager失败，请检查路径是否有误')
        return 1
    '''
    3.打开CAN1 CAN2两个通道,并设置通信参数
    假设收发的两个通道名称为CAN1 CAN2，实际使用时需改为实际通道名称，
    实际通道名称见SDeviceManager界面，也可右击名称修改通道名
    '''
    can1 = 'CAN1'
    can2 = 'CAN2'
    channel_namelist = [can1, can2]
    ret, channel_instancelist = open_canchannel(channel_namelist)
    if ret != RESULT.SUCCESS:
        print('打开端口失败，请检查端口是否存在')
        exit_demo(channel_instancelist)
        return 2
    # 4.加载数据库到两个通道
    ret = loaddbc(channel_instancelist)
    if ret != RESULT.SUCCESS:
        print('loaddbc', ret)
        exit_demo(channel_instancelist)
        return 4
    recvthread = startrecv_bychn(channel_instancelist[1])
    recvthread.start()
    # 5.通过CAN1发送数据库中的帧，每帧发送2次，第二次发送前修改其中的信号值
    txthread = start_sendmsg_indatabase(channel_instancelist[0])
    txthread.start()
    # 等待发送和接收完毕
    if txthread is not None:
        txthread.join()
    time.sleep(1)
    stop_flag.set()
    if recvthread is not None:
        recvthread.join()
        
    # 6.卸载通道上加载的数据库
    unload_dbc(channel_instancelist)
    # 7.关闭CAN1 CAN2,退出库
    exit_demo(channel_instancelist)
    return 0

main()