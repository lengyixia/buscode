from WizbusGlobal import *
from RespResult import *
class WizbusDevice:
    def __init__(self, devName: str):
        self.devName = devName
        self.dll = WizbusGlobal.dll

    # 使能/禁用TriggerIn
    # ifEnable: True:使能TriggerIn False:禁用TriggerIn
    # 成功返回RESULT.SUCCESS，失败返回见RespResult模块的RESULT
    def setTriggerInEnable(self, ifEnable: bool):
        nm = bytes(self.devName, 'utf-8')
        flag = 1 if ifEnable else 0
        ret = self.dll.wbSetTrggerInEnable(c_char_p(nm), c_uint8(flag))

        return RESULT(ret)
    
    # 读取TriggerIn状态
    # state: 用户传入用于获取TriggerIn状态的变量
    # 成功返回RESULT.SUCCESS，失败返回见RespResult模块的RESULT
    def readTriggerInState(self, state: c_uint32):
        nm = bytes(self.devName, 'utf-8')
        ret = self.dll.wbReadTriggerInState(c_char_p(nm), byref(state))

        return RESULT(ret)
    
    # 设置下位机上报TriggerIn状态的回调函数
    # 示例
    # def deviceCallBack(state: int):
    #     print('state', state)
    # Rxmes  = CFUNCTYPE(None, c_int)
    # callback = Rxmes(deviceCallBack)
    # device1.setTriggerInStateChangeCallback(callback)
    # 成功返回RESULT.SUCCESS，失败返回见RespResult模块的RESULT
    def setTriggerInStateChangeCallback(self, func):
        nm = bytes(self.devName, 'utf-8')
        ret = self.dll.wbSetTriggerInStateChangeCallback(c_char_p(nm), func)

        return RESULT(ret)
    
    # 清除下位机上报triggerIn状态的回调函数
    # 成功返回RESULT.SUCCESS，失败返回见RespResult模块的RESULT
    def clearTriggerInStateChangeCallback(self):
        nm = bytes(self.devName, 'utf-8')
        ret = self.dll.wbClearTriggerInStateChangeCallback(c_char_p(nm))

        return RESULT(ret)
    
    # 设置triggerOut工作状态
    # index: 0:TriggerOut1 1:TriggerOut2  state: 1: output,0 : no output,2:tonggle
    # 成功返回RESULT.SUCCESS，失败返回见RespResult模块的RESULT
    def triggerOut(self, index: c_uint8, state: c_uint8):
        nm = bytes(self.devName, 'utf-8')
        ret = self.dll.wbTriggerOut(c_char_p(nm), index, state)

        return RESULT(ret)
    
    # 切换以太网设备工作模式
    def setEthDeviceWorkMode(self, mode: c_int8):
        nm = bytes(self.devName, 'utf-8')
        ret = self.dll.wbSetEthDeviceWorkMode(c_char_p(nm), mode)

        return RESULT(ret)
    
    # 查询以太网设备工作模式
    def wbGetEthDeviceWorkMode(self, mode: c_int8):
        nm = bytes(self.devName, 'utf-8')
        ret = self.dll.wbGetEthDeviceWorkMode(c_char_p(nm), byref(mode))

        return RESULT(ret)