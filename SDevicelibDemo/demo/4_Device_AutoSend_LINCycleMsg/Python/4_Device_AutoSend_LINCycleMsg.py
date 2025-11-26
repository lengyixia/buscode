import sys
import os
from pathlib import Path
current_dir = os.path.dirname(os.path.abspath(__file__))
current_dir_path = Path(current_dir)
module_dir = current_dir_path.parent.parent.parent
print(str(module_dir))
sys.path.append(str(module_dir))
sys.path.append(str(module_dir) + '/SDK')

# Demo功能：
# 1. 展示使用SDeviceLib清除LIN仿真设备的周期性消息配置，并重新设置设备的LIN周期性消息，
# 使用周期性消息功能时，设备工作在Master模式
# 2. 初始化库并启动驱动程序
# 3. 先清空原有周期性消息
# 4. 逐个设置周期性消息，从0到8
# 5. 周期性消息永久保存
# 6. 关闭通道，退出库
#
# 运行条件：
# 1. 连接上鼎煜汽车仿真设备并打开SDeviceManager
# 2. 有名称为Lin1的通道
# 3. 在BusSimulyzer 的Trace上查看发送的周期性消息
# 4. CAN和LIN的周期性消息配置方法一致，以Lin为例
# 5. 编译条件：Python 3.x

from SDK.PythonLib.SDev_LIN import *

'''
 * @brief exit_demo 退出应用
 * @param lin_chn SDev_LIN实例对象
'''
def exit_demo(lin_chn: SDev_LIN):
    if lin_chn is not None:
        result = lin_chn.close() # 关闭通道
        print('close', result)
    result = SDev_Global.LibExit() # 清除连接，结束后台线程
    print('LibExit', result)
    
'''
 * @brief set_cycle_msg 配置周期性消息
 * @param lin_chn SDev_LIN实例对象
 * @return true=配置成功，false=配置失败
'''
def set_cycle_msg(lin_chn: SDev_LIN):
    # 3.先清空原有周期性消息
    # 当index传入-1时，清除所有周期性消息，当传入0-15时，清除该通道的对应index的条目
    result = lin_chn.delCycleMsgInHw(-1) # 清空LIN1通道所有周期性消息
    if result != RESULT.SUCCESS:
        print('delCycleMsgInHw', result)
        return False
    
    message = TxDataMessage()
    msg_id = TXMessageID()
    msg_id.linid.linid = 1 # Lin ID=0X01
    data = b'\x01\x13\x11\x01\xe2\xf3'
    option = OPTION()
    option.lin_option.need_add_checksum = 0 # 不使用自定义checksum值
    message.messageID = msg_id
    message.dataLeng = len(data)
    message.data = data
    message.option = option
    
    # 4.逐个设置周期性消息，从0到8
    # 每个LIN通道最多可设置16条周期性消息，周期性可以只发header或者发送header+数据
    # 每个index控制配置第几条
    # 周期的算法：LIN发送一条报文约需要15ms
    # 所以周期不能小于所有周期性条目*15ms，否则可能引发LIN总线超载，引起通信异常
    result = lin_chn.setCycleMsgInHw(0, 500, 15, message) # 设置第0帧周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    
    message.messageID.linid.linid = 2 # 修改LIN ID
    # 配置此周期性消息只发HEADER
    message.data = b''
    message.dataLeng = 0
    result = lin_chn.setCycleMsgInHw(1, 500, 15, message) # 设置第1帧周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    
    message.messageID.linid.linid = 3 # 修改LIN ID
    # 配置此周期性消息发头和数据
    message.data = data
    message.dataLeng = len(data)
    result = lin_chn.setCycleMsgInHw(2, 500, 15, message) # 设置第2帧周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    
    message.messageID.linid.linid = 4 # 修改LIN ID
    data = b'\x04\x13\x11\x01\xe2\xf3'
    message.data = data
    message.dataLeng = len(data)
    result = lin_chn.setCycleMsgInHw(3, 500, 15, message) # 设置第3帧周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    
    message.messageID.linid.linid = 5 # 修改LIN ID
    data = b'\x05\x13\x11\x01\xe2\xf3'
    message.data = data
    message.dataLeng = len(data)
    result = lin_chn.setCycleMsgInHw(4, 500, 15, message) # 设置第4帧周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    
    message.messageID.linid.linid = 6 # 修改LIN ID
    data = b'\x06\x13\x11\x01\xe2\xf3'
    message.data = data
    message.dataLeng = len(data)
    result = lin_chn.setCycleMsgInHw(5, 500, 15, message) # 设置第5帧周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    
    message.messageID.linid.linid = 7 # 修改LIN ID
    data = b'\x07\x13\x11\x01\xe2\xf3'
    message.data = data
    message.dataLeng = len(data)
    result = lin_chn.setCycleMsgInHw(6, 500, 15, message) # 设置第6帧周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    
    message.messageID.linid.linid = 8 # 修改LIN ID
    data = b'\x08\x13\x11\x01\xe2\xf3'
    message.data = data
    message.dataLeng = len(data)
    result = lin_chn.setCycleMsgInHw(7, 500, 15, message) # 设置第7帧周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    
    message.messageID.linid.linid = 9 # 修改LIN ID
    data = b'\x09\x13\x11\x01\xe2\xf3'
    message.data = data
    message.dataLeng = len(data)
    result = lin_chn.setCycleMsgInHw(8, 500, 15, message) # 设置第1帧周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    
    result = lin_chn.setCycleMsgEnabled(-1, True) # 使能已经配置的所有周期性消息
    if result != RESULT.SUCCESS:
        print('setCycleMsgEnabled', ret)
        return False
    return True
    
'''
 * @brief save_cyclicmessage_to_hardware 永久保存周期性消息到下位机
 * @param lin_chn WizbusLIN实例对象
'''
def save_cyclicmessage_to_hardware(lin_chn: SDev_LIN):
    device_name = bytearray(b'')
    result = lin_chn.getDeviceName(device_name) # 获取Lin1通道所属设备名
    print('getDeviceName', result)
    # 保存LIN仿真设备的参数配置，如果有周期性消息配置且使能，则在之后每次上电时自动发送配置的周期性消息
    result = SDev_Global.saveUserConfig(device_name.decode()) # 将内存中设备的所有参数都永久保存到flash中，周期性消息也会永久保存
    print('save_user_config', result)
    
# 1.展示使用SDeviceLib永久设置盒子的Lin周期性消息
def main():
    # 2.初始化库并启动驱动程序
    result = SDev_Global.LibInitAndStartSDeviceManager()
    if result != RESULT.SUCCESS:
        print('启动iEngine_Pro失败，请检查路径是否有误')
        return 1

    queue_size = 3000 # 设置Lin1通道可缓存3000帧消息
    lin1_chn = SDev_LIN('LIN1', queue_size) # 实例"Lin1"通道
    result = lin1_chn.open() # 使能该通道
    if result != RESULT.SUCCESS:
        print('open', result)
        exit_demo(None)
        return 2
    
    result = set_cycle_msg(lin1_chn)
    if result == False:
        print('set_cycle_msg', result)
        exit_demo(lin1_chn)
        return 3
    
    # 5.周期性消息永久保存
    result = save_cyclicmessage_to_hardware(lin1_chn)
    
    # 6.关闭通道，退出库
    exit_demo(lin1_chn)
    
    return 0

# 定义程序入口
if __name__ == "__main__":
    # 调用主函数，启动程序
    main()