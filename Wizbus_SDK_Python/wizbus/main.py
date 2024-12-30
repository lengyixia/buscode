from Wizbus import *
from WizbusBasic import *
import time
#-----------------------------------------------
#demo实现：1，在但单通道发送消息并且在单通道收消息
#         2. 添加过滤功能，收消息根据过滤选择性收消息



#1.导入dll，初始化库
load_dll(r'.\dll\wizbus_lib.dll')
LibInit()
time.sleep(1)
can1=WizbusChannel("CAN1",100)
print(can1.get_lib_version())
print(int(can1.open()))
#2.获取设备列表
# GetAvaliableChns()


# #3.打开can接口，最大缓冲区为1000
# OpenCanChn("CAN1",1000)

# EnableRecvByChn("CAN1",1)



# test=(c_uint32*2)(0x13,0x34)
# int_p_obj = cast(pointer(test),POINTER(c_uint32))
# #filter结构体对象
# filter = MessageFilter()
# #filter结构体对象赋值
# filter.directionfilter = 1#tx
# filter.filtertype = 2#id过滤
# filter.filtermode = 1#黑名单
# filter.protocol = 0#can+canfd都过滤
# filter.idList =int_p_obj
# filter.idLeng =2
# #4.在“CAN1”上设置filter结构体
# SetCanRecvFilter("CAN1",filter)


# GetCanRecvFilter("CAN1")

# #设置发送的id和data的起始数值
# id = 0x01
# bytearray = [0x11, 0x22, 0x33, 0x44, 0x00, 0x66, 0x77, 0x88]

# for i in range(0,50):
#     time.sleep(0.1)
#     #id和data每次累加
#     bytearray[0] = (bytearray[0]+0x23)&0xFF
#     id = (id + 0x01) & 0xFF
#     #data转为bytes
#     data = bytes(bytearray)
#     #5.在can1上发送data消息
#     SendCanDataMsg("CAN1",id,data)
#     #6.接收“can1”消息，并且过滤，最后输出列表
#     RecvMsg("CAN1",500)

#7.退出lib
LibExit()
