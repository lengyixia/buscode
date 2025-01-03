from WizbusDoCAN import *
from WizbusGlobal import *

WizbusGlobal.setDllPath(r".\dll\wizbus_lib.dll")
print(WizbusGlobal.LibInit())
channel = []
WizbusGlobal.getAvaliableChannel(Protocol.BusCAN,channel)
print(WizbusGlobal.getLibVersion)

if len(channel)>0:
    curChannel=channel[0]