from WizbusGlobal import *
from RespResult import *
class WizbusDevice:
    def __init__(self, devName: str):
        self.devName = devName
        self.dll = WizbusGlobal.dll

    def setTriggerInEnable(self, ifEnable: bool):
        nm = bytes(self.devName, 'utf-8')
        flag = 1 if ifEnable else 0
        ret = self.dll.wbSetTrggerInEnable(c_char_p(nm), c_uint8(flag))

        return RESULT(ret)
    
    def readTriggerInState(self, state: c_uint32):
        nm = bytes(self.devName, 'utf-8')
        ret = self.dll.wbReadTriggerInState(c_char_p(nm), byref(state))

        return RESULT(ret)
    
    def setTriggerInStateChangeCallback(self, func):
        nm = bytes(self.devName, 'utf-8')
        ret = self.dll.wbSetTriggerInStateChangeCallback(c_char_p(nm), func)

        return RESULT(ret)
    
    def clearTriggerInStateChangeCallback(self):
        nm = bytes(self.devName, 'utf-8')
        ret = self.dll.wbClearTriggerInStateChangeCallback(c_char_p(nm))

        return RESULT(ret)
    
    def triggerOut(self, index: c_uint8, state: c_uint8):
        nm = bytes(self.devName, 'utf-8')
        ret = self.dll.wbTriggerOut(c_char_p(nm), index, state)

        return RESULT(ret)