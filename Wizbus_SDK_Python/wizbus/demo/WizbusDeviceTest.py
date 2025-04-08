import sys
import os

# 获取当前脚本所在的目录
current_dir = os.path.dirname(os.path.abspath(__file__))
# 获取上一级目录的路径
parent_dir = os.path.dirname(current_dir)
# 将上一级目录添加到 sys.path
sys.path.append(parent_dir)

from WizbusDevice import *
WizbusGlobal.LibInit()

time.sleep(5)

device1 = WizbusDevice('WBMHG1235')
ret = device1.setTriggerInEnable(False)
print('setTrggerInEnable', ret)
state1 = c_uint32(0)
ret = device1.readTriggerInState(state1)
print('readTriggerInState', ret)
print(state1.value)
time.sleep(5)
ret = device1.setTriggerInEnable(True)
print('setTrggerInEnable', ret)
state1 = c_uint32(0)
ret = device1.readTriggerInState(state1)
print('readTriggerInState', ret)
print(state1.value)



def deviceCallBack(state: int):
        print('state', state)
Rxmes  = CFUNCTYPE(None, c_int)
callback = Rxmes(deviceCallBack)
ret = device1.setTriggerInStateChangeCallback(callback)
print('setTriggerInStateChangeCallback', ret)

time.sleep(5)
ret = device1.setTriggerInEnable(False)
time.sleep(5)
print('clearTriggerInStateChangeCallback', ret)
ret = device1.triggerOut(1, 2)