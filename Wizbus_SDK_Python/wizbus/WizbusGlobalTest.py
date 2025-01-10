from WizbusGlobal import *
# 不传入任何参数，默认以(当前项目路径\dll\wizbus_lib.dll)进行加载
ret = WizbusGlobal.LibInit('.\dll\wizbus_lib.dll')
# 传入dll文件路径，将在指定路径的加载dll文件
print('ret', ret)
libVersion = bytearray(b'')
ret = WizbusGlobal.getLibVersion(libVersion)
print(libVersion.decode('utf-8'))
devList = []
WizbusGlobal.getDeviceNames(devList)
WizbusGlobal.rebootDevice('WBMHG1234')
print(devList)
print(WizbusGlobal.LibExit())
