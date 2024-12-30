import time
from ctypes import *
import RespError
import WizbusMessage
from WizbusMessage import *
import binascii
import ctypes
import struct


global wizbus

wizbus = None
portinfo = (c_char * 2048)()



# 查询SDK通信端口和与iengine的连接状态
# 参数：chnname:通道名称
# 返回值：状态
def GetPortCommWithIengine(chnname):
    status = bytes('', 'utf-8').zfill(1)
    resp = wizbus.wbGetPortCommWithIengine(bytes(chnname,encoding = "utf-8"),c_char_p(status))
    status = int.from_bytes(status, byteorder='little', signed=True)
    print(status)
    return status

# 加载DLL
# 参数:path: dll的文件路径
# 无返回值
def load_dll(path: str) -> None:
    global wizbus
    wizbus = CDLL(path)  # 加载dll


# 获取wizbus
# 返回值: wizbus对象
def get_wizbus():
    return wizbus

#***********************************************************basic******************************************************#
    # #canrx
    # message.messageID.canid.canId = 23
    # message.dataLeng = 2
    # message.data = (c_ubyte*256)(*list(bytearray(b'111')))
    # message.m_errCode = 1
    # message.m_timestamp.time_t = 2
    # message.m_timestamp.millisecond = 2
    # message.m_timestamp.microsecond = 0
    # message.option.CanOption.isCanFd = 0
    # message.option.CanOption.frameType = 1
    # message.isTx = 2


    # #flexrayrx
    # message.messageID.flexrayid.reserved = None
    # message.messageID.flexrayid.slotId = None
    # message.messageID.flexrayid.repetition = None
    # message.messageID.flexrayid.offset = None
    # message.dataLeng = None
    # message.data = None
    # message.m_errCode = None
    # message.m_timestamp.time_t.millisecond = None
    # message.m_timestamp.time_t.microsecond = None
    # message.option.FrOption.reserved1 = None
    # message.option.FrOption.reserved2 = None
    # message.isTx = None
    #
    # # linrx
    # message.messageID.linid.reserved = None
    # message.messageID.linid.reserved2 = None
    # message.messageID.linid.linId = None
    # message.dataLeng = None
    # message.data = None
    # message.m_errCode = None
    # message.m_timestamp.time_t.millisecond = None
    # message.m_timestamp.time_t.microsecond = None
    # message.option.LinOption.needAddChecksum = None
    # message.option.LinOption.reserved2 = None
    # message.isTx = None

    #cantx
    # message.messageID.canid.canid = 0x23
    # message.dataLeng = 3
    # message.data = b'\x12\x12\x45'
    # message.option.CanOption.isCanFd = 0
    # message.option.CanOption.frameType = 1

    #lintx
    # message.messageID.linid.reserved = None 不需要
    # message.messageID.linid.reserved2 = None 不需要
    # message.messageID.linid.linId = None
    # message.option.LinOption.needAddChecksum = None  #1:下位机计算校验码，0：不需要机选
    # message.option.LinOption.reserved2 = None 不需要

    #frtx
    # message.messageID.flexrayid.reserved = None
    # message.messageID.flexrayid.slotId = None
    # message.messageID.flexrayid.repetition = None
    # message.messageID.flexrayid.offset = None
    # message.option.FrOption.reserved1 = None
    # message.option.FrOption.reserved2 = None


#退出
#返回值:successful:0，fail:-1
def LibExit():
    resp = wizbus.wbLibExit()
    return resp

#初始化
#返回值:successful:0，fail:-1
def LibInit():
    resp = wizbus.wbLibInit()
    wizbus.wbSetLogLevel(1)
    return resp

#设置log的等级
#参数:level:等级
#返回值:successful:0，fail:见RespError.py
def SetLogLevel(level):
    resp =  wizbus.wbSetLogLevel(c_uint8(level))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetLogLevel,renturn:%d" % returnResp, respErrorName)
        return respErrorName


#获取lib的版本号
#参数:无
#返回值:lib的版本号
def GetLibVersion():
    version = b'0' * 256
    length  = len(version)
    resp = wizbus.wbGetLibVersion(c_char_p(version),
                                  c_uint16(length))
    if resp == 0:
        cut = version.split(b'\x00')[0]
        version = cut.decode('utf-8')
        version_out = 'wizbus版本号：'+version
    return version_out



#获取在线的所有的通道名
#参数:chns:通道字符串length：长度
#返回值:successful:0，fail:见RespError.py
def GetAvaliableChns():
    time.sleep(1)
    chns = b'0' * 128
    length = len(chns)
    resp = wizbus.wbGetAvaliableChns(c_char_p(chns),
                                     c_uint16(length))
    if resp==0 :
        print("设备列表如下:")
        chns = chns.split(b'\x00')[0]
        chns = chns.decode(("utf-8"))
        chns = chns.split(",")
        for i in chns:
            print(i)
        return chns
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetAvaliableChns,renturn:%d"%returnResp,respErrorName)
        return respErrorName



#打开端口
#参数:chnname:端口名，queueSize:缓冲区大小
#返回值:successful:0，fail:见RespError.py
def OpenChn(chnname,maxBuffer:int):
    resp = wizbus.wbOpenChn(bytes(chnname,encoding ="utf-8" ),
                             c_uint16(maxBuffer))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbOpenChn,renturn:%d" % returnResp, respErrorName)
        return respErrorName



#关闭端口
#参数:chnname:端口名
#返回值:successful:0，fail:见RespError.py
def CloseChn(chnname):
    resp = wizbus.wbCloseChn(c_char_p(bytes(chnname,encoding = "utf-8")))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbCloseChn,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 设定是否可以通过端口名接收数据
# 参数:chnname:通道名，value:是否接收
# 返回值:successful:0，fail:见RespError.py
def EnableRecvByChn(chnname,value):
    resp = wizbus.wbEnableRecvByChn(bytes(chnname,encoding = "utf-8"),c_uint8(value))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbEnableRecvByChn,renturn:%d" % returnResp, respErrorName)
        return respErrorName

#保存下位机周期性消息
#参数：chnname：设备号,enable:使能，index：索引
#返回值:successful:0 ,fail:见RespError.py
def EnableCycleMsgInHw(chnname,enable,index):
    resp = wizbus.wbEnableCycleMsgInHw(bytes(chnname,encoding = "utf-8"),
                                       c_uint8(enable),
                                       c_uint16(index))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbEnableCycleMessage,renturn:%d" % returnResp, respErrorName)
        return respErrorName


#设定/修改周期性消息
#参数：chnname：设备号，msg：消息，index：索引，cycle：消息周期，delay：消息延迟
#返回值:successful:0 ,fail:见RespError.py
def SetCycleMsgInHw(chnname,index,cycle,delay,msg):
    resp = wizbus.wbSetCycleMsgInHw(bytes(chnname,encoding = "utf-8"),
                                    c_uint16(index), c_uint16(cycle),
                                    c_uint16(delay),byref(msg))

    if resp == 0:
        print("setcyclemessage：",resp)
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetCycleMsgInHw,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 删除周期性消息
# 参数：chnname：设备号，inde：索引
# 返回值:successful:0 ,fail:见RespError.py
def DelCycleMsgInHw(chnname,index):
    resp = wizbus.wbDelCycleMsgInHw(bytes(chnname,encoding = "utf-8"),c_uint16(index))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbDelCycleMsgInHw,renturn:%d" % returnResp, respErrorName)
        return respErrorName



# 获取周期性消息
# 参数：devname:设备号，index:索引
# 返回值:successful:get_msg,get_enable,get_cycle,get_delay ,fail:见RespError.py
def GetCycleMsgInHw(chnname,index):
    msg = RxDataMessage()
    enable = bytes('', 'utf-8').zfill(1)
    cycle = bytes('', 'utf-8').zfill(1)
    delay = bytes('', 'utf-8').zfill(1)
    resp = wizbus.wbGetCycleMsgInHw(bytes(chnname,encoding = "utf-8"),c_uint16(index),
                                   c_char_p(enable),
                                    c_char_p(cycle),c_char_p(delay),byref(msg))
    if resp == 0:
        get_msg = msg
        get_enable =int.from_bytes(enable,byteorder="little",signed=False)
        get_cycle = int.from_bytes(cycle,byteorder="little",signed=False)
        get_delay = int.from_bytes(delay,byteorder="little",signed=False)
        #print(get_msg,get_enable,get_cycle,get_delay)
        return get_msg,get_enable,get_cycle,get_delay
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetCycleMsgInHw,renturn:%d" % returnResp, respErrorName)
        return respErrorName




# 设置端口的过滤方式
# 端口:pchnname:端口名字，filter:结构体
# 返回值: successful:0 ,fail:见RespError.py
def SetRecvFilter(chnname,filter):
    resp = wizbus.wbSetRecvFilter(bytes(chnname,encoding = "utf-8"),byref(filter))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetRecvFilter,renturn:%d" % returnResp, respErrorName)
    return resp

# 获取端口的过滤方式
# 参数:chnname:端口名
# 返回值: successful:0 ,fail:见RespError.py
def GetRecvFilter(chnname):
    filter = MessageFilter()
    resp  = wizbus.wbGetRecvFilter(bytes(chnname,encoding = "utf-8"),byref(filter))
    if resp == 0:
        direction = {0:"rx",1:"tx",2:"rx+tx"}
        type = {0:"idfilter",1:"maskfilter"}
        mode = {0:"white",1:"black"}
        #//当为can总线时，0：can/canfd都接收，1：只接收can，2：只接收canfd，其他协议该字段无效
        protocol = {0:"can+canfd",1:"can",2:"canfd"}
        filterdirection  = direction[filter.directionfilter]
        filtertype = type[filter.filtertype]
        filtermode = mode[filter.filtermode]
        filterpro = protocol[filter.protocol]
        print(filterdirection,filtertype,filtermode,filterpro)
        idList = filter.idList
        list = []
        idLeng = filter.idLeng
        for i in range(0, idLeng):
            list.append(idList[i])
        print(filterdirection, filtertype, filtermode, filterpro, list, idLeng)
        return filterdirection, filtertype, filtermode, filterpro, idList, idLeng
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetRecvFilter,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 清除过滤规则
# 参数：chnname：端口名字
# 返回值: successful:0 ,fail:见RespError.py
def ClearRecvFilter(chnname):
    resp = wizbus.wbClearRecvFilter(bytes(chnname,encoding = "utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearRecvFilter,renturn:%d" % returnResp, respErrorName)
        return respErrorName


#清空接收缓冲区的所有数据
#参数:chnname:端口
#返回值: successful:0 ,fail:见RespError.py
def ClearRecvQueue(chnname):
    resp = wizbus.wbClearRecvQueue(bytes(chnname,encoding = "utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearRecvQueue,renturn:%d" % returnResp, respErrorName)
        return respErrorName



#端口发送和接收消息
#参数: chnname:端口名字,message:消息
#返回值: successful:0 ,fail:见RespError.py
def SendMsg(chnname,message):
    resp= wizbus.wbSendMsg(bytes(chnname,encoding = "utf-8"),
                               byref(message))
    if resp == 0:
        return resp

    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSendMsg,renturn:%d" % returnResp, respErrorName)
        return respErrorName



#接收消息
#参数:chnname:端口,message:接收消息的数组,bufferlen:期望接收消息的个数，值为数组元素的个数,realReadNum:实际读到的数据的个数,maxWaitTime:最长等待时间，为0时读取10ms
#返回值: successful:0 ,fail:见RespError.py
def RecvMsg(chnname,maxWaitTime):
    message = RxDataMessage * 10
    array = message()
    bufferlen =bytes('', 'utf-8').zfill(10)
    resp = wizbus.wbRecvMsg(bytes(chnname,encoding = "utf-8"),
                                array,
                                c_char_p(bufferlen),
                                c_uint32(maxWaitTime))
    if resp == 0:
        count = int(binascii.hexlify(bufferlen.split(b'\x00')[0]))
        print(count)
        print("count",count)
        DataArray = []
        IdArray = []
        for i in range(0,count):
            DataArray.append([array[i].data[j] for j in range(0, array[i].dataLeng)])
            IdArray.append(array[i].messageID.canid.canid)
        print(DataArray,IdArray)
        return DataArray,IdArray
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbRecvMsg,renturn:%d" % returnResp, respErrorName)
        return respErrorName




#通过注册回调函数来接收消息，同一个端口同一时间只能注册一个回调函数，注册函数后，使用wb_ReadMessage函数将读取不到消息
#参数:chnname:端口
#返回值: successful:0 ,fail:见RespError.py
Rxmes  = CFUNCTYPE(None,POINTER(RxDataMessage))
def rxmessage(para):
    obj = para.__getitem__(0)
    Len = obj.dataLeng
    rec_data = obj.data
    data = []
    data.append([rec_data[i] for i in range(0, Len)])
    if obj.messageID.linid.linid == 0:
        if obj.messageID.canid.canid == 0:
            if obj.messageID.flexrayid.slotid == 0:
                raise AttributeError("id callback wrong")
            else:
                id =hex(obj.messageID.flexrayid.slotid)
        else:
            id = hex(obj.messageID.canid.canid)
    else:
        id = hex(obj.messageID.linid.linid)
    print(id,data)
    return id,data
callback_rx = Rxmes(rxmessage)
def SetMsgRecvCallBack(chnname):
    resp= wizbus.wbSetMsgRecvCallBack(bytes(chnname,encoding = "utf-8"),
                                   callback_rx)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetMsgRecvCallBack,renturn:%d" % returnResp, respErrorName)
        return respErrorName



#清除回调函数
#参数:chnname:端口
#返回值: successful:0 ,fail:见RespError.py
def ClearMsgRecvCallBack(chnname):
    resp = wizbus.wbClearMsgRecvCallBack(bytes(chnname,encoding = "utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearMsgRecvCallBack,renturn:%d" % returnResp, respErrorName)
        return respErrorName









# 创建handle，通过handle可以接收多个端口的消息
# 参数：maxbuffer:缓冲区大小
# 返回值：handle对象
def CreateHandle(maxbuffer):
    WB_HANDLE = c_void_p(0)
    resp = wizbus.wbCreateRecvHandle(byref(WB_HANDLE),c_uint16(maxbuffer))
    handle = WB_HANDLE
    return handle

# 清除handle对象
# 参数：handle：handle对象
#返回值: successful:0 ,fail:见RespError.py
def DestroyRecvHandle(handle):
    resp = wizbus.wbDestroyRecvHandle(handle)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbDestroyRecvHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 添加接听端口到handle中
# 参数：handle：handle对象,chnname:端口名
#返回值: successful:0 ,fail:见RespError.py
def BindChnToHandle(handle,chnname):
    resp = wizbus.wbBindChnToHandle(handle,bytes(chnname,encoding = "utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbBindChnToHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 移除指定Handle收听的端口
# 参数：handle：handle对象,chnname:端口名
# 返回值: successful:0 ,fail:见RespError.py
def UnbindChnFromHandle(handle,chnname):
    resp = wizbus.wbUnbindChnFromHandle(handle,bytes(chnname,encoding = "utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbUnbindChnFromHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 设置handle的滤波
# 参数:handle:句柄对象，filter：过滤的结构体
# 返回值: successful:0 ,fail:见RespError.py
def BindFilterToHandle(handle,filter):
    resp = wizbus.wbBindFilterToHandle(handle,byref(filter))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbBindFilterToHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 删除handle的滤波
# 参数：handle:句柄对象
# 返回值: successful:0 ,fail:见RespError.py
def UnbindFilterFromHandle(handle):
    resp = wizbus.wbUnbindFilterFromHandle(handle)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbUnbindFilterFromHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 清除handle缓冲区当前数据
# handle:handle指针
# 返回值: successful:0 ,fail:见RespError.py
def ClearRecvQueueByHandle(handle):
    resp = wizbus.wbClearRecvQueueByHandle(handle)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearRecvQueueByHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 注册handle接收回调函数
# 参数: handle:句柄指针
# 返回值: successful:0 ,fail:见RespError.py
def SetRecvCallBackToHandle(handle):
    resp= wizbus.wbSetRecvCallBackToHandle(handle,
                                   callback_rx)
    if resp == 0:
        print(resp)
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetRecvCallBackToHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 清除handle接收的回调函数
# 参数:handle:句柄指针
# 返回值: successful:0 ,fail:见RespError.py
def ClearRecvCallBackFromHandle(handle):
    resp = wizbus.wbClearRecvCallBackFromHandle(handle)
    if resp == 0:
        print(resp)
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearRecvCallBackFromHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 接收handle消息
# handle:句柄指针，count:接收的数组的长度,maxwaittime:最长等待时间
# 返回值:successful:0 ,fail:见RespError.py
def RecvMsgByHandle(handle,count,maxWaitTime):
    count = (ctypes.c_uint32 * count)(0)
    rec_can = RxDataMessage()
    resp = wizbus.wbRecvMsgByHandle(handle,byref(rec_can),byref(count),c_uint32(maxWaitTime))
    if resp == 0:
        id = hex(rec_can.messageID.canid.canid)
        data = [hex(rec_can.data[j]) for j in range(0, rec_can.dataLeng)]
        if rec_can.isTx == 0:
            rx = "rx"
            print(id,data,rx)
        else:
            tx = "tx"
            print(id, data, tx)
        return id,data
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbRecvMsgByHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName


#***********************************************************devicesetting******************************************************#

# 获取设备
# 参数:无
# 返回值：successful:0,fail:见RespError.py
def GetDevNames():
    devnamelist = bytes('',encoding = "utf-8").zfill(64)
    length = len(devnamelist)
    resp = wizbus.wbGetDevNames(c_char_p(devnamelist),
                                     c_uint16(length))
    print(resp)
    if resp == 0:
        print("设备如下:")
        devnamelist = devnamelist.split(b'\x00')[0]
        devstr = devnamelist.decode(("utf-8"))
        devstr = devstr.split(",")
        for i in devstr:
            print(i)
        return devstr
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetDevNames,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 检索设备可用的chns
# 参数：devname：设备名
# 返回值：portlist
def GetChnsByDev(devname):
    info = ChannelInfo * 20
    info_chns = info()
    num = 20
    test = c_uint16(num)
    int_p_obj = cast(pointer(test), POINTER(c_uint16))
    resp = wizbus.wbGetChnsByDev(bytes(devname,encoding = "utf-8"),
                                byref(info_chns),byref(int_p_obj))
    portlist = []
    if resp == 0:
        for i in range(0,20):
            x = info_chns[i].portname[0:20]
            portlist.append(x)
        return portlist
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetChnsByDev,renturn:%d" % returnResp, respErrorName)
        return respErrorName





# 获取下位机固件版本
# 参数：devname：设备名称，version:版本，len：版本长度
# 返回值：successful:0,fail:见RespError.py
def GetDevFirmware(devname):
    version =bytes('',encoding = "utf-8").zfill(8)
    length = len(version)
    resp = wizbus.wbGetDevFirmware(bytes(devname, encoding="utf-8"),c_char_p(version),c_uint16(length))
    if resp == 0:
        version = version.split(b'\x00')[0]
        print(version)
        return version
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetDevNames,renturn:%d" % returnResp, respErrorName)
        return respErrorName



# 设置获取下位机变化时的回调函数
# 参数：无
# 返回值：successful:0,fail:见RespError.py
deviceInfo  = CFUNCTYPE(None,POINTER(c_int8))
def devinfo(para):
    obj = para.__getitem__(0)
    print(obj)
    return obj
callback_devinfo = deviceInfo(devinfo)
def SetDevChangeCallBack():
    resp = wizbus.wbSetDevChangeCallBack(callback_devinfo)
    if resp ==0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerror:wbSetDevChangeCallBack,return:%d"%returnResp,respErrorName)
        return respErrorName

# 清除获取下位机变化时的回调函数
# 参数：无
# 返回值： successful:0,fail:见RespError.py
def ClearDevChangeCallBack():
    resp = wizbus.wbClearDevChangeCallBack()
    if resp ==0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerror:wbClearDevChangeCallBack,return:%d"%returnResp,respErrorName)
        return respErrorName

# 向下位机发送原始数据
# 参数：devname:设备名 rawdata:数据，len：长度
# 返回值：successful:0,fail:见RespError.py
def SendRawDataToDev(devname,rawdata):
    lengh = len(rawdata)
    resp = wizbus.wbSendRawDataToDev(bytes(devname,encoding = "utf-8"),
                                     c_char_p(rawdata),
                                     c_uint16(lengh))
    if resp==0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerror:wbClearDevChangeCallBack,return:%d" % returnResp, respErrorName)
        return respErrorName



# 向下位机发送字符串形式的原始数据
# 参数: devname:设备名，rawdata：数据
# 返回值:successful:0,fail:见RespError.py
def SendRawDataStrToDev(devname,rawdate):
    resp = wizbus.wbSendRawDataStrToDev(bytes(devname,encoding = "utf-8"),
                                        bytes(rawdate,encoding = "utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerror:wbSendRawDataStrToDev,return:%d" % returnResp, respErrorName)
        return respErrorName


# 注册接收下位机原始数据的回调函数
# 参数:devname:设备名
# 返回值:successful:0,fail:见RespError.py
RawDataInfo  = CFUNCTYPE(None,POINTER(c_uint8),c_uint16)
def RawData(para):
    obj = para.__getitem__(0)
    print("RawData")
    return obj
callback_RawData = deviceInfo(RawData)
def SetRecvDevRawDataCallBack(devname):
    resp = wizbus.wbSetRecvDevRawDataCallBack(bytes(devname,encoding = "utf-8"),
                                              callback_RawData)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerror:wbSetRecvDevRawDataCallBack,return:%d" % returnResp, respErrorName)
        return respErrorName


# 删除下位机接收数据的回调函数注册的回调函数
# 参数：devname：设备名
# 返回值:successful:0,fail:见RespError.py
def ClearRecvDevRawDataCallBack(devname):
    resp= wizbus.wbClearRecvDevRawDataCallBack(bytes(devname,encoding = "utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerror:wbSetRecvDevRawDataCallBack,return:%d" % returnResp, respErrorName)
        return respErrorName




# 向下位机发送配置的命令期待回复 接收bytes
# 参数:devname:设备号，cmd:指令，cmdlen:指令长度，response:接收answer，reslen:实际收到回复的长度，maxwaittime:最长等待时间
# 返回值:successful:0 ,fail:见RespError.py
def SendCommandWaitResponse(devname,cmd,maxWaitTime):
    cmdlen = len(cmd)
    response = bytes('', 'utf-8').zfill(128)
    reslen = bytes('', 'utf-8').zfill(16)
    resp = wizbus.wbSendCommandWaitResponse(bytes(devname,encoding = "utf-8"),
                                            cmd,
                                            c_uint16(cmdlen),
                                            c_char_p(response),
                                            c_char_p(reslen),
                                            c_uint32(maxWaitTime))
    if resp == 0:
        reslen = int.from_bytes(reslen.split(b'\x00')[0], byteorder='little', signed=True)
        response =  binascii.b2a_hex(response.split(b"0000")[0])
        print(response)
        response = response[6:reslen*2-20]
        print(response,reslen)
        return response
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:SendCommandWaitResponse,renturn:%d" % returnResp, respErrorName)
        return respErrorName



# 向下位机发送配置的命令期待回复 str
# 参数:devname:设备名，cmd:data字符串，maxwaitTime
# 返回值：successful:0,fail:见RespError.py
def SendCommandStrWaitResponse(devname,cmd,maxWaitTime):
    response = bytes('', 'utf-8').zfill(128)
    reslen = bytes('', 'utf-8').zfill(16)
    resp = wizbus.wbSendCommandStrWaitResponse(bytes(devname,encoding = "utf-8"),
                                            bytes(cmd,encoding = "utf-8"),
                                            c_char_p(response),
                                            c_char_p(reslen),
                                            c_uint32(maxWaitTime))
    if resp == 0:
        reslen = int.from_bytes(reslen.split(b'\x00')[0], byteorder='little', signed=True)
        response =  binascii.b2a_hex(response.split(b"0000")[0])
        print(response)
        response = response[6:reslen*2-20]
        print(response,reslen)
        return response
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSendCommandStrWaitResponse,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 开启嵌入式仿真
# 参数：devname：通道名称，enable:是否开启
# 返回值：successful:0,fail:见RespError.py
def EnableEmbeddedEmulation(devname,enable):
    resp = wizbus.wbEnableEmbeddedEmulation(bytes(devname,encoding = "utf-8"),c_uint8(enable))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbEnableEmbeddedEmulation,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 获取嵌入式仿真是否开启
# 参数：devname：通道名
# 返回值：successful:enable,fail:见RespError.py
def GetEmbeddedEmulationState(devname):
    enable = bytes('', 'utf-8').zfill(1)
    resp = wizbus.wbGetEmbeddedEmulationState(bytes(devname,encoding = "utf-8"),c_char_p(enable))
    if resp == 0:
        print(enable)
        return enable
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetEmbeddedEmulationState,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 获取设备的SD卡CRC
# 参数：devname：设备名称，crc：字节数组和函数的指针将crc放入其中， len：输入数组大小，输出实际CRC大小
# 返回值：successful：crc，fail：见RespError.py
def GetSdCardCrc(devname):
    crc = bytes('',"utf-8").zfill(1)
    len = bytes('','utf-8').zfill(1)
    resp = wizbus.wbGetSdCardCrc(bytes(devname,encoding = 'utf-8'),c_char_p(crc),
                                 c_char_p(len))
    if resp == 0:
        print(crc,len)
        return crc
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetSdCardCrc,renturn:%d" % returnResp, respErrorName)
        return respErrorName



# 重新启动设备
# 参数：devname:设备名称,
# 返回值：successful:0,fail：见RespError.py
def RebootDevice(devname):
    resp = wizbus.wbRebootDevice(bytes(devname,encoding = 'utf-8'))
    if resp == 0 :
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetSdCardCrc,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 获取设备的chn状态
# 参数:devname:要操作的设备名称，state：状态，len：数组大小，输出的数组大小
# 返回值：successful:0,fail:见RespError.py
def GetDevChnState(devname):
    state = bytes('', "utf-8").zfill(1)
    len = bytes('', 'utf-8').zfill(1)
    resp = wizbus.wbGetDevChnState(bytes(devname, encoding='utf-8'), c_char_p(state),
                                 c_char_p(len))
    if resp == 0:
        print(state,len)
        return state
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetDevChnState,renturn:%d" % returnResp, respErrorName)
        return respErrorName



# 驱动设备的DO
# 参数:devname:设备名称，high:1，0:low
# 返回值：successful:0,fail:见RespError.py
def TriggerOut(devname,high):
    resp = wizbus.wbTriggerOut(bytes(devname,encoding = 'utf-8')
                                      ,c_uint8(high))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbTriggerOut,renturn:%d" % returnResp, respErrorName)
        return respErrorName



# 读取mac地址
# 参数：devname：设备名，addr：地址，len：长度
# 返回值：successful：addr,fail:见RespError.py
def GetMacAddr(devname):
    addr = bytes('','utf-8').zfill(64)
    len = bytes('','utf-8').zfill(1)
    resp = wizbus.wbGetMacAddr(bytes(devname,encoding = "utf-8"),c_char_p(addr),c_char_p(len))
    if resp == 0:
        addr = binascii.hexlify(addr.split(b'0000')[0])
        print(addr)
        return addr
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetMacAddr,renturn:%d" % returnResp, respErrorName)
    return respErrorName




# 获取设备的型号名称
# 参数:devname:设备名，modelname:模块名，len：数组大小，输出modelName大小。
# 返回值：successful：0,fail:见RespError.py
def GetModelName(devname):
    modelName = bytes('', "utf-8").zfill(1)
    len = bytes('', 'utf-8').zfill(1)
    resp = wizbus.wbGetModelName(bytes(devname, encoding='utf-8'), c_char_p(modelName),
                                   c_char_p(len))
    if resp == 0:
        print(modelName, len, "test")
        return modelName
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetModelName,renturn:%d" % returnResp, respErrorName)
        return respErrorName



# 获取设备的自定义名称
# 参数:devname:要操作的设备的名称，customName：名称，len:长度
# 返回值：successful：0,fail:见RespError.py
def GetCustomName(devname):
    customName = bytes('', "utf-8").zfill(1)
    len = bytes('', 'utf-8').zfill(1)
    resp = wizbus.wbGetCustomName(bytes(devname, encoding='utf-8'), c_char_p(customName),
                                   c_char_p(len))
    if resp == 0:
        print(customName, len, "test")
        return customName
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetCustomName,renturn:%d" % returnResp, respErrorName)
        return respErrorName




# 设置下位机以太网地址和端口
# 参数：devname：设备名，ip：以太网地址 ，mask：掩码，gateway：网关
# 返回值：successful：0，fail：RespError.py
def SetIpAddress(devname,ip,mask,gateway):
    ips = 0
    ip = ip.split(".")
    for i in ip:
        print(i)
        ips = (ips << 8) + int(i)
    ips_all = ips
    masks = 0
    mask = mask.split(".")
    for i in mask:
        print(i)
        masks = (masks << 8) + int(i)
    masks_all = masks
    gateways = 0
    gateway = gateway.split(".")
    for i in gateway:
        print(i)
        gateways = (gateways << 8) + int(i)
    gateways_all = gateways
    resp = wizbus.wbSetIpAddress(bytes(devname,encoding = 'utf-8'),c_uint32(ips_all),c_uint32(masks_all),c_uint32(gateways_all))
    if resp==0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetIpAddress,renturn:%d" % returnResp, respErrorName)
    return respErrorName



# 获取下位机以太网地址和端口
# 参数：devanme：设备名
# 返回值：successful：ip,mask,gateway，fail：见RespError.py
def GetIpSettings(devname):
    ip =  bytes('','utf-8').zfill(4)
    mask =  bytes('','utf-8').zfill(4)
    gateway =  bytes('','utf-8').zfill(4)
    resp = wizbus.wbGetIpSettings(bytes(devname,encoding = "utf-8"),
                                  c_char_p(ip),c_char_p(mask),c_char_p(gateway))
    if resp == 0:
        ip = int.from_bytes(ip, byteorder='little', signed=False)
        mask = int.from_bytes(mask, byteorder='little', signed=False)
        gateway = int.from_bytes(gateway,byteorder='little', signed=False)
        ip_list = []
        mask_list = []
        gateway_list = []
        for i in range(4):
            ip_list.append(str(int(ip % 256)))
            ip /= 256
        for i in range(4):
            mask_list.append(str(int(mask % 256)))
            mask /= 256
        for i in range(4):
            gateway_list.append(str(int(gateway % 256)))
            gateway /= 256
        ip_rec = '.'.join(ip_list[::-1])
        mask_rec = '.'.join(mask_list[::-1])
        gateway_rec = '.'.join(gateway_list[::-1])
        print(ip_rec,mask_rec,gateway_rec)
        return ip_rec,mask_rec,gateway_rec
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetIpSettings,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 获取设备的UDP端口
# 参数:devname:设备名， port需要设置的端口
# 返回值：successful：0，fail：见RespError.py
def GetUdpPort(devname):
    port = bytes('','utf-8').zfill(2)
    resp = wizbus.wbGetUdpPort(bytes(devname,encoding = "utf-8"),
                               c_char_p(port))
    if resp==0:
        print(port)
        return port
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetUdpPort,renturn:%d" % returnResp, respErrorName)
    return respErrorName





# 设置较低的计算机时间
# 参数：devname：设备名称
# 返回值：successful：0，fail：见RespError.py
def GetDeviceTime(devname,len):
    time = bytes('','utf-8').zfill(2)
    resp =wizbus.wbGetDeviceTime(bytes(devname,encoding = "utf-8"),
                                 c_char_p(time),c_uint8(len))
    if resp == 0:
        print(time)
        return time
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetDeviceTime,renturn:%d" % returnResp, respErrorName)
    return respErrorName


# 设置设备的当前系统时间，精确到微秒
# 参数：devname:设备名
# 返回值：successful：0，fail：见RespError.py
def SetLocalTimeToDevice(devname):
    resp = wizbus.wbSetLocalTimeToDevice(bytes(devname, encoding="utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetLocalTimeToDevice,renturn:%d" % returnResp, respErrorName)
    return respErrorName



# *将用户时间设置为设备，时间格式必须为“yyyy.MM.dd hh:MM:ss”
# * \param@indevName：要操作的设备的名称
# * \param@in时间：输入时间字符串
# *\return函数执行结果，参见定义的wizbus_error.h。
def SetUserTimeToDevice(devname):
    time = bytes('', 'utf-8').zfill(1)
    resp = wizbus.wbSetUserTimeToDevice(bytes(devname, encoding="utf-8"))
    if resp == 0:
        print(time)
        return time
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetUserTimeToDevice,renturn:%d" % returnResp, respErrorName)
    return respErrorName


# 让设备保存配置
# 参数：devname:设备名
# 返回值：successful：0，fail：见RespError.py
def SaveUserConfig(devname):
    resp = wizbus.wbSaveUserConfig(bytes(devname,encoding = 'utf-8'))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSaveUserConfig,renturn:%d" % returnResp, respErrorName)
        return respErrorName




# 下位机恢复出厂设置
# 参数：devname：设备名称
# 返回值：successful：0，fail：见RespError.py
def RestoreToDefault(devname):
    resp = wizbus.wbRestoreToDefault(bytes(devname,encoding = "utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbRestoreToDefault,renturn:%d" % returnResp, respErrorName)
        return respErrorName





#***********************************************************can********************************************************#


#can读取回调函数原型
readbackmes  = CFUNCTYPE(None,c_uint8,c_uint32,c_uint8,c_char_p,c_uint64,c_uint16,c_char_p)
def readbackmessage(x,y,z,a,b,c,d):
    print(x)
callback_readback = readbackmes(readbackmessage)


#获取总线上所有CAN端口
#参数：无
#返回值：successful:0 ,fail:见RespError.py
def GetAvaliableCanChns():
    caninfo=bytes('', 'utf-8').zfill(128)
    length = 128
    resp = wizbus.wbGetAvaliableCanChns(c_char_p(caninfo),
                                        length)
    if resp == 0:
        print("设备列表如下:")
        caninfo = caninfo.split(b'\x00')[0]
        canstr = caninfo.decode(("utf-8"))
        canstr = canstr.split(",")
        for i in canstr:
            print(i)
        return canstr
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetAvaliableCanChns,renturn:%d" % returnResp, respErrorName)
    return resp



#打开CAN接口
#参数:chnname:端口，buffersize:缓冲区大小(1000)
#返回值:successful:0 ,fail:见RespError.py
def OpenCanChn(chnname,buffersize):
    resp = wizbus.wbOpenCanChn(bytes(chnname,encoding = "utf-8"),
                                c_uint16(buffersize))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbOpenCanChn,renturn:%d" % returnResp, respErrorName)
        return respErrorName



#关闭CAN接口
#参数:chnname:端口
#返回值:successful:0 ,fail:见RespError.py
def CloseCanChn(chnname):
    resp = wizbus.wbCloseCanChn(bytes(chnname,encoding = "utf-8"))
    if resp == 0:
        return resp
        print("CloseChannel:",resp)
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbCloseCanChn,renturn:%d" % returnResp, respErrorName)
        return respErrorName



#设置CAN的波特率
#参数:chnname:端口,baudrate:波特率
#返回值:successful:0 ,fail:见RespError.py
def SetCanBaudrate(chnname,baudrate):
    if CanBaudrate(baudrate).value:
        resp = wizbus.wbSetCanBaudrate(bytes(chnname, encoding="utf-8"),
                                       c_uint64(baudrate))
        if resp == 0:
            print("set baudrate success")
            return resp
        else:
            returnResp = resp
            respErrorName = RespError.Error(resp).name
            print("functionerrer:wbSetCanBaudrate,renturn:%d" % returnResp, respErrorName)
            return respErrorName
    else:
        raise ValueError[("CanBaudrate value wrong")]




#获取指定CAN的波特率
#参数:chnname:端口
#返回值:successful:0 ,fail:见RespError.py
def GetCanBaudrate(chnname):
    baudrate = bytes('', 'utf-8').zfill(32)
    resp = wizbus.wbGetCanBaudrate(bytes(chnname,encoding = "utf-8"),
                                   c_char_p(baudrate))
    if resp == 0:
        baudrate = baudrate.split(b'\x00')[0]
        baudrate = int.from_bytes(baudrate, byteorder='little', signed=True)
        print(baudrate)
        return baudrate
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetCanBaudrate,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 设定是否启用该CAN通道负载率统计功能，
# 参数：chnname:通道名 enable：1：启用，0：停用
# 返回值：successful：0,fail:见RespError.py
def EnableCanBusloadCal(chnname,enable):
    resp = wizbus.wbEnableCanBusloadCal(bytes(chnname,encoding = "utf-8"),c_uint16(enable))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbEnableCanBusloadCal,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 获取该通道负载率使能状态
# 参数：chnname:通道名 ,enable:频率
# 返回值：successful：0,fail:见RespError.py
def GetCanBusloadCalState(chnname):
    enable = bytes('', 'utf-8').zfill(2)
    resp = wizbus.wbGetCanBusloadCalState(bytes(chnname,encoding = "utf-8"),c_char_p(enable))
    if resp == 0:
        print(enable)
        return enable
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetCanBusloadCalState,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 计算当前的can负载率
# 参数：chnname:通道名 ,percent:频率，time:时间
# 返回值：successful：0,fail:见RespError.py
def ReadCanBusLoad(chnname):
    percent = bytes('','utf-8').zfill(2)
    time = bytes('','utf-8').zfill(8)
    resp = wizbus.wbReadCanBusLoad(bytes(chnname,encoding= "utf-8"),c_char_p(percent),c_char_p(time))
    if resp == 0:
        print(percent,time)
        return percent,time
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbReadCanBusLoad,renturn:%d" % returnResp, respErrorName)
        return respErrorName


#设置canfd设置，是否启用CAN-FD功能，和是否使用可变波特率
#参数:chnname:端口,enable:是否开启canfd,brsenable:可变波特率
#返回值:successful:0 ,fail:见RespError.py
def SetCanfdOption(chnname,enable,brsenbale):
    resp = wizbus.wbSetCanfdOption(bytes(chnname,encoding = "utf-8"),
                                   c_uint8(enable),
                                   c_uint8(brsenbale))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetCanfdOption,renturn:%d" % returnResp, respErrorName)
        return respErrorName


#获取canfd设置，是否启用CAN-FD功能，和是否使用可变波特率（返回-10）
#参数:chnname:端口
#返回值:successful:0 ,fail:见RespError.py
def GetCanfdOption(chnname):
    enable = bytes('', 'utf-8').zfill(1)
    brs = bytes('', 'utf-8').zfill(1)
    resp = wizbus.wbGetCanfdOption(bytes(chnname,encoding = "utf-8"),
                                   c_char_p(enable),
                                   c_char_p(brs))

    if resp == 0:
        Canenable = {0:"不启用",1:"启用"}
        Canbrs = {0:"不启用",1:"启用"}
        enable =int.from_bytes(enable, byteorder='little', signed=True)
        brsenable = int.from_bytes(brs, byteorder='little', signed=True)
        print("canfdenable:",Canenable[enable],"brs:",Canbrs[brsenable])
        return enable,brsenable
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetCanfdOption,renturn:%d" % returnResp, respErrorName)
        return respErrorName


#使用CANFD功能和采用 brs时，设定数据段波特率
#参数:chnname:端口，baudrate:波特率
#返回值:successful:0 ,fail:见RespError.py
def SetCanDataBaudrate(chnname,baudrate):
    resp = wizbus.wbSetCanDataBaudrate(bytes(chnname,encoding = "utf-8"),
                                            c_uint64(baudrate))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetCanDataBaudrate,renturn:%d" % returnResp, respErrorName)
        return respErrorName



#使用CANFD功能和采用brs时，获取数据段波特率
#参数:chnname:端口
#返回值：successful:0 ,fail:见RespError.py
def GetCanDataBaudrate(chnname):
    baudrate = bytes('', 'utf-8').zfill(4)
    resp = wizbus.wbGetCanDataBaudrate(bytes(chnname,encoding = "utf-8"),
                                            c_char_p(baudrate))
    if resp == 0:
        baudrate = int.from_bytes(baudrate, byteorder='little', signed=True)
        print("CADFD+brs,baudrate:",baudrate)
        return baudrate
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetCanDataBaudrate,renturn:%d" % returnResp, respErrorName)
        return respErrorName



#设置CAN的模式
#参数:chnname:端口，mode:模式(0：normal mode，1：listen only mode)
#返回值：successful:0 ,fail:见RespError.py
def SetCanWorkMode(chnname,mode):
    resp = wizbus.wbSetCanWorkMode(bytes(chnname,encoding = "utf-8"),
                               c_uint8(mode))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetCanWorkMode,renturn:%d" % returnResp, respErrorName)
        return respErrorName



#获取can的模式(读取不到，输出的bytes 0)
#参数:chnname:端口
#返回值:successful:0 ,fail:见RespError.py
def GetCanWorkMode(chnname):
    mode = bytes('', 'utf-8').zfill(1)
    resp = wizbus.wbGetCanWorkMode(bytes(chnname,encoding = "utf-8"),
                               c_char_p(mode))

    if resp == 0:
        mode = int.from_bytes(mode, byteorder='little', signed=True)
        print("canmode:",mode)
        return mode
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetCanWorkMode,renturn:%d" % returnResp, respErrorName)
        return respErrorName





# 设定CAN端口的收发器的发送模式
# 参数: chnName:已经打开的端口,mode:0 turbo mode高速模式,1:fifo mode队列模式
# 返回值：successful:0 ,fail:见RespError.py
def SetCanTxQueueType(chnname,mode):
    resp = wizbus.wbSetCanTxQueueType(bytes(chnname,encoding = "utf-8"),c_uint8(mode))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetCanTxQueueType,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 获取CAN端口的收发器的发送模式
# 参数: chnName:已经打开的端口,mode:0 turbo mode高速模式,1:fifo mode队列模式
# 返回值：successful:0 ,fail:见RespError.py
def GetCanTxQueueType(chnname):
    mode = bytes('', 'utf-8').zfill(1)
    resp = wizbus.wbGetCanTxQueueType(bytes(chnname,encoding = "utf-8"),byref(mode))
    if resp == 0:
        print(mode)
        return mode
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetCanTxQueueType,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 是否启用120Ω终端电阻
# 参数:chnname:端口,enable:是否开启
# 返回值:successful:0 ,fail:见RespError.py
def EnableCanResistor(chnname,enable):
    resp = wizbus.wbEnableCanResistor(bytes(chnname,encoding = "utf-8"),
                                              c_uint8(enable))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbEnableCanResistor,renturn:%d" % returnResp, respErrorName)
        return respErrorName

#获取是否启用120Ω终端电阻
#参数:chnname:端口,enable:是否开启
#返回值:successful:0 ,fail:见RespError.py
def GetCanResistorState(chnname):
    mode = bytes('', 'utf-8').zfill(1)
    resp = wizbus.wbGetCanResistorState(bytes(chnname,encoding = "utf-8"),
                                              c_char_p(mode))
    if resp == 0:
        mode = int.from_bytes(mode, byteorder='little', signed=True)
        print("can120:",mode)
        return mode
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetCanResistorState,renturn:%d" % returnResp, respErrorName)
    return resp



# #设置canfilter，id区间过滤
# #参数:chnname:端口 startid:开始id， endid:结束id
# #返回值:successful:0 ,fail:见RespError.py
# def SetCanRecvFilterById(chnname,startid,endid):
#     resp = wizbus.wbSetCanRecvFilterById(bytes(chnname,encoding = "utf-8"),
#                                          c_uint32(startid),
#                                          c_uint32(endid))
#     if resp == 0:
#         pass
#     else:
#         returnResp = resp
#         respErrorName = RespError.Error(resp).name
#         print("functionerrer:wbSetCanRecvFilterById,renturn:%d" % returnResp, respErrorName)
#     return resp
#
#
#
# #设置canfilter，mask过滤
# #参数:chnname:端口，id:过滤id，mask:位数
# #返回值:successful:0 ,fail:见RespError.py
# def SetCanRecvFilterByMask(chnname,id,mask):
#     resp = wizbus.wbSetCanRecvFilterByMask(bytes(chnname,encoding = "utf-8"),
#                                            c_uint32(id),
#                                            c_uint32(mask))
#     if resp == 0:
#         pass
#     else:
#         returnResp = resp
#         respErrorName = RespError.Error(resp).name
#         print("functionerrer:wbSetCanRecvFilterByMask,renturn:%d" % returnResp, respErrorName)
#     return resp
#
#
#
# #清除过滤信息
# #参数:chnname:端口
# #返回值:successful:0 ,fail:见RespError.py
# def ClearCanRecvFilter(chnname):
#     resp = wizbus.wbClearCanRecvFilter(bytes(chnname,encoding = "utf-8"))
#     if resp == 0:
#         pass
#     else:
#         returnResp = resp
#         respErrorName = RespError.Error(resp).name
#         print("functionerrer:wbClearCanRecvFilter,renturn:%d" % returnResp, respErrorName)
#     return resp
#
#
#
# #设置过滤方式  白名单（1）或黑名单（0）
# #参数:chnname:端口，isWhiteFilter:是否是黑白名单
# #返回值:successful:0 ,fail:见RespError.py
# def SetCanRecvFilterType(chnname,isWhiteFilter):
#     resp = wizbus.wbSetCanRecvFilterType(bytes(chnname,encoding = "utf-8"),
#                                          c_uint8(isWhiteFilter))
#     if resp == 0:
#         pass
#     else:
#         returnResp = resp
#         respErrorName = RespError.Error(resp).name
#         print("functionerrer:SetCanRecvFilterType,renturn:%d" % returnResp, respErrorName)
#     return resp
#
#
#
# #获取过滤方式
# #参数:chnname:端口
# ##返回值:successful:0 ,fail:见RespError.py
# def GetCanFilterInfo(chnname):
#     idbuffer = bytes('', 'utf-8').zfill(32) #接收ID的数组
#     bufferlen = bytes('', 'utf-8').zfill(32) #实际返回的个数
#     isWhiteFilter = bytes('', 'utf-8').zfill(8) #是否是白名单
#     resp = wizbus.wbGetCanFilterInfo(bytes(chnname,encoding = "utf-8"),
#                                      c_char_p(idbuffer),
#                                      c_char_p(bufferlen),
#                                      c_char_p(isWhiteFilter))
#     print(idbuffer,bufferlen,isWhiteFilter)
#     if resp == 0:
#         cutidbuffer = idbuffer
#         # print(cutidbuffer)
#         if cutidbuffer[0] == 0:
#             cutid = cutidbuffer[4]
#             cutmask = cutidbuffer[8]
#             print("过滤消息：id=", hex(cutid), "mask=", hex(cutmask))
#             cutstartid = cutidbuffer[16]
#             cutendid = cutidbuffer[20]
#             print("过滤消息：startid=", hex(cutstartid), "endid=", hex(cutendid))
#         else:
#             pass
#         cutbufferlen = bufferlen
#         rellen = cutbufferlen[0]
#         print("过滤消息实际返回的个数=", rellen)
#         #isWhiteFilter = int.from_bytes(isWhiteFilter, byteorder='big', signed=True)
#         print("黑白名单：",isWhiteFilter)
#     else:
#         returnResp = resp
#         respErrorName = RespError.Error(resp).name
#         print("functionerrer:wbGetCanFilterInfo,renturn:%d" % returnResp, respErrorName)
#     return resp

#-----------------------------filter

# 读取当前通道错误帧个数
# 参数：chnname：通道名，rxEffNumber:接收的错误帧个数 txEffNumber:发送的错误帧个数 ,time:时间戳
# 返回值：successful：0,fail:见RespError.py
def ReadCanErrorStatistics(chnname):
    rxEffNumber = bytes('', 'utf-8').zfill(1)
    txEffNumber = bytes('', 'utf-8').zfill(1)
    time = bytes('', 'utf-8').zfill(8)
    resp = wizbus.wbReadCanErrorStatistics(bytes(chnname,encoding = "utf-8"),
                                     c_char_p(rxEffNumber),c_char_p(txEffNumber),
                                     c_char_p(time))
    if resp == 0:
        print(rxEffNumber,txEffNumber,time)
        return rxEffNumber,txEffNumber,time
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbReadCanErrorStatistics,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 设置canfilter
# 参数: chnname:端口，filter:filter结构体
# 返回值:successful:0 ,fail:见RespError.py
def SetCanRecvFilter(chnname:str,filter):
    resp = wizbus.wbSetCanRecvFilter(bytes(chnname,encoding = "utf-8"),byref(filter))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetCanRecvFilter,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 获取canfilter
# 参数:chnname:端口号
# 返回值:successful:0 ,fail:见RespError.py
def GetCanRecvFilter(chnname):
    filter = MessageFilter()
    resp = wizbus.wbGetCanRecvFilter(bytes(chnname,encoding = "utf-8"),byref(filter))
    if resp == 0:
        direction = {0: "rx", 1: "tx", 2: "rx+tx"}
        type = {0: "idfilter", 1: "maskfilter",2:"idsfilter"}
        mode = {0: "white", 1: "black"}
        protocol = {0: "can+canfd", 1: "can", 2: "canfd"}
        filterdirection = direction[filter.directionfilter]
        filtertype = type[filter.filtertype]
        filtermode = mode[filter.filtermode]
        filterpro = protocol[filter.protocol]
        idList = filter.idList
        list = []
        idLeng = filter.idLeng
        for i in range(0,idLeng):
            list.append(idList[i])
        print(filterdirection,filtertype,filtermode,filterpro,list,idLeng)
        return filterdirection,filtertype,filtermode,filterpro,idList,idLeng

    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetCanRecvFilter,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 清除canfilter设置
# 参数:chnname:端口号
# 返回值:successful:0 ,fail:见RespError.py
def ClearCanRecvFilter(chnname):
    resp = wizbus.wbClearCanRecvFilter(bytes(chnname,encoding = "utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearCanRecvFilter,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# /*!
#  *  Set user-defined sampling points for the CAN channel
#  * \param@in chnName：the chn's name to operate,which is a string end with '\0'
#  * \param@in sample: the sample value to be set
#  * \param@in option：indicator if the paramitor is user defined. 1:yes,0:no
#  * \param@in isDataField：indicator if set the arbit paramit or datafield paramit(CANFD).
#  * \return Function execution result，see wizbus_error.h defined.
#  * */
# WB_SHARED_EXPORT int    wbSetCanSamplePoint(const wb_int8_t *chnName,
#                                             const SamplePoint* sample,
#                                                   wb_uint8_t option,
#                                                   wb_uint8_t  isDataField
#                                                );

# 为CAN通道设置用户定义的采样点
# 参数：chnname：通道名， sample:采样点结构体，option：指示符，是否参数是用户定义的（0），isDataField:指示符，0:仲裁段，1:数据段 是否设置了仲裁参数或数据字段参数（CANFD）。
# 返回值:successful:0 ,fail:见RespError.py
def SetCanSamplePoint(chnname,sample,option,isDataField):
    resp = wizbus.wbSetCanSamplePoint(bytes(chnname,encoding = "utf-8"),
                                      byref(sample),c_uint8(option),c_uint8(isDataField))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetCanSamplePoint,renturn:%d" % returnResp, respErrorName)
        return respErrorName



#  *  get current sampling points for the CAN channel
#  * \param@in chnName：the chn's name to operate,which is a string end with '\0'
#  * \param@in sample: A pionter to a SamplePoint for put data to it.
#  * \param@in option：indicator if the paramitor is user defined. 1:yes,0:no
#  * \param@in isDataField：indicator if get the arbit paramit or datafield paramit(CANFD).
#  * \return Function execution result，see wizbus_error.h defined.
#  * */
# WB_SHARED_EXPORT int    wbGetCanSamplePoint(const wb_int8_t *chnName,
#                                                   wb_uint8_t* option,
#                                                   SamplePoint* sample,
#                                                   wb_uint8_t  isDataField
#                                            );


# 获取CAN通道的当前采样点
# 参数：chnname：通道名，option：指示符，是否参数是用户定义的，isDataField:指示符，是否设置了仲裁参数或数据字段参数（CANFD）
# 返回值:successful:0 ,fail:见RespError.py
def GetCanSamplePoint(chnname,isDatafield):
    sample = SamplePoint()
    option = bytes('','utf-8').zfill(1)
    resp = wizbus.wbGetCanSamplePoint(bytes(chnname,encoding = "utf-8"),byref(sample),
                                      c_char_p(option),c_uint8(isDatafield))
    if resp == 0:
        print(sample)
        return sample
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetCanSamplePoint,renturn:%d" % returnResp, respErrorName)
        return respErrorName


#  *  get current sample point list by rate.
#  * \param@in chnName：the chn's name to operate,which is a string end with '\0'
#  * \param@in rate: rate to be check.
#  * \param@in sampleList: a pionter to a  SamplePoint array for putting samplepionts in.
#  * \param@in sampleListLen: the elements number of the SamplePoint array.
#  * \param@in isDataField：indicator if set the arbit paramit or datafield paramit(CANFD).
#  * \return Function execution result，see wizbus_error.h defined.
#  * */
# WB_SHARED_EXPORT int    wbGetCanSamplePointList(const wb_int8_t *chnName,
#                                          wb_uint64_t rate,
#                                          SamplePoint* sampleList,
#                                          wb_uint16_t* sampleListLen,
#                                          wb_uint8_t  isDataField
#                                          );

# 按速率获取当前采样点列表。
# 参数：chnname：通道名称，rate:速率，sampleList：采样点列表。sampleListLen：采样点列表长度,isDataField:指示符，是否设置了仲裁参数或数据字段参数（CANFD）
# 返回值:successful:0 ,fail:见RespError.py
def GetCanSamplePointList(chnname,rate,isDataField):
    sampleList = SamplePoint()
    sampleListLen = bytes('','utf-8').zfill(1)
    resp = wizbus.wbGetCanSamplePointList(bytes(chnname,encoding = "utf-8"),
                                          c_uint64(rate),byref(sampleList),c_char_p(sampleListLen),
                                          c_uint8(isDataField))
    if resp == 0:
        print(sampleListLen,sampleList)
        return sampleListLen,sampleList
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetCanSamplePointList,renturn:%d" % returnResp, respErrorName)
        return respErrorName




#发送CAN数据帧
#参数:chnname:端口,id:can消息Id,data:data,dataLen:数据长度,useCanFd:是否使用canFd 0x80,0xc0
#返回值:successful:0,fail:见RespError.py
def SendCanDataMsg(chnname,id,data):
    datalen = len(data)
    resp = wizbus.wbSendCanDataMsg(bytes(chnname, encoding="utf-8"),
                                          c_uint32(id),
                                          c_char_p(data),
                                          c_uint8(datalen),
                                          c_uint8(0xc0))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSendCanDataMsg,renturn:%d" % returnResp, respErrorName)
        return respErrorName


#发送can远程帧
#参数:chnname:端口,id:can消息Id,dlc:需要获得的数据长度,useCanFd:是否使用canFd
#返回值:successful:0,fail:见RespError.py
def SendCanRemoteMsg(chnname,id,dlc,useCanFd):
    resp = wizbus.wbSendCanRemoteMsg(bytes(chnname, encoding="utf-8"),
                                          c_uint32(id),
                                          c_uint8(dlc),
                                          bool(useCanFd))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSendCanRemoteMsg,renturn:%d" % returnResp, respErrorName)
        return respErrorName


#读取一条CAN消息
#参数:chnname:端口,flag:(bit0:canfd,bit1:remote frame,bit2:txframe),
#id:can消息Id,dataptr:接收数据的数组,readDataLen:本帧接收到的数据长度,timeinfo:消息时间,errcode:错误码,maxWaitTime:最长读取时间
#返回值:successful:0,fail:见RespError.py
def RecvCanMsg(chnname,maxWaitTime):
    time.sleep(0.01)
    flag = bytes('', 'utf-8').zfill(8)  #tx:bit0 rx；bit0   0：rx,1:tx   can:0,canfd1,brs:0,nobrs:1
    id = bytes('', 'utf-8').zfill(4)
    dataptr = bytes('', 'utf-8').zfill(64)
    readDataLen = c_uint8(64)
    timeinfo = bytes('', 'utf-8').zfill(8)
    errcode = bytes('', 'utf-8').zfill(2)
    resp = wizbus.wbRecvCanMsg(bytes(chnname, encoding="utf-8"),
                                   c_char_p(flag),
                                   c_char_p(id),
                                   c_char_p(dataptr),
                                   byref(readDataLen),
                                   c_char_p(timeinfo),
                                   c_char_p(errcode),
                                   c_uint32(maxWaitTime))
    if resp == 0:
        flag = hex(int.from_bytes(flag.split(b'00')[0],byteorder='little', signed=False))
        id = hex(int.from_bytes(id.split(b'\x00')[0],byteorder='little', signed=True))
        readDataLen = int.from_bytes(readDataLen,byteorder='little', signed=True)
        dataptr = binascii.hexlify(dataptr[0:readDataLen])
        timeinfo = timeinfo.split(b'00')[0]
        Reclist = [flag,id,dataptr,readDataLen,timeinfo,errcode]
        print("Recsuccess")
        print(Reclist)
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbRecvCanMsg,renturn:%d" % returnResp, respErrorName)
        return respErrorName



#清空缓冲区所有的消息
#参数:chnname:端口
#返回值:successful:0,fail:见RespError.py
def ClearCanRecvQueue(chnname):
    resp = wizbus.wbClearCanRecvQueue(bytes(chnname, encoding="utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearCanRecvQueue,renturn:%d" % returnResp, respErrorName)
        return respErrorName


#通过注册回调函数来接收can消息
#参数:chnname:端口
#返回值: successful:0 ,fail:见RespError.py
def SetCanRecvCallBack(chnname):
    resp= wizbus.wbSetCanRecvCallBack(bytes(chnname,encoding = "utf-8"),
                                   callback_rx)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetCanRecvCallBack,renturn:%d" % returnResp, respErrorName)
        return respErrorName


#清除can回调函数
#参数:chnname:端口
#返回值: successful:0 ,fail:见RespError.py
def ClearCanRecvCallBack(chnname):
    resp = wizbus.wbClearCanRecvCallBack(bytes(chnname,encoding = "utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearCanRecvCallBack,renturn:%d" % returnResp, respErrorName)
        return respErrorName

#--------------handle---------------#

# 创建handle指针
# 参数:maxbuffer:最大缓冲区
# 返回值: successful:0 ,fail:见RespError.py
def CreatCanRecvHandle(maxbuffer):
    WB_HANDLE = c_void_p(0)
    resp = wizbus.wbCreatCanRecvHandle(byref(WB_HANDLE), c_uint16(maxbuffer))
    handle = WB_HANDLE
    return handle

# 销毁handle指针
# 参数：handle对象
# 返回值: successful:0 ,fail:见RespError.py
def DestroyCanRecvHandle(handle):
    resp = wizbus.wbDestroyCanRecvHandle(handle)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbDestroyCanRecvHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 给can指定Handle增加收听的端口
# 参数：handle：handle对象,chnname:端口名
#返回值: successful:0 ,fail:见RespError.py
def BindChnToCanHandle(handle,chnname):
    resp = wizbus.wbBindChnToCanHandle(handle,bytes(chnname,encoding = "utf-8"))
    if resp == 0:
       return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbBindChnToCanHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 移除can指定Handle收听的端口
# 参数：handle：handle对象,chnname:端口名
# 返回值: successful:0 ,fail:见RespError.py
def UnbindChnFromCanHandle(handle,chnname):
    resp = wizbus.wbUnbindChnFromCanHandle(handle,bytes(chnname,encoding = "utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbUnbindChnFromCanHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 设置can的handle的滤波
# 参数:handle:句柄对象，filter：过滤的结构体
# 返回值: successful:0 ,fail:见RespError.py
def BindFilterToCanHandle(handle,filter):
    resp = wizbus.wbBindFilterToCanHandle(handle,byref(filter))
    if resp == 0:
        return resp
        print(resp)
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbBindFilterToCanHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 删除handle的滤波
# 参数：handle:句柄对象
# 返回值: successful:0 ,fail:见RespError.py
def UnbindFilterFromCanHandle(handle):
    resp = wizbus.wbUnbindFilterFromCanHandle(handle)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbUnbindFilterFromCanHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 清除handle缓冲区当前数据
# handle:handle指针
# 返回值: successful:0 ,fail:见RespError.py
def ClearRecvQueueByCanHandle(handle):
    resp = wizbus.wbClearRecvQueueByCanHandle(handle)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearRecvQueueByCanHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 注册handle接收回调函数
# 参数：handle:句柄指针
# 返回值: successful:0 ,fail:见RespError.py
def SetRecvCallBackToCanHandle(handle):
    resp = wizbus.wbSetRecvCallBackToCanHandle(handle,callback_rx)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetRecvCallBackToCanHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 清除handle接收消息回调函数
# 参数：handle：句柄指针
# 返回值: successful:0 ,fail:见RespError.py
def ClearRecvCallBackFromCanHandle(handle):
    resp = wizbus.wbClearRecvCallBackFromCanHandle(handle)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearRecvCallBackFromCanHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 接收handle消息
# 参数：handle：句柄指针
# 返回值: successful:0 ,fail:见RespError.py
def RecvMsgByCanHandle(handle,maxWaitTime,chnname):
    flag = bytes('', 'utf-8').zfill(8)
    id = bytes('', 'utf-8').zfill(32)
    dataptr = bytes('', 'utf-8').zfill(8)
    readDataLen = bytes('', 'utf-8').zfill(8)
    timeinfo = bytes('', 'utf-8').zfill(8)
    errcode = bytes('', 'utf-8').zfill(8)
    chnnamearray =  create_unicode_buffer(chnname)
    resp = wizbus.wbRecvMsgByCanHandle(handle,c_char_p(flag),c_char_p(id),c_char_p(dataptr),
                                         c_char_p(readDataLen),c_char_p(timeinfo),c_char_p(errcode),
                                         c_uint32(maxWaitTime),byref(chnnamearray))
    if resp == 0:
        flag = int.from_bytes(flag.split(b'00')[0], byteorder='little', signed=True)
        id = hex(int.from_bytes(id.split(b'\x00')[0], byteorder='little', signed=True))
        dataptr = binascii.hexlify(dataptr)
        readDataLen = int.from_bytes(readDataLen.split(b'00')[0], byteorder='little', signed=True)
        timeinfo = binascii.hexlify(timeinfo.split(b'00')[0])
        print(flag, id, dataptr, readDataLen, timeinfo)
        return flag, id, dataptr, readDataLen, timeinfo
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearRecvCallBackFromCanHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName



# #添加CAN周期性消息
# #参数:chnname:端口,id:can消息Id, data:数据, dlc:数据长度, period:周期（毫秒）, delay:延迟 ms, option:(bit0:是否使用canfd，bit1：是否为远程帧) ,enable:是否启用canfd
# #返回值:successful:0,fail:见RespError.py
# def SetCanPeriodMessage(chnname,id,data,dlc,period,delay,option,enable):
#     resp = wizbus.wbSetCanPeriodMessage(bytes(chnname, encoding="utf-8"),
#                                         c_uint32(id),
#                                         c_char_p(data),
#                                         c_uint8(dlc),
#                                         c_uint32(period),
#                                         c_uint32(delay),
#                                         c_uint8(option),
#                                         c_uint8(enable))
#     if resp == 0:
#         pass
#     else:
#         returnResp = resp
#         respErrorName = RespError.Error(resp).name
#         print("functionerrer:wbSetCanPeriodMessage,renturn:%d" % returnResp, respErrorName)
#     return resp
#
#
# #删除一条周期性消息
# #参数:chnname:端口
# #返回值:successful:0,fail:见RespError.py
# def DelCanPeriodMessage(chnname,id):
#     resp = wizbus.wbDelCanPeriodMessage(bytes(chnname, encoding="utf-8"),
#                                         c_uint32(id))
#     if resp == 0:
#         pass
#     else:
#         returnResp = resp
#         respErrorName = RespError.Error(resp).name
#         print("functionerrer:wbDelCanPeriodMessage,renturn:%d" % returnResp, respErrorName)
#     return resp
#
#
#
# #删除所有周期性消息
# #参数:chnname:端口
# #返回值:successful:0,fail:见RespError.py
# def ClearCanPeriodMessage(chnname):
#     resp = wizbus.wbClearCanPeriodMessage(bytes(chnname, encoding="utf-8"))
#     if resp == 0:
#         pass
#     else:
#         returnResp = resp
#         respErrorName = RespError.Error(resp).name
#         print("functionerrer:wbClearCanPeriodMessage,renturn:%d" % returnResp, respErrorName)
#     return resp
#
#
# #获取所有的周期性消息的ID
# #参数:chnname:端口,idbuffer:can消息Id, bufferSize: 缓冲区
# #返回值:successful:0,fail:见RespError.py
# def GetCanPeriodMessageID(chnname):
#     idbuffer = bytes('', 'utf-8').zfill(32)
#     bufferSize = bytes('', 'utf-8').zfill(8)
#     resp = wizbus.wbGetCanPeriodMessageID(bytes(chnname, encoding="utf-8"),
#                                           c_char_p(idbuffer),
#                                           c_char_p(bufferSize))
#     if resp == 0:
#         print(idbuffer)
#     else:
#         returnResp = resp
#         respErrorName = RespError.Error(resp).name
#         print("functionerrer:wbGetCanPeriodMessageID,renturn:%d" % returnResp, respErrorName)
#     return resp
#
#


#********************************************************DoCan********************************************************#

#启用诊断功能
#参数：chnname:端口号,enable:是否开启
#返回值:successful:0,fail:见RespError.py
def EnableDoCanByChn(chnname,enable):
    resp = wizbus.wbEnableDoCanByChn(bytes(chnname, encoding="utf-8"),c_uint8(enable))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbEnableDoCanByChn,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 清除之前DoCan设定
#参数：chnname:端口号,enable:是否开启
#返回值:successful:0,fail:见RespError.py
def ClearDoCanConfig(chnname):
    resp = wizbus.wbClearDoCanConfig(bytes(chnname, encoding="utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearDoCanConfig,renturn:%d" % returnResp, respErrorName)
        return respErrorName


#是否使用canfd功能
#参数：chnname:端口号,enable:是否开启0:不启用，1 ：启用,dlc:长度，设定诊断时canfd一帧的数据长度：有效值为8、12、16、20、24、32、48、64
#返回值:successful:0,fail:见RespError.py
def EnableDoCanCanfd(chnname,enable,dlc):
    resp = wizbus.wbEnableDoCanCanfd(bytes(chnname, encoding="utf-8"),c_uint8(enable),c_uint8(dlc))
    if resp == 0 :
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbEnableDoCanCanfd,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 设定发送请求和回复的ID
# 参数：chnname:端口号,requestId:请求id,responseId:回复id
# 返回值:successful:0,fail:见RespError.py
def SetDoCanIds(chnname,requestId,responseId):
    resp = wizbus.wbSetDoCanIds(bytes(chnname, encoding="utf-8"),c_uint32(requestId),c_uint32(responseId))
    if resp == 0:
        print(requestId, responseId)
        return resp

    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetDoCanIds,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 设置发送给前端的Flow Control ID 扩展ID，不设定时使用和request 相同的ID
# 参数:chnname:端口号,fcid:Flow Control ID
# 返回值:successful:0,fail:见RespError.py
def SetDoCanReqExtId(chnname,fcid):
    resp = wizbus.wbSetDoCanReqExtId(bytes(chnname, encoding="utf-8"),c_uint32(fcid))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetDoCanReqExtId,renturn:%d" % returnResp, respErrorName)
        return respErrorName



# 设定发送请求时，每帧不足 8字节部分填充的值
# 参数:chnname:端口号,padding:填充,enable:是否填充，True：填充，False：不填充
# 返回值:successful:0,fail:见RespError.py
def SetDoCanReqPaddingData(chnname,padding,enable):
    resp = wizbus.wbSetDoCanReqPaddingData(bytes(chnname, encoding="utf-8"),c_uint8(padding),bool(enable))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetDoCanReqPaddingData,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 回复时是否添加 external id
# 参数:chnname:端口号,respon_externId:回复填充id,enable:是否开启0:不启用,1:启用
# 返回值:successful:0,fail:见RespError.py
def SetDoCanRespExtId(chnname,respon_externId,enable):
    resp = wizbus.wbSetDoCanRespExtId(bytes(chnname, encoding="utf-8"), c_uint16(respon_externId), c_uint8(enable))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetDoCanRespExtId,renturn:%d" % returnResp, respErrorName)
        return respErrorName



# 设置发送Flow control时最小间隔时间字段填充的值
# 参数：chnname:端口号，stmin：发送方发送连续帧的最小时间间隔
# 返回值：successful:0,fail:见RespError.py
def SetDoCanFlowControlSTmin(chnname,stmin):
    resp = wizbus.wbSetDoCanFlowControlSTmin(bytes(chnname, encoding="utf-8"),c_uint8(stmin))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetDoCanFlowControlSTmin,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 设置发送Flow control时，blocksize值，当 blocksize为0时，告诉对方没有流控帧了，可以无限制发送，当 blocksize为n时：（不为0） 告诉接下来发n针后再发留空帧
# 参数:chnname:端口号，blocksize：留空帧
# 返回值：successful:0,fail:见RespError.py
def SetDoCanFlowControlBlockSize(chnname,blocksize):
    resp = wizbus.wbSetDoCanFlowControlBlockSize(bytes(chnname, encoding="utf-8"), c_uint8(blocksize))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetDoCanFlowControlBlockSize,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 设置发送Flow control时，不足8字节部分填充的数据
# 参数:chnname:端口号,padding:填充的数据,enable:是否添加
# 返回值：successful:0,fail:见RespError.py
def SetDoCanFlowControlPaddingData(chnname,padding,enable):
    resp = wizbus.wbSetDoCanFlowControlPaddingData(bytes(chnname, encoding="utf-8"), c_char_p(padding),c_uint8(enable))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetDoCanFlowControlPaddingData,renturn:%d" % returnResp, respErrorName)
        return respErrorName







# isotp接收请求
# 参数：chnname:端口名,requestdata:请求数据,requestLen:请求长度,maxWaitTime:最长等待时间
# 返回值：successful:0,fail:见RespError.py
def RecvDoCanData(chnname,maxWaitTime):
    recdata = bytes('', 'utf-8').zfill(128)
    recdataLen = bytes('', 'utf-8').zfill(1)
    resp = wizbus.wbRecvDoCanData(bytes(chnname, encoding="utf-8"),c_char_p(recdata),c_char_p(recdataLen),c_uint16(maxWaitTime))
    if resp == 0:
        data = recdata
        data = binascii.hexlify(data.split(b'000000')[0])
        recdataLen = int.from_bytes(recdataLen, byteorder='little', signed=True)
        print(data,recdataLen,"rec")
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbRecvDoCanData,renturn:%d" % returnResp, respErrorName)
        return respErrorName




# isotp发送回复
# 参数：chnname:端口名respone:回复,responseLen:回复长度，bit0：当使用canfd时是否使用brs
# 返回值：successful:0,fail:见RespError.py
def SendDoCanData(chnname,docandata,option):
    datalen=len(docandata)
    resp = wizbus.wbSendDoCanData(bytes(chnname, encoding="utf-8"),c_char_p(docandata),c_uint16(datalen),c_uint8(option))
    if resp == 0:
        #print(docandata,datalen)
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSendDoCanData,renturn:%d" % returnResp, respErrorName)
        return respErrorName

#********************************************************Lin********************************************************#

# 获取总线上所有LIN端口
# 参数：无
# 返回值：successful:0,fail:见RespError.py
def GetAvaliableLinChns():
    lininfo=bytes('', 'utf-8').zfill(128)
    length = 128
    resp = wizbus.wbGetAvaliableLinChns(c_char_p(lininfo),
                                        length)
    if resp == 0:
        #print("lininfo",lininfo)
        print("LIN设备列表如下:")
        lininfo = lininfo.split(b'\x00')[0]
        linstr = lininfo.decode(("utf-8"))
        linstr = linstr.split(",")
        for i in linstr:
            print(i)
        return linstr
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetAvaliableLinChns,renturn:%d" % returnResp, respErrorName)
    return resp


# 打开lin的通道
# 参数：chnname:通道名称,buffersize:最大缓冲区
# 返回值：successful：0,fail:见RespError.py
def OpenLinChn(chnname,buffersize):
    resp = wizbus.wbOpenLinChn(bytes(chnname,encoding="utf-8"),c_uint16(buffersize))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbOpenLinChn,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 设定是否可以通过端口名接收LIN数据
# 参数:chnname:通道名，value:是否接收
# 返回值:successful:0，fail:见RespError.py
def EnableRecvByLinChn(chnname,value):
    resp = wizbus.wbEnableRecvByLinChn(bytes(chnname,encoding = "utf-8"),c_uint8(value))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbEnableRecvByLinChn,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 关闭lin通道
# 参数：chnname:通道名称
# 返回值：successful：0,fail:见RespError.py
def CloseLinChn(chnname):
    resp = wizbus.wbCloseLinChn(bytes(chnname,encoding="utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbOpenLinChn,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 设置lin的波特率
# 参数：chnname：通道名称，rate：波特率
# 返回值：successful：0，fail:见RespError.py
def SetLinBaudrate(chnname,rate):
    resp = wizbus.wbSetLinBaudrate(bytes(chnname,encoding = "utf-8"),
                                   c_uint16(rate))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetLinBaudrate,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 获取lin波特率
# 参数：chnname：通道名称
# 返回值：successful：rate，fail:见RespError.py
def GetLinBaudrate(chnname):
    rate = bytes('','utf-8').zfill(2)
    resp = wizbus.wbGetLinBaudrate(bytes(chnname,encoding = "utf-8"),c_char_p(rate))
    if resp == 0:
        rate= int.from_bytes(rate, byteorder='little', signed=True)
        print(rate)
        return rate
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetLinBaudrate,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 设置lin的版本
# 参数:chnname:通道名，version:版本号0：lin1.3 1:lin2.0
# 返回值：successful：0，fail:见RespError.py
def SetLinVersion(chnname,version):
    resp = wizbus.wbSetLinVersion(bytes(chnname,encoding = "utf-8"),c_uint8(version))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetLinVersion,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 获取lin版本号
# 参数:chnname:通道名
# 返回值：successful：version，fail:见RespError.py
def GetLinVersion(chnname):
    version = bytes("","utf-8").zfill(1)
    resp = wizbus.wbGetLinVersion(bytes(chnname, encoding="utf-8"),c_char_p(version))
    if resp == 0:
        print(version)
        return version
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetLinVersion,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 发送lin头（id中不包括pid）
# 参数：chnname：通道名， id;id
# 返回值：successful：0，fail:见RespError.py
def LinMasterSendHead(chnname,id):
    resp = wizbus.wbLinMasterSendHead(bytes(chnname,encoding = "utf-8"),c_uint8(id))
    if resp == 0:
        print(resp)
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbLinMasterSendHead,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# Master 发送Lin头和数据
# 参数：chnname：通道名,id:linid,data:数据，length:data长度，autoCheckSum：是否需要下位机计算校验
# 返回值：successful：0，fail:见RespError.py
def LinMasterSendHeadWithData(chnname,id,data,autoCheckSum):
    length = len(data)
    resp = wizbus.LinMasterSendHeadWithData(bytes(chnname,encoding="utf-8"),c_uint8(id),
                                        c_char_p(data),c_uint8(length),c_uint8(autoCheckSum))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbLinMasterSendHeadWithData,renturn:%d" % returnResp, respErrorName)
        return respErrorName



#添加一条LinSalve消息,添加消息默认为不使能
#参数:chnname:通道名称,id:linid,data:lin data ,length:data长度,autoCheckSum:是否需要下位机配置,saveFlag:指示符是在操作静态消息（可保存消息）还是动态消息。
#返回值:successful:0,fail:见RespError.py
def SetLinSlaveData(chnname,id,data,autoCheckSum,saveFlag):
    length = len(data)
    resp = wizbus.wbSetLinSlaveData(bytes(chnname,encoding = "utf-8"),
                                    c_uint8(id),c_char_p(data),c_uint8(length),c_uint8(autoCheckSum),
                                    c_uint8(saveFlag))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetLinSlaveData,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 使能Slave消息
# 参数：chnname:通道名， id：id，enable：使能,saveFlag:指示符是在操作静态消息（可保存消息）还是动态消息。
# 返回值：successful：0，fail:见RespError.py
def EnableLinSlaveData(chnname,id,enable,saveFlag):
    resp = wizbus.wbEnableLinSlaveData(bytes(chnname,encoding = "utf-8"),
                                       c_uint8(id),c_uint8(enable),c_uint8(saveFlag))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbEnableLinSlaveData,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 删除salve消息
# 参数：chnname:通道名,id：id,saveFlag:指示符是在操作静态消息（可保存消息）还是动态消息。
# 返回值：successful：0，fail:见RespError.py
def ClearLinSlaveData(chnname,id):
    resp = wizbus.wbClearLinSlaveData(bytes(chnname,encoding = "utf-8"),
                                       c_uint8(id))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearLinSlaveData,renturn:%d" % returnResp, respErrorName)
        return respErrorName



# 获取已经配置的salveid
# 参数：chnname:通道名， ids：id们，idNum：id数量,saveFlag:指示符是在操作静态消息（可保存消息）还是动态消息。
# 返回值：successful：ids,idNum，fail:见RespError.py
def GetSlaveIds(chnname,saveFlag):
    ids = bytes("","utf-8").zfill(16)
    idNum = bytes("","utf-8").zfill(1)
    resp = wizbus.wbGetSlaveIds(bytes(chnname,encoding = "utf-8"),
                                c_char_p(ids),c_char_p(idNum),c_uint8(saveFlag))
    if resp == 0:
        idNum = int.from_bytes(idNum, byteorder='little', signed=True)
        id_all = []
        ids_str = str(binascii.hexlify(ids))
        ids_get = ids_str[2:-1]
        print(ids_get)
        for i in range(1,idNum*2+1):
            if i%2 == 0:
                id_all.append(ids_get[i-2:i])
        print(id_all)
        return id_all,idNum
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetSlaveIds,renturn:%d" % returnResp, respErrorName)
        return respErrorName




# 根据ID获取已配置slave消息的具体参数(:-15 DEVICE_EXEC_COMMAND_ERROR)
# 参数：chnname:通道名，id：id，enable：使能，autoCheckSum：是否需要下位机计算校验，data：数据，datalen：数据长度,saveFlag:指示符是在操作静态消息（可保存消息）还是动态消息。
# 返回值：successful：enable，autoCheckSum，data，datalen,fail:见RespError.py
def GetSlaveDataById(chnname,id,saveFlag):
    enable = bytes("","utf-8").zfill(1)
    autoCheckSum = bytes("","utf-8").zfill(1)
    data = bytes("","utf-8").zfill(1)
    datalen = bytes("","utf-8").zfill(1)
    resp = wizbus.wbGetSlaveDataById(bytes(chnname,encoding = "utf-8"),
                                         c_uint8(id),
                                         c_char_p(enable),
                                         c_char_p(autoCheckSum),
                                         c_char_p(data),
                                         c_char_p(datalen),
                                         c_uint8(saveFlag)
                                         )
    if resp == 0:
        print(id,enable,autoCheckSum,data,datalen)
        return enable,autoCheckSum,data,datalen
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetSlaveDataById,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 设定lin消息接收滤波
# 参数：chnname：通道名，filter:过滤结构体
# 返回值：successful:0,fail:见RespError.py
def SetLinRecvFilter(chnname,filter):
    resp = wizbus.wbSetLinRecvFilter(bytes(chnname,encoding = "utf-8"),byref(filter))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetLinRecvFilter,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 清除LIN消息接收滤波
# 参数：chnname：通道名
# 返回值：successful:0,fail:见RespError.py
def ClearLinRecvFilter(chnname):
    resp = wizbus.wbClearLinRecvFilter(bytes(chnname,encoding = "utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetLinRecvFilter,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 清空Lin接收消息缓冲区
# 参数：chnname：通道名
# 返回值：successful:0,fail:见RespError.py
def ClearLinRecvQueue(chnname):
    resp = wizbus.wbClearLinRecvQueue(bytes(chnname,encoding = "utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearLinRecvQueue,renturn:%d" % returnResp, respErrorName)
        return respErrorName





# 读取lin消息
# 参数：chnname：通道
# 返回值：successful:0,fail:见RespError.py,maxWaitTime:最长等待时间
def RecvLinMsg(chnname,maxWaitTime):
    time.sleep(0.1)
    flag = bytes("","utf-8").zfill(1)
    id = bytes("","utf-8").zfill(1)
    data = bytes("","utf-8").zfill(8)
    recleng = bytes("","utf-8").zfill(1)
    timestamp = bytes("","utf-8").zfill(8)
    errorcode = bytes("","utf-8").zfill(2)
    checksum = bytes("","utf-8").zfill(1)
    resp = wizbus.wbRecvLinMsg(bytes(chnname,encoding = "utf-8"),
                                   c_char_p(flag),c_char_p(id),c_char_p(data),c_char_p(recleng),
                                   c_char_p(checksum),c_char_p(timestamp),c_char_p(errorcode),
                                   c_uint32(maxWaitTime))
    if resp == 0:
        reclist = []
        flag = int.from_bytes(flag.split(b'00')[0],byteorder='little', signed=True)
        id = hex(int.from_bytes(id,byteorder='little', signed=True))
        recleng = int.from_bytes(recleng.split(b'00')[0], byteorder='little', signed=True)
        data = binascii.hexlify(data[0:recleng])
        timestamp = binascii.hexlify(timestamp.split(b'00')[0])
        errorcode = hex(int.from_bytes(errorcode,byteorder='little', signed=True))
        print(flag,id,data,recleng,timestamp,errorcode)
        reclist.append(flag,id,data,recleng,timestamp,errorcode)
        return reclist

    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbRecvLinMessage,renturn:%d" % returnResp, respErrorName)
        return respErrorName



# //注册接收Lin消息的回调函数
# WB_SHARED_EXPORT int wbSetLinRecvCallBack(const wb_uint8_t *chnName,LinRecvCallBack);
# WB_SHARED_EXPORT int wbClearLinRecvCallBack(const wb_uint8_t *chnName);


# 注册接收Lin消息的回调函数(-1 PORT_NOT_MATCH_PROTOCOL)
# 参数：chnname：通道名
# 返回值：successful:0,fail:见RespError.py,maxWaitTime:最长等待时间
# typedef void (*LinRecvCallBack)(
#                             wb_uint8_t /*是否为发送的消息标志*/,
#                             wb_uint8_t /*id*/,
#                             wb_uint8_t /*数据长度*/,
#                             wb_uint8_t* /*数据指针*/,
#                             wb_uint64_t,/*消息时间*/
#                             wb_uint16_t,/*错误码*/
#                             wb_int8_t*  /*端口名*/
#                             );//can读取回调函数原型
lincallbackmes  = CFUNCTYPE(None,c_uint8,c_uint8,c_uint8,POINTER(c_uint8),c_uint64,c_uint16,POINTER(c_uint8))
def linmessage(para1,para2,para3,para4,para5,para6,para7):
    flag = para1
    id = para2
    datalen = para3
    data = para4
    timestamp = para5
    errorcode = para6
    chnname = para7
    reclist = []
    reclist.append(flag,id,datalen,data,timestamp,errorcode,chnname)
    return flag,id,datalen,data,timestamp,errorcode,chnname

LinRecvCallBack = lincallbackmes(linmessage)
def SetLinRecvCallBack(chnname):
    resp = wizbus.wbSetLinRecvCallBack(bytes(chnname,encoding = "utf-8"),
                                       LinRecvCallBack)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetLinRecvCallBack,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 清除接收Lin消息的回调函数
# 参数：chnname:通道名
# 返回值：successful:0,fail:见RespError.py,maxWaitTime:最长等待时间
def ClearLinRecvCallBack(chnname):
    resp = wizbus.wbClearLinRecvCallBack(bytes(chnname,encoding = "utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearCanRecvCallBack,renturn:%d" % returnResp, respErrorName)
        return respErrorName



#-----------------------------handle------------------------------#
# 创建一个handle读取lin消息
# 参数：buffersize:最大缓冲区
# 返回值: successful:0 ,fail:见RespError.py
def CreateLinRecvHandle(maxbuffer):
    WB_HANDLE = c_void_p(0)
    resp = wizbus.wbCreateLinRecvHandle(byref(WB_HANDLE), c_uint16(maxbuffer))
    handle = WB_HANDLE
    return handle


# 销毁handle指针
# 参数：handle对象
# 返回值: successful:0 ,fail:见RespError.py
def DestroyLinRecvHandle(handle):
    resp = wizbus.wbDestroyLinRecvHandle(handle)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbDestroyLinRecvHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName



# 给LIN指定Handle增加收听的端口
# 参数：handle：handle对象,chnname:端口名
#返回值: successful:0 ,fail:见RespError.py
def BindChnToLinHandle(handle,chnname):
    resp = wizbus.wbBindChnToLinHandle(handle,bytes(chnname,encoding = "utf-8"))
    if resp == 0:
       return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbBindChnToLinHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 移除LIN指定Handle收听的端口
# 参数：handle：handle对象,chnname:端口名
# 返回值: successful:0 ,fail:见RespError.py
def UnbindChnFromLinHandle(handle,chnname):
    resp = wizbus.wbUnbindChnFromLinHandle(handle,bytes(chnname,encoding = "utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbUnbindChnFromLinHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 设置LIN的handle的滤波
# 参数:handle:句柄对象，filter：过滤的结构体
# 返回值: successful:0 ,fail:见RespError.py
def BindFilterToLinHandle(handle,filter):
    resp = wizbus.wbBindFilterToLinHandle(handle,byref(filter))
    if resp == 0:
        return resp
        print(resp)
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbBindFilterToLinHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 删除handle的滤波
# 参数：handle:句柄对象
# 返回值: successful:0 ,fail:见RespError.py
def UnbindFilterFromLinHandle(handle):
    resp = wizbus.wbUnbindFilterFromLinHandle(handle)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbUnbindFilterFromLinHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 清除handle缓冲区当前数据
# handle:handle指针
# 返回值: successful:0 ,fail:见RespError.py
def ClearRecvQueueByLinHandle(handle):
    resp = wizbus.wbClearRecvQueueByLinHandle(handle)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearRecvQueueByLinHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 注册handle接收回调函数
# 参数：handle:句柄指针
# 返回值: successful:0 ,fail:见RespError.py
def SetRecvCallBackToLinHandle(handle):
    resp = wizbus.wbSetRecvCallBackToLinHandle(handle,LinRecvCallBack)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetRecvCallBackToLinHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 清除handle接收消息回调函数
# 参数：handle：句柄指针
# 返回值: successful:0 ,fail:见RespError.py
def ClearRecvCallBackFromLinHandle(handle):
    resp = wizbus.wbClearRecvCallBackFromLinHandle(handle)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearRecvCallBackFromLinHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName



# 接收handle消息
# 参数：handle：句柄指针,maxWaitTime:最长等待时间,chnname:端口名
# 返回值: successful:0 ,fail:见RespError.py
def RecvMsgByLinHandle(handle,maxWaitTime):
    time.sleep(0.01)
    flag = bytes('', 'utf-8').zfill(8)
    id = bytes('', 'utf-8').zfill(1)
    dataptr = bytes('', 'utf-8').zfill(8)
    readDataLen = bytes('', 'utf-8').zfill(8)
    checksum = bytes('', 'utf-8').zfill(8)
    timeinfo = bytes('', 'utf-8').zfill(8)
    errcode = bytes('', 'utf-8').zfill(2)
    array = bytes('','utf-8').zfill(20)
    resp = wizbus.wbRecvMsgByLinHandle(handle,c_char_p(flag),c_char_p(id),c_char_p(dataptr),
                                         c_char_p(readDataLen),c_char_p(checksum),c_char_p(timeinfo),c_char_p(errcode),
                                         c_uint32(maxWaitTime),c_char_p(array))
    if resp == 0:
        reclist = []
        flag = int.from_bytes(flag.split(b'00')[0], byteorder='little', signed=True)
        id = hex(int.from_bytes(id, byteorder='little', signed=True))
        dataptr = binascii.hexlify(dataptr)
        readDataLen = int.from_bytes(readDataLen.split(b'00')[0], byteorder='little', signed=True)
        timeinfo = binascii.hexlify(timeinfo.split(b'00')[0])
        errcode =binascii.hexlify(errcode)
        print(flag, id, dataptr, readDataLen, timeinfo,errcode)
        reclist.append(flag)
        reclist.append(id)
        reclist.append(dataptr)
        reclist.append(readDataLen)
        reclist.append(timeinfo)
        reclist.append(errcode)
        return reclist
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbRecvMessageByLinHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName



#********************************************************DoLin********************************************************#


# 启用下位机DoLin功能
# 参数：chnname:通道名， enable：使能
# 返回值: successful:0 ,fail:见RespError.py
def EnableDoLin(chnname,enable):
    resp = wizbus.wbEnableDoLin(bytes(chnname,encoding = "utf-8"),c_uint8(enable))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbEnableDoLin,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 设置下位机工作模式
# 参数：chnname:通道名，mode：模式
# 返回值：successful：0，fail:见RespError.py
def SetDoLinMode(chnname,mode):
    resp = wizbus.wbSetDoLinMode(bytes(chnname,encoding = "utf-8"),c_uint8(mode))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetDoLinMode,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 设定在数据不满时的padding数据
# 参数：chnname：通道名，enable：使能，padding：填充数据
# 返回值：successful：0，fail:见RespError.py
def SetDoLinPadding(chnname,enable,padding):
    resp = wizbus.wbSetDoLinPadding(bytes(chnname,encoding = "utf-8"),c_uint8(enable),c_uint8(padding))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetDoLinPadding,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 设定St Min值
# 参数：chnname：通道名，stValue:StMin数值
# 返回值：successful：0，fail:见RespError.py
def SetDoLinStMin(chnname,stValue):
    resp = wizbus.wbSetDoLinStMin(bytes(chnname,encoding = "utf-8"),c_uint8(stValue))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetDoLinStMin,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# master发送nad
# 参数：chnname：通道名，nadValue:nadvalue
# 返回值：successful：0，fail:见RespError.py
def SetDoLinMasterNad(chnname,nadValue):
    resp = wizbus.wbSetDoLinMasterNad(bytes(chnname,encoding = "utf-8"),c_uint8(nadValue))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetDoLinMasterNad,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 工作在 slave时设定下位机 nad
# 参数：chnname：通道名，nadValue:nadvalue
# 返回值：successful：0，fail:见RespError.py
def SetDoLinSlaveNad(chnname,nadValue):
    resp = wizbus.wbSetDoLinSlaveNad(bytes(chnname,encoding = "utf-8"),c_uint8(nadValue))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetDoLinMasterNad,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 发送DoLin data
# 参数:chnname:通道名，data：数据，datalen:数据长度
# 返回值：successful：0，fail:见RespError.py
def SendDoLinData(chnname,data,dataleng):
    resp = wizbus.wbSendDoLinData(bytes(chnname,encoding = "utf-8"),c_char_p(data),c_uint16(dataleng),1000)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSendDoLinData,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 接收DoLin消息
# 参数:chnname:通道名，maxWaitTime:最长等待时间
# 返回值:successful:linId,nad,recBuffer,leng,fail:见RespError.py
def RecvDoLinData(chnname,maxWaitTime):
    linId = bytes('', 'utf-8').zfill(1)
    nad = bytes('', 'utf-8').zfill(1)
    recBuffer = bytes('', 'utf-8').zfill(16)
    leng = c_uint16(8)
    resp = wizbus.wbRecvDoLinData(bytes(chnname,encoding = "utf-8"),
                                  c_char_p(linId),c_char_p(nad),c_char_p(recBuffer),
                                  byref(leng),c_uint16(maxWaitTime))
    if resp == 0:
        linId = binascii.hexlify(linId)
        leng = int.from_bytes(leng,byteorder='little', signed=True)
        recBuffer = binascii.hexlify(recBuffer[0:leng])
        print(linId,nad,recBuffer,leng)
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbRecvDoLinData,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 设置接受lin诊断数据的回调函数
# 参数:chnname:通道名
# 返回值：successful：0，fail:见RespError.py
dolinrecfun = CFUNCTYPE(None,c_uint8,c_uint8,POINTER(c_uint8),c_uint16)
def dolincallback(a,b,c,d):
    linid = a
    nad = b
    data = c
    datalen = d
    return linid,nad,data,datalen
callback_lin = dolinrecfun(dolincallback)

def SetRecvDoLinDataCallBack(chnname):
    resp = wizbus.wbSetRecvDoLinDataCallBack(bytes(chnname,encoding = "utf-8"),callback_lin)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSendDoLinData,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 清除设置的lin回调函数
# 参数:chnname:通道名
# 返回值：successful：0，fail:见RespError.py
def ClearRecvDoLinDataCallBack(chnname):
    resp = wizbus.wbClearRecvDoLinDataCallBack(bytes(chnname,encoding = "utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearRecvDoLinDataCallBack,renturn:%d" % returnResp, respErrorName)
        return respErrorName
#******************************************************frfibex******************************************************#

# 导入 fibex
# 参数：chnname:通道名，fibexPath:fibex的路径
# 返回值：successful：0，,no files found:-1
def LoadFibexFile(chnname,fibexPath):
    resp = wizbus.wbLoadFibexFile(bytes(chnname,encoding = "utf-8"),
                                  c_char_p(bytes(fibexPath, encoding='utf-8')))
    if resp == 0:
        return resp
    elif resp == -1:
        print("no files found")
        return  resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbLoadFibexFile,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 取消导入Fibex
# 参数：chnname:通道名
# 返回值：successful：0 ,no files found:-1
def UnLoadFibexFile(chnname):
    resp = wizbus.wbUnloadFibexFile(bytes(chnname,encoding = "utf-8"))
    if resp == 0:
        return resp
    elif resp == -1:
        print("no files found")
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbUnloadFibexFile,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 获取fibex数据库中ecu节点的信息
# 参数：chnname：通道名， ecuname：节点名称，length：长度
# 返回值：successful：0 ,未载入数据库:-1，-2：xml数据库错误，-3：ecu节点名错误
def GetFibexEcuList(chnname):
    ecuname=bytes('', 'utf-8').zfill(128)
    length = 128
    resp = wizbus.wbGetFibexEcuList(bytes(chnname,encoding = "utf-8"),c_char_p(ecuname)
                                        ,length)
    if resp == 0:
        print("ecu节点列表如下:")
        ecuname = ecuname.split(b'\x00')[0]
        eculist = ecuname.decode(("utf-8"))
        eculist = eculist.split(",")
        for i in eculist:
            print(i)
        return eculist
    elif resp == -1:
        print("未载入数据库")
        return resp
    elif resp == -2:
        print("xml数据库错误")
        return resp
    elif resp == -3:
        print("ecu节点名错误")
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetFibexEcuList,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 把数据库中节点配置信息导出到文件
# 参数：chnname:通道名称，ecuname:节点名称，filePath:文件路径
# 返回值：successful：0 ,未载入数据库:-1，-2：xml数据库错误，-3：ecu节点名错误
def ExportEcuParaToFile(chnname,ecuname,filePath):
    resp = wizbus.wbExportEcuParaToFile(bytes(chnname,encoding = "utf-8"),
                                        bytes(ecuname, encoding='utf-8'),
                                        c_char_p(bytes(filePath, encoding='utf-8')))

    if resp == 0:
        print("success")
        return resp
    elif resp == -1:
        print("未载入数据库")
        return resp
    elif resp == -2:
        print("xml数据库错误")
        return resp
    elif resp == -3:
        print("ecu节点名错误")
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbExportEcuParaToFile,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 把数据库中节点配置信息导入到文件
# 参数：chnname:通道名称，filePath:文件路径
# 返回值：successful：0 ,未载入数据库:-1，-2：xml数据库错误，-3：ecu节点名错误
def ImportEcuParaFromFile(chnname,filePath):
    resp = wizbus.wbImportEcuParaFromFile(bytes(chnname,encoding = "utf-8"),
            c_char_p(bytes(filePath, encoding='utf-8')))
    if resp == 0:
        print("success")
        return resp
    elif resp == -1:
        print("未载入数据库")
        return resp
    elif resp == -2:
        print("xml数据库错误")
        return resp
    elif resp == -3:
        print("ecu节点名错误")
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbImportEcuParaFromFile,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 配置wizbus flexray 通讯参数
# 参数：chnname:通道名称，ecuname:数据库中节点的名字，tosalve:是否配置到从机
# 返回值：successful：0 ，-1：未载入数据库，-2：分配数组空间过短
def SetFrProtocolPara(chnname,ecuname,toSalve):
    resp = wizbus.wbSetFrProtocolPara(bytes(chnname,encoding = "utf-8"),
                                      bytes(ecuname,encoding = "utf-8"),
                                      c_uint8(toSalve))
    if resp == 0:
        return resp
    elif resp == -1:
        print("未载入数据库")
        return resp
    elif resp == -2:
        print("分配数组空间过短")
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetFrProtocolPara,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 改变Flexray rawvalue信号值
# 参数: chnname:通道名称  frameName:消息名 signalName:信号名 rawValue:原始值
# 返回值：successful：0 ，-1：未载入数据库，-2：分配数组空间过短
def ChangeFrSignalRawValue(chnname, frameName: str, signalName: str, rawvalue):
    resp = wizbus.wbChangeFrSignalRawValue(bytes(chnname,encoding = "utf-8"),bytes(frameName, encoding='utf-8'),
                                                  bytes(signalName, encoding='utf-8'),
                                                  rawvalue)
    if resp == 0:
        return resp
    elif resp == -1:
        print("未载入数据库")
        return resp
    elif resp == -2:
        print("分配数组空间过短")
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbChangeFrSignalRawValue,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 改变Flexray phyvalue信号值
# 参数: chnname:设备通道  frameName:消息名 signalName:信号名 phyValue:信号物理值
# 返回值：successful：0 ，-1：未载入数据库，-2：分配数组空间过短
def ChangeFrSignalPhyValue(chnname, frameName: str, signalName: str, phyvalue):
    resp =  wizbus.wbChangeFrSignalPhyValue(bytes(chnname,encoding = "utf-8"), bytes(frameName, encoding='utf-8'),
                                                  bytes(signalName, encoding='utf-8'),
                                                  c_double(phyvalue))  # 注意改值一定是c_double类型
    if resp == 0:
        return resp
    elif resp == -1:
        print("未载入数据库")
        return resp
    elif resp == -2:
        print("分配数组空间过短")
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbChangeFrSignalPhyValue,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 把一帧数据配置到下位机，下位机将开始发送此帧数据
# 参数：chnname:设备通道  frameName:消息名
# 返回值：successful：0 ，-1：未载入数据库，-2：分配数组空间过短
def StartSendFrFrame(chnname,frameName):
    resp = wizbus.wbStartSendFrFrame(bytes(chnname,encoding = "utf-8"), bytes(frameName, encoding='utf-8'),)
    if resp == 0:
        return resp
    elif resp == -1:
        print("未载入数据库")
        return resp
    elif resp == -2:
        print("分配数组空间过短")
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbStartSendFrFrame,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 从下位机中删除此帧，下位机停止发送此帧数据
# 参数；chnname:设备通道  frameName:消息名
# 返回值：successful：0 ，-1：未载入数据库，-2：分配数组空间过短
def StopSendFrFrame(chnname,frameName):
    resp = wizbus.wbStopSendFrFrame(bytes(chnname,encoding = "utf-8"), bytes(frameName, encoding='utf-8'),)
    if resp == 0:
        return resp
    elif resp == -1:
        print("未载入数据库")
        return resp
    elif resp == -2:
        print("分配数组空间过短")
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbStopSendFrFrame,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 保存一帧数据到下位机，下位机会在上电时自动发送
# 参数；chnname:设备通道  frameName:消息名
# 返回值：successful：0 ，-1：未载入数据库，-2：分配数组空间过短
def SaveFrFrameToDevice(chnname,frameName):
    resp = wizbus.wbSaveFrFrameToDevice(bytes(chnname,encoding = "utf-8"), bytes(frameName, encoding='utf-8'),)
    if resp == 0:
        return resp
    elif resp == -1:
        print("未载入数据库")
        return resp
    elif resp == -2:
        print("分配数组空间过短")
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSaveFrFrameToDevice,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 从下位机中删除已经保存的一帧数据
# 参数；chnname:设备通道  frameName:消息名
# 返回值：successful：0 ，-1：未载入数据库，-2：分配数组空间过短
def DelFrFrameFromDevice(chnname,frameName):
    resp = wizbus.wbDelFrFrameFromDevice(bytes(chnname, encoding="utf-8"), bytes(frameName, encoding='utf-8'), )
    if resp == 0:
        return resp
    elif resp == -1:
        print("未载入数据库")
        return resp
    elif resp == -2:
        print("分配数组空间过短")
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbDelFrFrameFromDevice,renturn:%d" % returnResp, respErrorName)
        return respErrorName



# 读取一个信号的raw值
# 参数: chnname:设备通道  frameName:消息名 signalName:信号名 rawValue:信号物理值
# 返回值：successful：0 ，-1：未载入数据库，-2：分配数组空间过短
def GetFrSignalRawValue(chnname,frameName,signalName):
    rawvalue = c_uint64(0)
    resp = wizbus.wbGetFrSignalRawValue(bytes(chnname,encoding = "utf-8"),bytes(frameName, encoding='utf-8'),
                                                  bytes(signalName, encoding='utf-8'),byref(rawvalue))
    if resp == 0:
        return rawvalue
    elif resp == -1:
        print("未载入数据库")
        return resp
    elif resp == -2:
        print("分配数组空间过短")
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetFrSignalRawValue,renturn:%d" % returnResp, respErrorName)
        return respErrorName



# 读取一个信号的phy值
# 参数: chnname:设备通道  frameName:消息名 signalName:信号名 phyValue:信号物理值
# 返回值：successful：0 ，-1：未载入数据库，-2：分配数组空间过短
def GetFrSignalPhyValue(chnname,frameName,signalName):
    phyValue = c_double(0)
    resp = wizbus.wbGetFrSignalPhyValue(bytes(chnname,encoding = "utf-8"),bytes(frameName, encoding='utf-8'),
                                                  bytes(signalName, encoding='utf-8'),byref(phyValue))
    if resp == 0:
        return phyValue
    elif resp == -1:
        print("未载入数据库")
        return resp
    elif resp == -2:
        print("分配数组空间过短")
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetFrSignalPhyValue,renturn:%d" % returnResp, respErrorName)
        return respErrorName



# 获取Fibex中所有消息名列表
# 参数：chnname:通道名称
# 返回值：successful：0 ，-1：未载入数据库，-2：分配数组空间过短
def GetAllFrFrameNames(chnname):
    msgsList = ((c_char * 120) * 1000)()
    length = c_int(1000)
    resp = wizbus.wbGetAllFrFrameNames(bytes(chnname,encoding = "utf-8"),msgsList,byref(length))
    msgNameList = []
    if resp == 0:
        for i in range(length.value):
            msgNameList.append(msgsList[i].value)
        return msgNameList
    elif resp == -1:
        print("未载入数据库")
        return resp
    elif resp == -2:
        print("分配数组空间过短")
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetAllFrFrameNames,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 获取Fibex中所有信号名列表
# 参数：chnname：通道名称
# 返回值：successful：0 ，-1：未载入数据库，-2：分配数组空间过短
def GetAllFrSignalNames(chnname):
    sigsList = ((c_char * 120) * 15000)()
    length = c_int(15000)
    resp = wizbus.wbGetAllFrSignalNames(bytes(chnname,encoding = "utf-8"),sigsList, byref(length))
    sigNameList = []
    print(length.value)
    if resp == 0:
        for i in range(length.value):
            sigNameList.append(sigsList[i].value)
        return sigNameList
    elif resp == -1:
        print("未载入数据库")
        return resp
    elif resp == -2:
        print("分配数组空间过短")
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetAllFrSignalNames,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 获取指定消息的信号名列表
# 参数: chnname:通道名称，msgName:消息名
# 返回值：successful：0 ，-1：未载入数据库，-2：分配数组空间过短
def GetFrSignalsInFrame(chnname,msgName: str):
    sigsList = ((c_char * 120) * 15000)()
    length = c_int(15000)
    resp = wizbus.wbGetFrSignalsInFrame(bytes(chnname,encoding = "utf-8"),
                                        bytes(msgName, encoding='utf-8'),sigsList,byref(length))
    print(resp)
    sigNameList = []
    print(length.value)
    if resp == 0:
        for i in range(length.value):
            sigNameList.append(sigsList[i].value)
        return sigNameList
    elif resp == -1:
        print("未载入数据库")
        return resp
    elif resp == -2:
        print("分配数组空间过短")
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetFrSignalsInFrame,renturn:%d" % returnResp, respErrorName)
        return respErrorName



# 获取Flexray的信号对象
# 参数: chnname:通道名称,sigName: 信号名
# 返回值: 信号对象,spxl_fr_signal_Info, 定义在spxlib_struct.py中
def GetFrSignalInfo(chnname,sigName: str):
    signalInfo_S = spxl_fr_signal_Info_Struct()
    resp = wizbus.wbGetFrSignalInfo(bytes(chnname,encoding = "utf-8"),bytes(sigName, encoding='utf-8'), byref(signalInfo_S))
    if resp == 0:
        valueRange = []
        for i in range(signalInfo_S.valueRangeNum):
            valueRange.append(signalInfo_S.valueRange[i].value)
        receivers = []
        for i in range(signalInfo_S.receiversNum):
            receivers.append(signalInfo_S.receivers[i].value)
        signalInfo_S = spxl_fr_signal_Info(signalInfo_S.name, signalInfo_S.description, signalInfo_S.defaultValue, valueRange,
                                         signalInfo_S.minPhyValue, signalInfo_S.maxPhyValue, signalInfo_S.unit,
                                         signalInfo_S.factor, signalInfo_S.offset, signalInfo_S.transmitter, receivers)
        return signalInfo_S
    elif resp == -1:
        print("未载入数据库")
        return resp
    elif resp == -2:
        print("分配数组空间过短")
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetFrSignalInfo,renturn:%d" % returnResp, respErrorName)
        return respErrorName



# 获取Flexray的消息对象
# 参数: chnname:通道名称,msgName: 消息名
# 返回值: 消息对象.
def GetFrFrameInfo(chnname,msgName: str):
    msgInfo_S = spxl_fr_msg_Info_Struct()
    resp = wizbus.wbGetFrFrameInfo(bytes(chnname,encoding = "utf-8"),bytes(msgName, encoding='utf-8'), byref(msgInfo_S))
    if resp == 0:
        signalList = []
        for i in range(msgInfo_S.signalsNum):
            valueRange = []
            for j in range(msgInfo_S.signalsList[i].valueRangeNum):
                valueRange.append(msgInfo_S.signalsList[i].valueRange[j].value)
            receivers = []
            for j in range(msgInfo_S.signalsList[i].receiversNum):
                receivers.append(msgInfo_S.signalsList[i].receivers[j].value)
            signalInfo = spxl_fr_signal_Info(msgInfo_S.signalsList[i].name, msgInfo_S.signalsList[i].description,
                                             msgInfo_S.signalsList[i].defaultValue,
                                             valueRange, msgInfo_S.signalsList[i].minPhyValue,
                                             msgInfo_S.signalsList[i].maxPhyValue, msgInfo_S.signalsList[i].unit,
                                             msgInfo_S.signalsList[i].factor, msgInfo_S.signalsList[i].offset,
                                             msgInfo_S.signalsList[i].transmitter, receivers)
            signalList.append(signalInfo)
        msgReceivers = []
        for i in range(msgInfo_S.receiversNum):
            msgReceivers.append(msgInfo_S.receivers[i].value)
        msgInfo = spxl_fr_msg_Info(msgInfo_S.slotId, msgInfo_S.baseCycle, msgInfo_S.cycleRepetition, msgInfo_S.cycleCounter,
                                   msgInfo_S.cycleTime,
                                   msgInfo_S.isTimeTriggered, msgInfo_S.name, msgInfo_S.transmitter, msgReceivers,
                                   signalList)
        return msgInfo
    elif resp == -1:
        print("未载入数据库")
        return resp
    elif resp == -2:
        print("分配数组空间过短")
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetFrFrameInfo,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 获取一帧消息中的所有信号
# 参数: msgName:消息名
# 返回值: list
def GetFrSignalInfo(chnname,sigName: str):
    signalInfo_S = spxl_fr_signal_Info_Struct()
    resp = wizbus.wbGetFrSignalInfo(bytes(chnname,encoding = "utf-8"),bytes(sigName, encoding='utf-8'), byref(signalInfo_S))
    if resp == 0:
        valueRange = []
        print("num",signalInfo_S.valueRangeNum)
        for i in range(signalInfo_S.valueRangeNum):
            valueRange.append(signalInfo_S.valueRange[i].value)
        receivers = []
        for i in range(signalInfo_S.receiversNum):
            receivers.append(signalInfo_S.receivers[i].value)
        signalInfo_S = spxl_fr_signal_Info(signalInfo_S.name, signalInfo_S.description, signalInfo_S.defaultValue,
                                           valueRange,signalInfo_S.minPhyValue, signalInfo_S.maxPhyValue, signalInfo_S.unit,
                                           signalInfo_S.factor, signalInfo_S.offset, signalInfo_S.transmitter, receivers)
        return signalInfo_S
    elif resp == -1:
        print("未载入数据库")
        return resp
    elif resp == -2:
        print("分配数组空间过短")
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetFrSignalsInFrame,renturn:%d" % returnResp, respErrorName)
        return respErrorName


#******************************************************flexray******************************************************#

#flexray回调函数原型
flexraybackmsgs = CFUNCTYPE(None,c_uint8,c_uint16,c_uint8,c_uint8,c_uint8,c_uint8,POINTER(c_uint8),c_uint64,c_uint16,POINTER(c_int8))
def flexraymsg(para1,para2,para3,para4,para5,para6,para7,para8,para9):
    option = para1
    slotid = para2
    offset = para3
    repetition = para4
    cycleCount = para5
    datalen = para6
    data = para7
    errorcode = para8
    chnname = para9
    return option,slotid,offset,repetition,cycleCount,datalen,data,errorcode,chnname
flexrayRecvCallBack = flexraybackmsgs(flexraymsg)


# 获取所有flexray接口
# 参数：无
# 返回值：successful：0，fail:见RespError.py
def GetAvaliableFrChns():
    frinfo=bytes('', 'utf-8').zfill(128)
    length = 128
    resp = wizbus.wbGetAvaliableFrChns(c_char_p(frinfo),
                                        length)
    if resp == 0:
        #print("lininfo",lininfo)
        print("flexray设备列表如下:")
        frinfo = frinfo.split(b'\x00')[0]
        frstr = frinfo.decode(("utf-8"))
        frstr = frstr.split(",")
        for i in frstr:
            print(i)
        return frstr
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetAvaliableFrChn,renturn:%d" % returnResp, respErrorName)
    return resp


# 打开flexray端口
# 参数：chnname:端口名,buffersizez:缓冲区大小
# 返回值：successful：0，fail:见RespError.py
def OpenFrChn(chnname,buffersize):
    resp = wizbus.wbOpenFrChn(bytes(chnname,encoding = 'utf-8'),c_uint16(buffersize))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbOpenFrChn,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 关闭flexray端口
# 参数：chnname:端口名
# 返回值:successful：0，fail:见RespError.py
def CloseFrChn(chnname):
    resp = wizbus.wbCloseFrChn(bytes(chnname,encoding = "utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbCloseFrChn,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 使能端口
# 参数：chnname:端口名
# 返回值:successful：0，fail:见RespError.py
def EnableRecvByFrChn(chnname,enable):
    resp = wizbus.wbEnableRecvByFrChn(bytes(chnname,encoding = 'utf-8'),c_int8(enable))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbEnableRecvByFrChn,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 设定flexray控制器状态
# 参数：chnName:通道名，state：状态
# 返回值:successful：0，fail:见RespError.py
def SetFrControllerState(chnname,state):
    resp = wizbus.wbSetFrControllerState(bytes(chnname,encoding = 'utf-8'),c_int8(state))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetFrControllerState,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 发送一次自定义消息
# 参数：chnname:端口名，option:其他选项,slotid:frid,offset:周期，reprtition:重复值,data:数据
# 返回值:successful：0，fail:见RespError.py
def SendFrMsg(chnname,option,slotid,offset,repetition,data):
    datalen = len(data)
    resp = wizbus.wbSendFrMsg(bytes(chnname,encoding = 'utf-8'),c_uint8(option),c_uint16(slotid)
                              ,c_uint8(offset),c_uint8(repetition),c_char_p(data),
                              datalen)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSendFrMsg,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 设置flexray周期性消息
# 参数：chnname:端口名，slotid:fr id,offset:周期，repetition:重复，data:数据，datalen：数据长度，flowNumber：流编号
# 返回值:successful：0，fail:见RespError.py
def SetFrTimeTriggerMsg(chnname,option,slotid,offset,repetition,data):
    datalen = len(data)
    resp = wizbus.wbSetFrTimeTriggerMsg(bytes(chnname,encoding = "utf-8"),c_uint8(option),
                                        c_uint16(slotid),c_uint8(offset),c_uint8(repetition),
                                        c_char_p(data),datalen)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetFrTimeTriggerMsg,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 使能flexray周期性消息
# 参数：chnname:端口名，slotid:fr id,offset:周期，repetition:重复，enable:使能
# 返回值:successful：0，fail:见RespError.py
def EnableFrTimeTriggerMsg(chnname,slotid,offset,repetition,enable):
    resp = wizbus.wbEnableFrTimeTriggerMsg(bytes(chnname,encoding = 'utf-8'),
                                        c_uint16(slotid),c_uint8(offset),c_uint8(repetition)
                                        ,c_uint8(enable))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbEnableFrTimeTriggerMsg,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 删除flexray周期性消息
# 参数：chnname:端口名，slotid:fr id,offset:周期，repetition:重复
# 返回值:successful：0，fail:见RespError.py
def DelFrTimeTriggerMsg(chnname,slotid,offset,repetition):
    resp = wizbus.wbDelFrTimeTriggerMsg(bytes(chnname,encoding = 'utf-8'),
                                        c_uint16(slotid),c_uint8(offset),c_uint8(repetition))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbDelFrTimeTriggerMsg,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 删除所有的flexray周期性消息
# 参数：chnname:端口名，slotid:fr id,offset:周期，repetition:重复，enable:使能
# 返回值:successful：0，fail:见RespError.py
def DelAllFrTimeTriggerMsg(chnname):
    resp = wizbus.wbDelAllFrTimeTriggerMsg(bytes(chnname,encoding = 'utf-8'))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbDelAllFrTimeTriggerMsg,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 清空该端口的消息缓冲区
# 参数:chnname:端口名称
# 返回值:successful：0，fail:见RespError.py
def ClearFrRecvQueue(chnname):
    resp = wizbus.wbClearFrRecvQueue(bytes(chnname,encoding = "utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearFrRecvBuffer,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 设置flexray消息的filter
# 参数:chnname：通道名，fliter：过滤结构体
# 返回值:successful：0，fail:见RespError.py
def SetFrRecvFilter(chnname,filter):
    resp = wizbus.wbSetFrRecvFilter(bytes(chnname,encoding ="utf-8"),byref(filter))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetFrRecvFilter,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 获取filter参数
# 参数：chnname:通道名
# 返回值:successful：0，fail:见RespError.py
def GetFrRecvFilter(chnname):
    filter = MessageFilter()
    resp = wizbus.wbGetFrRecvFilter(bytes(chnname,encoding = "utf-8"),byref(filter))
    if resp == 0:
        filterlist = []
        dir = filter.directionfilter
        type = filter.filtertype
        mode = filter.filtermode
        idList = filter.idList
        idLeng = filter.idLeng
        filterlist.append(dir)
        filterlist.append(type)
        filterlist.append(mode)
        filterlist.append(idLeng)
        list = []
        for i in range(0, idLeng):
            list.append(idList[i])
        filterlist.append(list)
        filterlist.append(idLeng)
        return filterlist
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbGetFrRecvFilter,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 清除filter
# 参数：chnname：通道名称
# 返回值:successful：0，fail:见RespError.py
def ClearFrRecvFilter(chnname):
    resp = wizbus.wbClearFrRecvFilter(bytes(chnname,encoding = "utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearFrRecvFilter,renturn:%d" % returnResp, respErrorName)
        return respErrorName

# 读取一条flexray消息
# 参数：chnname:端口名，maxwaittime:最长等待时间
# 返回值:successful：0，fail:见RespError.py
def RecvFrMsg(chnname,maxWaitTime):
    flag = bytes('', 'utf-8').zfill(1)
    id = bytes('', 'utf-8').zfill(1)
    offset = bytes('', 'utf-8').zfill(1)
    repetition = bytes('', 'utf-8').zfill(1)
    cycleCount = bytes('', 'utf-8').zfill(1)
    dataptr = bytes('', 'utf-8').zfill(8)
    readDataLen = bytes('', 'utf-8').zfill(1)
    timeinfo = bytes('', 'utf-8').zfill(8)
    name = (c_char * 120)()
    name = bytes(bytearray(name))
    errcode = bytes('', 'utf-8').zfill(2)
    resp = wizbus.wbRecvFrMsg(bytes(chnname,encoding = "utf-8"),
                              c_char_p(flag),c_char_p(id),
                              c_char_p(offset),c_char_p(repetition),
                              c_char_p(cycleCount),
                              c_char_p(dataptr),c_char_p(readDataLen),
                              c_char_p(timeinfo),c_char_p(errcode),
                              name,c_uint32(maxWaitTime))
    print(resp)
    if resp == 0:
        flag = int.from_bytes(flag,byteorder='little', signed=True)
        id = hex(int.from_bytes(id, byteorder='little', signed=True))

        offset =int.from_bytes(offset,byteorder='little', signed=True)
        repetition =int.from_bytes(repetition,byteorder='little', signed=True)
        cycleCount =int.from_bytes(cycleCount,byteorder='little', signed=True)
        readDataLen = int.from_bytes(readDataLen,byteorder='little', signed=True)
        dataptr = binascii.hexlify(dataptr[0:readDataLen])
        timeinfo = timeinfo.split(b'00')[0]
        name = name.split(b"\x00")[0]
        print(flag,id,offset,repetition,cycleCount,dataptr,readDataLen,timeinfo,errcode,name)
        return flag,id,offset,repetition,cycleCount,dataptr,readDataLen,timeinfo,errcode,name
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbRecvFrMsg,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 设置读取数据的回调函数
# 参数：chnname：端口名称
# 返回值:successful：0，fail:见RespError.py
def SetFrRecvCallBack(chnname):
    resp = wizbus.wbSetFrRecvCallBack(bytes(chnname,encoding = "utf-8"),
                                      flexrayRecvCallBack)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetFrRecvCallBack,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 清除读取数据的回调函数
# 参数：chnname：端口名称
# 返回值:successful：0，fail:见RespError.py
def ClearFrReadCallBack(chnname):
    resp = wizbus.wbClearFrReadCallBack(bytes(chnname, encoding="utf-8"),)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearFrReadCallBack,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 创建handle接收flexray消息
# 参数:buffersize:最大缓冲区
# 返回值:successful：0，fail:见RespError.py
def CreateFrRecvHandle(buffersize):
    WB_HANDLE = c_void_p(0)
    resp = wizbus.wbCreateFrRecvHandle(byref(WB_HANDLE), c_uint16(buffersize))
    handle = WB_HANDLE
    return handle

# 清除handle对象
# 参数：handle：handle对象
#返回值: successful:0 ,fail:见RespError.py
def DestroyFrRecvHandle(handle):
    resp = wizbus.wbDestroyFrRecvHandle(handle)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbDestroyFrRecvHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName



# 给指定Handle增加收听的flexray端口
# 参数：handle：handle对象,chnname:端口名
#返回值: successful:0 ,fail:见RespError.py
def BindChnToFrHandle(handle,chnname):
    resp = wizbus.wbBindChnToFrHandle(handle,bytes(chnname,encoding = "utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbBindChnToFrHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 移除指定Handle收听的端口
# 参数：handle：handle对象,chnname:端口名
# 返回值: successful:0 ,fail:见RespError.py
def UnbindChnFromFrHandle(handle,chnname):
    resp = wizbus.wbUnbindChnFromFrHandle(handle,bytes(chnname,encoding = "utf-8"))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbUnbindChnFromFrHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 设置handle的滤波
# 参数:handle:句柄对象，filter：过滤的结构体
# 返回值: successful:0 ,fail:见RespError.py
def BindFilterToFrHandle(handle,filter):
    resp = wizbus.wbBindFilterToFrHandle(handle,byref(filter))
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbBindFilterToFrHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 删除handle的滤波
# 参数：handle:句柄对象
# 返回值: successful:0 ,fail:见RespError.py
def UnbindFilterFromFrHandle(handle):
    resp = wizbus.wbUnbindFilterFromFrHandle(handle)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbUnbindFilterFromFrHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 清除handle缓冲区当前数据
# handle:handle指针
# 返回值: successful:0 ,fail:见RespError.py
def ClearRecvQueueByFrHandle(handle):
    resp = wizbus.wbClearRecvQueueByFrHandle(handle)
    if resp == 0:
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearRecvQueueByFrHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 注册handle接收回调函数
# 参数: handle:句柄指针
# 返回值: successful:0 ,fail:见RespError.py
def SetRecvCallBackToFrHandle(handle):
    resp= wizbus.wbSetRecvCallBackToFrHandle(handle,
                                   flexrayRecvCallBack)
    if resp == 0:
        print(resp)
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbSetRecvCallBackToFrHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 清除handle接收的回调函数
# 参数:handle:句柄指针
# 返回值: successful:0 ,fail:见RespError.py
def ClearRecvCallBackFromFrHandle(handle):
    resp = wizbus.wbClearRecvCallBackFromFrHandle(handle)
    if resp == 0:
        print(resp)
        return resp
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbClearRecvCallBackFromFrHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName


# 通过handle接收flexray消息
# 参数：handle:句柄指针，maxWaitTime:最长等待时间，chnname:通道名称
# 返回值: successful:0 ,fail:见RespError.py
def RecvMsgByFrHandle(handle,maxWaitTime,chnname):
    option = bytes('', 'utf-8').zfill(8)
    id = bytes('', 'utf-8').zfill(8)
    offset = bytes('', 'utf-8').zfill(8)
    repetition = bytes('', 'utf-8').zfill(8)
    dataptr = bytes('', 'utf-8').zfill(8)
    readDataLen = bytes('', 'utf-8').zfill(8)
    timeinfo = bytes('', 'utf-8').zfill(8)
    errcode = bytes('', 'utf-8').zfill(8)
    chnnamearray = create_unicode_buffer(chnname)
    resp = wizbus.wbRecvMsgByFrHandle(handle,c_char_p(option),c_char_p(id),
                              c_char_p(offset),c_char_p(repetition),
                              c_char_p(dataptr),c_char_p(readDataLen),
                              c_char_p(timeinfo),c_char_p(errcode),
                                    maxWaitTime,chnnamearray)
    if resp == 0:
        print(option,id,offset,repetition,dataptr,readDataLen,timeinfo,errcode)
        return option,id,offset,repetition,dataptr,readDataLen,timeinfo,errcode
    else:
        returnResp = resp
        respErrorName = RespError.Error(resp).name
        print("functionerrer:wbRecvMsgFrHandle,renturn:%d" % returnResp, respErrorName)
        return respErrorName
