import sys
import os
from pathlib import Path
current_dir = os.path.dirname(os.path.abspath(__file__))
current_dir_path = Path(current_dir)
module_dir = current_dir_path.parent.parent.parent
print(str(module_dir))
sys.path.append(str(module_dir))

# Demo功能：
# 1.展示发送和接收ldf数据库中的LIN消息
# 2.初始化库并启动驱动程序
# 3.打开lin1 lin3两个通道,并设置通信参数
# 4.使能两个通道接收消息
# 5.加载数据库到两个通道
# 6.将数据库中的消息使用master发送报头和slave发送数据的模式收发，循环收发一遍数据库中所有消息
# 7.将数据库中的消息使用master发送报头和数据的模式，循环收发一遍数据库中所有消息
# 8.卸载通道上加载好的数据库
# 9.关闭lin1 lin3,退出库

# 运行条件：
# 1.连接上鼎煜汽车仿真设备并打开SDeviceManager
# 2.有名称为lin1和lin3的两个通道，且可互相通信
# 3.编译条件：C++11及以上

from SDK.PythonLib.SDev_LIN import *

'''
 * @brief openandconfigure_linchannel 实例化并打开LIN通道，进行参数配置，将实例化后的LIN通道存储在列表中通道函数第二个返回值进行返回
 * @param name_list 该列表存储了LIN通道的名称
 * @return result(见RESULT定义)，chninstance_list(该列表存储实例化后的LIN通道，元素为SDev_LIN类型)
'''
def openandconfigure_linchannel(name_list: list):
    chninstance_list = []
    buffer_size = 1000 # 通道可缓冲1000帧消息
    for chnname in name_list:
        # 实例化LIN通道
        linchn = SDev_LIN(chnname, buffer_size)
        # 将通道实例添加到列表当中，传出供用户使用
        chninstance_list.append(linchn)
        # 打开LIN通道，使能通道接收功能
        ret = linchn.open()
        if ret != RESULT.SUCCESS:
            print('open', ret)
            return ret, []
        # 设置LIN总线波特率：范围1k-20kbps，出厂默认19.2kbps
        ret = linchn.setLinBaudRate(19200) # 设置LIN总线波特率为19200bps
        if ret != RESULT.SUCCESS:
            print('setLinBaudRate', ret)
            return ret, []
        # 设置LIN总线协议版本，支持1.3和2.x版本，出厂默认版本是2.0版本
        ret = linchn.setLinVersion(LinVersion.Version2_0)
        if ret != RESULT.SUCCESS:
            print('setLinVersion', ret)
            return ret, []
    return RESULT.SUCCESS, chninstance_list

'''
 * @brief exit_demo 退出应用
 * @param chnlist LIN通道实例
'''
def exit_demo(chnlist: list):
    for linchn in chnlist:
        ret = linchn.close()
        if ret != RESULT.SUCCESS:
            print('continue:', ret)
    ret = SDev_Global.LibExit() # 清除连接、结束后台线程等
    print('LibExit', ret)
    
'''
 * @brief unload_ldf 卸载已经加载的数据库
 * @param channel1 被卸载通道1实例
 * @param channel2 被卸载通道2实例
'''
def unload_ldf(channel1: SDev_LIN, channel2: SDev_LIN):
    ret = channel1.unLoadLdfFile()
    if ret != RESULT.SUCCESS:
        print('unLoadLdfFile', ret)
    ret = channel2.unLoadLdfFile()
    if ret != RESULT.SUCCESS:
        print('unLoadLdfFile', ret)
    
'''
 * @brief print_frameallsignals_rawvalue 打印某一帧消息里所有信号的原始值
 * @param channel SDev_LIN实例
 * @param framename 帧名称
 * @return 0=成功，其他=失败
'''
def print_frameallsignals_rawvalue(channel: SDev_LIN, framename: str):
    signalname_list = []
    ret = channel.getLinSignalsInFrame(framename, signalname_list)
    if ret != RESULT.SUCCESS:
        print('getLinSignalsInFrame', ret)
        return ret
    if len(signalname_list) > 0:
        signal_rawvalue = c_ulonglong(0)
        for signalname in signalname_list:
            ret = channel.getLinSignalRawValue(framename, signalname, signal_rawvalue)
            if ret != RESULT.SUCCESS:
                print('getLinSignalRawValue', ret)
                continue
            print(signalname, ':', signal_rawvalue.value)
    return RESULT.SUCCESS

'''
 * @brief sendandreceive_masterframe 从一个通道发送消息并从另一个通道接收消息并显示消息数据
 * @param channel1 发送通道实例
 * @param channel2 接收通道实例
 * @param framename 帧消息
 * @return 0=成功，其他=失败
'''
def sendandreceive_masterframe(channel1: SDev_LIN, channel2: SDev_LIN, framename: str):
    ret = channel1.linMasterSendFrame(framename) # 使用消息在数据库中的名称发送一帧消息
    if ret != RESULT.SUCCESS:
        print('linMasterSendFrame', ret)
        return ret
    flag = c_uint8(0) # 用于获取接收到的消息标志， bit0: =1传输方向为发送
    id = c_uint8(0)
    data = bytearray(b'')
    checksum = c_uint8(0)
    timestamp = c_uint64(0) # 时间戳
    errorcode = c_uint16(0) # 用于获取接收消息时是否发生错误，0没有发生，其他见SDev_Types tagErrCode
    msgname_buffer = bytearray(b'')
    max_waittime = 5000 # 当缓冲区没有数据时最长等待5s然后返回
    ret = channel2.recvLinMsgExt(flag, id, data, checksum, timestamp, errorcode, msgname_buffer, max_waittime)
    if ret != RESULT.SUCCESS:
        print('recvLinMsgExt', ret)
        return ret
    
    # 打印接收到的帧名和数据
    print('msgname_buffer', bytes(msgname_buffer).decode())
    print_frameallsignals_rawvalue(channel2, bytes(msgname_buffer).decode())
    return RESULT.SUCCESS

'''
 * @brief sendandreceive_slaveframe 从一个通道发送消息并从另一个通道接收消息并显示消息数据
 * @param master_channel 主节点通道实例
 * @param framename 帧消息
 * @return 0=成功，其他=失败
'''
def sendandreceive_slaveframe(master_channel: SDev_LIN, framename: str):
    ret = master_channel.linMasterSendFrameId(framename) # 使用消息在数据库中的名称发送一帧消息
    if ret != RESULT.SUCCESS:
        print('linMasterSendFrameId', ret)
        return ret
    
    flag = c_uint8(0) # 用于获取接收到的消息标志， bit0: =1传输方向为发送
    id = c_uint8(0)
    data = bytearray(b'')
    checksum = c_uint8(0)
    timestamp = c_uint64(0) # 时间戳
    errorcode = c_uint16(0) # 用于获取接收消息时是否发生错误，0没有发生，其他见SDev_Types.h tagErrCode
    msgname_buffer = bytearray(b'')
    max_waittime = 5000 # 当缓冲区没有数据时最长等待5s然后返回
    ret = master_channel.recvLinMsgExt(flag, id, data, checksum, timestamp, errorcode, msgname_buffer, max_waittime)
    if ret != RESULT.SUCCESS:
        print('recvLinMsgExt', ret)
        return ret
    # 打印接收到的帧名和数据
    print('msgname_buffer', bytes(msgname_buffer).decode())
    print_frameallsignals_rawvalue(master_channel, bytes(msgname_buffer).decode())
    return RESULT.SUCCESS

'''
 * @brief changeallsignals_inframe 修改帧的第一个信号值
 * @param slavechannel 通道实例
 * @param framename 帧名
 * @return 0=成功，其他=失败
'''
def changeallsignals_inframe(slavechannel: SDev_LIN, framename: str):
    signalname_list = [] # 该列表用于存储数据库中定义的信号，以字符串形式进行存储
    ret = slavechannel.getLinSignalsInFrame(framename, signalname_list)
    if ret != RESULT.SUCCESS:
        print('getLinSignalsInFrame', ret)
    if len(signalname_list) > 0:
        new_rawvalue = 1
        for signalname in signalname_list:
            ret = slavechannel.changeLinSignalRawValue(framename, signalname, new_rawvalue)
            if ret != RESULT.SUCCESS:
                print('changeLinSignalRawValue', ret)
    else:
        print('There no signal in frame:', framename)
    return RESULT.SUCCESS

'''
 * @brief sendandrecv_ldfmastermsg 使用主节点发报头和数据的方式收发数据库中的消息
 * @param channel1 发送数据的通道实例
 * @param channel2 接收数据的通道实例
'''
def sendandrecv_ldfmastermsg(channel1: SDev_LIN, channel2: SDev_LIN):
    msgname_list = [] # 该列表用于存储获取到的所有帧名称
    ret = channel1.getAllLinFrameNames(msgname_list)
    if ret != RESULT.SUCCESS:
        print('getAllLinFrameNames', ret)
        return
    ret = channel1.clearRecvQueue() # 收发前清空通道2，即接收通道的接收缓冲区
    if ret != RESULT.SUCCESS:
        print('clearRecvQueue', ret)
        return
    for msgname in msgname_list:
        # 先发信号值没被修改前的帧
        ret = sendandreceive_masterframe(channel1, channel2, msgname)
        if ret != RESULT.SUCCESS:
            print('sendandreceive_masterframe', ret)
            continue
        
        # 修改帧里的每一个信号
        ret = changeallsignals_inframe(channel1, msgname)
        if ret != RESULT.SUCCESS:
            print('changeallsignals_inframe', ret)
            continue
        
        # 再发送一次修改信号后的帧
        ret = sendandreceive_masterframe(channel1, channel2, msgname)
        if ret != RESULT.SUCCESS:
            print('sendandreceive_masterframe', ret)
            
'''
 * @brief sendandrecv_ldfslavemsg 使用主从节点的方式收发数据库中的消息
 * @param channel1 发送数据的通道实例
 * @param channel2 接收数据的通道实例
'''
def sendandrecv_ldfslavemsg(channel1: SDev_LIN, channel2: SDev_LIN):
    msgname_list = [] # 该列表用于存储ldf数据库中所有消息的帧名称
    ret = channel1.getAllLinFrameNames(msgname_list) # 获取帧名
    if ret != RESULT.SUCCESS:
        print('getAllLinFrameNames', ret)
        return
    ret = channel1.clearRecvQueue() # 收发前清空通道2，即接收通道的接收缓冲区
    if ret != RESULT.SUCCESS:
        print('clearRecvQueue', ret)
        return
    for msgname in msgname_list:
        ret = channel2.linSlaveSetFrame(msgname) # 配置从节点帧
        if ret != RESULT.SUCCESS:
            print('linSlaveSetFrame', ret)
            continue
        ret = sendandreceive_slaveframe(channel1, msgname)
        if ret != RESULT.SUCCESS:
            print('sendandreceive_slaveframe', ret)
            continue
        ret = channel2.linSlaveDelFrame(msgname) # 收发完成后删除配置好的从节点帧
        if ret != RESULT.SUCCESS:
            print('linSlaveDelFrame', ret)
            continue
        
'''
 * @brief loadldf 两个通道加载数据库
 * @param chnlist 通道实例列表
 * @return 成功返回0，失败返回其他
'''
def loadldf(chnlist: list):
    dllpath_buffer = bytearray(b'')
    ret = SDev_Global.getLibPath(dllpath_buffer)
    if ret != RESULT.SUCCESS:
        print('getLibPath', ret)
        return ret
    ldfpath = dllpath_buffer.decode() + r'\..\..\..\demodatabase\demoLDF.ldf'
    for channel in chnlist:
        ret = channel.loadLdfFile(ldfpath) # 通道1加载数据库
        if ret != RESULT.SUCCESS:
            print('loadLdfFile', ret)
            return ret
    return RESULT.SUCCESS

# 1.展示发送和接收ldf数据库中的LIN消息
def main():
    # 2.初始化库并启动驱动程序
    ret = SDev_Global.LibInitAndStartSDeviceManager()
    if ret != RESULT.SUCCESS:
        print('启动SDeviceManager失败，请检查路径是否有误')
        return 1
    # 3.打开lin1 lin3两个通道,并设置通信参数
    # 假设收发的两个通道名称为lin1 lin3，实际使用时需改为实际通道名称，
    # 实际通道名称见SDeviceManager界面，也可右击名称修改通道名
    lin1 = 'LIN1'
    lin3 = 'LIN3'
    channelname_list = [lin1, lin3]
    ret, channel_list = openandconfigure_linchannel(channelname_list)
    if ret != RESULT.SUCCESS:
        print('打开端口失败，请检查端口是否存在')
        exit_demo(channel_list)
        return 2
    # 4.加载数据库到两个通道
    ret = loadldf(channel_list)
    if ret != RESULT.SUCCESS:
        print('loadLdf:', ret)
        exit_demo(channel_list)
        return 4
    # 5.将数据库中的消息使用master发送报头和slave发送数据的模式收发，循环收发一遍数据库中所有消息
    sendandrecv_ldfslavemsg(channel_list[0], channel_list[1])
    # 6.将数据库中的消息使用master发送报头和数据的模式，循环收发一遍数据库中所有消息
    sendandrecv_ldfmastermsg(channel_list[0], channel_list[1])
    # 7.卸载通道上加载好的数据库
    unload_ldf(channel_list[0], channel_list[1])
    # 8.关闭lin1 lin3,退出库
    exit_demo(channel_list)
    return 0
main()