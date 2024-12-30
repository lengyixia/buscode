from Wizbus import *
import time
#-----------------------------------------------
#demo实现：1，在但单通道发送消息并且在单通道收消息
#         2. 添加过滤功能，收消息根据过滤选择性收消息



#1.导入dll，初始化库
load_dll(r'.\wizbus_lib.dll')
LibInit()
time.sleep(1)


#test:ch0：CAN1,,,,ECU:

#2.获取设备列表
list=GetAvaliableCanChns()
print(list[0],list[1],list[2],list[3])
testport = "CAN3"
r = OpenChannel(testport,200)

#如果是can1 test 0 ---can2 ecu 1
#如果是can2 test 1 ---can1 ecu 0
#如果是can3 test 2 ---can4 ecu 3
#如果是can4 test 3 ---can3 ecu 2



# for i in list:
#     if testport==i:
#         test_i = i

# 0---1
# 1---0
# 2---3
# 3---2

test_ecu={0:1,1:0,2:3,3:2}


for i in range(0,len(list)):
    if testport == list[i]:
        test_num = i
        ecu_num = test_ecu[test_num]
        ecuport = list[ecu_num]
        print(ecuport)

