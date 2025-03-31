#!/usr/bin/env python
# -*- coding=utf-8 -*-

from enum import Enum
import sys
import inspect
from PythonQt import *
from SystemVariables import *

class EventType(Enum):
    eTimer = 0
    eMessage = 1
    eKey = 2
    eStart = 3
    eStop = 4
    eSignal = 5
    ePanel = 7
    eSysVar=8

class FilterType(Enum):
    eBlockFilter = 0
    ePassFilter = 1

def translateDB(dbElementName : str) -> list:
    levelInfo = dbElementName.split(':')
    if len(levelInfo) > 0:
        levelInfo[0] = levelInfo[0][1:]
    
    return levelInfo

# def log(str):
#     m_bscore.log(str)

def sendRaw(s):
    m_bscore.sendRaw(s)
#    return m_container.sendRaw(s)


def registerFuc(type : EventType, fucName : str, para : str) -> int:
    print(SystemVariables.Variable0)
    m_bscore.registerFuc(int(type.value), fucName, para)
    
def registerFucOnPanel(type : EventType, fucName : str, panelName : str, moduleName : str) -> int:
    return m_bscore.registerFuc(int(type.value), fucName, panelName, moduleName)

def newTimer(timerName : str, moduleName : str) -> str:
    return m_bscore.newTimer(timerName, moduleName)

def startTimer(timerName : str, msecs : int, moduleName : str) -> int:
    m_bscore.setTimer(timerName, msecs, moduleName)
    
def sendMsg(busName : str, id : int, data : bytearray) -> int:
    m_bscore.sendFrame(busName, id, data)

#"$node:msg:sig"
def updateMsgByMsgName(dbMsgName : str, data : bytes, moduleName : str) -> int:
    levelInfo = translateDB(dbMsgName)
    if len(levelInfo) != 2:
        return -1
    
    m_bscore.updateFrameByName(levelInfo[1], data, moduleName)

# def updateMsgByMsgName(msgName, data, moduleName):
#     m_bscore.updateFrameByName(msgName, data, moduleName)

def updateMsgeByMsgId(id : int, data : bytearray, moduleName : str) -> int:
    m_bscore.updateFrameById(id, data, moduleName)

def updateSignal(dbSignalName : str, phyValue : float, moduleName : str) -> int:
    levelInfo = translateDB(dbSignalName)
    if len(levelInfo) != 3:
        return -1
    
    m_bscore.updateSignalByName(levelInfo[1], levelInfo[2], phyValue, moduleName)

def updateSignalByMsgName(msgName : str, sigName : str, phyValue : float, moduleName : str) -> int:
    m_bscore.updateSignalByName(msgName, sigName, phyValue, moduleName)

# def updateSignalByMsgId(id, sigName, phyValue, moduleName):
#     m_bscore.updateSignalById(id, sigName, phyValue, moduleName)

def stopTimer(timerName : str, moduleName : str) -> int:
    m_bscore.deleteTimer(timerName, moduleName)

def setCanEnable(busName : str, enable : bool) -> int:
    m_bscore.setCanEnable(busName, enable)

# def setCanFrequency(busName : str, frequency : int) -> int:
#     return m_bscore.setCanFrequency(busName, frequency)

def setCanFdOption(busName : str, canFdEnable : bool, brsEnable : bool, arbiRate : int, dataRate : int) -> int:
    m_bscore.setCanFdOption(busName, canFdEnable, brsEnable, arbiRate, dataRate)


def setLogFileName(fileName : str, moduleName : str) -> int:
    m_bscore.setLogFileName(fileName, moduleName)

def startLogging(moduleName : str) -> int:
    m_bscore.startLogging(moduleName)

def stopLogging(moduleName : str) -> str:
    m_bscore.stopLogging(moduleName)

def syncDiaRequest(serviceName:str, timeout:int = 3000) -> tuple:
    m_bscore.syncDiaRequest(serviceName, timeout)

def setServiceDataDirectly(serviceName:str, rawData:bytes) -> int:
    m_bscore.setServiceDataDirectly(serviceName, rawData)

def appendPassFilter(key:int, moduleName:str) -> int:
    m_bscore.appendPassFilter(key, moduleName)

def removePassFilter(key:int, moduleName:str) -> int:
    m_bscore.removePassFilter(key, moduleName)

def clearPassFilter(moduleName:str) -> int:
    m_bscore.clearPassFilter(moduleName)

def appendBlockFilter(key:int, moduleName:str) -> int:
    m_bscore.appendBlockFilter(key, moduleName)

def removeBlockFilter(key:int, moduleName:str) -> int:
    m_bscore.removeBlockFilter(key, moduleName)

def clearBlockFilter(moduleName:str) -> int:
    m_bscore.clearBlockFilter(moduleName)

def setActivedFilter(filterType:FilterType, moduleName:str) -> int:
    m_bscore.setActivedFilter(int(filterType.value), moduleName)

def setCmd(cmd:str)->str:
    return m_bscore.setCmd(cmd);

def getCmd()->str:
    return

def setSysVar(sysVarName,newValue)
    return m_bscore.setSysVar(sysVarName,newValue)
