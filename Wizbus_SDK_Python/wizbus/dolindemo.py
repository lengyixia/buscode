# Dolin诊断
from Wizbus import *
import time
'''
unlock_dll = cdll.LoadLibrary("Security_Unlock_New.dll")
def CalculateKeyFromSeed(seed, constant=None):
    """key 算法"""
    if constant is None:
        constant = bytearray.fromhex('3C8FECA1B9C69ABB2D6D778FCBF1F679')
    unlock_dll.GenerateKey.argtypes = (POINTER(c_uint8),  # seed
                                            POINTER(c_uint8),  # constant
                                            POINTER(c_uint8),  # output
                                            c_uint8)  # seed_len

    # 定义返回类型（此函数没有返回值）
    unlock_dll.GenerateKey.restype = None

    # 创建 seed 和 constant 字节数组
    seed = bytearray(seed)

    # 创建 output 字节数组
    output = bytearray(16)  # 初始化为全0

    # 调用 DLL 函数
    unlock_dll.GenerateKey(byref(c_uint8.from_buffer(seed)),
                                byref(c_uint8.from_buffer(constant)),
                                byref(c_uint8.from_buffer(output)),
                                c_uint8(len(seed)))

    # 打印 output 结果
    print("Generated Key:", output.hex(','))
    return list(output)'''

load_dll(r'.\wizbus_lib.dll')  # 导入dll库
Res = LibInit()
print('Lib Init:', Res)
version = GetLibVersion()  # 获取版本号
print('GetLibVersion:', version)
GetAvaliableLinChns()  # 获取lin接口
Res = OpenChn("LIN1", 300)  # 打开linchannel300)
print('OpenChn:', Res)
Res = EnableRecvByLinChn("LIN1", 1)  # 使能lin缓冲区
print('EnableRecvByLinChn:', Res)
Res = EnableDoLin("LIN1", 1)  # 使能lin
print('EnableDoLin:', Res)
Res = SetDoLinMode("LIN1", 0)  # 设置lin1为主机模式
print('SetDoLinMode:', Res)
Res = SetDoLinPadding("LIN1", 1, 0xFF)  # 设置padding数值
print('SetDoLinPadding:', Res)
Res = SetDoLinStMin("LIN1", 10)  # 设置两帧间隔
print('SetDoLinStMin:', Res)
Res = SetDoLinMasterNad("LIN1", 0x51)  # master发送nad
print('SetDoLinMasterNad:', Res)

# 周期性消息配置
msg_id_02 = TxDataMessage()
msg_id_02.messageID.linid.linid = 0x02
msg_id_02.dataLeng = 8
msg_id_02.data = b'\x00\x00\x00\x00\x00\x00\x00\x00'
msg_id_02.option.LinOption.needAddChecksum = 1
SetCycleMsgInHw("LIN1", 1, 90, 15, msg_id_02)

msg_id_03 = TxDataMessage()
msg_id_03.messageID.linid.linid = 0x03
msg_id_03.dataLeng = 8
msg_id_03.data = b'\x00\x00\x00\x00\x00\x00\x01\x10'
msg_id_03.option.LinOption.needAddChecksum = 1
SetCycleMsgInHw("LIN1", 2, 90, 30, msg_id_03)

msg_id_04 = TxDataMessage()
msg_id_04.messageID.linid.linid = 0x04
msg_id_04.dataLeng = 8
msg_id_04.data = b'\x00\x01\x00\x00\x00\x00\x00\x00'
msg_id_04.option.LinOption.needAddChecksum = 1
SetCycleMsgInHw("LIN1", 3, 90, 45, msg_id_04)

msg_id_18 = TxDataMessage()
msg_id_18.messageID.linid.linid = 0x18
msg_id_18.dataLeng = 7
msg_id_18.data = b'\x00\x00\x00\x00\x00\x00\x00'
msg_id_18.option.LinOption.needAddChecksum = 1
SetCycleMsgInHw("LIN1", 4, 90, 55, msg_id_18)

msg_id_20 = TxDataMessage()
msg_id_20.messageID.linid.linid = 0x20
msg_id_20.dataLeng = 7
msg_id_20.data = b'\x00\x00\x00\x00\x00\x00\x00'
msg_id_20.option.LinOption.needAddChecksum = 1
SetCycleMsgInHw("LIN1", 5, 90, 65, msg_id_20)

msg_id_2F = TxDataMessage()
msg_id_2F.messageID.linid.linid = 0x2F
msg_id_2F.dataLeng = 7
msg_id_2F.data = b'\x0A\x00\x00\x00\x00\x00\x00'
msg_id_2F.option.LinOption.needAddChecksum = 1
SetCycleMsgInHw("LIN1", 6, 90, 75, msg_id_2F)

EnableCycleMsgInHw("LIN1", 2, 1)
time.sleep(5)

EnableCycleMsgInHw("LIN1", 2, 0)
Res = SendDoLinData("LIN1", b'\x10\x60', 2)
print('SendDoLinData:', Res)
Res = SendDoLinData("LIN1", b'\x10\x60', 0)
print('SendDoLinData:', Res)
linId = bytes('', 'utf-8').zfill(1)
nad = bytes('', 'utf-8').zfill(1)
recBuffer = bytes('', 'utf-8').zfill(16)
leng = c_uint16(8)
Res = RecvDoLinData("LIN1", 900)
print('RecvDoLinData:', Res)
EnableCycleMsgInHw("LIN1", 1, 1)
EnableCycleMsgInHw("LIN1", 2, 1)
EnableCycleMsgInHw("LIN1", 3, 1)
EnableCycleMsgInHw("LIN1", 4, 1)
EnableCycleMsgInHw("LIN1", 5, 1)
EnableCycleMsgInHw("LIN1", 6, 1)
time.sleep(3)
EnableCycleMsgInHw("LIN1", 1, 0)
EnableCycleMsgInHw("LIN1", 2, 0)
EnableCycleMsgInHw("LIN1", 3, 0)
EnableCycleMsgInHw("LIN1", 4, 0)
EnableCycleMsgInHw("LIN1", 5, 0)
EnableCycleMsgInHw("LIN1", 6, 0)
time.sleep(3)
Res = SendDoLinData("LIN1", b'\x27\x61', 2)
print('SendDoLinData:', Res)
Res = SendDoLinData("LIN1", b'\x27\x61', 0)
print('SendDoLinData:', Res)
linId = bytes('', 'utf-8').zfill(1)
nad = bytes('', 'utf-8').zfill(1)
recBuffer = bytes('', 'utf-8').zfill(64)
leng = c_uint16(32)
Res = RecvDoLinData("LIN1",900)
print('RecvDoLinData:', Res)

# EnableCycleMsgInHw("LIN1", 1, 1)
# EnableCycleMsgInHw("LIN1", 3, 1)
# EnableCycleMsgInHw("LIN1", 4, 1)
# EnableCycleMsgInHw("LIN1", 5, 1)
# EnableCycleMsgInHw("LIN1", 6, 1)

# SendMsg("LIN1",msg_id_03)
time.sleep(5)

# 在LIN1上发送诊断数据
# Res = SendDoLinData("LIN1",b'\x10\x60',2)
# print('SendDoLinData:',Res)
# time.sleep(0.02)
# 在LIN3上接收LIN1发的诊断数据
# Res = RecvDoLinData("LIN1",900)
# print('RecvDoLinData:',Res)
#
# time.sleep(5)
# print('1060会话')
# #在LIN1上发送诊断数据
# SendDoLinData("LIN1",b'\x10\x60',2)
# time.sleep(0.02)
# #在LIN3上接收LIN1发的诊断数据
# resp = RecvDoLinData("LIN1",900)
#
# if resp ==0:
#     #从机返回发送data
#   # 主设备发送3d
#     time.sleep(0.1)
#     resp1 = SendDoLinData("LIN1", b'\x10\x60',2)
#     print(resp1,"send on lIN1")
#     #在主机上接收从机返回发送的data
#     time.sleep(0.1)
#     RecvDoLinData("LIN1",800)
#     LibExit()
# else:
#     LibExit()

LibExit()
