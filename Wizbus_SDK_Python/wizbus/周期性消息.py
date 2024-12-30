#周期性消息接口测试

from enum import Enum

class Protocol(Enum):
    CAN = 0xA0
    ISO15765 = 0xA2
    LIN = 0xA3
    FLEXRAY = 0xA5
    ETHERNET = 0xA4
    GLOBAL = 0xAF
    UNKNOWN = 0xFF


#
# print(Protocol.CAN.value)