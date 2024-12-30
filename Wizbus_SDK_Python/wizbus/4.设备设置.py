from Wizbus import *
import time


#导入dll库
load_dll(r'.\wizbus_lib.dll')
LibInit()

#获取版本号
version = GetLibVersion()

#获取所有的设备名称
time.sleep(0.01)
GetDevNames()
GetAvaliableChns()

print(version)
time.sleep(1)


#设置log的等级
time.sleep(0.1)
resp = SetLogLevel(1)
print(resp)


#想下位机发送设置的数据
data = "AF80C5"
SendRawDataStrToDev("SZ5A6666", data)

SendCommandStrWaitResponse("WB5A4333",data,500)


LibExit()
