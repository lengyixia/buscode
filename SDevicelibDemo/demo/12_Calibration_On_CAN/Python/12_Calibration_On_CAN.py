import sys
import os
from pathlib import Path
current_dir = os.path.dirname(os.path.abspath(__file__))
current_dir_path = Path(current_dir)
module_dir = current_dir_path.parent.parent.parent
print(str(module_dir))
sys.path.append(str(module_dir))

from SDK.PythonLib.SDev_XcpLib import *
import threading
import datetime
import time

'''
Demo功能:
    1.展示使用SDevXcpLib库实现测量和标定功能
    2.启动SDeviceManager并加载a2l数据库
    3.显示当前a2l包含的ECU名称和设置需要标定的ECU
    4.获取标定辆和测量量名称
    5.创建句柄并绑定具体的标定通道到句柄
    6.连接到ECU
    7.在子线程中启动测量和标定
    8.断开连接
    9.释放资源，退出库
运行条件:
    1.连接上鼎煜汽车仿真设备并打开SDeviceManager
    2.有名称为CAN1通道并连接上需要标定的ECU（也可以使用鼎煜汽车的UDS ECU Simulation模拟ECU）
    3.编译条件：Python3.x
'''

g_quit = threading.Event()
g_measurementname_list = []
g_characteristicname_list = []
g_canParameter = EcuParamit()
DAQ_MODE = False

'''
 * @brief readmeasurement_bypolling_inthread：在子线程中使用polling的方式进行周期性测量
 * @param xcp_instance：SDevXCPInstance
 * @return 0=成功，其他=失败
'''
def readmeasurement_bypolling_inthread(xcp_instance: SDevXCPInstance):
    global g_measurementname_list
    measurement_information = MeasuredInfo() # 测量量信息
    count = 0 # 测量的个数
    last_time = datetime.datetime.now()  # 上次发起测量的时间
    while not g_quit.is_set():
        # 测量周期为1000毫秒
        time_diff = (datetime.datetime.now() - last_time).total_seconds() * 1000
        if time_diff > 1000.0:
            count = 0 # 重置测量个数
            for measurementname in g_measurementname_list:
                # 读取测量量的值
                measurement_value = XcpElements()
                ret = xcp_instance.readMeasurementValue(measurementname, measurement_value)
                if ret != RESULT.XCP_SUCCESS:
                    print('readMeasurementValue', ret)
                    return ret
                print('pollling ', measurementname, ':', measurement_value.Myvalue())
                # 获取测量量信息
                ret = SDevXCPGlobal.viewMeasureOption(measurementname, measurement_information)   
                if ret != RESULT.XCP_SUCCESS:
                    print('viewMeasureOption', ret)
                    return ret
                # 使用测量量地址读取测量量的值
                measurementvalue_list = []
                ret = xcp_instance.readMeasurementValueByAddr(measurement_information.address, measurement_information.extAddress, measurementvalue_list, measurement_information.valueType)
                if ret != RESULT.XCP_SUCCESS:
                    print('readMeasurementValueByAddr', ret)
                    return ret
                print('pollling ', measurementname, ':', measurementvalue_list[0].Myvalue()) 
                count = count + 1
                if count > 49: # 读取50个测量量
                    break
                last_time = datetime.datetime.now()    
        else:
            time.sleep(10e-6) # 如果未到测量时间，测线程休眠10毫秒
    return RESULT.XCP_SUCCESS

'''
 * @brief readmeasurement_bypolling：创建polling线程
 * @param xcp_instance：SDevXCPInstance实例对象
 * @return ：polling线程
'''
def readmeasurement_bypolling(xcp_instance: SDevXCPInstance):
    return threading.Thread(target=readmeasurement_bypolling_inthread, args=(xcp_instance, ))

'''
 * @brief readmeasurement_bydaq_inthread：在子线程中实现daq测量
 * @param xcp_instsance：SDevXCPInstance实例对象
 * @return ：0=成功，其他=失败
'''
def readmeasurement_bydaq_inthread(xcp_instsance: SDevXCPInstance):
    channel_count = c_int(0) # daq通道数量
    ret = SDevXCPGlobal.getDaqChannels(channel_count) # 获取daq通道数量
    if ret != RESULT.XCP_SUCCESS:
        print('getDaqChannels', channel_count.value())
        return ret
    if channel_count.value <= 0:
        print('channel_count', channel_count.value)
        return -1
    
    # 打印每个daq通道信息
    channelname_buffer = bytearray(b'')
    channel_number = c_char(0)
    cycle = c_uint64(0)
    for i in range(channel_count.value):
        # 获取某个daq通道信息
        ret = SDevXCPGlobal.getDaqChannelInfo(i, channelname_buffer, channel_number, cycle)
        if ret != RESULT.XCP_SUCCESS:
            print('getDaqChannelInfo', ret)
            return ret
        print(channelname_buffer.decode(), ':', ' channel number=', channel_number.value, ' cycle=', cycle.value)
    stop_alldaq = True # 清空daq列表的同时停止测量
    xcp_instsance.clearAndStopAllDaq(stop_alldaq)
    global g_measurementname_list # 测量量名称
    count = 0 # 添加到daq列表中的测量量个数
    daqchannel_number = 0 # 当前的daq通道
    measuerment_info = MeasuredInfo() # 测量量信息
    for measurement_name in g_measurementname_list:
        ret = SDevXCPGlobal.viewMeasureOption(measurement_name, measuerment_info) # 获取测量量信息
        if ret != RESULT.XCP_SUCCESS:
            print('viewMeasureOption', ret)
            return ret
        if 1 == measuerment_info.arraySize: # 不是数组类型
            ret = xcp_instsance.addMeasuredToDaqByName(daqchannel_number, measurement_name)
            if ret != RESULT.XCP_SUCCESS:
                print('addMeasuredToDaqByName', ret)
                return ret
        else: # 数组类型
            for i in range(measuerment_info.arraySize): # 根据数组的长度逐个添加到daq列表中
                ret = xcp_instsance.addMeasuredToDaqByName(daqchannel_number, measurement_name, i)
                if ret != RESULT.XCP_SUCCESS:
                    print('addMeasuredToDaqByName', ret)
                    return ret
        count = count + 1
        if count > 4: # 添加五个测量量到daq列表
            break
        
    startnow = True # 配置好就立即启动测量
    ret = xcp_instsance.configDaqConfigToDevice(startnow) # 往ECU配置测量信息并启动测量
    if ret != RESULT.XCP_SUCCESS:
        print('configDaqConfigToDevice', ret)
        return ret
    
    ret = xcp_instsance.startAllDaqList() # 启动测量
    if ret != RESULT.XCP_SUCCESS:
        print('startAllDaqList', ret)
        return ret
    
    # ret = xcp_instsance.startDaqlist(daqchannel_number) # 启动某个daq通道开始测量
    # if ret != RESULT.XCP_SUCCESS:
    #     print('startDaqlist', ret)
    #     return ret
    
    daq_datacount_inqueue = c_uint32(0) # 接收队列里待接收的测量量个数
    daqmeastred_valuelist = [] # 接收到的测量量列表，列表元素为DaqMeasuredValue，详见DaqMeasuredValue定义
    while not g_quit.is_set():
        ret = xcp_instsance.getDaqReadValueCount(daq_datacount_inqueue)
        if ret != RESULT.XCP_SUCCESS:
            print('getDaqReadValueCount', ret)
            return ret
        if daq_datacount_inqueue.value > 0:
            ret = xcp_instsance.readDaqMeasuredValue(daqmeastred_valuelist)
            if ret != RESULT.XCP_SUCCESS:
                print('readDaqMeasuredValue', ret)
                return ret
            for daqmeasuredvalue in daqmeastred_valuelist:
                print('channelName:', bytes(daqmeasuredvalue.chnName).decode(), ' daqChannel:', daqmeasuredvalue.daqChannel, ' time:', daqmeasuredvalue.time, ' value:', daqmeasuredvalue.value.Myvalue())
    ret = xcp_instsance.stopAllDaqList() # 停止测量
    if ret != RESULT.XCP_SUCCESS:
        print('stopAllDaqList', ret)
        return ret
    # ret = xcp_instsance.stopDaqlist(channel_number) # 也可以仅停止某一个列表
    # if ret != RESULT.XCP_SUCCESS:
    #     print('stopDaqlist', ret)
    #     return ret
    return RESULT.XCP_SUCCESS

'''
 * @brief readmeasurement_bydaq
 * @param xcp_instance：SDevXCPInstance
 * @return ：daq测量子线程
'''
def readmeasurement_bydaq(xcp_instance: SDevXCPInstance):
    return threading.Thread(target=readmeasurement_bydaq_inthread, args=(xcp_instance, ))

'''
 * @brief calibration_inthread：在子线程中实现标定
 * @param xcp_instance：代表标定ECU的句柄
 * @return ：0=成功，其他=失败
'''
def calibration_inthread(xcp_instance: SDevXCPInstance):
    global g_characteristicname_list #  标定量名称
    dimention = CalibrationValueDimention() # 存储标定量类型和元素个数，比如MAP CURVE VALUE,
    characteristic_valuelist = []
    cali_count = 0 # 标定个数
    for characteristicname in g_characteristicname_list:
        ret = SDevXCPGlobal.getElementDemitition(characteristicname, dimention) # 获取标定量类型和元素个数
        if ret != RESULT.XCP_SUCCESS:
            print('getElementDemitition', ret)
            return ret
        # 读取标定量值
        if dimention.type == CalibrationValueType.VALUE:
            ret = xcp_instance.readCalibrationValueByIndexExt(characteristicname, characteristic_valuelist, dimention, 0, dimention.ValueNumber.ValueBlkNumber)
            if ret != RESULT.XCP_SUCCESS:
                print('readCalibrationValueByIndexExt', ret)
                return ret
        elif dimention.type == CalibrationValueType.CURVE:
            ret = xcp_instance.readCalibrationValueByIndexExt(characteristicname, characteristic_valuelist, dimention, 0, dimention.ValueNumber.CurveNumber)
            if ret != RESULT.XCP_SUCCESS:
                print('readCalibrationValueByIndexExt', ret)
                return ret
        elif dimention.type == CalibrationValueType.MAP:
            ret = xcp_instance.readCalibrationValueByIndexExt(characteristicname, characteristic_valuelist, dimention, 0, dimention.ValueNumber.mapAxis.row * dimention.ValueNumber.mapAxis.colunm)
            if ret != RESULT.XCP_SUCCESS:
                print('readCalibrationValueByIndexExt', ret)
                return ret
            
        
        # readCalibrationValueByAddr//也可以使用标定量的内存地址读取标定量的值
        # 打印标定量值
        count = 0
        for calibrationvalue in characteristic_valuelist:
            print(characteristicname, '[', count, ']=', calibrationvalue.Myvalue())
            calibrationvalue.setValue(9) # 修改所有标定量的值为9
            count = count + 1
            
        
        # 将修改后的值写入ECU
        ret = xcp_instance.setCalibrationValueExt(characteristicname, characteristic_valuelist, 0)
        if ret != RESULT.XCP_SUCCESS:
            print('setCalibrationValue', ret)
            mode = 0x83 # 选中所有段，逻辑段序号segmentNumber不起作用，并且生ECU和XCP驱动都可以访问所有段
            segment_number = 0x00 # 段序号
            page_number = 0x01 # 页序号
            ret = xcp_instance.setXcpCalPage(mode, segment_number, page_number) # 切换到标定页
            if ret != RESULT.XCP_SUCCESS:
                print('setXcpCalPage', ret)
                return ret
        # 再次读取标定量值，以检验写值是否成功
        ret = xcp_instance.readCalibrationValue(characteristicname, characteristic_valuelist, dimention)
        if ret != RESULT.XCP_SUCCESS:
            print('readCalibrationValue2', ret)
            return ret
        count = 0
        for calibrationvalue in characteristic_valuelist:
            print(characteristicname, '[', count, ']=', calibrationvalue.Myvalue())
            count = count + 1
        cali_count = cali_count + 1
        if cali_count > 5:
            break
    return RESULT.XCP_SUCCESS

'''
 * @brief calibration ：创建标定子线程
 * @param handle：代表ECU的句柄
 * @return ：标定子线程
'''
def calibration(xcp_instance: SDevXCPInstance):
    return threading.Thread(target=calibration_inthread, args=(xcp_instance, ))

'''
 * @brief start_devicemanager_andopena2l：启动SDeviceManager并加载a2l数据库：启动SDeviceManager并加载a2l数据库
 * @return：0=成功，其他=失败
'''
def start_devicemanager_andopena2l():
    xcpdll_pathbuffer = bytearray(b'')
    ret = SDevXCPGlobal.LibInit() # 启动SDeviceManager.exe
    if ret != RESULT.XCP_SUCCESS:
        print('LibInit', ret)
        return ret
    ret = SDevXCPGlobal.getXcpDllPath(xcpdll_pathbuffer)
    if ret != RESULT.XCP_SUCCESS:
        print('getXcpDllPath', ret)
        return ret
    a2l_path = xcpdll_pathbuffer.decode() + '\\..\\..\\..\\demodatabase\\demoA2L.a2l' # 根据SDevXcpLib.dll路径获取demoA2L.a2l路径
    ret = SDevXCPGlobal.openA2LFile(a2l_path)
    if ret != RESULT.XCP_SUCCESS:
        print('openA2LFile', ret)
        return ret
    return RESULT.XCP_SUCCESS

'''
 * @brief setCurrentEcu：显示当前a2l包含的ECU名称和设置需要标定的ECU
 * @return ：0=成功，其他=失败
'''
def set_currentecu():
    eculist = []
    # 获取a2l文件里的ECU名称以str类型存储在eculist列表中
    ret = SDevXCPGlobal.getECUListInA2L(eculist)
    if ret != RESULT.XCP_SUCCESS:
        print('getECUListInA2L', ret)
        return ret
    
    print('ECU Name: ', eculist)
    if len(eculist) > 1: # 只有a2l里有多个ECU时需要设定
        ret = SDevXCPGlobal.setA2LUsedEcuName(eculist[0])
        if ret != RESULT.XCP_SUCCESS:
            print('setA2LUsedEcuName', ret)
            return ret
    return RESULT.XCP_SUCCESS

'''
 * @brief get_measurementname_andcharacteristicnames：获取测量量个标定量名称
 * @return ：0=成功，其他=失败
'''
def get_measurementname_andcharacteristicnames():
    ret = SDevXCPGlobal.getCalibrationList(g_characteristicname_list, 10*1024*1024)
    if ret != RESULT.XCP_SUCCESS:
        print('getCalibrationList', ret)
        return ret
    ret = SDevXCPGlobal.getMeasurementList(g_measurementname_list, 10*1024*1024)
    if ret != RESULT.XCP_SUCCESS:
        print('getMeasurementList', ret)
        return ret
    return RESULT.XCP_SUCCESS

'''
 * @brief set_busparameter_andbindhandle：根据a2l设置CAN总线
 * @param xcp_instance：SDevXCPInstance实例
 * @return ：0=成功，其他=失败
'''
def set_busparameter_andbindhandle(xcp_instance: SDevXCPInstance):
    canchannel_list = []
    ret = SDevXCPGlobal.getXcpCanChannels(canchannel_list) # 获取可用的标定CAN通道
    if ret != RESULT.XCP_SUCCESS:
        print('getXcpCanChannels', ret)
        return ret
    print('Can Channel Name:', canchannel_list)
    global g_canParameter
    ret = SDevXCPGlobal.getECUInfoOfCAN(g_canParameter) # 获取某个ECU的总线参数
    if ret != RESULT.XCP_SUCCESS:
        print('getECUInfoOfCAN', ret)
        return ret
    can1 = 'CAN1' # 假设使用CAN1标定
    enable_canfd = True # 使用CAN FD
    enable_brs = True # 启动可变波特率
    ret = xcp_instance.setXcpCommParamit(can1, enable_canfd, enable_brs, g_canParameter) # handle和端口绑定
    if ret != RESULT.XCP_SUCCESS:
        print('setXcpCommParamit', ret)
        return ret
    return RESULT.XCP_SUCCESS

def waitfor_exit():
    while True:
        user_input = input().strip()  # 阻塞等待用户输入
        print('user_input', user_input.encode())
        if user_input.lower() == 'q':
            print('exit')
            g_quit.set()
            break
        
def exit_demo(can1_instance):
    if can1_instance is not None:
        del can1_instance
    ret = SDevXCPGlobal.LibExit()
    if ret != RESULT.XCP_SUCCESS:
        print('LibExit', ret)
        
def measurement_andcalibration(can1_instance: SDevXCPInstance):
    daqthread = threading.Thread()
    polling_thread = threading.Thread()
    
    if DAQ_MODE:
        daqthread = readmeasurement_bydaq(can1_instance)
        daqthread.start()
        time.sleep(1)
    else:
        polling_thread = readmeasurement_bypolling(can1_instance)
        polling_thread.start()
    calibration_thread = calibration(can1_instance)
    calibration_thread.start()
    waitfor_exit()
    if DAQ_MODE:
        daqthread.join()
    else:
        polling_thread.join()
    calibration_thread.join()
    
# 1.展示使用SDevXcpLib库实现测量和标定功能
def main():
    # 2.启动SDeviceManager并加载a2l数据库
    ret = start_devicemanager_andopena2l()
    if ret != RESULT.XCP_SUCCESS:
        print('start_devicemanager_andopena2l', ret)
        SDevXCPGlobal.LibExit()
        return ret
    # 3.显示当前a2l包含的ECU名称和设置需要标定的ECU
    ret = set_currentecu()
    if ret != RESULT.XCP_SUCCESS:
        print('set_currentecu', ret)
        SDevXCPGlobal.LibExit()
        return ret
    # 4.获取标定量和测量量名称
    ret = get_measurementname_andcharacteristicnames()
    if ret != RESULT.XCP_SUCCESS:
        print('get_measurementname_andcharacteristicnames', ret)
        SDevXCPGlobal.LibExit()
        return ret
    # 5.创建句柄并绑定具体的标定通道到句柄
    xcp_instance = SDevXCPInstance()
    ret = set_busparameter_andbindhandle(xcp_instance)
    if ret != RESULT.XCP_SUCCESS:
        print('set_busparameter_andbindhandle', ret)
        exit_demo(xcp_instance)
        return ret
    # 6.连接到ECU
    ret = xcp_instance.connectXcpDevice()
    if ret != RESULT.XCP_SUCCESS:
        print('connectXcpDevice', ret)
        exit_demo(xcp_instance)
        return ret
    # 7.在子线程中启动测量和标定
    measurement_andcalibration(xcp_instance)
    # 8.断开连接
    ret = xcp_instance.disConnectXcpDevice()
    if ret != RESULT.XCP_SUCCESS:
        print('disConnectXcpDevice', ret)
    # 9.释放资源，退出库
    exit_demo(xcp_instance)
    
    
main()