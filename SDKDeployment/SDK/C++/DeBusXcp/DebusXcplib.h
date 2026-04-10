#ifndef DEBUSXCPLIB_H
#define DEBUSXCPLIB_H

#include "DebusXcplib_global.h"
#include "DebusXcpGlobalDefine.h"
#include "DebusXcpErrorDefine.h"

using namespace  std;
#ifdef __cplusplus
extern "C"{
#endif

//funcitons for C and C++

typedef void (*CanPortInfoFunction)(const char*);
/*!
 *  Initialize the library, which must be called before starting to use the library function,
 *  otherwise the program will report an error.
 * \param none.
 * \return Function execution result，see ErrorDefine.h defined.
 * */
void DEBUS_XCPLIB_EXPORT getXcpLibVersion(char* version,uint8_t len);
/**
 * @brief getXcpDllPath:读取dll运行时的路径
 * @param path：存放路径的buffer
 * @param len
 * @return
 */
int  DEBUS_XCPLIB_EXPORT getXcpDllPath(char* path,uint16_t len);
void DEBUS_XCPLIB_EXPORT XcpLibSetLogLevel(int level,const char* logDir);
/**
 * @brief xcpDllInit:初始化XCP库，在进行标定函数调用前需先调用此函数
 * @return
 */
int  DEBUS_XCPLIB_EXPORT xcpDllInit();
/**
 * @brief xcpDllInitExt:功能同xcpDllInit，初始化XCP库并且启动驱动程序，
 * 在进行标定函数调用前需先调用此函数
 * @param deviceManagerPath：SDeviceManager 程序的路径
 * @param asService ：true；作为服务启动，一般不显示驱动的画面
 * @return
 */
int  DEBUS_XCPLIB_EXPORT xcpDllInitExt(const char* deviceManagerPath,bool asService);
/*!
 *  Exit the library and release memory, which must be called before programe exit,
 *  after this funciton called,you must not call any other funcitons in the library.
 * \param none.
 * \return Function execution result，see ErrorDefine.h defined.
 * */
int DEBUS_XCPLIB_EXPORT xcpDllExit();
/*!
 *  set a callback to recieve error msg or debug msg from dll.
 * \param none.
 * \return Function execution result，see ErrorDefine.h defined.
 * */
void DEBUS_XCPLIB_EXPORT setXcpDebugOutputFunction(callbk);
//查询CAN通道，通道名称列表以","分隔
int DEBUS_XCPLIB_EXPORT getXcpCanChannels(char* buffer,uint32_t bufferLen);
void DEBUS_XCPLIB_EXPORT setCanchnsCallback(CanPortInfoFunction func);

// 打开 A2L文件，filePath：A2L文件的路径
int DEBUS_XCPLIB_EXPORT openA2LFile(const char* filePath);
//获取A2L文件中定义的ECU列表,一般只有1个，如果多个的话用";"分隔
int DEBUS_XCPLIB_EXPORT getECUListInA2L(char* buffer,uint32_t bufferLen);
//在调用getECUInfoOfCAN函数获取ECU信息前，先设定将要使用的ECU
int DEBUS_XCPLIB_EXPORT setA2LUsedEcuName(const char* name);
//获取ECU的信息，功能同getECUInfoOfCAN
int DEBUS_XCPLIB_EXPORT getECUInfoOfCANExt(EcuParamit* info);
// 查看A2L中所有标定量名称,名字以 ";"分隔
int DEBUS_XCPLIB_EXPORT getCalibrationListNameLen(uint32_t* nameLen);
int DEBUS_XCPLIB_EXPORT getCalibrationList(char* buffer,uint32_t bufferLen);
// 查看A2L中所有测量量，名字以 ";"分隔
int DEBUS_XCPLIB_EXPORT getMeasurementListNameLen(uint32_t* nameLen);
int DEBUS_XCPLIB_EXPORT getMeasurementList(char* buffer,uint32_t bufferLen);
//读取一个标定量的维度类型
int DEBUS_XCPLIB_EXPORT getElementDemitition(const char* name,CalibrationValueDimention* dimetion);
//查看标定量的详细信息，功能同viewCaliOption，此函数使用自定义结构体类型
int DEBUS_XCPLIB_EXPORT viewCaliOptionExt(const char* name,CharactorInfo* option);
//查看测量量详细信息，功能同viewMeasureOption
int DEBUS_XCPLIB_EXPORT viewMeasureOptionExt(const char* name,MeasuredInfo* option);
/**
 * @brief getElementCompuMethod:查看一个测量/标定量的 物理值转换参数
 * @param name
 * @param isMeasurement
 * @param method
 * @return
 */
int DEBUS_XCPLIB_EXPORT getElementCompuMethod(const char* name,bool isMeasurement,ElementCompuMethod* method);
/**
 * @brief createXcpHandle:创建一个handle，用于XCP标定的接口，同一个进程可以创建多个handle，
 * 并为每个handle绑定不同的CAN通道，以达到同时标定/测量多个设备的目的。
 * @return
 */
int DEBUS_XCPLIB_EXPORT createXcpHandle(XCPHandle*);
/**
 * @brief destroyXcpHandle:销毁一个创建的handle
 * @return
 */
int DEBUS_XCPLIB_EXPORT destroyXcpHandle(XCPHandle);

/**
 * @brief setXcpCommParamitExt:设定CAN通道的XCP通信参数，功能同setXcpCommParamit
 * @param h:操作的handle
 * @param port:CAN通道名称
 * @param useCanFd ：是否使用CANFD进行标定
 * @param isBrs ：当为CAN FD时，是否使用BRS
 * @param info ：从A2L中读取的ECU的参数
 * @return
 */
int DEBUS_XCPLIB_EXPORT setXcpCommParamitExt(XCPHandle h,
                                         const char* port,
                                         bool useCanFd,
                                         bool isBrs,
                                         const EcuParamit* info
                                                );
//当下位机有些功能锁住时，设定用来计算key的dll路径
int DEBUS_XCPLIB_EXPORT setXcpCalcKeyDllPath(XCPHandle h, const char* dllPath);
//解锁功能,level取值，见UnlockLevel
int DEBUS_XCPLIB_EXPORT unlockXcpOption(XCPHandle h, char level);
//连接被标定设备
int DEBUS_XCPLIB_EXPORT connectXcpDevice(XCPHandle h);
//与设备断开连接
int DEBUS_XCPLIB_EXPORT disConnectXcpDevice(XCPHandle h);
//测试与下位机是否正常连接
int DEBUS_XCPLIB_EXPORT testDeviceConnectState(XCPHandle h);
/**
 * @brief getSlaveStatus:查询被标定设备的状态
 * @param h
 * @param status：保存状态的结构体
 * @return
 */
int DEBUS_XCPLIB_EXPORT getSlaveStatus(XCPHandle h,SlaveStatus* status);

/**
 * @brief readCalibrationValueExt:读取一个标定量的所有值
 * @param h：操作的handle
 * @param name :A2L中标定量的名称
 * @param valuePtr:存储标定量的值的数组首地址
 * @param valueNumber：当标定量类型为CURVE时，valueNumber不能小于CURVE中元素的个数，当为MAP时，不能小于x*y，输出实际读取到的个数
 * @param dimetion:标定量的维度类型
 * @return
 */
int DEBUS_XCPLIB_EXPORT readCalibrationValueExt(XCPHandle h,const char* name,Variant* valuePtr,uint32_t* valueNumber,CalibrationValueDimention* dimetion);
/**
 * @brief readCalibrationValueByIndexExt:读取一个标定量，当为CURVE或MAP时，从用户指定的index位置开始读取
 * @param h
 * @param name：A2L中标定量的名称
 * @param valuePtr：:存储标定量的值的数组首地址
 * @param valueNumber;当标定量类型为CURVE时，valueNumber不能小于CURVE中元素的个数，当为MAP时，不能小于x*y，输出实际读取到的个数
 * @param dimetion :标定量的维度类型
 * @param fromIndex：开始的序号
 * @param readNumber：读取的个数
 * @return
 */
int DEBUS_XCPLIB_EXPORT readCalibrationValueByIndexExt(XCPHandle h,const char* name,Variant* valuePtr,uint32_t* valueNumber,CalibrationValueDimention* dimetion,uint32_t fromIndex,uint32_t readNumber);

/**
 * @brief readCalibrationValueByAddr:根据地址读取标定量的值
 * @param h
 * @param addr :读取的起始地址
 * @param extAddr：读取的扩展地址
 * @param type ：读取的值的类型
 * @param valuesPtr :用来存储读取的数据的数组的首地址
 * @param varNumber :读取的个数，必须和valuesPtr大小相同
 * @return
 */
int DEBUS_XCPLIB_EXPORT readCalibrationValueByAddr(XCPHandle h,int addr,uint8_t extAddr,ElementValueType type,Variant* valuesPtr,uint32_t varNumber);

/**
 * @brief readMeasurementValue:读取一次测量量的值，只会读取一个值
 * @param h : 操作的handle
 * @param name:测量量的名称
 * @param valuesPtr：用来存储值的Variant容器
 * @param arrIndex：当测量量为数组时，指定读取第几个
 * @return
 */
int DEBUS_XCPLIB_EXPORT readMeasurementValue(XCPHandle h,const char* name,Variant* valuesPtr,uint32_t arrIndex=0);
/// @date: 2025.03.05 change by mahg
/// @brief:添加：读取一个测量量的所有值，当测量量是数组时，会读取多个值
int DEBUS_XCPLIB_EXPORT readMeasurementAllValue(XCPHandle h,const char* name,Variant* valuesPtr,uint32_t valuesSize,uint32_t* realValueNumber);
/// @date: 2025.03.05 change by mahg
/// @brief:添加可以读取多个元素功能，valuesPtr 第一个元素必须指定类型
int DEBUS_XCPLIB_EXPORT readMeasurementValueByAddr(XCPHandle h,uint32_t addr,uint8_t extAddr, Variant* valuesPtr,uint32_t readNumber=1);

/**
 * @brief setCalibrationValue:设定标定量值
 * @param h
 * @param name:标定量的名称
 * @param values:待设定的值的数组，当标定量为数组，curve，map时，可以有多个元素
 * @param count：值的个数
 * @return:操作结果
 */
int DEBUS_XCPLIB_EXPORT setCalibrationValue(XCPHandle h,const char* name,const Variant* values,int count);
/**
 * @brief setCalibrationValueExt:从指定的index开始设定标定量值
 * @param h
 * @param name:标定量的名称
 * @param values：待设定的值的数组，当标定量为数组，curve，map时，可以有多个元素
 * @param count：值的个数
 * @param startIndex：起始的index
 * @return
 */
int DEBUS_XCPLIB_EXPORT setCalibrationValueExt(XCPHandle h,const char* name,const Variant* values,int count,uint32_t startIndex);
/**
 * @brief setCalibrationValueByAddr:根据地址进行设定标定量的值
 * @param h
 * @param addr：标定量的起始地址
 * @param extAddr：标定量的扩展地址
 * @param values：值数组
 * @param count：值个数
 * @return
 */
int DEBUS_XCPLIB_EXPORT setCalibrationValueByAddr(XCPHandle h,int addr,uint8_t extAddr,const Variant* values,int count);
//获取下位机Segment和Page信息
int DEBUS_XCPLIB_EXPORT getDeviceSegmentInfo(XcpSegment* segBuffer,uint8_t bufferNumber,uint8_t* realSegNumber);
//设定被标定设备的标定页
int DEBUS_XCPLIB_EXPORT setXcpCalPage(XCPHandle h,uint8_t mode, uint8_t segmentNum, uint8_t pageNum);
int DEBUS_XCPLIB_EXPORT getXcpCalPage(XCPHandle h,uint8_t mode, uint8_t segmentNum, uint8_t *pageNum);
//根据A2L中的参数，设定标定设备的标定页
int DEBUS_XCPLIB_EXPORT setXcpCalPageFromA2l(XCPHandle h);
//DAQ测量操作部分
//获取下位机的daq通道数
int DEBUS_XCPLIB_EXPORT getDaqChannels(int* channels);
//获取某一个daq通道的参数信息，功能同getDaqChannelInfo
int DEBUS_XCPLIB_EXPORT getDaqChannelInfoExt(int chanelIndex,char *channelName,uint8_t nameLen,char *channelNumber,uint64_t* cycle);
//清空daq测量列表信息并停止daq采集，在每一次配置（增加或减少）daq测量元素前必须调用此函数
//影响 daqhe stim
void DEBUS_XCPLIB_EXPORT clearAndStopAllDaq(XCPHandle h,bool alsoStop=false);

//获取可用的daq通道列表
//type:0:daq,1；stim
int DEBUS_XCPLIB_EXPORT getAvaliableDaqChannelList(XCPHandle h,uint8_t type,int* chnList,uint32_t* number);
//Stimulation
//添加一个标定量到 stim 列表中
int DEBUS_XCPLIB_EXPORT addCalToStimByName(XCPHandle h,int channelIndex,const char* name,double initValue=0.0,uint32_t arrayIndex=0);

//添加一个标定量信息到stim 列表中
int DEBUS_XCPLIB_EXPORT addCalInfoToStim(XCPHandle h,int channelIndex, const char* userdefname, uint32_t addr, uint8_t extAddr, const Variant* initValue,const ElementCompuMethod* compuMethod);

//修改 stim 中的标定量的值,当addCalToStimByName时arrayIndex不为0，则名称为 name[arrayIndex] 格式
int DEBUS_XCPLIB_EXPORT updateCalValueInStim(XCPHandle h,int channelIndex, const char* name, double Value);
//通过回调函数，DLL每次发送Stim时向应用层获取最新数据发送，当addCalToStimByName时arrayIndex不为0，则名称为 name[arrayIndex] 格式
typedef void(*StimElementValueCallback)(const char* name,uint64_t timeMs, double* Value);
int DEBUS_XCPLIB_EXPORT SetStimElementValueCallback(XCPHandle h, int channelIndex, StimElementValueCallback);
//添加A2L中的一个测量量到待测列表中，channel不得大于(getDaqChannels获取的通道数-1);
/// @date: 2025.03.05 change by mahg
/// @brief:添加一个arrayIndex 参数，当测量量为数组时，为数组的下标。测量输出的名字为 name[arrayIndex]
/// 当测量量不是数组时，输出的名字无下标
int DEBUS_XCPLIB_EXPORT addMeasuredToDaqByName(XCPHandle h,int channelIndex,const char* name,uint32_t arrayIndex=0);
//添加一个自定义测量量到 测量列表,采集到值时用用户给的名称区分测量值
int DEBUS_XCPLIB_EXPORT addMeasureInfoToDaq(XCPHandle h,
                                        int channelIndex,//daq通道序号
                                        const char* name,//用户自定义的名字
                                        uint32_t addr, //测量量地址
                                        uint8_t extAddr,//测量量扩展地址
                                        ElementValueType type//值类型
                                           );


//添加一个自定义测量量到 测量列表,采集到值时用用户给的名称区分测量值。支持用户自定义compuMethod 转换方法
int DEBUS_XCPLIB_EXPORT addMeasureInfoToDaqExt(XCPHandle h,
                                        int channelIndex,
                                        const char* name,
                                        uint32_t addr,
                                        uint8_t extAddr,
                                        ElementValueType type,
                                        const ElementCompuMethod* compuMethod //raw到物理值转换方法，不得为空
                                              );
//获取实际的Daq 采集序列的顺序。为了充分利用总线带宽，实际顺序可能和用户添加的顺序不一致
int DEBUS_XCPLIB_EXPORT getRealDaqElementsNamesOrder(XCPHandle h,int channel,char* nameOrder,uint32_t size);
//配置测量量表中的参数到下位机，如果startAtNow为true，同时发送命令让下位机开始测量
//如果有stim ，同时配置stim到下位机
int DEBUS_XCPLIB_EXPORT configDaqConfigToDevice(XCPHandle h,bool startAtNow=true);

//开始某一个通道的DAQ测量（一般情况无需调用，除非在调用configDaqConfigToDevice时参数为false）
int DEBUS_XCPLIB_EXPORT startDaqlist(XCPHandle h,int channel);
//停止某一个通道的daq测量
int DEBUS_XCPLIB_EXPORT stopDaqlist(XCPHandle h,int channel);
//开始/停止所有通道daq测量
int DEBUS_XCPLIB_EXPORT startAllDaqList(XCPHandle h);
int DEBUS_XCPLIB_EXPORT stopAllDaqList(XCPHandle h);
//查看当前DAQ测量的状态，状态见DaqMeasureState枚举。
int DEBUS_XCPLIB_EXPORT getDaqState(XCPHandle h, int *state);

//清空/设定 DAQ 数据缓冲区大小
int DEBUS_XCPLIB_EXPORT clearDaqRecvBuffer(XCPHandle h);
int DEBUS_XCPLIB_EXPORT setDaqValueBufferSize(XCPHandle handle,uint32_t maxCount=20000);
//获取当前可读取的daq测量值的个数
int DEBUS_XCPLIB_EXPORT getDaqReadValueCount(XCPHandle handle,uint32_t* count);
//读取daq测量值，不管缓冲区有无数据，会立即返回读取到的个数
int DEBUS_XCPLIB_EXPORT readDaqMeasuredValue(XCPHandle h,DaqMeasuredValue* values,int* count);
//读取daq测量值，当缓冲区无数据时，会堵塞maxReadTime ms的时间，直到有数据，有数据时，立即返回读取到的个数
int DEBUS_XCPLIB_EXPORT readDaqMeasuredValueExt(XCPHandle h,DaqMeasuredValue* values,int* count,uint32_t maxReadTime);
//使能Daq收到的数据按通道放在不同的队列，并且可以按照通道读取
int DEBUS_XCPLIB_EXPORT setEnableDaqMeasuredSingleQueue(XCPHandle h,int maxChnNumber);
//通过DAQ通道读取各个通道的测量量，当未读到最大数量时，会堵塞maxReadTime ms的时间，直到读取到指定的数量
int DEBUS_XCPLIB_EXPORT readDaqMeasuredValueByDaqChn(XCPHandle h,int chnIndex,DaqMeasuredValue* values,int* count,uint32_t maxReadTime);


//读取当前Daq测量状态，state:见DaqMeasureState 枚举定义
int DEBUS_XCPLIB_EXPORT getDaqRecvState(XCPHandle h,uint32_t* state);
//通过回调函数读取daq测量值，功能同setMeasuredDaqValueCallbackObj
typedef void (*DaqMeasureValue)(const char* name,const Variant* value,uint64_t time);
void DEBUS_XCPLIB_EXPORT setMeasuredDaqValueCallback(XCPHandle h,DaqMeasureValue function);


int DEBUS_XCPLIB_EXPORT setRawDataCallback(XCPHandle h,RawDataCallback);
//开始/停止把CAN总线的数据写入blf日志
int DEBUS_XCPLIB_EXPORT startWriteLog(XCPHandle h,const char* path);
int DEBUS_XCPLIB_EXPORT stopWirteLog(XCPHandle h);


#ifdef __cplusplus
}
#endif

//declare funcitons import from other dll.
extern "C" int __declspec(dllimport) readDataFromDevice(XCPHandle,uint32_t bytes, uint32_t addr, uint8_t externAddr, ByteArray &data);
extern "C" int __declspec(dllimport) downloadDataToDevice(XCPHandle,const std::vector<XcpElementValue>& data,uint32_t addr,uint8_t externAddr);

template <typename T>
int  pollingValueFromDevice(XCPHandle h,uint32_t addr,uint8_t externAddr,T& ret){
    ByteArray data;
    int runret= readDataFromDevice(h,sizeof(T),addr,externAddr,data);
    if(runret)
        return ret;
    memcpy(&ret,data.data(),data.size());
    return XCP_SUCCESS;
}

template <typename T>
int  downloadValueToDevice(XCPHandle h,const T& value,uint32_t addr,uint8_t externAddr)
{
    if(sizeof(T)>ElementValueType::E_DOUBLE)
        return XCP_VALUE_TYPE_NOT_SUPPORT;
    XcpElementValue elements;
    elements.fillTypeByLen(sizeof(T));
    memcpy(&elements.Data,&value,sizeof(T));
    std::vector<XcpElementValue> vec;
    vec.push_back(elements);
    return downloadDataToDevice(h,vec,addr,externAddr);
}


#endif
