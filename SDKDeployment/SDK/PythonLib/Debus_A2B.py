from .Debus_Channel import *

class Debus_A2B(Debus_Channel):
    def __init__(self, chn_name: str, max_buffer: int):
        super().__init__(chn_name, max_buffer)

    '''获取当前在线的所有A2B通道
    参数：
        chns_list：传入一个空列表函数调用成功，在线的A2B通道会以字符串形式存储在chns_list中返回
    返回值：
        见RESULT定义
    '''
    @staticmethod
    def get_a2b_chns(chns_list: list):
        buffer = b'\x00' * 4095
        ret = Debus_Global.dll.GetA2BChns(buffer, 4095)
        if ret == RESULT.SUCCESS.value:
            chns_list.extend(buffer.decode().rstrip('\x00').split(','))
        return RESULT(ret)

    '''打开A2B通道
    返回值：
        见RESULT定义
    '''
    def open_a2b_chn(self):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.OpenA2BChn(port_bytes, self.max_buffer)
        return RESULT(ret)

    '''关闭A2B通道
    返回值：
        见RESULT定义
    '''
    def close_a2b_chn(self):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.CloseA2BChn(port_bytes)
        return RESULT(ret)

    '''设置A2B通道工作模式
    参数：
        as_master：0 slave 1 master
    返回值：
        见RESULT定义
    '''
    def set_a2b_workmode(self, as_master: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setA2BWorkMode(port_bytes, as_master)
        return RESULT(ret)

    '''获取A2B通道工作模式
    参数：
        as_master：as_master = c_uint8(0) 调用成功，as_master存储当前工作模式
    返回值：
        见RESULT定义
    '''
    def get_a2b_workmode(self, as_master: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getA2BWorkMode(port_bytes, byref(as_master))
        return RESULT(ret)

    '''设置音频输出左右声道使用的slot
    参数：
        left_slot ：左声道槽位
        right_slot：右声道槽位
        返回值：
        见RESULT定义
    '''
    def set_audio_output_slots(self, left_slot: c_uint8, right_slot: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setAudioOutputSlots(port_bytes, left_slot, right_slot)
        return RESULT(ret)
    
    '''获取音频输出左右声道使用的slot
    参数：
        left_slot ：left_slot   = c_uint8(0)，调用成功，left_slot存储左声道使用槽位
        right_slot：lright_slot = c_uint8(0)，调用成功，right_slot存储右声道使用槽位
        返回值：
        见RESULT定义
    '''
    def get_audio_output_slots(self, left_slot: c_uint8, right_slot: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getAudioOutputSlots(port_bytes, byref(left_slot), byref(right_slot))
        return RESULT(ret)

    '''设置音频输出音量
    参数：
        is_silent： 是否静音
        volume   ：音量
    返回值：
    见RESULT定义
    '''
    def set_audio_output_volume(self, is_silent: c_uint8, volume: c_uint16):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setAudioOutputVolume(port_bytes, is_silent, volume)
        return RESULT(ret)

    '''获取音频输出音量
    参数：
        is_silent：is_silent = c_uint8(0)，函数调用成功，is_silent存储是否静音
        volume   ：volume    = c_uint16(0)，函数调用成功，volume存储音量
    返回值：
    见RESULT定义
    '''
    def get_audio_output_volume(self, is_silent: c_uint8, volume: c_uint16):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getAudioOutputVolume(port_bytes, byref(is_silent), byref(volume))
        return RESULT(ret)

    '''设置音频注入源，支持AUX口注入以及内置音源注入
    参数：
        source：0 AUX注入 1 内置音源注入
    返回值：
    见RESULT定义
    '''
    def set_audio_input_source(self, source: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setAudioInputSource(port_bytes, source)
        return RESULT(ret)

    '''获取音频注入源，支持AUX口注入以及内置音源注入
    参数：
        source：source = c_uint8(0)，函数调用成功，source存储音源
    返回值：
    见RESULT定义
    '''
    def get_audio_input_source(self, source: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getAudioInputSource(port_bytes, byref(source))
        return RESULT(ret)

    '''设置注入源左右声道与slot的映射关系
    参数：
        left_slots  ：左声道分别映射到哪些slot
        left_number ：左声道映射到slot个数
        right_slots ：右声道分别映射到哪些slot
        right_number：右声道映射到slot个数
    返回值：
    见RESULT定义
    '''
    def set_audio_input_slotsmapping(self, left_slots: list, right_slots: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        left_buffer = (c_uint8 * len(left_slots))(*left_slots)
        right_buffer = (c_uint8 * len(right_slots))(*right_slots)
        ret = self.dll.setAudioInputSlotsMapping(port_bytes, left_buffer, len(left_slots), right_buffer, len(right_slots))
        return RESULT(ret)

    '''获取注入源左右声道与slot的映射关系
    参数：
        left_slots ：left_slots = []，函数调用成功，：left_slots存储左声道分别映射到哪些slot
        right_slots：right_slots = []，函数调用成功，：right_slots存储右声道分别映射到哪些slot
    返回值：
    见RESULT定义
    '''
    def get_audio_input_slotsmapping(self, left_slots: list, right_slots: list):
        left_buffer = (c_uint8 * 255)()
        right_buffer = (c_uint8 * 255)()
        left_number = c_uint8(255)
        right_number = c_uint8(255)
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getAudioInputSlotsMapping(port_bytes, left_buffer, byref(left_number), right_buffer, byref(right_number))
        print(left_buffer)
        print(right_buffer)
        left_buffer = left_buffer[:left_number.value]
        right_buffer = right_buffer[:right_number.value]
        left_slots[:] = list(left_buffer)
        right_slots[:] = list(right_buffer)
        return RESULT(ret)

    '''设置注入源音量
    参数：
        is_silent ：是否静音
        volume    ：音量 -80 ~ 20
    返回值：
    见RESULT定义
    '''
    def set_audio_inputvolume(self, is_silent: c_uint8, volume: c_uint32):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setAudioInputVolume(port_bytes, is_silent, volume)
        return RESULT(ret)
    
    '''获取注入源音量
    参数：
        is_silent ：is_silent = c_uint8(0) 函数调用成功，返回是否静音
        volume    ：volume = c_uint32(0) 函数调用成功，返回音量
    返回值：
    见RESULT定义
    '''
    def get_audio_inputvolume(self, is_silent: c_uint8, volume: c_uint32):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getAudioInputVolume(port_bytes, byref(is_silent), byref(volume))
        return RESULT(ret)

    '''设置内置音频频率
    参数：
        frequency ：频率
    返回值：
    见RESULT定义
    '''
    def set_inside_audiosource_frequency(self, frequency: c_int16):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setInsideAudioSourceFrequency(port_bytes, frequency)
        return RESULT(ret)

    '''获取内置音频频率
    参数：
        frequency ：frequency = c_int16(0), 函数调用成功返回内置音频配置的频率
    返回值：
    见RESULT定义
    '''
    def get_inside_audiosource_frequency(self, frequency: c_int16):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getInsideAudioSourceFrequency(port_bytes, byref(frequency))
        return RESULT(ret)

    '''设置上下行bit size
    参数：
        down_bits ：下行bit size
        upper_bits ：上行bit size
    返回值：
    见RESULT定义
    '''
    def set_slot_bitsize(self, down_bits: c_uint8, upper_bits: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setSlotBitSize(port_bytes, down_bits, upper_bits)
        return RESULT(ret)

    '''获取上下行bit size
    参数：
        down_bits ：down_bits = c_uint8(0), 函数调用成功返回下行bit size
        upper_bits ：upper_bits = c_uint8(0), 函数调用成功返回上行bit size
    返回值：
    见RESULT定义
    '''
    def get_slot_bitsize(self, down_bits: c_uint8, upper_bits: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getSlotBitSize(port_bytes, byref(down_bits), byref(upper_bits))
        return RESULT(ret)

    '''设置上下行slot number
    参数：
        down_slots ：下行slot 个数
        upper_bits ：上行slot 个数
    返回值：
    见RESULT定义
    '''
    def set_slots_number(self, down_slots: c_uint8, upper_slots: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setSlotsNumber(port_bytes, down_slots, upper_slots)
        return RESULT(ret)

    '''获取上下行slot number
    参数：
        down_slots ：down_slots = c_uint8(0), 函数调用成功返回下行slot number
        upper_bits ：upper_slots = c_uint8(0), 函数调用成功返回上行slot number
    返回值：
    见RESULT定义
    '''
    def get_slots_number(self, down_slots: c_uint8, upper_slots: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getSlotsNumber(port_bytes, byref(down_slots), byref(upper_slots))
        return RESULT(ret)

    '''设置TDM参数
    参数：
        dest ：1 A2B 2 DSP
        tdm_mode ：tdm模式 0:tdm2 1:tdm4 2:tdm8 3:tdm16 4:tdm32
        tdm_size ：tdm size 0:16 1:32
    返回值：
    见RESULT定义
    '''
    def set_tdm_para(self, dest: c_uint8, tdm_mode: c_uint8, tdm_size: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setTDMPara(port_bytes, dest, tdm_mode, tdm_size)
        return RESULT(ret)

    '''获取TDM参数
    参数：
        dest ：1 A2B 2 DSP
        tdm_mode ：tdm_mode = c_uint8(0), 函数调用成功返回TDM工作模式
        tdm_size ：tdm_size = c_uint8(0), 函数调用成功返回TDM Size
    返回值：
    见RESULT定义
    '''
    def get_tdm_para(self, dest: c_uint8, tdm_mode: c_uint8, tdm_size: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getTDMPara(port_bytes, dest, byref(tdm_mode), byref(tdm_size))
        return RESULT(ret) 

    '''设置从节点线长
    参数：
        slave_index ：从节点index
        wire_length ：线长以m为单位
    返回值：
    见RESULT定义
    '''
    def set_slavenode_wirelength(self, slave_index: c_uint8, wire_length: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setSlaveNodeWireLength(port_bytes, slave_index, wire_length)
        return RESULT(ret) 

    '''获取从节点线长，将所有从节点线长按顺序存储到列表中返回
    参数：
        wire_length ：wire_length = [], 函数调用成功返回所有从节点线长
    返回值：
    见RESULT定义
    '''
    def get_slavenode_wirelength(self, wire_length: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        wire_buffer = b'\x00' * 255
        slave_number = c_uint8(255)
        ret = self.dll.getSlaveNodeWireLength(port_bytes, wire_buffer, byref(slave_number))
        wire_length[:] = list(wire_buffer, slave_number.value)
        return RESULT(ret) 

    '''获取可发现从节点数量
    参数：
        slave_number ：slave_number = c_uint8(0), 函数调用成功返回可发现从节点的数量
    返回值：
    见RESULT定义
    '''
    def find_slavenodes(self, slave_number: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.findSlaveNodes(port_bytes, byref(slave_number))
        return RESULT(ret) 

    '''设置从节点参数
    参数：
        para ：列表类型存储了所有要设置的从节点参数信息
        para_size ：从节点数量
    返回值：
    见RESULT定义
    '''
    def set_slavepara(self, para, para_size: int):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setSlavePara(port_bytes, para, para_size)
        return RESULT(ret) 

    '''获取指定从节点参数
    参数：
        slave_index ：标识是哪个从节点
        para ：para = A2BSlaveNodePara(), 函数调用成功返回指定从节点信息
    返回值：
    见RESULT定义
    '''
    def get_slavepara(self, slave_index: c_uint8, para: A2BSlaveNodePara):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getSlavePara(port_bytes, slave_index, byref(para))
        return RESULT.SUCCESS

    '''将从节点参数进行配置
    参数：
        无
    返回值：
    见RESULT定义
    '''
    def config_slavepara_tonodes(self):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.configSlaveParaToNodes(port_bytes)
        return RESULT(ret)

    '''设置当前设备参数
    参数：
        para ：当前设备参数
    返回值：
    见RESULT定义
    '''
    def set_localnode_para(self, para: A2BLocalNodePara):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setLocalNodePara(port_bytes, para)
        return RESULT(ret)
    
    '''设置tx1/rx1是否enable
    参数：
        enable ：0 不使能 1 使能
    返回值：
    见RESULT定义
    '''
    def set_tx1rx1_enable(self, enable: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setTx1Rx1Enable(port_bytes, enable)
        return RESULT(ret)
    
    '''获取tx1/rx1是否enable
    参数：
        enable ：enable = c_uint8(0), 函数调用成功返回tx1/rx1是否使能
    返回值：
    见RESULT定义
    '''
    def get_tx1rx1_enable(self, enable: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getTx1Rx1Enable(port_bytes, byref(enable))
        return RESULT(ret)

    '''设置resp cycle参数
    参数：
        resp_cycle ：resp cycle
    '''
    def set_respcycle(self, resp_cycle: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setRespCycle(port_bytes, resp_cycle) 
        return RESULT(ret)