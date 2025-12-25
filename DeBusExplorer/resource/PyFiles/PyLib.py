#!/usr/bin/env python
# -*- coding=utf-8 -*-

from enum import Enum
import sys
import inspect
from PythonQt import *
from typing import Tuple
import csv
from ctypes import *

class EventType(Enum):
     eTimer = 0
     eMessage = 1
     eKey = 2
     eStart = 3
     eStop = 4
     eSignal = 5
     ePanel = 7
     eSysVar=8
     eUds=9
     eBeforeSendMsg=12


class FilterType(Enum):
    ePassFilter = 0#白名单
    eBlockFilter = 1#黑名单


def translateDB(dbElementName : str) -> list:
    levelInfo = dbElementName.split(':')
    if len(levelInfo) > 0:
        levelInfo[0] = levelInfo[0][1:]
    return levelInfo

def registerFuc(type : EventType, fucName : str, para : str) -> int:
    return m_bscore.registerFuc(int(type.value), fucName, para)

def newTimer(timerName : str, moduleName : str) -> str:
    return m_bscore.newTimer(timerName, moduleName)

def startTimer(timerName : str, msecs : int, moduleName : str, isSingleShot : bool) -> int:
    return m_bscore.setTimer(timerName, msecs, moduleName,isSingleShot)

def sendMsg(bus_name : str, id : int, data : bytearray) -> int:
    return m_bscore.sendFrame(bus_name, id, data)

#--------------------修改Flexray的值-------------------------
def updateFlexrayMsgeByMsgeName(msgName : str, data : bytes, moduleName : str) -> int: #python
    return m_bscore.updateFlexrayFrame(msgName, data, moduleName)

def updateFlexrayMsge(dbMsgName : str, data : bytes, moduleName : str) -> int: #sapy
    levelInfo = translateDB(dbMsgName)
    if len(levelInfo) != 2:
        return -1
    return m_bscore.updateFlexrayFrame(levelInfo[1], data, moduleName)

def updateFlexrayMsgeByMsgeId(slotId : int, baseCycle : int, cycleRepetition : int, data : bytes, moduleName : str) -> int: #python
    return m_bscore.updateFlexrayFrame(slotId, baseCycle, cycleRepetition, data, moduleName)

def updateFlexraySignalByMsgeName(msgName : str, sigName : str, phyValue : float, moduleName : str) -> int: #python
    return m_bscore.updateFlexraySignal(msgName, sigName, phyValue, moduleName)

def updateFlexraySignalByMsgeId(slotId : int, baseCycle : int, cycleRepetition : int, sigName : str, phyValue : float, moduleName : str) -> int: #python
    return m_bscore.updateFlexraySignal(slotId, baseCycle, cycleRepetition, sigName, phyValue, moduleName)

def updateFlexraySignal(dbSignalName : str, phyValue : float, moduleName : str) -> int : #sapy
    levelInfo = translateDB(dbSignalName)
    if len(levelInfo) != 3:
        return -1
    return m_bscore.updateFlexraySignal(levelInfo[1], levelInfo[2], phyValue, moduleName)

#--------------------Flexray-------------------------
def send_fr_msg(chn_name:str,option:int,slotId : int,offset:int,repetition:int,data:bytearray) -> int:
    return m_bscore.sdevSendFrMsg(chn_name,option,slotId,offset,repetition,data)

def send_fr_frame_once(chn_name:str,frame_name:str,option:int) -> int:
    return m_bscore.sdevSendFrFrameOnce(chn_name,frame_name,option)

def recv_fr_msg(channel_name:str,max_wait_time:int)->list:
    ret,flag,id,offset,repetition,cycle_count,data,timestamp,error_code,msg_name=m_bscore.sdevRecvFrMsg(channel_name,max_wait_time)
    return [ret,flag,id,offset,repetition,cycle_count,data.data(),timestamp,error_code,msg_name]

def stopTimer(timerName : str, moduleName : str) -> int:
    return m_bscore.deleteTimer(timerName, moduleName)

def setLogFileName(fileName : str, moduleName : str) -> int:
    return m_bscore.setLogFileName(fileName, moduleName)

def startLogging(moduleName : str) -> int:
    return m_bscore.startLogging(moduleName)

def stopLogging(moduleName : str) -> int:
    return m_bscore.stopLogging(moduleName)

def appendPassFilter(key:int, moduleName:str) -> int:
    return m_bscore.appendPassFilter(key, moduleName)

def removePassFilter(key:int, moduleName:str) -> int:
    return m_bscore.removePassFilter(key, moduleName)

def clearPassFilter(moduleName:str) -> int:
    return m_bscore.clearPassFilter(moduleName)

def appendBlockFilter(key:int, moduleName:str) -> int:
    return m_bscore.appendBlockFilter(key, moduleName)

def removeBlockFilter(key:int, moduleName:str) -> int:
    return m_bscore.removeBlockFilter(key, moduleName)

def clearBlockFilter(moduleName:str) -> int:
    return m_bscore.clearBlockFilter(moduleName)

def setActivedFilter(filterType:FilterType, moduleName:str) -> int:
    return m_bscore.setActivedFilter(filterType, moduleName)

def setSysVarValue(sysVarName:str,newValue)->int:
    return m_bscore.setSysVarValue(sysVarName,newValue)

def getSysVarValue(sysVarName:str):
    return m_bscore.getSysVarValue(sysVarName)

#--------------------uds-------------------------
def start_uds_service(service_name:str)->int:
    return m_bscore.startUdsService(service_name)

def start_uds_service_task(task_name:str)->int:
    return m_bscore.startUdsServiceGroup(task_name)

def message_box(title:str,text:str):
    m_bscore.messageBox(title,text)

#--------------------Can-------------------------
#"$node:msg:sig"
def updateCanMsge(dbMsgName : str, data : bytes, moduleName : str) -> int:  #sapy
    levelInfo = translateDB(dbMsgName)
    if len(levelInfo) != 2:
        return -1
    return m_bscore.updateFrameByName(levelInfo[1], data, moduleName)

def updateCanMsgeByMsgeName(msgName : str, data : bytes, moduleName : str)->int: #python
    return m_bscore.updateFrameByName(msgName, data, moduleName)

def updateCanMsgeByMsgeId(id : int, data : bytearray, moduleName : str) -> int: #python
    return m_bscore.updateFrameById(id, data, moduleName)

def updateCanSignal(dbSignalName : str, phyValue : float, moduleName : str) -> int: #sapy
    levelInfo = translateDB(dbSignalName)
    if len(levelInfo) != 3:
        return -1
    return m_bscore.updateSignalByName(levelInfo[1], levelInfo[2], phyValue, moduleName)

def updateCanSignalByMsgeName(msgName : str, sigName : str, phyValue : float, moduleName : str) -> int: #python
    return m_bscore.updateSignalByName(msgName, sigName, phyValue, moduleName)

def updateCanSignalByMsgeId(id : int, sigName : str, phyValue : float, moduleName : str) -> int: #python
    return m_bscore.updateSignalById(id, sigName, phyValue, moduleName)

def send_can_frame(bus_name : str, id : int, data : bytearray,option:int) -> int:
    return m_bscore.sendCanFrame(bus_name, id, data,option)

def setCanEnable(bus_name : str, enable : bool) -> int:
    return m_bscore.setCanEnable(bus_name, enable)

def setCanFdOption(bus_name : str, canFdEnable : bool, brsEnable : bool, arbi_rate : int, data_rate : int) -> int:
    return m_bscore.setCanFdOption(bus_name, canFdEnable, brsEnable, arbi_rate, data_rate)

def send_can_remote_msg(bus_name:str,id:int,dlc:int,use_canfd:int) -> int:
    return m_bscore.sdevSendCanRemoteMsg(bus_name, id, data,option)

def recv_can_msg(bus_name:str,max_wait_time:int) -> list:
    ret,flag,can_id,received_data,timestamp,err_code=m_bscore.sdevRecvCanMsg(bus_name,max_wait_time)
    return [ret,flag,can_id,received_data.data(),timestamp,err_code]

def recv_can_msg_ext(bus_name:str,max_wait_time:int) -> list:
    ret,flag,can_id,received_data,timestamp,err_code,message_name=m_bscore.sdevRecvCanMsgExt(bus_name,max_wait_time)
    return [ret,flag,can_id,received_data.data(),timestamp,err_code,message_name]

def send_can_frame(bus_name:str,frame_name:str,option:int) -> int:
    return m_bscore.sdevSendCanFrame(bus_name,frame_name,option)

def send_can_data_has_e2e(bus_name:str,frame_name:str,can_id:int,option:int,data:bytes,rolling_counter:int,callback) -> int:
    return m_bscore.sdevSendCanDataHasE2E(bus_name,frame_name,can_id,option,data,rolling_counter,callback)

def send_can_frame_has_e2e(bus_name:str,frame_name:str,option:c_ubyte,rolling_counter:int,callback) -> int:
    return m_bscore.sdevSendCanFrameHasE2e(bus_name,frame_name,option,rolling_counter,callback)

def send_can_data_has_e2e_ext(bus_name:str,frame_name:str,can_id:int,option:int,data:bytes,rolling_counter:int) -> int:
    return m_bscore.sdevSendCanDataHasE2eExt(bus_name,frame_name,can_id,option,data,rolling_counter)

def set_can_signal_phy_value_to_frame_raw(chn_name:str,raw_data:bytearray,frame_name:str,signal_name:str,phy_value) -> int:
    ret,changed_raw_data=m_bscore.setCanSignalPhyValueToFrameRaw(chn_name,raw_data,frame_name,signal_name,phy_value)
    return [ret,changed_raw_data.data()]

#--------------------do can-------------------------
def set_docan_ids(channel_name:str,request_id:int,response_id:int)->int:
    return m_bscore.setDoCanIds(channel_name,request_id,response_id)

def send_docan_raw_data(channel_name:str,raw_data:bytes)->int:
    return m_bscore.sendDoCanRawData(channel_name,raw_data)

def recv_docan_data(channel_name:str)->Tuple[int,bytes]:
    result=m_bscore.recvDoCanData(channel_name)
    return (result[0],result[1].data())

#---------------------lin--------------------------
def send_lin_raw_data(channel_name:str,id:int,raw_data:bytearray,auto_checksum:int=1)->int:
    return m_bscore.sendLinRawData(channel_name,id,raw_data,auto_checksum)

def lin_master_send_frame(channel_name:str,frame_name:str,auto_checksum:int=1,user_checksum:int=0)->int:
    return m_bscore.sdevLinMasterSendFrame(channel_name,frame_name,auto_checksum,user_checksum)

def set_lin_slave_data(channel_name:str,id:int,raw_data:bytes,auto_checksum:int=1,save_flag:int=0)->int:
    return m_bscore.sdevSetLinSlaveData(channel_name,id,raw_data,auto_checksum,save_flag)

def enable_lin_slave_data(channel_name:str,id:int,enable:int,save_flag:int=0)->int:
    return m_bscore.sdevEnableLinSlaveData(channel_name,id,enable,save_flag)

def clear_lin_slave_data(channel_name:str,id:int,save_flag:int=0)->int:
    return m_bscore.sdevClearLinSlaveData(channel_name,id,save_flag)

def recv_lin_msg(channel_name:str,max_wait_time:int)->list:
    ret,flag,id,data,checksum,timestamp,error_code=m_bscore.sdevRecvLinMsg(channel_name,max_wait_time)
    return [ret,flag,id,data.data(),checksum,timestamp,error_code]

def recv_lin_msg_ext(channel_name:str,max_wait_time:int)->list:
    ret,flag,id,data,checksum,timestamp,error_code,msg_name=m_bscore.sdevRecvLinMsgExt(channel_name,max_wait_time)
    return [ret,flag,id,data.data(),checksum,timestamp,error_code,msg_name]

#---------------------do lin--------------------------
def set_dolin_mode(channel_name:str,is_slave_mode:bool):
    return m_bscore.setDoLinMode(channel_name,is_slave_mode)

def set_dolin_master_nad(channel_name:str,nad:int)->int:
    return m_bscore.setDoLinMasterNad(channel_name,nad)

def send_dolin_raw_data(channel_name:str,raw_data:bytes)->int:
    ret,response=m_bscore.sendDoLinRawData(channel_name,raw_data)
    return [ret,response.data()]

def recv_dolin_data(channel_name:str)->Tuple[int,bytes]:
    result=m_bscore.recvDoLinData(channel_name)
    return (result[0],result[1].data())

#---------------------do ip--------------------------
def set_logic_address(source_address:int,target_address:int)->int:
    return m_bscore.setLogicAddress(source_address,target_address)

def set_doip_routing_active_type(type: int) -> int:
    return m_bscore.setDoipRoutingActiveType(type)

def connect_to_ecu(ecu_ip_address: str, ecu_port: int) -> int:
    return m_bscore.connectToEcu(ecu_ip_address, ecu_port)

def set_doip_max_resp_time(ms: int) -> int:
    return m_bscore.setDoipMaxRespTime(ms)

def set_tcp_blocked_connect(is_blocked: bool) -> int:
    return m_bscore.setTcpBlockedConnect(is_blocked)

def set_doip_user_src_ip(enable: bool, ip: str, port: int) -> int:
    return m_bscore.setDoipUserSrcIp(enable, ip, port)

def send_doip_request(service_id: int, request_data: bytes) ->Tuple[int,int, int,bytes]:
    response= m_bscore.sendDoipRequest(service_id,request_data)
    return (response[0],response[1],response[2],response[3].data())

#---------------------csv log--------------------------
def open_csv_log_file(file_path:str):
    return m_bscore.openCsvFile(file_path)

def csv_log_write_row(data):
    list_data=[]
    for item in data:
        list_data.append(str(item))
    return m_bscore.csvLogWriteRow(list_data)

def close_csv_log_file():
    return m_bscore.closeCsvFile()

def load_db(channel_name:str,file_full_name:str)->bool:
    return m_bscore.loadDb(channel_name,file_full_name)

def new_ecu_window(window_type:str)->str:
    return m_bscore.onNewEcuWindowByScript(window_type)

#lin_node_type=slave or schedule
def add_node_to_ecu_window(ecu_window_name:str,channel_name:str,db_node_name:str,lin_node_type="slave")->str:
    return m_bscore.onAddEcuNodeByScript(ecu_window_name,channel_name,db_node_name,lin_node_type)

def new_message_window(window_type:str)->str:
    return m_bscore.onNewMessageWindowByScript(window_type)

def add_send_message_to_window(send_message_window_name:str,channel_name:str,message_name:str)->str:
    return m_bscore.onAddSendMessageByScript(send_message_window_name,channel_name,message_name)







