from .SDev_Global import *

class SDev_Device:
    def __init__(self, device_name: str):
        self.devName = device_name
        self.dll = SDev_Global.dll

    '''使能/禁用设备Trigger in功能
    参数:
        if_enable: 1为使能，0为禁用
    示例:
    '''
    def setTriggerInEnable(self, if_enable: c_uint8):
        nm = bytes(self.devName, 'utf-8')
        ret = self.dll.SDev_SetTrggerInEnable(c_char_p(nm), if_enable)

        return RESULT(ret)
    
    '''读取设备Trigger in状态
    参数:
        state: bit0表示trigger in 1口状态: 0低电平 1高电平 bit1表示trigger in 2口状态: 0低电平 1高电平
    '''
    def readTriggerInState(self, state: c_uint32):
        nm = bytes(self.devName, 'utf-8')
        ret = self.dll.SDev_ReadTriggerInState(c_char_p(nm), byref(state))
        return RESULT(ret)
    
    '''注册设备电平采集口状态改变时的回调函数
    callback_func: 电平采集口状态改变时的回调函数   
    示例:
    '''
    def setTriggerInStateChangeCallback(self, callback_func):
        nm = bytes(self.devName, 'utf-8')
        ret = self.dll.SDev_SetTriggerInStateChangeCallback(c_char_p(nm), callback_func)
        return RESULT(ret)
    
    '''清除设备电平采集口状态改变时的回调函数
    示例:
    '''
    def clearTriggerInStateChangeCallback(self):
        nm = bytes(self.devName, 'utf-8')
        ret = self.dll.SDev_ClearTriggerInStateChangeCallback(c_char_p(nm))
        return RESULT(ret)
    
    '''设置index对应trigger out端口工作状态
    参数:
        index: trigger out 端口索引， 0: trigger out 1口  1: trigger out 2口
        state: 端口工作状态 1: output 0: no output 2: toggle
    示例:
    
    '''
    def triggerOut(self, index: c_uint8, state: c_uint8):
        nm = bytes(self.devName, 'utf-8')
        ret = self.dll.SDev_TriggerOut(c_char_p(nm), index, state)
        return RESULT(ret)
    
    '''设置以太网工作模式
    参数:
        work_mode: 参见EthDevWorkMode定义
    示例:
    '''
    def setEthDeviceWorkMode(self, work_mode: c_int8):
        nm = bytes(self.devName, 'utf-8')
        ret = self.dll.SDev_SetEthDeviceWorkMode(c_char_p(nm), work_mode)

        return RESULT(ret)
    
    '''查询以太网工作模式
    参数:
        work_mode: 参见EthDevWorkMode定义
    示例:
    '''
    def wbGetEthDeviceWorkMode(self, work_mode: c_int8):
        nm = bytes(self.devName, 'utf-8')
        ret = self.dll.SDev_GetEthDeviceWorkMode(c_char_p(nm), byref(work_mode))

        return RESULT(ret)