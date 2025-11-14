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
eth_list = []
ret = WizbusGlobal.getAvaliableChannel(Protocol.BusETHERNET, eth_list)
print('getAvaliableChannel', ret)
print('eth_list', eth_list)
eth_channel_1 = WizbusEthernet('ETH1', 1000)
ret = eth_channel_1.openEthChannel()
print('openEthChannel', ret)
# ip_string = IpString()
# ret = eth_channel_1.getEthChnLanIpv4(3, ip_string)
# print('getEthChnLanIpv4', ret)
# print('ip_string', ip_string.ip)
# ret = eth_channel_1.setEthChnLanIpv4(3, '192.168.0.88')
# print('setEthChnLanIpv4', ret)
# ret = eth_channel_1.getEthChnLanIpv4(3, ip_string)
# print('getEthChnLanIpv4', ret)
# print('ip_string', ip_string.ip)
# ret = eth_channel_1.getEthChnLanIpv6(0, ip_string)
# print('getEthChnLanIpv6', ret)
# print(ip_string.ip)
# ret = eth_channel_1.setEthChnLanIpv6(0, "2001:0db8:85a3:0000:1111:8a2e:0370:7334")
# print('setEthChnLanIpv6', ret)
# ret = eth_channel_1.getEthChnLanIpv6(0, ip_string)
# print('getEthChnLanIpv6', ret)
# print(ip_string.ip)

# mac_byte_array = bytearray(b'')
# ret = eth_channel_1.getEthChnLanMacAddr(mac_byte_array)
# print('getEthChnLanMacAddr', ret)
# print('mac_byte_array', mac_byte_array)
# ret = eth_channel_1.setEthChnLanMacAddr('00.1A.2B.3C.4D.5E')
# print('setEthChnLanMacAddr', ret)
# ret = eth_channel_1.getEthChnLanMacAddr(mac_byte_array)
# print('getEthChnLanMacAddr', ret)
# print('mac_byte_array', mac_byte_array)

# self_negotiating = c_int8(0)
# speed = c_int8(0)
# mode = c_int8(0)
# work_mode = c_int8(0)
# ret = eth_channel_1.getEthChnMode(self_negotiating, speed, mode, work_mode)
# print('getEthChnMode', ret)
# print('self_negotiating', self_negotiating.value)
# print('speed', speed.value)
# print('mode', mode.value)
# print('work_mode', work_mode.value)

# ret = eth_channel_1.setTargetEcuIpv4(0, '192.168.99.66', '255.255.0.0')
# print('setTargetEcuIpv4', ret)

# mask_string = IpString()
# ret = eth_channel_1.getTargetEcuIpv4(0, ip_string, mask_string)
# print('getTargetEcuIpv4', ret)
# print('ip_string', ip_string.ip)
# print('mask_string', mask_string.ip)

# ret = eth_channel_1.setTargetEcuIpv6(0, '2001:db8:3c4d:15::1b2f:1a2b', 32)
# print('setTargetEcuIpv6', ret)

# ipv6_string = IpString()
# net_vlan = c_int8(0)
# ret = eth_channel_1.getTargetEcuIpv6(0, ipv6_string, net_vlan)
# print('getTargetEcuIpv6', ret)
# print('ipv6_string', ipv6_string.ip)
# print('net_vlan', net_vlan.value)

# ret = eth_channel_1.setEcuVlanId(0, 1)
# print('setEcuVlanId', ret)

# ret = eth_channel_1.getEcuVlanId(0, net_vlan)
# print('getEcuVlanId', ret)
# print('net_vlan', net_vlan.value)

# ret = eth_channel_1.setTesterIpv4('192.168.0.253')
# print('setTesterIpv4', ret)
# tester_ip = c_int32(0)
# ret = eth_channel_1.getTesterIpv4(tester_ip)
# print('getTesterIpv4', ret)
# print('tester_ip_bytearray', socket.inet_ntoa(struct.pack('!I', tester_ip.value & 0xFFFFFFFF)))

# ret = eth_channel_1.setTesterIpv6('2001:0db8:85a3:0000:0000:8a2e:0370:7335')
# print('setTesterIpv6', ret)
# ipv6_addr = bytearray(b'')
# ret = eth_channel_1.getTesterIpv6(ipv6_addr)
# print('ipv6_addr', ipv6_addr)

# ret = eth_channel_1.setSpecifyDeviceIpV4(0, '192.168.66.88')
# print('setSpecifyDeviceIpV4', ret)
# specify_ip_address = IpString()
# ret = eth_channel_1.getSpecifyDeviceIpV4(0, specify_ip_address)
# print('getSpecifyDeviceIpV4', ret)
# print('specify_ip_address', specify_ip_address.ip)

# ret = eth_channel_1.setSpecifyDeviceIpV6(0, '2002:0db8:85a3:0000:0000:8a2e:0370:7334')
# print('setSpecifyDeviceIpV6', ret)
# ipv6_string = IpString()
# ret = eth_channel_1.getSpecifyDeviceIpV6(0, ipv6_string)
# print('getSpecifyDeviceIpV6', ret)
# print('ipv6_string', ipv6_string.ip)

ret = eth_channel_1.setRoutingIpv4('192.168.0.66', '255.255.255.0', 2)
print('setRoutingIpv4', ret)
routing_ipv4 = c_int32(0)
routing_netmask = c_int32(0)
routing_vlan = c_int16(0)
ret = eth_channel_1.getRoutingIpv4(routing_ipv4, routing_netmask, routing_vlan)
print('getRoutingIpv4', ret)
print('routing_ipv4', socket.inet_ntoa(struct.pack('!I', routing_ipv4.value)[::-1]))
print('routing_netmask', socket.inet_ntoa(struct.pack('!I', routing_netmask.value)[::-1]))
print('routing_vlan', routing_vlan.value)

# # ret = eth_channel_1.setRoutingIpv6('2001:0db8:85a3:0000:0000:8a2e:0370:7334', 22)
# # print('setRoutingIpv6', ret)
ret = eth_channel_1.setMirrorOption(0, 1)
print('setMirrorOption', ret)
tx_mirror_enable = c_int8(-1)
rx_mirror_enable = c_int8(-1)
ret = eth_channel_1.getMirrorOption(tx_mirror_enable, rx_mirror_enable)
print('getMirrorOption', ret)
print('tx_mirror_enable', tx_mirror_enable.value)
print('rx_mirror_enable', rx_mirror_enable.value)
static_arp1 = StaticARP()
static_arp1.ip = b"192.168.0.1"
static_arp1.mac = b"00.1A.2B.3C.4D.5E"
static_arp2 = StaticARP()
static_arp2.ip = b"192.168.0.2"
static_arp2.mac = b"AB.CD.EF.01.23.45"
static_arp3 = StaticARP()
static_arp3.ip = b"192.168.0.3"
static_arp3.mac = b"55.66.77.88.99.AA"

arp_list = [static_arp1, static_arp2, static_arp3]
ret = eth_channel_1.setStaticARP(arp_list)
print('setStaticARP', ret)

arp_get_list = []
ret = eth_channel_1.getStaticARP(arp_get_list)
for arp_ip in arp_get_list:
    print('arp_ip', arp_ip.ip)
    print('arp_mac', arp_ip.mac)
    
ret = eth_channel_1.setEcuVlanIdIpv6(0, 33)
print('setEcuVlanIdIpv6', ret)
ret = eth_channel_1.setEcuVlanIdIpv6(1, 44)   
print('setEcuVlanIdIpv6', ret)
# WizbusGlobal.LibExit()
eth_dev = WizbusDevice('WB6E6666')
mode = c_int8(0)
ret = eth_dev.wbGetEthDeviceWorkMode(mode)
print('wbGetEthDeviceWorkMode', ret)
print('mode', mode.value)
ret = eth_dev.setEthDeviceWorkMode(2)