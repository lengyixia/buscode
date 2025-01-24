import sys
import os
current_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(current_dir)
sys.path.append(parent_dir)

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

dest = [0, 1, 2, 3, 4, 5, 6, 7, 8]
dest3 = bytearray(dest)
ret = WizbusGlobal.encodeDataByRaw(dest3, 4, 2, False  , 1)
print('encodeDataByRaw', ret)
print(list(dest3))
dest2 = bytearray(b'\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00')
ret = WizbusGlobal.encodeDataByPhy(dest2, 1, 4, True , 1, 0, 4)
print('encodeDataByPhy', ret)
print(dest2)
print(WizbusGlobal.LibExit())
