from .SDev_Channel import *

class IpString(Structure):
    _fields_ = [
        ("ip", c_char * 128)
    ]
    
class StaticARP(Structure):
    _fields_ = [
        ("ip", c_char * 255),
        ("mac", c_char * 255)
    ]
    
class SDev_Ethernet(SDev_Channel):
    def __init__(self, eth_name: str, max_buffer: c_int):
        super().__init__(eth_name, max_buffer)
    
    # 获取所有可用以太网通道名，不同通道名使用‘,’隔离
    # chn_list: 用于存储调用函数获取的所有以太网通道名称
    # 返回值: 见RESULT定义
    @staticmethod
    def getAvaliableEthChns(ethchn_list: list):
        chn_bytes = (c_char_p * 4096)()
        ret = SDev_Global.dll.SDev_GetEthChns(chn_bytes, 4096)
        if ret == RESULT.SUCCESS.value:
            ethchn_list.extend(chn_bytes.raw.rstrip('\x00').rsplit(','))
        return RESULT(ret)
    
    # 打开以太网通道
    # bufferSize: 缓冲区大小
    # 返回值: 见RESULT定义
    def openEthChannel(self):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ret = SDev_Global.dll.SDev_OpenEthChn(chn_name_bytes, self.maxBuffer)
        return RESULT(ret)
    
    # 关闭以太网通道
    # 返回值: 见RESULT定义
    def closeEthChn(self):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ret = SDev_Global.dll.SDev_CloseEthChn(chn_name_bytes)
        return RESULT(ret)
    
    # 设置以太网通道的IPv4地址
    # index： 索引号  ip_addr： IPv4地址字符串
    # 返回值: 见RESULT定义
    def setEthChnLanIpv4(self, index: c_uint8, ip_addr: str):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ip_addr_bytes = bytes(ip_addr, 'utf-8')
        ret = SDev_Global.dll.SDev_SetEthChnLanIpv4(chn_name_bytes, index, ip_addr_bytes)
        return RESULT(ret)
    
    # 获取以太网通道的IPv4地址
    # index: 索引号  ip_addr: 用于获取IPv4地址的结构体
    # 返回值: 见RESULT定义
    def getEthChnLanIpv4(self, index: c_uint8, ip_addr: IpString):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ret = SDev_Global.dll.SDev_GetEthChnLanIpv4(chn_name_bytes, index, byref(ip_addr))
        return RESULT(ret)
    
    # 设置以太网通道的IPv6地址
    # index: 索引号  ip_addr: IPv6地址字符串
    # 返回值: 见RESULT定义
    def setEthChnLanIpv6(self, index: c_int8, ip_addr: str):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ip_addr_bytes = bytes(ip_addr, 'utf-8')
        ret = SDev_Global.dll.SDev_SetEthChnLanIpv6(chn_name_bytes, index, ip_addr_bytes)
        return RESULT(ret)
    
    # 获取以太网通道的IPv6地址
    # index: 索引号  ip_addr: 用于获取IPv6地址的结构体
    # 返回值: 见RESULT定义
    def getEthChnLanIpv6(self, index: c_int8, ip_addr: IpString):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ret = SDev_Global.dll.SDev_GetEthChnLanIpv6(chn_name_bytes, index, byref(ip_addr))
        return RESULT(ret)
    
    # 设置以太网通道的MAC地址
    # mac_addr: MAC地址字符串
    # 返回值: 见RESULT定义
    def setEthChnLanMacAddr(self, mac_addr: str):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        mac_addr_bytes = bytes(mac_addr, 'utf-8')
        ret = SDev_Global.dll.SDev_SetEthChnLanMacAddr(chn_name_bytes, mac_addr_bytes)
        return RESULT(ret) 
    
    # 获取以太网通道的MAC地址
    # mac_byte_array: 存储MAC地址的bytearray对象
    # 返回值: 见RESULT定义
    def getEthChnLanMacAddr(self, mac_byte_array: bytearray):
        mac_byte_array.clear()
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        mac_bytes = (c_char * 255)()
        ret = SDev_Global.dll.SDev_GetEthChnLanMacAddr(chn_name_bytes, mac_bytes, 255)
        if ret == RESULT.SUCCESS.value:
            mac_byte_array.extend(mac_bytes.raw.rstrip(b'\x00'))
        return RESULT(ret) 
    
    # 获取以太网通道的工作模式
    # self_negotiating: 自检状态  speed: 速率  mode: 模式  workMode: 工作模式
    # 返回值: 见RESULT定义
    def getEthChnMode(self, self_negotiating: c_int8, speed: c_int8, mode: c_int8, work_mode: c_int8):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ret = SDev_Global.dll.SDev_GetEthChnMode(chn_name_bytes, byref(self_negotiating), byref(speed), byref(mode), byref(work_mode))
        return RESULT(ret) 
    
    # 设置目标ECU的IPv4地址
    # index: 索引号  ip_addr: IPv4地址  net_mask: 子网掩码
    # 返回值: 见RESULT定义
    def setTargetEcuIpv4(self, index: c_int8, ip_addr: str, net_mask: str):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ip_addr_bytes = bytes(ip_addr, 'utf-8')
        net_mask_bytes = bytes(net_mask, 'utf-8')
        ret = SDev_Global.dll.SDev_SetTargetEcuIpv4(chn_name_bytes, index, ip_addr_bytes, net_mask_bytes)
        return RESULT(ret)
    
    # 获取目标ECU的IPv4地址
    # index: 索引号  ip_addr: 存储IPv4地址的结构体  net_mask: 存储子网掩码的结构体
    # 返回值: 见RESULT定义
    def getTargetEcuIpv4(self, index: c_int8, ip_addr: IpString, net_mask: IpString):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ret = SDev_Global.dll.SDev_GetTargetEcuIpv4(chn_name_bytes, index, byref(ip_addr), byref(net_mask))
        return RESULT(ret)
    
    # 设置目标ECU的IPv6地址
    # index: 索引号  ip_addr: IPv6地址  net_mask: 子网掩码
    # 返回值: 见RESULT定义
    def setTargetEcuIpv6(self, index: c_int8, ip_addr: str, net_mask: c_int8):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ip_addr_bytes = bytes(ip_addr, 'utf-8')
        ret = SDev_Global.dll.SDev_SetTargetEcuIpv6(chn_name_bytes, index, ip_addr_bytes, net_mask)
        return RESULT(ret)
    
    # 获取目标ECU的IPv6地址
    # index: 索引号  ip_addr: 存储IPv6地址的结构体  net_mask: 子网掩码
    # 返回值: 见RESULT定义
    def getTargetEcuIpv6(self, index: c_int8, ip_addr: IpString, net_mask: c_int8):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ret = SDev_Global.dll.SDev_GetTargetEcuIpv6(chn_name_bytes, index, byref(ip_addr), byref(net_mask))
        return RESULT(ret)
    
    # 设置ECU的VLAN
    # index: 索引号  vlan_id: VLAN
    # 返回值: 见RESULT定义
    def setEcuVlanId(self, index: c_int8, vlan_id: c_uint16):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ret = SDev_Global.dll.SDev_SetEcuVlanId(chn_name_bytes, index, vlan_id)
        return RESULT(ret)
    
    # 获取ECU的VLAN
    # index: 索引号  vlan_id: 存储VLAN的缓存
    # 返回值: 见RESULT定义
    def getEcuVlanId(self, index: c_int8, vlan_id: c_uint16):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ret = SDev_Global.dll.SDev_GetEcuVlanId(chn_name_bytes, index, byref(vlan_id))
        return RESULT(ret)
    
    # 设置上位机电脑的IPv4地址
    # ip_addr: IPv4地址
    # 返回值: 见RESULT定义
    def setTesterIpv4(self, ip_addr: str):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ip_addr_bytes = bytes(ip_addr, 'utf-8')
        ret = SDev_Global.dll.SDev_SetTesterIpv4(chn_name_bytes, ip_addr_bytes)
        return RESULT(ret)
    
    # 获取上位机电脑的IPv4地址
    # ip_addr: IPv4地址
    # 返回值: 见RESULT定义
    def getTesterIpv4(self, ip_addr: c_int32):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ret = SDev_Global.dll.SDev_GetTesterIpv4(chn_name_bytes, byref(ip_addr))
        return RESULT(ret)
    
    # 设置上位机电脑的IPv6地址
    # ip_addr: IPv6地址
    # 返回值: 见RESULT定义
    def setTesterIpv6(self, ip_addr: str):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ip_addr_bytes = bytes(ip_addr, 'utf-8')
        ret = SDev_Global.dll.SDev_SetTesterIpv6(chn_name_bytes, ip_addr_bytes, len(ip_addr))
        return RESULT(ret)
    
    # 获取上位机电脑的IPv6地址
    # ip_addr: 存储IPv6地址的缓冲区
    # 返回值: 见RESULT定义
    def getTesterIpv6(self, ip_addr: bytearray):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ip_addr_bytes = (c_char * 255)()
        ret = SDev_Global.dll.SDev_GetTesterIpv6(chn_name_bytes, ip_addr_bytes, 255)
        if ret == RESULT.SUCCESS.value:
            ip_addr.extend(ip_addr_bytes.raw.rstrip(b'\x00'))
        return RESULT(ret)
    
    # 设置指定设备的IPv4地址
    # index: 索引号  ip_addr: IPv4地址
    # 返回值: 见RESULT定义
    def setSpecifyDeviceIpV4(self, index: c_int8, ip_addr: str):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ip_addr_bytes = bytes(ip_addr, 'utf-8')
        ret = SDev_Global.dll.SDev_SetSpecifyDeviceIpV4(chn_name_bytes, index, ip_addr_bytes)
        return RESULT(ret)
    
    # 获取指定设备的IPv4地址
    # index: 索引号  ip_addr: 存储IPv4地址的结构体
    # 返回值: 见RESULT定义
    def getSpecifyDeviceIpV4(self, index: c_int8, ip_addr: IpString):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ret = SDev_Global.dll.SDev_GetSpecifyDeviceIpV4(chn_name_bytes, index, byref(ip_addr))
        return RESULT(ret)
    
    # 设置指定设备的IPv6地址
    # index: 索引号  ip_addr: IPv6地址
    # 返回值: 见RESULT定义
    def setSpecifyDeviceIpV6(self, index: c_int8, ip_addr: str):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ip_addr_bytes = bytes(ip_addr, 'utf-8')
        ret = SDev_Global.dll.SDev_SetSpecifyDeviceIpV6(chn_name_bytes, index, ip_addr_bytes)
        return RESULT(ret)
    
    # 获取指定设备的IPv6地址
    # index: 索引号  ip_addr: 存储IPv6地址的结构体
    # 返回值: 见RESULT定义
    def getSpecifyDeviceIpV6(self, index: c_int8, ip_addr: IpString):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ret = SDev_Global.dll.SDev_GetSpecifyDeviceIpV6(chn_name_bytes, index, byref(ip_addr))
        return RESULT(ret)
    
    # 设置路由模式时的IPv4
    # ip_addr: IPv4地址  net_mask: 子网掩码  vlan_id: VLAN
    # 返回值: 见RESULT定义
    def setRoutingIpv4(self, ip_addr: str, net_mask: str, vlan_id: c_int16):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ip_addr_bytes = bytes(ip_addr, 'utf-8')
        net_mask_bytes = bytes(net_mask, 'utf-8')
        ret = SDev_Global.dll.SDev_SetRoutingIpv4(chn_name_bytes, ip_addr_bytes, net_mask_bytes, vlan_id)
        return RESULT(ret)
    
    # 获取路由模式的IPv4
    # ip_addr: 存储IPv4地址  net_mask: 存储子网掩码  vlan_id: 存储VLAN ID
    # 返回值: 见RESULT定义
    def getRoutingIpv4(self, ip_addr: c_int32, net_mask: c_int32, vlan_id: c_int16):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ret = SDev_Global.dll.SDev_GetRoutingIpv4(chn_name_bytes, byref(ip_addr), byref(net_mask), byref(vlan_id))
        return RESULT(ret)
    
    # 设置路由模式IPv6(暂不支持)
    # ip_addr: IPv6地址  net_mask: 掩码长度
    # 返回值: 见RESULT定义
    def __setRoutingIpv6(self, ip_addr: str, net_mask: c_int8):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ip_addr_bytes = bytes(ip_addr, 'utf-8')
        ret = SDev_Global.dll.SDev_SetRoutingIpv6(chn_name_bytes, ip_addr_bytes, net_mask)
        return RESULT(ret)
    
    # 获取路由模式IPv6(暂不支持)
    # ip_addr: 存储IPv6地址  net_mask: 存储掩码长度
    # 返回值: 见RESULT定义
    def __getRoutingIpv6(self, ip_addr: bytearray, net_mask: c_int8):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ip_addr_bytes = (c_char * 255)()
        real_len = c_int16(255)
        ret = SDev_Global.dll.SDev_GetRoutingIpv6(chn_name_bytes, ip_addr_bytes, byref(real_len), byref(net_mask))
        if ret == RESULT.value:
            ip_addr.expand(ip_addr_bytes[: real_len.value])
        return RESULT(ret)
    
    # 设置镜像功能
    # txMirrorEnable: 使能发送镜像  rxMirrorEnable: 使能接收镜像
    # 返回值: 见RESULT定义
    def setMirrorOption(self, txMirrorEnable: c_int8, rxMirrorEnable: c_int8):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ret = SDev_Global.dll.SDev_SetMirrorOption(chn_name_bytes, txMirrorEnable, rxMirrorEnable)
        return RESULT(ret)
    
    # 获取镜像设置
    # txMirrorEnable: 存储使能发送镜像  rxMirrorEnable: 存储使能接收镜像
    # 返回值: 见RESULT定义
    def getMirrorOption(self, txMirrorEnable: c_int8, rxMirrorEnable: c_int8):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ret = SDev_Global.dll.SDev_GetMirrorOption(chn_name_bytes, byref(txMirrorEnable), byref(rxMirrorEnable))
        return RESULT(ret)
    
    # 设置静态ARP
    # arp_list: 静态ARP结构体列表
    # 返回值: 见RESULT定义
    def setStaticARP(self, arp_list: list):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        arp_num = len(arp_list)
        arp_array = (StaticARP * arp_num)()
        for index, arp_info in enumerate(arp_list):
            arp_array[index].ip = arp_info.ip
            arp_array[index].mac = arp_info.mac
        ret = SDev_Global.dll.SDev_SetStaticARP(chn_name_bytes, arp_array, arp_num)
        return RESULT(ret)
    
    # 获取静态ARP
    # arp_list： 存储静态ARP表项的列表
    # 返回值: 见RESULT定义
    def getStaticARP(self, arp_list: list):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        arp_array = (StaticARP * 1024)()
        real_len = c_uint16(1024)
        ret = SDev_Global.dll.SDev_GetStaticARP(chn_name_bytes, arp_array, 1024, byref(real_len))
        if ret == RESULT.SUCCESS.value:
            arp_list.clear()
            for index in range(real_len.value):
                arp_list.append(arp_array[index])
        return RESULT(ret)
    
    # 设置ECU的IPv6 VLAN
    # index: 索引号  vlan_id: 存储VLAN
    # 返回值: 见RESULT定义
    def setEcuVlanIdIpv6(self, index: c_int8, vlan_id: c_uint16):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ret = SDev_Global.dll.SDev_SetEcuVlanIdIpv6(chn_name_bytes, index, vlan_id)
        return RESULT(ret)
    
    # 获取ECU的IPv6 VLAN
    # index: 索引号  vlan_id: 存储VLAN
    # 返回值: 见RESULT定义
    def getEcuVlanIdIpv6(self, index: c_int8, vlan_id: c_uint16):
        chn_name_bytes = bytes(self.channelName, 'utf-8')
        ret = SDev_Global.dll.SDev_GetEcuVlanIdIpv6(chn_name_bytes, index, byref(vlan_id))
        return RESULT(ret)