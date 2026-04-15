import sys
import os
from pathlib import Path
current_dir = os.path.dirname(os.path.abspath(__file__))
current_dir_path = Path(current_dir)
module_dir = current_dir_path.parent.parent.parent
print(str(module_dir))
sys.path.append(str(module_dir))
sys.path.append(str(module_dir) + '/SDK')

from SDK.PythonLib.Debus_A2B import *

'''
Demo实现的功能：展示使用DebusCommLib调用A2BAPI完成A2B参数配置功能
具体实现：
1.初始化Debus Dll
2.发现A2B设备
3.打开A2B1
4.设置A2B工作模式为主机模式
5.设置设备工作参数
6.设置respcycle
7.发现从机
8.配置从节点参数
9.配置注入源

Demo运行条件：
@.连接上鼎煜汽车A2B仿真设备
@.有一个从机与仿真设备A2B1接口连接
4.编译条件：C++11及以上版本
'''
from time import *

# 1.初始化Lib并启动IEnginePro
ret = Debus_Global.LibInitAndStartDebusManager()
if ret != RESULT.SUCCESS:
    print("Dll init Error")
    exit(-1)

# 2.发现A2B设备
chn_list = []
ret = Debus_A2B.get_a2b_chns(chn_list)
if ret != RESULT.SUCCESS:
    print('Find A2B channel failed!')
    exit(-2)
print('Available Channels:')
for a2b_chn in chn_list:
    print(a2b_chn + ' ')

# 3.实例化并打开A2B通道，这里使用A2B1
a2b_chn1 = Debus_A2B('A2B1', 1000)
ret = a2b_chn1.open_a2b_chn()
if ret != RESULT.SUCCESS:
    print('Open A2B channel failed')
    exit(-3)

# 4.设置A2B工作模式为主机模式
ret = a2b_chn1.set_a2b_workmode(1)
if ret != RESULT.SUCCESS:
    print('A2B work mode config failed')
    exit(-4)

# 5.设置A2B设备工作参数

ret = a2b_chn1.set_slot_bitsize(4, 4)
if ret != RESULT.SUCCESS:
    print('Slot size config failed!')
    exit(-5)

ret = a2b_chn1.set_slots_number(32, 0)
if ret != RESULT.SUCCESS:   
    print('Slot number config failed!')
    exit(-6)

ret = a2b_chn1.set_tdm_para(1, 4, 1)
if ret != RESULT.SUCCESS:   
    print('Tdm para config failed!')
    exit(-7)

# 6.设置respcycle
ret = a2b_chn1.set_respcycle(0xe1)
if ret != RESULT.SUCCESS:   
    print('Resp Cycle config failed!')
    exit(-8)

# 7.发现从机
slave_number = c_uint8(0)
ret = a2b_chn1.find_slavenodes(slave_number)
if ret != RESULT.SUCCESS:  
    print('Slave nodes find failed!')
    exit(-9)

# 8.配置从节点参数
slave_paras = (A2BSlaveNodePara * 1)()
slave_paras[0].slaveIndex = 0
slave_paras[0].dnSlots = 0x20
slave_paras[0].upSlots = 0x00
slave_paras[0].i2sgCfg = 0x64
slave_paras[0].i2sCfg = 0x3b
slave_paras[0].idnSlots = 0x80
slave_paras[0].iupSlots = 0x00
slave_paras[0].i2cCfg = 0x00
slave_paras[0].upMask0 = 0x00
slave_paras[0].upMask1 = 0x00
slave_paras[0].upMask2 = 0x00
slave_paras[0].upMask3 = 0x00
slave_paras[0].upOffset = 0x00
slave_paras[0].dnMask0 = 0xff
slave_paras[0].dnMask1 = 0xff
slave_paras[0].dnMask2 = 0xff
slave_paras[0].dnMask3 = 0xff
slave_paras[0].dnOffset = 0x00
slave_paras[0].fmtSlot = 0x44
ret = a2b_chn1.set_slavepara(slave_paras, 1)
if ret != RESULT.SUCCESS:
    print('Slave para config failed!')
    exit(-10)

ret = a2b_chn1.config_slavepara_tonodes()
if ret != RESULT.SUCCESS:
    print('Slave para save failed!')
    exit(-11)

# 9.配置注入源
# # 设置注入源为AUX
# ret = a2b_chn1.set_audio_input_source(0)
# if ret != RESULT.SUCCESS:
#     print('Audio input source failed!')
#     exit(-12)

# # 设置注入源音量
# ret = a2b_chn1.set_audio_inputvolume(0, 20)
# if ret != RESULT.SUCCESS:
#     print('Audio input volume failed!')
#     exit(-13)

# 设置注入源为内置音频可以设置其频率
ret = a2b_chn1.set_audio_input_source(1)
if ret != RESULT.SUCCESS:
    print('Audio input source failed!')
    exit(-12)

# 设置注入源音量
ret = a2b_chn1.set_audio_inputvolume(0, 20)
if ret != RESULT.SUCCESS:
    print('Audio input volume failed!')
    exit(-13)

# 设置注入源频率内置音频特有
ret = a2b_chn1.set_inside_audiosource_frequency(2000)
if ret != RESULT.SUCCESS:
    print('Inside audio frequency config failed!')
    exit(-14)

# 设置注入源通道映射关系
left_slots = [0, 2, 4, 6, 8]
right_slots = [1, 3, 5, 7, 9]
ret = a2b_chn1.set_audio_input_slotsmapping(left_slots, right_slots)
if ret != RESULT.SUCCESS:
    print('Audio input slots mapping config failed!')
    exit(-15)

sleep(100)