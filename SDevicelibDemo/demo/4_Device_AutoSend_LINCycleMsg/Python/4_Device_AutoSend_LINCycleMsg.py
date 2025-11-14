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
# 1. 展示使用Wizbus SDK永久设置盒子的CAN周期性消息
# 2. 初始化库并启动驱动程序
# 3. 先清空原有周期性消息
# 4. 逐个设置周期性消息，从0到8
# 5. 周期性消息永久保存
# 6. 关闭通道，退出库

# 运行条件：
# 1. 连接上鼎煜汽车Wizbus盒子并打开iEngine
# 2. 存在名称为CAN1的通道
# 3. 在BusInsight_Pro的Trace上查看发送的周期性消息
# 4. CAN和LIN的周期性消息配置方法一致，以CAN为例
# 5. 运行环境：Python 3.x（需匹配相关库的版本要求）

from PythonLib.WizbusGlobal import *
from PythonLib.WizbusLin import *

'''
 * @brief exitDemo 退出应用
 * @param channelName CAN通道名称
'''
def exit_demo(lin_chn: WizbusLIN):
    result = lin_chn.close() # 关闭通道
    print('close', result)
    result = WizbusGlobal.LibExit()
    print('LibExit', result)
    
'''
 * @brief setCycleMsg 配置周期性消息
 * @param channel 通道名称
 * @return true=配置成功，false=配置失败
'''
def set_cycle_msg(lin_chn: WizbusLIN):
    # 3.先清空原有周期性消息
    result = lin_chn.delCycleMsgInHw(-1) # 清空CAN1通道所有周期性消息
    if result != RESULT.SUCCESS:
        print('delCycleMsgInHw', result)
        return False
    message = TxDataMessage()
    msg_id = TXMessageID()
    msg_id.canid.canid = 1 # CAN ID=0X01
    data = b'\x01\x13\x11\x01\xe2\xf3'
    option = OPTION()
    option.CanOption.option = 0 # 不使用CAN FD
    option.CanOption.frameType = 0 # 发送数据帧
    message.messageID = msg_id
    message.dataLeng = len(data)
    message.data = data
    message.option = option
    
    # 4.逐个设置周期性消息，从0到8
    result = lin_chn.setCycleMsgInHw(0, 500, 15, message) # 设置第0帧周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    result = lin_chn.setCycleMsgEnabled(0, True)
    if result != RESULT.SUCCESS:
        print('setCycleMsgEnabled', result)
        return False
    
    message.messageID.canid.canid = 2 # 修改CAN ID
    data = b'\x02\x13\x11\x01\xe2\xf3'
    result = lin_chn.setCycleMsgInHw(1, 500, 15, message) # 设置第1帧周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    result = lin_chn.setCycleMsgEnabled(1, True)
    if result != RESULT.SUCCESS:
        print('setCycleMsgEnabled', result)
        return False
    
    message.messageID.canid.canid = 3 # 修改CAN ID
    data = b'\x03\x13\x11\x01\xe2\xf3'
    result = lin_chn.setCycleMsgInHw(2, 500, 15, message) # 设置第1帧周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    result = lin_chn.setCycleMsgEnabled(2, True)
    if result != RESULT.SUCCESS:
        print('setCycleMsgEnabled', result)
        return False
    
    message.messageID.canid.canid = 4 # 修改CAN ID
    data = b'\x04\x13\x11\x01\xe2\xf3'
    result = lin_chn.setCycleMsgInHw(3, 500, 15, message) # 设置第1帧周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    result = lin_chn.setCycleMsgEnabled(3, True)
    if result != RESULT.SUCCESS:
        print('setCycleMsgEnabled', result)
        return False
    
    message.messageID.canid.canid = 5 # 修改CAN ID
    data = b'\x05\x13\x11\x01\xe2\xf3'
    result = lin_chn.setCycleMsgInHw(4, 500, 15, message) # 设置第1帧周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    result = lin_chn.setCycleMsgEnabled(4, True)
    if result != RESULT.SUCCESS:
        print('setCycleMsgEnabled', result)
        return False
    
    message.messageID.canid.canid = 6 # 修改CAN ID
    data = b'\x06\x13\x11\x01\xe2\xf3'
    result = lin_chn.setCycleMsgInHw(5, 500, 15, message) # 设置第1帧周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    result = lin_chn.setCycleMsgEnabled(5, True)
    if result != RESULT.SUCCESS:
        print('setCycleMsgEnabled', result)
        return False
    
    message.messageID.canid.canid = 7 # 修改CAN ID
    data = b'\x07\x13\x11\x01\xe2\xf3'
    result = lin_chn.setCycleMsgInHw(6, 500, 15, message) # 设置第1帧周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    result = lin_chn.setCycleMsgEnabled(6, True)
    if result != RESULT.SUCCESS:
        print('setCycleMsgEnabled', result)
        return False
    
    message.messageID.canid.canid = 8 # 修改CAN ID
    data = b'\x08\x13\x11\x01\xe2\xf3'
    result = lin_chn.setCycleMsgInHw(7, 500, 15, message) # 设置第1帧周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    result = lin_chn.setCycleMsgEnabled(7, True)
    if result != RESULT.SUCCESS:
        print('setCycleMsgEnabled', result)
        return False
    
    message.messageID.canid.canid = 9 # 修改CAN ID
    data = b'\x09\x13\x11\x01\xe2\xf3'
    result = lin_chn.setCycleMsgInHw(8, 500, 15, message) # 设置第1帧周期性消息，周期为500毫秒，延时为15毫秒
    if result != RESULT.SUCCESS:
        print('setCycleMsgInHw', result)
        return False
    result = lin_chn.setCycleMsgEnabled(8, True)
    if result != RESULT.SUCCESS:
        print('setCycleMsgEnabled', result)
        return False