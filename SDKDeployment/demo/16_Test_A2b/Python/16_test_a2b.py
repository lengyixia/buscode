import sys
import os
from pathlib import Path
current_dir = os.path.dirname(os.path.abspath(__file__))
current_dir_path = Path(current_dir)
module_dir = current_dir_path.parent.parent.parent
print(str(module_dir))
sys.path.append(str(module_dir))
sys.path.append(str(module_dir) + '/SDK')

from SDK.PythonLib.Debus_A2B import *

from time import *
Debus_Global.LibInitAndStartDebusManager()

chn_list = []
ret = Debus_A2B.get_a2b_chns(chn_list)
print('get_a2b_chns', ret)
print('chn_list', chn_list)

a2b_chn1 = Debus_A2B('A2B1', 1000)
ret = a2b_chn1.open_a2b_chn()
print('open_a2b_chn', ret)

ret = a2b_chn1.set_a2b_workmode(1)
print('set_a2b_workmode', ret)

as_master = c_uint8(0)
ret = a2b_chn1.get_a2b_workmode(as_master)
print('get_a2b_workmode', ret)
print('as_master', as_master.value)

ret = a2b_chn1.set_slot_bitsize(4, 4)
print('set_slot_bitsize', ret)

ret = a2b_chn1.set_slots_number(32, 0)
print('set_slots_number', ret)

ret = a2b_chn1.set_tdm_para(0, 4, 1)
print('set_tdm_para', ret)

# 作为主机发现所有从机
ret = a2b_chn1.set_respcycle(0xe1)
print('set_respcycle', ret)

slave_number = c_uint8(0)
ret = a2b_chn1.find_slavenodes(slave_number)
print('find_slavenodes', ret)
print('slave_number', slave_number.value)

ret = a2b_chn1.set_audio_input_source(0)
print('set_audio_input_source', ret)

ret = a2b_chn1.set_audio_inputvolume(0, 20)
print('set_audio_input_source', ret)

slave_paras = (A2BSlaveNodePara * 1)()
slave_paras[0].slaveIndex = 0
slave_paras[0].dnSlots = 0x20
slave_paras[0].upSlots = 0x00
slave_paras[0].i2sgCfg = 0x64
slave_paras[0].i2sCfg = 0x3b
slave_paras[0].idnSlots = 0x80
slave_paras[0].iupSlots = 0x00
slave_paras[0].i2cCfg = 0x00
slave_paras[0].upMask0 = 0x00
slave_paras[0].upMask1 = 0x00
slave_paras[0].upMask2 = 0x00
slave_paras[0].upMask3 = 0x00
slave_paras[0].upOffset = 0x00
slave_paras[0].dnMask0 = 0xff
slave_paras[0].dnMask1 = 0xff
slave_paras[0].dnMask2 = 0xff
slave_paras[0].dnMask3 = 0xff
slave_paras[0].dnOffset = 0x00
slave_paras[0].fmtSlot = 0x44
ret = a2b_chn1.set_slavepara(slave_paras, 1)
print('set_slavepara', ret)

ret = a2b_chn1.config_slavepara_tonodes()
print('config_slavepara_tonodes', ret)

local_para = A2BLocalNodePara()
ret = a2b_chn1.set_localnode_para(local_para)
print('set_localnode_para', ret)

ret = a2b_chn1.set_audio_output_slots(0, 1)
print('set_audio_output_slots', ret)

leftuse_slot = c_uint8(0)
rightuse_slot = c_uint8(0)
ret = a2b_chn1.get_audio_output_slots(leftuse_slot, rightuse_slot)
print('get_audio_output_slots', ret)
print('leftuse_slot', leftuse_slot.value)
print('rightuse_slot', rightuse_slot.value)

# ret = a2b_chn1.set_audio_output_volume(0, 4000)
# print('set_audio_output_volume', ret)

# output_volume = c_uint16(0)
# output_issilent = c_uint8(0)
# ret = a2b_chn1.get_audio_output_volume(output_issilent, output_volume)
# print('get_audio_output_volume', ret)
# print('output_volume', output_volume.value)
# print('output_issilent', output_issilent.value)

sleep(100)