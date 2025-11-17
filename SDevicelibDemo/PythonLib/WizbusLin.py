from WizbusChannel import *
from WizbusGlobal import WizbusGlobal
from RespResult import *
import enum
from ctypes import *


class LinVersion(enum.Enum):
    Version1_3 = 0
    Version2_0 = 1

class WizbusLIN(WizbusChannel):
    def __init__(self, chnname: str, maxBuffer: int):
        super().__init__(chnname, maxBuffer)
        self.__autoCalcChecksum = True
        self.__userCheckSum = 0

    # 使能/禁用下位机计算校验和
    # 参数: True: 使能  False: 禁用
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def setAutoCalcChecksum(self, calcCheckSum: bool):
        self.__autoCalcChecksum = calcCheckSum

    def setUserCheckSum(self, userCheckSum: int):
        self.__userCheckSum = userCheckSum

    # 设定LIN通道通信的波特率
    # 参数:baudrate:波特率,范围(1k, 20k)
    # 返回值: 成功返回RESULT.SUCCESS，其他参见RespResult模块中RESULT定义
    def setLinBaudRate(self, baudrate: int):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_SetLinBaudrate(c_char_p(nm), c_short(baudrate))
        return RESULT(ret)
    
    # 设定此端口 LIN 通信所用的 LIN 协议版本，LinVersion.Version1_3：LIN1.3; LinVersion.Version2_0：LIN2.0
    # 参数: linVersion: lin的版本, 见本模块LinVersion
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def setLinVersion(self, linVersion: LinVersion):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_SetLinVersion(c_char_p(nm), c_uint8(linVersion.value))
        return RESULT(ret)
    
    # 驱动wizbus从此端口发送LIN数据ID和数据
    # 参数: linId: 消息id  data: 要发送的数据, 当传入的数据是空时, 只发送帧头, 由从机响应后面的数据部分
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def linMasterSendData(self, linId: int, data: bytes):
        nm = bytes(self.channelName, 'utf-8')
        length = len(data)
        option = 1 if self.__autoCalcChecksum else 0
        if length > 0:
            ret = self.dll.SDev_LinMasterSendHeadWithData(c_char_p(nm), c_uint8(linId), c_char_p(data), c_uint8(length), c_uint8(option))
        else:
            ret = self.dll.SDev_LinMasterSendHeadWithData(c_char_p(nm), c_uint8(linId), None, c_uint8(length), c_uint8(option))
        return RESULT(ret)
    
    # 驱动wizbus从此端口发送LIN数据ID和数据
    # 参数: linId: lin报文头的消息id  data: 需要发送的数据  saveFlag: 标识消息是否可保存在下位机 flash，为True时可通过保存配置函数保存消息
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def setLinSlaveData(self, linId: int, data: bytes, saveFlag: bool):
        nm = bytes(self.channelName, 'utf-8')
        length = len(data)
        option = 1 if self.__autoCalcChecksum else 0
        fg = 1 if saveFlag else 0
        if length == 0:
            ret = self.dll.SDev_SetLinSlaveData(c_char_p(nm), c_uint8(linId), None, c_uint8(length), c_uint8(option), c_uint8(fg))
        else:
            ret = self.dll.SDev_SetLinSlaveData(c_char_p(nm), c_uint8(linId), c_char_p(data), c_uint8(length), c_uint8(option), c_uint8(fg))
        return RESULT(ret)
    
    # 使能/禁用下位机的slave消息
    # 参数: linId: lin报文头的消息id  enable: True使能 False禁用  saveFlag: 标识消息是否操作保存在 flash 中的消息，为True时可通过保存配置函数保存消息
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def EnableSlaveData(self, linId: int, enable: bool, saveFlag: bool):
        nm = bytes(self.channelName, 'utf-8')
        en = 1 if enable else 0
        fg = 1 if saveFlag else 0
        ret = self.dll.SDev_EnableLinSlaveData(c_char_p(nm), c_uint8(linId), c_uint8(en), c_uint8(fg))
        return RESULT(ret)
    
    # 根据linid删除下位机的lin消息
    # 参数: linId: lin报文头的消息id  saveFLag: 标识消息是否操作保存在 flash 中的消息，为True时可通过保存配置函数保存消息息
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def clearSlaveData(self, linId: int, saveFlag: bool):
        nm = bytes(self.channelName, 'utf-8')
        fg = 1 if saveFlag else 0
        ret = self.dll.SDev_ClearLinSlaveData(c_char_p(nm), c_uint8(linId), c_uint8(fg))
        return RESULT(ret)

    # 查询下位机当前配置的 slave 消息的所有 id 信息
    # 参数: ids列表类型，所有的 slave 消息id存储到list当中传出  saveFlag: 标识消息是否操作保存在 flash 中的消息，为True时为是
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def getSlaveIds(self, ids: list, saveFlag: bool):
        ids.clear()
        nm = bytes(self.channelName, 'utf-8')
        fg = 1 if saveFlag else 0
        midIds = bytes("","utf-8").zfill(16)
        length = c_uint64(len(midIds))
        ret = self.dll.SDev_GetSlaveIds(c_char_p(nm), c_char_p(midIds), byref(length), c_uint8(fg))
        idsBytes = bytes(midIds[:length.value])
        for byte in idsBytes:
            ids.append(byte)
        return RESULT(ret)
    
    # 从一个 LIN 通道的接口缓冲区中读取一条消息
    # 参数：flag: bit0:tx/rx indicator(1:tx).bit1:checksum indicator(1:has checksum)
    # linid: 消息id  data: 用户定义的bytearray，用于接收数据，当只接受到消息头时，data为空
    # checkSum: 消息的校验和  time: 用于接收 timestamp 值的变量，转化成 TSP 解析时间
    # errcode: 用户定义的用于接收 errorcode 值的变量
    # maxWaitTime: 最长读取时间（ms）, 为 0 时无限等待读取，一直到有数据可读
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def recvLinMsg(self, flag: c_uint8, linid: c_uint8, data: bytearray, checkSum: c_uint8, time: c_uint64, errcode: c_uint16, waitTime: c_uint32):
        nm = bytes(self.channelName, 'utf-8')
        data.clear()
        # 创建一个长度为 8 的可修改的字节缓冲区
        rxData = bytes("","utf-8").zfill(8)
        length = c_uint8(8)
        # 调用 wbRecvLinMsg 函数
        resp = self.dll.SDev_RecvLinMsg(nm, byref(flag), byref(linid), c_char_p(rxData), byref(length), byref(checkSum), byref(time), byref(errcode), waitTime)
        data.extend(rxData[: length.value].rstrip(b'\x00'))
        return RESULT(resp)
    
    # 加载LDF文件
    # ldfPath: Ldf文件的路径
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def loadLdfFile(self, ldfPath: str):
        nm = bytes(self.channelName, 'utf-8')
        filePath = bytes(ldfPath, 'utf-8')
        ret = self.dll.SDev_LoadLinDbFile(c_char_p(nm), c_char_p(filePath))

        return RESULT(ret)
    
    # 卸载LDF文件
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def unLoadLdfFile(self):
        nm = bytes(self.channelName, 'utf-8')
        ret = self.dll.SDev_UnloadLinDbFile(c_char_p(nm))

        return RESULT(ret)
    
    # 获取LDF文件中的所有ECU
    # ecuNameList: 用户传入用于存储ECU名字的列表
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def getLdfEcuList(self, ecuNameList: list):
        nm = bytes(self.channelName, 'utf-8')
        length = 2048
        ecuNames = b'\x00' * length
        ret = self.dll.SDev_GetLinEcuListInDb(c_char_p(nm), c_char_p(ecuNames), length)
        if ret == RESULT.SUCCESS.value:
            try:
                decoded_ecuNames = ecuNames.decode('utf-8').rstrip('\x00')
            except UnicodeDecodeError:
                print("Error decoding channels as UTF-8")
                decoded_ecuNames = ""
            ecuNameList.clear()
            ecuNameList.extend(decoded_ecuNames.split(','))
            
        return RESULT(ret)
    
    # 更改指定信号的rawValue
    # frameName: 帧名  signalName: 信号名  rawValue: 目标rawValue值
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def changeLinSignalRawValue(self, frameName: str, signalName: str, rawValue: c_longlong):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        fs = bytes(signalName, 'utf-8')

        ret = self.dll.SDev_ChangeLinSignalRawValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), c_longlong(rawValue))

        return RESULT(ret)
    
    # 更改指定信号的phyValue
    # frameName: 帧名  signalName: 信号名  phyNalue: phyValue的目标值
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def changeLinSignalPhyValue(self, frameName: str, signalName: str, phyNalue: c_double):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        fs = bytes(signalName, 'utf-8')

        ret = self.dll.SDev_ChangeLinSignalPhyValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), c_double(phyNalue))

        return RESULT(ret)

    # 主机发送帧头
    # frameName: 帧名
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def linMasterSendFrameId(self, frameName: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')

        ret = self.dll.SDev_LinMasterSendFrameId(c_char_p(nm), c_char_p(ff))

        return RESULT(ret)
    
    # 主机发送帧报文
    # frameName: 帧名
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def linMasterSendFrame(self, frameName: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        option = 1 if self.__autoCalcChecksum else 0

        ret = self.dll.SDev_LinMasterSendFrame(c_char_p(nm), c_char_p(ff), c_uint8(option), c_uint8(self.__userCheckSum))

        return RESULT(ret)
    
    # 设置从机任务要响应的帧
    # frameName: 帧名
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def linSlaveSetFrame(self, frameName: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        option = 1 if self.__autoCalcChecksum else 0

        ret = self.dll.SDev_LinSlaveSetFrame(c_char_p(nm), c_char_p(ff), c_uint8(option), c_uint8(self.__userCheckSum))

        return RESULT(ret)
    
    # 删除从机任务要响应的帧
    # frameName: 帧名
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def linSlaveDelFrame(self, frameName: str):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        ret = self.dll.SDev_LinSlaveDelFrame(c_char_p(nm), c_char_p(ff))

        return RESULT(ret)
    
    # 获取指定信号的rawValue
    # frameName: 帧名  signalName: 信号名  rawValue: 用户传入用于存储rawValue的变量
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def getLinSignalRawValue(self, frameName: str, signalName: str, rawValue: c_ulonglong):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        fs = bytes(signalName, 'utf-8')

        ret = self.dll.SDev_GetLinSignalRawValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), byref(rawValue))

        return RESULT(ret)
    
    # 获取指定信号的phyValue
    # frameName: 帧名  signalName: 信号名  phyValue: 用户传入用于存储phyValue的变量
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def getLinSignalPhyValue(self, frameName: str, signalName: str, phyValue: c_double):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        fs = bytes(signalName, 'utf-8')

        ret = self.dll.SDev_GetLinSignalPhyValue(c_char_p(nm), c_char_p(ff), c_char_p(fs), byref(phyValue))

        return RESULT(ret)
    

    # 从一帧报文中获取指定Signal的phyValue数据
    # frameName: 帧名  signalName: 信号名  rawData: 数据  phyValue: 用户传入用于获取phyValue的变量
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def getLinSignalPhyValueFromRaw(self, frameName: str, signalName: str, rawData: bytes, phyValue: c_double):
        nm = bytes(self.channelName, 'utf-8')
        ff = bytes(frameName, 'utf-8')
        fs = bytes(signalName, 'utf-8')
        length = len(rawData)
        ret = self.dll.SDev_GetLinSignalPhyValueFromRaw(c_char_p(nm), c_char_p(ff), c_char_p(fs), c_char_p(rawData), c_uint16(length), byref(phyValue))

        return RESULT(ret)
    
    # 获取数据库中的所有帧名
    # frameNames: 用户传入用于存储帧名的列表
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def getAllLinFrameNames(self, frameNames: list):
        frameNames.clear()
        nm = bytes(self.channelName, 'utf-8')
        number = c_int(1024)
        doubleArr = b'\x00' * number.value * 120
        ret = self.dll.SDev_GetAllLinFrameNames(c_char_p(nm), c_char_p(doubleArr), byref(number))
        if ret == RESULT.SUCCESS.value:
            frameNames.clear()
            for i in range(number.value):
                frameNames.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))

        return RESULT(ret)
    
    # 获取指定Ecu的所有帧名
    # ecuName: Ecu名  frameNames: 用户传入存储帧名的列表  getOutputFrame: True：包含输出帧 False：不包含输出帧
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def getAllLinFrameNamesInEcu(self, ecuName: str, frameNames: list, getOutputFrame: bool):
        frameNames.clear()
        nm = bytes(self.channelName, 'utf-8')
        ecu = bytes(ecuName, 'utf-8')
        number = c_int(4096)
        doubleArr = b'\x00' * number.value * 120
        ret = self.dll.SDev_GetAllLinFrameNamesInEcu(c_char_p(nm), c_char_p(ecu), c_char_p(doubleArr), byref(number), c_uint8(getOutputFrame))

        if ret == RESULT.SUCCESS.value:
            frameNames.clear()
            for i in range(number.value):
                frameNames.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))

        return RESULT(ret)
    
    # 获取数据库中所有信号名
    # signalNames: 用户传入用于存储信号的列表
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def getAllLinSignalNames(self, signalNames: list):
        signalNames.clear()
        nm = bytes(self.channelName, 'utf-8')
        number = c_int(20000)
        doubleArr = b'\x00' * number.value * 120
        ret = self.dll.SDev_GetAllLinSignalNames(c_char_p(nm), c_char_p(doubleArr), byref(number))
        if ret == RESULT.SUCCESS.value:
            signalNames.clear()
            for i in range(number.value):
                signalNames.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))

        return RESULT(ret)
    
    # 获取指定帧中的所有信号
    # frameName: 帧名  signalNames: 用户传入用于存储获取的信号名
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def getLinSignalsInFrame(self, frameName: str, signalNames: list):
        signalNames.clear()
        nm = bytes(self.channelName, 'utf-8')
        fm = bytes(frameName, 'utf-8')
        number = c_int(512)
        doubleArr = b'\x00' * number.value * 120
        ret = self.dll.SDev_GetLinSignalsInFrame(c_char_p(nm), c_char_p(fm), c_char_p(doubleArr), byref(number))
        if ret == RESULT.SUCCESS.value:
            signalNames.clear()
            for i in range(number.value):
                signalNames.append(doubleArr[i * 120: (i + 1) * 120].rstrip(b'\x00').decode('utf-8'))

        return RESULT(ret)
    
    # 接收一条Lin消息
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def recvLinMsgExt(self, flag: c_uint8, id: c_uint8, data: bytearray, checkSum: c_uint8, timestamp: c_uint64, errorcode: c_uint16, msgName: bytearray, maxWaitTime: int):
        data.clear()
        msgName.clear()
        nm = bytes(self.channelName, 'utf-8')
        rxdata = (c_char * 255)()
        length = c_uint16(255)
        msgnm = (c_char * 200)()
        ret = self.dll.SDev_RecvLinMsgExt(c_char_p(nm), byref(flag), byref(id), cast(rxdata, c_char_p), byref(length), byref(checkSum), byref(timestamp), byref(errorcode), 
                                       cast(msgnm, c_char_p), maxWaitTime)
        if(ret == RESULT.SUCCESS.value):
            data.extend(rxdata[: length.value])
            msgName.extend(bytes(msgnm).rstrip(b'\x00'))

        return RESULT(ret)
    
    # 创建调度表
    # scheduleTableName: 调度表名
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def createScheduleTable(self, scheduleTableName: str):
        nm = bytes(self.channelName, 'utf-8')
        sn = bytes(scheduleTableName, 'utf-8')
        ret = self.dll.SDev_CreateScheduleTable(c_char_p(nm), c_char_p(sn))

        return RESULT(ret)
    
    # 销毁调度表
    # scheduleTableName: 调度表名
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def destroyScheduleTable(self, scheduleTableName: str):
        nm = bytes(self.channelName, 'utf-8')
        sn = bytes(scheduleTableName, 'utf-8')
        ret = self.dll.SDev_DestroyScheduleTable(c_char_p(nm), c_char_p(sn))

        return RESULT(ret)
    
    # 向调度表添加一条自定义消息
    # scheduleTableName: 调度表名  id: 存储linID的结构体  data: 要发送的数据  delayTime: 每条调度表消息发送间隔时间
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def addScheduleData(self, scheduleTableName: str, id: LINID, data: bytes, delayTime: int):
        nm = bytes(self.channelName, 'utf-8')
        sn = bytes(scheduleTableName, 'utf-8')
        autoCheck = 1 if self.__autoCalcChecksum else 0
        length = len(data)
        ret = self.dll.SDev_AddScheduleData(c_char_p(nm), c_char_p(sn), id, c_char_p(data), c_uint8(length), c_uint8(autoCheck), c_uint8(self.__userCheckSum), delayTime)

        return RESULT(ret)
    
    # 向调度表添加一条数据库中的帧
    # scheduleTableName: 调度表名  frameName: 帧名  sendData: 标志位 0:只发送帧头,1:发送帧头+数据  useUserChecksum: True:使用用户自定义校验和
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def addScheduleLdfFrame(self, scheduleTableName: str, frameName: str, sendData: int, useUserChecksum: bool, delayTime: int):
        nm = bytes(self.channelName, 'utf-8')
        sn = bytes(scheduleTableName, 'utf-8')
        fm = bytes(frameName, 'utf-8')
        useUserCheck = 1 if useUserChecksum else 0
        ret = self.dll.SDev_AddScheduleLdfFrame(c_char_p(nm), c_char_p(sn), c_char_p(fm), c_uint8(sendData), c_uint8(useUserCheck), c_uint8(self.__userCheckSum),  delayTime)

        return RESULT(ret)
    
    # 从调度表中删除一条消息
    # scheduleTableName: 调度表名  id: LINID类型变量
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def removeScheduleData(self, scheduleTableName: str, id: LINID):
        nm = bytes(self.channelName, 'utf-8')
        sn = bytes(scheduleTableName, 'utf-8')

        ret = self.dll.SDev_RemoveScheduleData(c_char_p(nm), c_char_p(sn), id)
        
        return RESULT(ret)
    
    # 从调度表中删除一帧数据
    # scheduleTableName: 调度表名  frameName: 帧名
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def removeScheduleLdfFrame(self, scheduleTableName: str, frameName: str):
        nm = bytes(self.channelName, 'utf-8')
        sn = bytes(scheduleTableName, 'utf-8')
        fm = bytes(frameName, 'utf-8')

        ret = self.dll.SDev_RemoveScheduleLdfFrame(c_char_p(nm), c_char_p(sn), c_char_p(fm))

        return RESULT(ret)
    
    # 启动调度表
    # scheduleTableName: 调度表名
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def startScheduleTable(self, scheduleTableName: str):
        nm = bytes(self.channelName, 'utf-8')
        sn = bytes(scheduleTableName, 'utf-8')

        ret = self.dll.SDev_StartScheduleTable(c_char_p(nm), c_char_p(sn))

        return RESULT(ret)
    
    # 暂停调度表
    # scheduleTableName: 调度表名
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def stopScheduleTable(self, scheduleTableName: str):
        nm = bytes(self.channelName, 'utf-8')
        sn = bytes(scheduleTableName, 'utf-8')

        ret = self.dll.SDev_StopScheduleTable(c_char_p(nm), c_char_p(sn))

        return RESULT(ret)
    
    # 在rawData中改变指定信号的phyValue
    # rawData: 数据  frameName: 帧名  signalName: 信号名  phyValue: 要设置的PhyValue的目标值
    # 返回值: 成功返回RESULT.SUCCESS, 其他参见RespResult模块中RESULT定义
    def setLinSignalPhyValueToFrameRaw(self, rawData: bytearray, frameName: str, signalName: str, phyValue: c_double):
        nm = bytes(self.channelName, 'utf-8')
        fm = bytes(frameName, 'utf-8')
        sm = bytes(signalName, 'utf-8')
        rawBytes = bytes(rawData)
        dataLen = len(rawBytes)
        ret = self.dll.SDev_SetLinSignalPhyValueToFrameRaw(c_char_p(nm), c_char_p(rawBytes), dataLen, c_char_p(fm), c_char_p(sm), c_double(phyValue))
        if ret == RESULT.SUCCESS.value:
            rawData.clear()
            rawData.extend(rawBytes)
        return RESULT(ret)
    
    # 在rawData中改变指定信号的rawValue
    # rawData: 数据  frameName: 帧名  signalName: 信号名  rawValue: 要设置的rawValue的目标值
    # 成功返回RESULT.SUCCESS，失败返回见RespResult模块的RESULT
    def setLinSignalRawValueToFrameRaw(self, rawData: bytearray, frameName: str, signalName: str, rawValue: c_uint64):
        nm = bytes(self.channelName, 'utf-8')
        fm = bytes(frameName, 'utf-8')
        sm = bytes(signalName, 'utf-8')
        rawBytes = bytes(rawData)
        dataLen = len(rawBytes)
        ret = self.dll.SDev_SetLinSignalRawValueToFrameRaw(c_char_p(nm), c_char_p(rawBytes), dataLen, c_char_p(fm), c_char_p(sm), c_uint64(rawValue))
        if ret == RESULT.SUCCESS.value:
            rawData.clear()
            rawData.extend(rawBytes)
        return RESULT(ret)



    