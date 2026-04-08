from .Debus_Channel import *

def Debus_IOController(Debus_Channel):
    def __init__(self, chn_name: str, max_buffer: int):
        super().__init__(chn_name, max_buffer)

    @staticmethod
    def get_io_chns(self, io_chns: list):
        io_buffer = b'\x00' * 8192
        ret = self.dll.getIOChns(io_buffer, 8192)
        io_chns.extend(io_buffer.rstrip(b'\x00').split(','))
        return RESULT(ret)

    def open_io(self):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.openIO(port_bytes)
        return RESULT(ret)

    def close_io(self):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.closeIO(port_bytes)
        return RESULT(ret)

    def get_ioport_number(self, dio_number: c_uint16, ai_number: c_uint16, ao_number: c_uint16):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getIOPortNumber(port_bytes, byref(dio_number), byref(ai_number), byref(ao_number))
        return RESULT(ret)

    def set_dio_mode(self, dio_modes: list[tagDIOMode]):
        port_bytes = bytes(self.channelName, 'utf-8')
        length = len(dio_modes)
        ArrayType = tagDIOMode * length.value
        c_mode_array = ArrayType(*dio_modes)
        ret = self.dll.setDIOMode(port_bytes, c_mode_array, length)
        return RESULT(ret)

    def get_dio_mode(self, dio_modes: list, number: c_uint16):
        port_bytes = bytes(self.channelName, 'utf-8')
        number = c_uint16(255)
        dio_array = (c_uint8 * 255)()
        ret = self.dll.getDIOMode(port_bytes, dio_array, byref(number))
        return RESULT(ret)

    def get_dio_mode_byindex(self, mode: c_uint8, index: c_uint16):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getDIOModeByIndex(port_bytes, byref(mode), byref(index))
        return RESULT(ret)
        
    def set_enable_di_autoacquisition(self, enable: c_uint8, frequency: c_uint16):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setEnableDIAutoAcquisition(port_bytes, enable, frequency)
        return RESULT(ret)

    def get_enable_di_autoacquisition(self, enable: c_uint8, frequency: c_uint16):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getEnableDIAutoAcquisition(port_bytes, byref(enable), byref(frequency))
        return RESULT(ret)

    def set_do_drv_para(self, do_drvs: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        dodrives_para = (tagSDoDrivePara * len(do_drvs))()
        ret = self.dll.setDODrvPara(port_bytes, dodrives_para, len(do_drvs))
        return RESULT(ret)

    def get_do_drv_para(self, dodrive_paras: list, number: c_uint16):
        port_bytes = bytes(self.channelName, 'utf-8')
        dodrive_array = (DoDrivePara * 255)()
        ret = self.dll.getDODrvPara(port_bytes, dodrive_array, byref(number))
        dodrive_paras = list(dodrive_array, number.value)
        return RESULT(ret)

    def set_ai_voltagerange(self, aivolranges: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        aivolrange_array = (tagSAIVolRange * len(aivolranges))()
        ret = self.dll.setAIVoltageRange(port_bytes, aivolrange_array, len(aivolranges))
        return RESULT(ret)

    def get_ai_voltagerange(self, aivolranges: list, number: c_uint16):
        port_bytes = bytes(self.channelName, 'utf-8')
        aivolrange_array = (AIVolRange * number.value)()
        ret = self.dll.getAIVoltageRange(port_bytes, aivolrange_array, byref(number))
        aivolranges = list(aivolrange_array, number.value)
        return RESULT(ret)
    
    def set_ai_enable(self, ai_enables: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        aienable_array = (tagAIEnable * len(ai_enables))()
        ret = self.dll.setAIEnable(port_bytes, aienable_array, len(ai_enables))
        return RESULT(ret)
    
    def get_ai_enable(self, ai_enables: list, number: c_uint16):
        port_bytes = bytes(self.channelName, 'utf-8')
        aienable_array = (c_uint8 * number.value)()
        ret = self.dll.getAIEnable(port_bytes, aienable_array, byref(number))
        return RESULT(ret)
    
    def set_aiacquisition_frq(self, frequency: c_uint16):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setAIAutoAcquisitionPara(port_bytes, frequency)
        return RESULT(ret)
    
    def get_aiacquisition_frq(self, frequency: c_uint16):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getAIAutoAcquisitionPara(port_bytes, byref(frequency))
        return RESULT(ret)
    
    def set_ai_autoacquisition_para(self, seg_number: c_uint16, seg_len: c_uint16):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setAIAutoAcquisitionPara(port_bytes, seg_number, seg_len)
        return RESULT(ret)
    
    def get_ai_autoacquisition_para(self, seg_number: c_uint16, seg_len: c_uint16):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getAIAutoAcquisitionPara(port_bytes, byref(seg_number), byref(seg_len))
        return RESULT(ret)
    
    def set_enable_aiautoacquisition(self, ai_enables: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        aienbale_array = (tagAIEnable * len(ai_enables))()
        ret = self.dll.setEnableAIAutoAcquisition(port_bytes, aienbale_array, len(ai_enables))
        return RESULT(ret)
    
    def get_enable_aiautoacquisition(self, ai_enables: list, para_len: c_uint16):
        port_bytes = bytes(self.channelName, 'utf-8')
        aienbale_array = (tagAIEnable * para_len.value)()
        ret = self.dll.getEnableAIAutoAcquisition(port_bytes, aienbale_array, byref(para_len))
        ai_enables = list(aienbale_array, para_len.value)
        return RESULT(ret)
    
    def set_aicalc_coeff(self, index: c_uint8, range: AIVolRange, k: c_float, b: c_float):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setAICalcCoeff(port_bytes, index, range, k, b)
        return RESULT(ret)
    
    def get_aicalc_coeff(self, index: c_uint8, range: AIVolRange, k: c_float, b: c_float):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getAICalcCoeff(port_bytes, index, range, byref(k), byref(b))
        return RESULT(ret)
    
    def set_aooutput_para(self, ao_output_paras: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        aooutput_array =  (tagSAOOutputPara * len(ao_output_paras))()
        ret = self.dll.setAoOutPutPara(port_bytes, aooutput_array, len(ao_output_paras))
        return RESULT(ret)
    
    def get_aooutput_para(self, ao_output_paras: list, number: c_uint16):
        port_bytes = bytes(self.channelName, 'utf-8')
        aooutput_array =  (tagSAOOutputPara * number.value)()
        ret = self.dll.getAoOutPutPara(port_bytes, aooutput_array, byref(number))
        ao_output_paras = list(aooutput_array, number.value)
        return RESULT(ret)
    
    def set_aocalc_para(self, index: c_uint8, range: c_uint8, fullrange_offset: c_uint32, zero_offset: c_uint32):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setAoCalcPara(port_bytes,  index, range, fullrange_offset, zero_offset)
        return RESULT(ret)
    
    def get_aocalc_para(self, index: c_uint8, range: c_uint8, fullrange_offset: c_uint32, zero_offset: c_uint32):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getAoCalcPara(port_bytes, byref(index), byref(range), byref(fullrange_offset), byref(zero_offset))
        return RESULT(ret)
    
    def write_ao_outputvalue(self, index: c_uint8, value: c_uint16):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.writeAoOutputValue(port_bytes, index, value)
        return RESULT(ret)
    
    def readAoOutputValue(self, index: c_uint8, value: c_uint16):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.readAoOutputValue(port_bytes, index, byref(value))
        return RESULT(ret)
    
    def set_signal_tosigtable(self, configs: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        config_array = (IOSigConfig * len(configs))()
        ret = self.dll.setSignalToSigTable(port_bytes, config_array, len(configs))
        return RESULT(ret)
    
    def get_signal_tosigtable(self, configs: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        config_array = (IOSigConfig * 255)
        number = c_uint8(255)
        ret = self.dll.getSignalInSigTable(port_bytes, config_array, byref(number))
        configs.extend(*config_array)
        return RESULT(ret)
    
    def set_ioport_signalmapping(self, conns: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        conns_array = (IOSignalConnector * len(conns))()
        ret = self.dll.setIOPortSignalMapping(port_bytes, conns_array, len(conns))
        return RESULT(ret)
    
    def get_ioport_signalmapping(self, conns: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        conns_array = (IOSignalConnector * 255)()
        number = c_uint8(255)
        ret = self.dll.setIOPortSignalMapping(port_bytes, conns_array, byref(number))
        return RESULT(ret)
    
    def del_ioport_signalmapping(self, sig_index: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setIOPortSignalMapping(port_bytes, sig_index)
        return RESULT(ret)
    
    def set_msg_tomsgtable(self, configs: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        configs_array = (IOMsgConfig * len(configs))()
        ret = self.dll.setMsgToMsgTable(port_bytes, configs_array, len(configs))
        return RESULT(ret)
    
    def get_msg_tomsgtable(self, configs: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        configs_array = (IOMsgConfig * 255)()
        number = c_uint8(255)
        ret = self.dll.getMsgInMsgTable(port_bytes, configs_array, byref(number))
        return RESULT(ret)
    
    def del_msg_tomsgtable(self, msg_index: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.delMsgFromMsgTable(port_bytes, msg_index)
        return RESULT(ret)
    
    def set_msg_autotx_config(self, configs: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        configs_array = (MsgCycleConfig * len(configs))()
        ret = self.dll.setMsgAutoTxConfig(port_bytes, configs_array, len(configs))
        return RESULT(ret)
    
    def get_msg_autotx_config(self, configs: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        configs_array = (MsgCycleConfig * 255)()
        number = c_uint8(255)
        ret = self.dll.getMsgAutoTxConfig(port_bytes, configs_array, byref(number))
        return RESULT(ret)
    
    def set_msg_autotx_enable(self, msg_index: c_uint8, enable: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setMsgAutoTxEnable(port_bytes, msg_index, enable)
        return RESULT(ret)
    
    def get_msg_autotx_enable(self, msg_index: c_uint8, enable: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.getMsgAutoTxEnable(port_bytes, byref(msg_index), byref(enable))
        return RESULT(ret)
    
    def set_msgsignal_mapping(self, configs: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        configs_array = (IOSignalInMsg * len(configs))()
        ret = self.dll.setMsgSignalMapping(port_bytes, configs_array, len(configs))
        return RESULT(ret)
    
    def get_msgsignal_mapping(self, configs: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        configs_array = (IOSignalInMsg * 255)()
        number = c_uint8(255)
        ret = self.dll.setMsgSignalMapping(port_bytes, configs_array, byref(number))
        return RESULT(ret)
    
    def del_msgsignal_mapping(self, msg_index: c_uint8):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.delMsgSignalMapping(port_bytes, msg_index)
        return RESULT(ret)
    
    def do_output(self, outputs: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        outputs_array = (tagOutputState * len(outputs))()
        ret = self.dll.DoOutput(port_bytes, outputs_array, len(outputs))
        return RESULT(ret)
    
    def ao_output(self, outputs: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        outputs_array = (tagOutputState * len(outputs))()
        ret = self.dll.AoOutput(port_bytes, outputs_array, len(outputs))
        return RESULT(ret)
    
    def write_sigvalue(self, sig_values: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        sigvalue_array = (SigValue * len(sig_values))()
        ret = self.dll.WriteSigValue(port_bytes, sigvalue_array, len(sig_values))
        return RESULT(ret)
    
    def sendmsg_byindex(self, indexs: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        indexs_array = (c_uint8 * len(indexs))()
        ret = self.dll.SendMsgByIndex(port_bytes, indexs_array, len(indexs))
        return RESULT(ret)
    
    def upload_value(self, io_type: Type, indexs: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        indexs_array = (c_uint8 * len(indexs))()
        ret = self.dll.UpLoadValue(port_bytes, indexs_array, len(indexs))
        return RESULT(ret)
    
    def set_io_callback(self, call_back):
        port_bytes = bytes(self.channelName, 'utf-8')
        ret = self.dll.setIODataCallback(port_bytes, call_back)
        return RESULT(ret)
    
    def read_iodata(self, values: list):
        port_bytes = bytes(self.channelName, 'utf-8')
        values_array = (IOValue * 255)()
        number = c_uint8(255)
        ret = self.dll.readIOData(port_bytes, values_array, byref(number))
        return RESULT(ret)