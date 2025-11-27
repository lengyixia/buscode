# This Python file uses the following encoding: utf-8
from .SDev_Global import *

class SDev_Channel:
    '''端口构造函数
    参数:
        channel_name: 通道名称
        buffer_size: 缓冲区大小
    '''
    def __init__(self, channel_name: str, buffer_size: int):
        self.dll = SDev_Global.dll
        self.channelName = channel_name
        self.max_buffer = buffer_size

    '''获取通道名称以字符串形式返回
    '''
    def getChannelName(self):
        return self.channelName
    
    '''获取当前端口示例对应的设备名称
    参数:
        device_name: 传入传出参数，获取到的设备名称存储在其中，可通过device_name.decode()转换为字符串进行使用
    示例:
    
    '''
    def getDeviceName(self, device_name: bytearray):
        tmpName = (c_byte * 20)()
        tmpNameLen = c_uint8(20)
        ret = self.dll.SDev_GetDeviceNameByChn(bytes(self.channelName,encoding = "utf-8"), cast(tmpName, c_char_p), tmpNameLen)
        print('tmpName', tmpNameLen.value)
        device_name.extend(bytes(tmpName).rstrip(b'\x00'))
        return RESULT(ret)

    '''打开端口，未开放给用户，用户打开通道使用open()
    '''
    def __openChannel(self):
        resp = self.dll.SDev_OpenChn(bytes(self.channelName,encoding ="utf-8" ), c_uint16(self.max_buffer))
        return RESULT(resp)

    '''使能当前端口接收
    '''
    def setRecieveEnabled(self):
        port_bytes = bytes(self.channelName, 'utf-8')
        resp = self.dll.SDev_EnableRecvByChn(port_bytes, True)
        return RESULT(resp)
    
    '''禁用当前端口接收
    '''
    def setRecieveDisabled(self):
        port_bytes = bytes(self.channelName, 'utf-8')
        resp = self.dll.SDev_EnableRecvByChn(port_bytes, False)
        return RESULT(resp)

    '''打开端口并使能端口接收功能
    '''
    def open(self):
        resp=self.__openChannel()
        self.setRecieveEnabled()
        return RESULT(resp)

    '''关闭端口
    '''
    def close(self):
        port_bytes = bytes(self.channelName, 'utf-8')
        resp = self.dll.SDev_CloseChn(port_bytes)
        return RESULT(resp)

    '''设置端口过滤规则
    参数:
        filter: MessageFilter类型对象，包含了过滤规则，详见SDev_Type.py中的MessageFilter
    示例:

    '''
    def setFilter(self, filter: MessageFilter):
        resp = self.dll.SDev_SetRecvFilter(bytes(self.channelName,encoding = "utf-8"), byref(filter))
        return RESULT(resp)
    
    '''清除端口过滤规则
    示例:
    '''
    def clearFilter(self):
        resp = self.dll.SDev_ClearRecvFilter(bytes(self.channelName, encoding = "utf-8"))
        return RESULT(resp)
    
    '''清空接收缓冲区
    示例:
    
    '''
    def clearRecvQueue(self):
        resp = self.dll.SDev_ClearRecvQueue(bytes(self.channelName, encoding = "utf-8"))
        return RESULT(resp)
    
    '''读取缓冲区中的消息个数
    参数:
        msg_number: 函数调用成功返回当前缓冲区中消息个数
    示例:

    '''
    def getMsgNumberInRxQueue(self, msg_number: c_uint32):
        resp = self.dll.SDev_GetMsgNumInRecvQueue(bytes(self.channelName,encoding = "utf-8"), byref(msg_number))
        return RESULT(resp)
    
    '''发送消息
    参数:
        tx_message: TxDataMessage类型，详见SDev_Type.py中TxDataMessage，包含了消息的详细参数
    示例:

    '''
    def sendMsg(self, tx_message: TxDataMessage):
        resp= self.dll.SDev_SendMsg(bytes(self.channelName,encoding = "utf-8"), byref(tx_message))
        return RESULT(resp)
    
    '''接收消息
    参数:
        message_list: 用户传入空列表，函数调用成功存储接收到的消息
        wanted_recvnumber: 传入传出参数，在传入时指定期望接收消息的个数，在传出时指示实际接收到的消息个数
        max_waittime: 最长等待时间，如果超过最长等待时间，即使没有接受够期望接收到的消息个数也返回，0时读取10ms
    示例:

    '''
    def recvMsg(self, message_list: list, wanted_recvnumber: c_uint32, max_waittime: c_uint32):
        message_list.clear()
        message_array = (RxDataMessage * wanted_recvnumber)()
        real_recvnumber = c_uint32(wanted_recvnumber)
        ret = self.dll.SDev_RecvMsg(bytes(self.channelName,encoding = "utf-8"), message_array, byref(real_recvnumber), max_waittime)
        if ret == 0:
           for i in range(0, real_recvnumber.value):
               message_list.append(message_array[i])
        return RESULT(ret)
        
    '''注册接收消息后执行的回调函数，同一端口同时只能注册一个回调函数，注册函数后，使用readMsg函数将读取不到消息
    参数:
        callback_func: 回调函数
    示例:

    '''
    def setMsgRecvCallBack(self, callback_func):
        resp= self.dll.SDev_SetMsgRecvCallBack(bytes(self.channelName,encoding = "utf-8"), callback_func)
        return RESULT(resp)
        
    '''清除端口注册的回调函数
    '''
    def clearMsgRecvCallBack(self):
        resp = self.dll.SDev_ClearMsgRecvCallBack(bytes(self.channelName,encoding = "utf-8"))
        return RESULT(resp)
        
    '''设定/修改周期性消息
    参数:
        index: 索引，指示第几条周期性消息，最多可配置16条周期性消息，即最大index为15，如果索引指示的周期性消息为空就是设定周期性消息，若不为空就是修改周期性消息
        cycle: 消息发送周期
        delay: 消息延迟
        cycle_message: TxDataMessage类型包含了周期性消息的详细配置参数，具体可见SDev_Type.py中的TxDataMessage定义
    示例:
    
    '''
    def setCycleMsgInHw(self, index: c_int16, cycle: c_uint16, delay: c_uint16, cycle_message: TxDataMessage):
        resp = self.dll.SDev_SetCycleMsgInHw(bytes(self.channelName,encoding = "utf-8"),
                                             c_uint16(index), c_uint16(cycle),
                                             c_uint16(delay), byref(cycle_message))
        return RESULT(resp)
        
    '''使能/禁用指定index的周期消息
    参数:
        index: 索引，指示第几条周期性消息，最多可配置16条周期性消息，即最大index为15
        enable: 1表示使能，0表示禁用
    示例:
    
    '''
    def setCycleMsgEnabled(self, index: c_int16, enable: c_uint8):
        resp = self.dll.SDev_EnableCycleMsgInHw(bytes(self.channelName,encoding = "utf-8"), c_uint16(index), c_uint8(enable))
        return RESULT(resp)
        
    '''删除指定index的周期消息
    参数:
        index: 索引，指示第几条周期性消息，最多可配置16条周期性消息，即最大index为15
    示例:

    '''
    def delCycleMsgInHw(self, index: c_int16):
        resp = self.dll.SDev_DelCycleMsgInHw(bytes(self.channelName,encoding = "utf-8"), c_uint16(index))
        return RESULT(resp)

    '''阻塞接收消息
    参数:
        rxmessage_list: 存储指定时间内接收到的消息，包含的元素为RxDataMessage类型，详见RxDataMessage定义
        max_wait_time: 最长等待时间
    示例:

    '''
    def recvMsgBlocked(self, rxmessage_list: list, max_wait_time: c_uint32):
        rxmessage_list.clear()
        msg_array = (RxDataMessage * 1000)()
        msg_num = c_uint32(1000)
        ret = self.dll.SDev_RecvMsgBlocked(bytes(self.channelName,encoding = "utf-8"), msg_array, byref(msg_num), max_wait_time)
        if ret == RESULT.SUCCESS.value or ret == RESULT.NOT_ENOUGH_MSG_RECV_IN_TIME.value:
            for index in range(msg_num.value):
                rxmessage_list.append(msg_array[index])
        return RESULT(ret)