from .Debus_Channel import *

class Debus_A2B(Debus_Channel):
    def __init__(self, chn_name: str, max_buffer: int):
        super().__init__(chn_name, max_buffer)

    def get_a2b_chns(self, chns_list: list):
        buffer = b'\x00' * 4095
        ret = self.dll.GetA2BChns(buffer, 4095)
        if ret == RESULT.SUCCESS:
            chns_list.extend(buffer.split(','))
        return RESULT(ret)

    def open_a2b_chn(self):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.OpenA2BChn(port_bytes, self.max_buffer)
        return RESULT(ret)

    def close_a2b_chn(self):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.CloseA2BChn(port_bytes)
        return RESULT(ret)

    def set_a2b_workmode(self, as_master: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setA2BWorkMode(port_bytes, as_master)
        return RESULT(ret)

    def get_a2b_workmode(self, as_master: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getA2BWorkMode(port_bytes, byref(as_master))
        return RESULT(ret)

    def set_audio_output_slots(self, left_slot: c_uint8, right_slot: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setAudioOutputSlots(port_bytes, left_slot, right_slot)
        return RESULT(ret)
    
    def get_audio_output_slots(self, left_slot: c_uint8, right_slot: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getAudioOutputSlots(port_bytes, byref(left_slot), byref(right_slot))
        return RESULT(ret)

    def set_audio_output_volume(self, is_silent: c_uint8, volume: c_uint16):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setAudioOutputVolume(port_bytes, is_silent, volume)
        return RESULT(ret)

    def get_audio_output_volume(self, is_silent: c_uint8, volume: c_uint16):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getAudioOutputVolume(port_bytes, byref(is_silent), byref(volume))
        return RESULT(ret)

    def set_audio_input_source(self, source: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setAudioInputSource(port_bytes, source)
        return RESULT(ret)

    def get_audio_input_source(self, source: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getAudioInputSource(port_bytes, byref(source))
        return RESULT(ret)

    def set_audio_input_slotsmapping(self, left_slots: bytes, left_number: c_uint8, right_slots: bytes, right_number: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getAudioInputSource(port_bytes, left_slots, left_number, right_slots, right_number)
        return RESULT(ret)

    def get_audio_input_slotsmapping(self, left_slots: list, right_slots: list):
        left_buffer = b'\x00' * 255
        right_buffer = b'\x00' * 255
        left_number = c_uint8(255)
        right_number = c_uint8(255)
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getAudioInputSlotsMapping(port_bytes, left_buffer, byref(left_number), right_buffer, byref(right_number))
        left_slots[:] = list(left_buffer)
        right_slots[:] = list(right_buffer)
        return RESULT(ret)

    def set_audio_inputvolume(self, is_silent: c_uint8, volume: c_uint32):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setAudioInputVolume(port_bytes, is_silent, volume)
        return RESULT(ret)

    def get_audio_inputvolume(self, is_silent: c_uint8, volume: c_uint32):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getAudioInputVolume(port_bytes, byref(is_silent), byref(volume))
        return RESULT(ret)

    def set_inside_audiosource_frequency(self, frequency: c_int16):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setInsideAudioSourceFrequency(port_bytes, frequency)
        return RESULT(ret)

    def get_inside_audiosource_frequency(self, frequency: c_int16):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getInsideAudioSourceFrequency(port_bytes, byref(frequency))
        return RESULT(ret)

    def set_slot_bitsize(self, down_bits: c_uint8, upper_bits: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setSlotBitSize(port_bytes, down_bits, upper_bits)
        return RESULT(ret)

    def get_slot_bitsize(self, down_bits: c_uint8, upper_bits: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getSlotBitSize(port_bytes, byref(down_bits), byref(upper_bits))
        return RESULT(ret)

    def set_slots_number(self, down_slots: c_uint8, upper_slots: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setSlotsNumber(port_bytes, down_slots, upper_slots)
        return RESULT(ret)

    def get_slots_number(self, down_slots: c_uint8, upper_slots: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setSlotsNumber(port_bytes, byref(down_slots), byref(upper_slots))
        return RESULT(ret)

    def set_tdm_para(self, dest: c_uint8, tdm_mode: c_uint8, tdm_size: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setTDMPara(port_bytes, dest, tdm_mode, tdm_size)
        return RESULT(ret)

    def get_tdm_para(self, dest: c_uint8, tdm_mode: c_uint8, tdm_size: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setTDMPara(port_bytes, dest, byref(tdm_mode), byref(tdm_size))
        return RESULT(ret) 

    def set_slavenode_wirelength(self, slave_index: c_uint8, wire_length: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setSlaveNodeWireLength(port_bytes, slave_index, wire_length)
        return RESULT(ret) 

    def get_slavenode_wirelength(self, wire_length: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        wire_buffer = b'\x00' * 255
        slave_number = c_uint8(255)
        ret = self.dll.getSlaveNodeWireLength(port_bytes, wire_buffer, byref(slave_number))
        wire_length[:] = list(wire_buffer, slave_number.value)
        return RESULT(ret) 

    def find_slavenodes(self, slave_number: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setSlaveNodeWireLength(port_bytes, byref(slave_number))
        return RESULT(ret) 

    def set_slavepara(self, para: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setSlavePara(port_bytes, para, len(para))
        return RESULT(ret) 

    def get_slavepara(self, para: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        return RESULT.SUCCESS

    def config_slavepara_tonodes(self):
        port_bytes = bytes(self.channelName, 'utf-8')
        return self.dll.configSlaveParaToNodes(port_bytes)

    def set_localnode_para(self, para: A2BLocalNodePara):
        port_bytes = bytes(self.channelName, 'utf-8')
        return self.dll.setLocalNodePara(port_bytes, para)
    
    def set_tx1rx1_enable(self, enable: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        return self.dll.setTx1Rx1Enable(port_bytes, enable)

    def get_tx1rx1_enable(self, enable: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        return self.dll.getTx1Rx1Enable(port_bytes, byref(enable))

    def set_respcycle(self, resp_cycle: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        return self.dll.setRespCycle(port_bytes, resp_cycle) 