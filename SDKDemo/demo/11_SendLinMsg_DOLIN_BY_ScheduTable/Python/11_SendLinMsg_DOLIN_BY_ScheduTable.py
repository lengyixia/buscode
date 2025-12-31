import sys
import os
from pathlib import Path
current_dir = os.path.dirname(os.path.abspath(__file__))
current_dir_path = Path(current_dir)
module_dir = current_dir_path.parent.parent.parent
print(str(module_dir))
sys.path.append(str(module_dir))


"""
Demo功能：
1. 展示使用调度表发送LIN消息的同时进行LIN诊断
2. 初始化库并启动驱动程序
3. 打开LIN1 通道,并设置通信参数
4. 加载数据库到LIN通道
5. 创建2个调度表，分别用于发送普通帧和诊断数据
6. 数据库中所有帧添加到普通帧调度表中
7. 设定诊断传输层相关的参数，添加诊断数据到诊断调度表
8. 运行调度表60秒
9.卸载通道上加载好的数据库
10.关闭LIN1,退出库

运行条件：
1. 连接上鼎煜汽车仿真设备并打开SDeviceManager
2. 有名称为LIN1，且可和被诊断设备通信
3. 运行环境：Python 3.x（需安装对应的依赖库）
"""
from SDK.PythonLib.SDev_DoLIN import *

import time

'''
 * @brief openandconfigure_linchannel 打开LIN通道并配置参数
 * @param name_list 存储LIN通道名称
 * @return 成功返回0，失败返回其他
'''
def openandconfigure_linchannel(name_list: list):
    channel_instance_list = [] # 该列表用于存储所有LIN实例对象
    buffer_size = 1000 # 通道可缓存1000帧消息
    for channelname in name_list:
        # 实例化LIN通道
        linchn = SDev_LIN(channelname, buffer_size)
        # 将实例化后的LIN通道添加到列表当中
        channel_instance_list.append(linchn)
        # 打开LIN通道自动使能通道接收功能
        ret = linchn.open()
        if ret != RESULT.SUCCESS:
            print('open', ret)
            return ret, []
        # 设置LIN总线波特率：范围1K-20Kbps,出厂默认19.2Kbps
        ret = linchn.setLinBaudRate(19200)
        if ret != RESULT.SUCCESS:
            print('setLinBaudRate', ret)
            return ret, []
        # 设置LIN总线协议版本，支持1.3和2.x版本，出厂默认版本是2.0
        lin_version = LinVersion.Version2_0
        ret = linchn.setLinVersion(lin_version)
        if ret != RESULT.SUCCESS:
            print('setLinVersion', ret)
            return ret, []
        
    return RESULT.SUCCESS, channel_instance_list

'''
 * @brief exitDemo 退出应用
 * @param channelNames LIN通道名称
'''
def exit_demo(channel_instance_list: list):
    for channelinstance in channel_instance_list:
        ret = channelinstance.close() # 关闭通道
        print('close', ret)
    ret = SDev_Global.LibExit()
    print('LibExit', ret)
    
'''
 * @brief unloadldf 卸载已经加载的数据库
 * @param channel1 被卸载通道1名称
 * @param channel2 被卸载通道2名称
'''
def unload_ldf(channel_instance: SDev_LIN):
    ret = channel_instance.unLoadLdfFile()
    print('unLoadLdfFile', ret)
    
'''
 * @brief loadldf 两个通道加载数据库
 * @param channelNames 通道名称
 * @return 成功返回0，失败返回其他
'''
def load_ldf(channel_instance_list: list):
    dllpath_buffer = bytearray(b'')
    ret = SDev_Global.getLibPath(dllpath_buffer)
    if ret != RESULT.SUCCESS:
        print('getLibPath', ret)
        return ret
    ldfpath = dllpath_buffer.decode() + r'\..\..\..\demodatabase\demoLDF.ldf'
    for channel_instance in channel_instance_list:
        ret = channel_instance.loadLdfFile(ldfpath)
        if ret != RESULT.SUCCESS:
            print('loadLdfFile', ret)
            return ret
    return RESULT.SUCCESS

'''
 * @brief configureLdfFrameScheduleTable 数据库中所有帧都添加到调度表中
 * @param chnName 调度表所在通道
 * @param scheduleTableName 调度表名称
 * @return 0=成功，其他=失败
'''
def configure_ldfframe_scheduletable(channel_instance: SDev_LIN, scheduletable_name: str):
    # 创建调度表，后续根据scheduleTableName来操作该调度表
    ret = channel_instance.createScheduleTable(scheduletable_name) # 根据调度表名称创建一个调度表
    if ret != RESULT.SUCCESS:
        print('createScheduleTable', ret)
        return ret
    msgname_list = [] # 该列表用于存储ldf数据库中所有消息的帧名称
    ret = channel_instance.getAllLinFrameNames(msgname_list) # 获取帧名
    print('msgname_list', msgname_list)
    if ret != RESULT.SUCCESS:
        print('getAllLinFrameNames', ret)
        return ret
    for msgname in msgname_list:
        ret = channel_instance.addScheduleLdfFrame(scheduletable_name, msgname) # ldf数据库中的帧添加到调度表
        print('addScheduleLdfFrame', ret)
        if ret != RESULT.SUCCESS:
            print('addScheduleLdfFrame', ret)
            return ret
    enable_scheduletable = True
    ret = channel_instance.setScheduleEnabled(scheduletable_name, enable_scheduletable) # 使能调度表
    if ret != RESULT.SUCCESS:
        print('setScheduleEnabled', ret)
        return ret
    return RESULT.SUCCESS

'''
 * @brief set_dolin_parameters 设置LIN诊断相关参数
 * @param channelName LIN通道名称
 * @return 0=成功，其他=失败
'''
def set_dolin_parameters(channel_instance: SDev_LIN):
    # 实例化SDev_DoLIN，同时启用Dolin功能，设置工作模式为Master，Nad为0x2
    dolin = SDev_DoLIN(channel_instance, DoLINWorkMode.Master, 0x2)
    # 
    enable_padding = True # 使能诊断帧填充
    padding_data = 0xcc # 填充值
    ret = dolin.setDoLinPadding(enable_padding, padding_data) # 帧填充=cc，可选
    if ret != RESULT.SUCCESS:
        print('setDoLinPadding', ret)
        return ret
    return RESULT.SUCCESS

'''
 * @brief configureDoLinScheduleTableCallback 从调度表中接收诊断回复的回调函数，打印诊断名称和回复数据
 * @param responseData 响应数据
'''
@LinDiagScheduleRespCb
def configure_dolin_scheduletable_callback(response_data: POINTER(LinDiagScheduleRespData)):
    print('-------------------------------------')
    print('response_data.diagName:', response_data.contents.diagName.decode())
    print('responseData:', bytes(response_data.contents.respData[: response_data.contents.respDataLen]).hex())
    print('-------------------------------------')    

def configure_dolin_scheduletable(request_channel: SDev_LIN, schedule_tablename: str):
    ret = request_channel.createScheduleTable(schedule_tablename) # 创建调度表
    if ret != RESULT.SUCCESS:
        print('createScheduleTable', ret)
        return ret
    diag_message = LinDiagScheduleTableMsg()
    request_data = b'\x10\x03'
    diag_message.reqData = cast(request_data, POINTER(c_uint8))
    diag_message.reqDataLen = len(request_data)
    diag_message.useNad7f = False # 是否使用NAD 7F发次此诊断请求，使用场景较少，一般为false
    diag_message.maxSendReqTime = 1000 # 如果超过这个时间上位机没收到下位机发送成功的命令，则判定这次诊断请求发送失败
    diag_message.needResp = True # 需要ECU回复正响应数据是为true，如果抑制正响应，此值要设为false
    diag_message.recvRespDelay = 200 # ms，从发送完3C数据到发送3D之间间隔的时间(P2Time)
    diag_message.maxRecvRespTime = 3000 # 等待诊断响应的最长时间
    diag_message.maxTimeIfNRC78 = 5000 # 如果收到否定响应78后继续等待的时间，超时则判定为诊断失败
    diag_message.delay = 15 # 调度表中两帧消息之间的时间间隔
    '''
    回调函数指针，用于通知用户诊断的返回数据和执行结果，可以为nullptr，此时该诊断不会通知用户。
    如不为空必须保证在调度表执行期间，该函数始终有效。
    '''
    diag_message.respCallBack = cast(configure_dolin_scheduletable_callback, c_void_p) # 设置回调函数
    # 添加一个诊断任务到调度表
    diagnose_1003 = '1003' # 诊断名称，用户可以在回调函数中根据名称区分是哪个任务返回的数据
    ret = request_channel.addDiagnosticReqToSchedule(schedule_tablename, diagnose_1003, diag_message)
    if ret != RESULT.SUCCESS:
        print('addDiagnosticReqToSchedule', ret)
        return ret
    diagnose_1002 = '1002'
    request_data = b'\x10\x02'
    diag_message.reqData = cast(request_data, POINTER(c_uint8)) # 修改诊断请求数据
    ret = request_channel.addDiagnosticReqToSchedule(schedule_tablename, diagnose_1002, diag_message)
    if ret != RESULT.SUCCESS:
        print('addDiagnosticReqToSchedule', ret)
        return ret
    
    diagnose_1001 = '1001'
    request_data = b'\x10\x01'
    diag_message.reqData = cast(request_data, POINTER(c_uint8)) # 修改诊断请求数据
    ret = request_channel.addDiagnosticReqToSchedule(schedule_tablename, diagnose_1001, diag_message)
    if ret != RESULT.SUCCESS:
        print('addDiagnosticReqToSchedule', ret)
        return ret
    
    enable_scheduletable = True
    ret = request_channel.setScheduleEnabled(schedule_tablename, enable_scheduletable) # 使能调度表
    if ret != RESULT.SUCCESS:
        print('setScheduleEnabled', ret)
        return ret
    print('sadalskd;laskd;ljfkmewe ,n     ')
    return RESULT.SUCCESS

'''
 * @brief runScheduleTable20Seconds 运行调度表20秒然后清掉调度表
 * @param channelName 通道名
 * @param scheduleTable1 被清除调度表名称1
 * @param scheduleTable2 被清除调度表名称2
'''
def runscheduletable_20seconds(channel_instance: SDev_LIN, schedule_table1: str, schedule_table2: str):
    '''
    开始该端口的调度表功能，会按照用户创建的调度表顺序执行调度表中的任务，如下方说明：
    表1 任务1->表1 任务2->......->表1任务N(表1的最后一个任务)->表2任务1->表2任务2->
    .....->表2任务M->表3任务->....->表P任务Q(最后一个表的最后一个任务)->表1任务1->重复循环
    当一个调度表未使能时，跳过该表中的所有任务
    '''
    ret = channel_instance.startScheduleTable()
    print('startScheduleTable', ret)
    if ret != RESULT.SUCCESS:
        print('startScheduleTable', ret)
    time.sleep(30)
    print('dsajdlkjsalkda')
    # 停止调度表功能
    ret = channel_instance.stopScheduleTable()
    if ret != RESULT.SUCCESS:
        print('stopScheduleTable', ret)
    # 销毁创建的调度表
    ret = channel_instance.destroyScheduleTable(schedule_table1)
    if ret != RESULT.SUCCESS:
        print('destroyScheduleTable', ret)
    # 销毁创建的调度表
    ret = channel_instance.destroyScheduleTable(schedule_table2)
    if ret != RESULT.SUCCESS:
        print('destroyScheduleTable', ret)
    
# 1.展示使用调度表发送LIN消息的同时进行LIN诊断
def main():
    # 2.初始化库并启动驱动程序
    ret = SDev_Global.LibInitAndStartSDeviceManager()
    if ret != RESULT.SUCCESS:
        print('启动SDeviceManager失败，请检查路径是否有误')
        return 1
    '''
    3.打开lin1 lin3两个通道,并设置通信参数
    假设收发的两个通道名称为lin1 lin3，实际使用时需改为实际通道名称，
    实际通道名称见SDeviceManager界面，也可右击名称修改通道名
    '''
    lin1 = 'LIN1'
    name_list = [lin1]
    ret, channelistance_list = openandconfigure_linchannel(name_list)
    if ret != RESULT.SUCCESS:
        print('打开端口失败，请检查端口是否存在')
        exit_demo(channelistance_list)
        return 2
    # 4.加载数据库到两个通道
    ret = load_ldf(channelistance_list)
    if ret != RESULT.SUCCESS:
        print('load_ldf', ret)
        exit_demo(channelistance_list)
        return 4
    # 5.数据库中所有帧添加到调度表中
    scheduletable_name = 'scheduleTable'
    ret = configure_ldfframe_scheduletable(channelistance_list[0], scheduletable_name)
    if ret != RESULT.SUCCESS:
        print('configure_ldfframe_scheduletable', ret)
        exit_demo(channelistance_list)
        return 5
    # 6.设定诊断传输层相关的参数
    ret = set_dolin_parameters(channelistance_list[0])
    if ret != RESULT.SUCCESS:
        print('设置诊断参数失败，请检查设备连接状态')
        return 6
    dolin_scheduletable_name = 'doLinScheduleTable'
    ret = configure_dolin_scheduletable(channelistance_list[0], dolin_scheduletable_name)
    if ret != RESULT.SUCCESS:
        print('configure_dolin_scheduletable', ret)
        return 7
    # 7.运行调度表20秒
    runscheduletable_20seconds(channelistance_list[0], scheduletable_name, dolin_scheduletable_name)
    # 8.卸载通道上加载好的数据库
    unload_ldf(channelistance_list[0])
    # 9.关闭lin1 lin3,退出库
    exit_demo(channelistance_list)
    print('skaldksa;lda')
    return 0

main()