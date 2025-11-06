import sys
import os
current_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(current_dir)
sys.path.append(parent_dir)

from WizbusEthernet import *
from WizbusDevice import *
import socket
import struct

WizbusGlobal.LibInit()
eth_chn1 = WizbusEthernet("Eth-1", 1000)
eth_chn1.openEthChannel()
ipv6_string = IpString()
ret = eth_chn1.getSpecifyDeviceIpV6(0, ipv6_string)
print('getSpecifyDeviceIpV6', ret)
print('ipv6_string', ipv6_string.ip)
eth_chn1.closeEthChn()
WizbusGlobal.LibExit()