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

# Demo功能：
# 1. 展示使用SDeviceLib清除CAN仿真设备的周期性消息配置，并重新设置设备的CAN周期性消息
# 2. 初始化库并启动驱动程序
# 3. 先清空原有周期性消息
# 4. 逐个设置周期性消息，从0到8（每个通道最大16条）
# 5. 周期性消息永久保存
# 6. 关闭通道，退出库
# 7. 用户可以在我司的仿真软件中查看周期性消息的发送情况，也可以通道相关API读取已经发送的周期性消息

# 运行条件：
# 1. 连接上鼎煜汽车Wizbus盒子并打开SDeviceManager
# 2. 存在名称为CAN1的通道
# 3. 在BusSimulyzer的Trace上查看发送的周期性消息
# 4. CAN和LIN的周期性消息配置方法一致，以CAN为例
# 5. 运行环境：Python 3.x（需匹配相关库的版本要求）

from SDev_CAN import *

'''
 * @brief exit_demo 退出应用
 * @param can_chn SDev_CAN实例对象
'''
def exit_demo(can_chn: SDev_CAN):
    if can_chn is not None:
        result = can_chn.close() # 关闭通道
        print('close', result)
    
    result = SDev_Global.LibExit() # 清除连接、结束后台线程等
    print('LibExit', result)
    
'''
 * @brief set_cycle_msg 配置周期性消息
 * @param can_chn SDev_CAN实例对象，基于此进行CAN相关操作
 * @return true=配置成功，false=配置失败
'''
def set_cycle_msg(can_chn: SDev_CAN):
    # 3.先清空原有周期性消息
    # 当index传入-1时，清除所有周期性消息，当传入0-15时，清除该通道的对应的index的条目
    result = can_chn.delCycleMsgInHw(-1) # 清空CAN1通道所有周期性消息
    if result != RESULT.SUCCESS:
        print('delCycleMsgInHw', result)
        return False
    
    message = TxDataMessage()
    msg_id = TXMessageID()
    msg_id.canid.canid = 1 # CAN ID=0X01
    
    data = b'\x01\x13\x11\x01\xe2\xf3'
    option = OPTION()
    # option: bit7:是否使用CAN FD，bit6：是否brs，其他bit为0
    option.can_option.option = 0 # 不使用CAN FD
    option.can_option.frame_type = 0 # 发送数据帧
    message.messageID = msg_id
    message.dataLeng = len(data)
    message.data = data
    message.option = option
    # 4.逐个设置周期性消息，从0到8
    # 每个通道最多可设置16条周期性消息，通过index参数控制配置第几条，index范围0-15
    result = can_chn.setCycleMsgInHw(0, 500, 15, message) # 设置index为0的周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    
    message.messageID.canid.canid = 2 # 修改CAN ID
    data = b'\x02\x13\x11\x01\xe2\xf3' # 修改第一个字节
    message.dataLen = len(data)
    message.data = data
    result = can_chn.setCycleMsgInHw(1, 500, 15, message) # 置index为1的周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    
    message.messageID.canid.canid = 3 # 修改CAN ID
    data = b'\x03\x13\x11\x01\xe2\xf3' # 修改第一个字节
    message.dataLeng = len(data)
    message.data = data
    result = can_chn.setCycleMsgInHw(2, 500, 15, message) # 置index为2的周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    
    message.messageID.canid.canid = 4 # 修改CAN ID
    data = b'\x04\x13\x11\x01\xe2\xf3' # 修改第一个字节
    message.dataLeng = len(data)
    message.data = data
    result = can_chn.setCycleMsgInHw(3, 500, 15, message) # 置index为3的周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    
    message.messageID.canid.canid = 5 # 修改CAN ID
    data = b'\x05\x13\x11\x01\xe2\xf3' # 修改第一个字节
    message.dataLeng = len(data)
    message.data = data
    result = can_chn.setCycleMsgInHw(4, 500, 15, message) # 置index为4的周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    
    message.messageID.canid.canid = 6 # 修改CAN ID
    data = b'\x06\x13\x11\x01\xe2\xf3' # 修改第一个字节
    message.dataLeng = len(data)
    message.data = data
    result = can_chn.setCycleMsgInHw(5, 500, 15, message) # 置index为5的周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    
    message.messageID.canid.canid = 7 # 修改CAN ID
    data = b'\x07\x13\x11\x01\xe2\xf3' # 修改第一个字节
    message.dataLeng = len(data)
    message.data = data
    result = can_chn.setCycleMsgInHw(6, 500, 15, message) # 置index为6的周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    
    message.messageID.canid.canid = 8 # 修改CAN ID
    data = b'\x08\x13\x11\x01\xe2\xf3' # 修改第一个字节
    message.dataLeng = len(data)
    message.data = data
    result = can_chn.setCycleMsgInHw(7, 500, 15, message) # 置index为7的周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    
    message.messageID.canid.canid = 9 # 修改CAN ID
    data = b'\x09\x13\x11\x01\xe2\xf3' # 修改第一个字节
    message.dataLeng = len(data)
    message.data = data
    result = can_chn.setCycleMsgInHw(8, 500, 15, message) # 置index为8的周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    
    # 使能周期性消息：消息刚配置到仿真设备是不使能的，使能之后才开始发送
    # 通过index 控制使能第几条，index为-1时，为使能所有
    ret = can_chn.setCycleMsgEnabled(-1, True) # 使能已经配置的所有周期性消息
    if ret != RESULT.SUCCESS:
        print('setCycleMsgEnabled', ret)
        return False
    return True

'''
 * @brief save_cyclemsg_tohardware 永久保存周期性消息到下位机
 * @param can_chn SDev_CAN实例对象
'''
def save_cyclemsg_tohardware(can_chn: SDev_CAN):
    device_name = bytearray(b'')
    result = can_chn.getDeviceName(device_name) # 获取CAN1通道所属设备名
    print('getDeviceName', device_name.decode())
    print('getDeviceName', result)
    # 保存CAN仿真设备的参数配置，如果有周期性消息配置且使能，则在之后每次上电时自动发送配置的周期性消息
    result = SDev_Global.saveUserConfig(device_name.decode()) # 将内存中设备的所有参数都永久保存到flash中，周期性消息也会永久保存
    print('save_user_config', result)

# 1.展示使用SDeviceLib永久设置盒子的CAN周期性消息
def main():
    # 2.初始化库并启动驱动程序
    result = SDev_Global.LibInitAndStartSDeviceManager()
    if result != RESULT.SUCCESS:
        print('启动iEngine_Pro失败，请检查路径是否有误"<<endl')
        return 1
    
    can_chns = []
    SDev_Global.getAvaliableChannel(Protocol.BusCAN, can_chns)
    
    can1_str = 'CAN1' # 假设获取到的通道名有CAN1
    queue_size = 3000 # 设置CAN1通道可缓存3000帧消息
    can1_chn = SDev_CAN(can1_str, queue_size)
    result = can1_chn.open() # 打开"CAN1"通道,即使能该通道,同时使能通道接收功能
    if result != RESULT.SUCCESS:
        print('open', result)
        return 2
    
    result = set_cycle_msg(can1_chn)
    if result == False:
        exit_demo(can1_chn)
        print('set_cycle_msg', result)
        return 3
        
    # 5.周期性消息永久保存
    save_cyclemsg_tohardware(can1_chn)
    
    # 6.关闭通道，退出库
    exit_demo(can1_chn)
    return 0

# 定义程序入口
if __name__ == "__main__":
    # 调用主函数，启动程序
    main()