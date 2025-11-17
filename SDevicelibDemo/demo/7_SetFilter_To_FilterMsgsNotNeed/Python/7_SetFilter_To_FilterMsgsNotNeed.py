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
# 1. 展示对CAN通道接收到的消息使用ID进行过滤
# 2. 初始化库并启动驱动程序
# 3. 向总线安装消息过滤器
# 4. 清空接收队列
# 5. 接收1000帧消息，从控制台查看是否实现了过滤效果
# 6. 关闭通道，退出库

# 运行条件：
# 1. 连接上鼎煜汽车Wizbus盒子并打开iEngine
# 2. 存在名称为CAN1和CAN2的两个通道，且可互相通信
# 3. 先运行cyclicMessage demo从CAN1发送周期性消息
# 4. CAN和LIN的消息过滤方式一样，以CAN为例
# 5. 运行环境：Python 3.x（需匹配相关库的版本要求）

from PythonLib.WizbusGlobal import *
from PythonLib.WizbusCAN import *

'''
 * @brief openCanChannel 打开用于诊断的端口并设置总线参数
 * @param channelName 通道名
 * @return 成功返回0，失败返回其他
'''
def open_and_configure_can_channel(chn_name: str):
    buffer_size = 2000 # CAN1通道可缓存2000帧消息
    can_chn = WizbusCAN(chn_name, buffer_size)
    result = can_chn.open()
    if result != RESULT.SUCCESS:
        print('open', result)
        return result, can_chn
    # 设定是否启用CAN FD和BRS.设备出厂时默认启动CANFD和BRS
    enable_canfd = True # 启用CAN FD功能
    enable_canfd_brs = True # 启用可变波特率
    result = can_chn.set_canfd_option(enable_canfd, enable_canfd_brs)
    if result != RESULT.SUCCESS:
        print('set_canfd_option', result)
        return result, can_chn
    # 设置CAN总线仲裁段波特率,设备出厂时默认值500Kbps，如果波特率与ECU不匹配将导致通信失败可选
    result = can_chn.setCanBaudrate(CanBaudrate.BAUDRATE_500000)
    if result != RESULT.SUCCESS:
        print('setCanBaudrate', result)
        return result, can_chn
    # 设置CAN FD数据段波特率，默认2Mbps
    result = can_chn.setCanDataBaudrate(CanBaudrate.BAUDRATE_2000000)
    if result != RESULT.SUCCESS:
        print('setCanDataBaudrate', result)
        return result, can_chn
    
    # 设置采样点的过程为可选，如被诊断ECU和WIZBUS总线已经可正常通信，可跳过这一步，
    # 也可使用BusInsight_Pro设置采样点,如采样点设置错误可能会无法通信或者通信不稳定
    # 如默认值不符合需求，到BusInsight_Pro->Hardware Setting->CAN Settings获取相应参数
    # 设备出厂时仲裁段默认采样点85%，数据段默认采样点85%

    # 设置仲裁段采样点为80%
    sample_point = SamplePoint()
    sample_point.baudrate = CanBaudrate.BAUDRATE_500000
    sample_point.sample = 80.0
    sample_point.pro_seg = 0
    sample_point.phase_seg1 = 14
    sample_point.phase_seg2 = 3
    sample_point.preDivider = 3
    sample_point.rJumpwidth = 1
    
    user_custom_sample_point = True # 使用用户自定义的采样点
    id_datafield = False # 设置仲裁段
    result = can_chn.setCanSamplePoint(sample_point, user_custom_sample_point, id_datafield)
    if result != RESULT.SUCCES:
        print('setCanSamplePoint', result)
        return result
    return RESULT.SUCCESS

'''
 * @brief exitDemo 退出库
 * @param channelName CAN通道名称
'''
def exit_demo(chn_can: WizbusCAN):
    result = chn_can.close() # 关闭通道
    print('close', result)
    result = WizbusGlobal.LibExit() # 清除连接、结束后台线程等
    print('LibExit', result)

'''
 * @brief setFilter 安装过滤器
 * @param channelName 被安装过滤器的通道名称
 * @return
'''
def set_filter(chn_can: WizbusCAN):
    # 添加消息过滤
    message_filter = MessageFilter()
    message_filter.filtermode = FilterMode.Black  # 黑名单模式，ID名单中的不接收
    message_filter.directionfilter = FilterDirection.BothRxAndTx  # RX和TX都可以通过
    id_blackList = (RxDataMessage * 2)()
    filter_type  = FilterType.IdList
    if filter_type == 0: # id段过滤
        print('IdSegment')
        message_filter.filtertype = FilterType.IdSegment
        id_blackList[0].canid.canid = 0x03
        id_blackList[1].canid.canid = 0x06
        message_filter.idList = id_blackList
    elif filter_type == 1: # mask过滤
        # 掩码和模板计算规则：
        # 掩码中值为1的位，需要比较被过滤的ID与模板中对应位是否相同，相同则匹配成功
        # 掩码中值为0的位，被过滤的ID中对应位无需比较（无论值是什么都不影响匹配）
        # 下面有一些例子可供参考
        print('IdMask')
        message_filter.filterType=FilterType.IdMask
        id_blackList[0].canid.canid = 0x03 # 模板
        id_blackList[1].canid.canid = 0x0F # 掩码，此组合过滤掉ID为0x3的帧（因为是黑名单）
        
        id_blackList[0].canid.canid=0x03   # 模板
        id_blackList[1].canid.canid=0x03;  # 掩码，此组合过滤掉0x03-0xf3的帧（因为是黑名单）

        id_blackList[0].canid.canid=0x05;  # 模板
        id_blackList[1].canid.canid=0x04;  # 掩码，此组合过滤掉ID的bit2为1的所有帧

        id_blackList[0].canid.canid=0x05;  # 模板
        id_blackList[1].canid.canid=0x05;  # 掩码，此组合过滤掉ID的bit2和bit0为1的所有帧

        id_blackList[0].canid.canid=0x05;  # 模板
        id_blackList[1].canid.canid=0x0D;  # 掩码，此组合过滤掉ID的bit2和bit0为1,bit3为0的所有帧
        
        message_filter.idList = id_blackList
    elif filter_type == 2: # id列表过滤
        print('IdList')
        message_filter.filterType=FilterType.IdList
        id_blackList[0].canid.canid = 0x03
        id_blackList[1].canid.canid = 0x05 # 过滤掉ID为0x03和0x05的帧
        message_filter.idLeng = len(id_blackList)
        message_filter.idList = id_blackList
    
    result = chn_can.setFilter(message_filter)
    if result != RESULT.SUCCESS:
        print('setFilter', result)
        return result
    # 4.清空接收队列
    result = chn_can.clearRecvQueue()
    if result != RESULT.SUCCESS:
        print('clearRecvQueue', result)
        return result
    return RESULT.SUCCESS

'''
 * @brief checkFilterResult 检验过滤效果，即查看是否接收到周期性消息demo配置好的0x03 和0x05消息
 * @param channelName 安装了过滤器的通道
 * @return 0=安装过滤器成功，其他失败
'''
def check_filter_result(chn_can:WizbusCAN):
    enable_receive = True
    result = chn_can.setRecieveEanbled() # 使能通道接收数据
    if result != RESULT.SUCCESS:
        print('setRecieveEanbled', result)
        return result
    frame_count = 0
    max_waittime = 500
    buffer_len = 500
    message = RxDataMessage()
    while frame_count < 1000: # 循环接收1000帧消息
        buffer_len = 500
        result = chn_can.recvMsgBlocked()

# 1.展示对CAN通道接收到的消息使用ID进行过滤
def main():
    result = WizbusGlobal.LibInit('')
    if result != RESULT.SUCCESS:
        print('启动iEngine_Pro失败，请检查路径是否有误')
        return 1
    can2_chn = 'CAN2'
    result, chn_can = open_and_configure_can_channel(can2_chn)
    if result != RESULT.SUCCESS:
        print('open_and_configure_can_channel', result)
        return 2
    # 3.向总线安装消息过滤器
    
    # 5.接收1000帧消息，从Console中查看是否实现了过滤效果
    result = check_filter_result(chn_can)
    if result != RESULT.SUCCESS:
        print('check_filter_result', result)
        exit_demo(chn_can)
        return 4
    exit_demo(chn_can)
    return 0
        