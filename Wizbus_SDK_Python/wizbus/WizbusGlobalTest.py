from WizbusGlobal import *
WizbusGlobal.LibInit('.\wizbus_lib.dll')
libVersion = ctypes.c_char_p(b'')
WizbusGlobal.getLibVersion(libVersion)
print(libVersion.value.decode('utf-8'))