#ifndef DYXCPLIB_H
#define DYXCPLIB_H

#include "SDevXcplib_global.h"
#include "A2lLib.h"
#include "GlobalDefine.h"
#include "ErrorDefine.h"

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
void SDEV_XCPLIB_EXPORT getXcpLibVersion(char* version,uint8_t len);
int  SDEV_XCPLIB_EXPORT getXcpDllPath(char* path,uint16_t len);
int  SDEV_XCPLIB_EXPORT xcpDllInit();
void SDEV_XCPLIB_EXPORT XcpLibSetLogLevel(int level,const char* logDir);
int  SDEV_XCPLIB_EXPORT xcpDllInitAndStartEngine(const char* iEnginePath,bool asService);
/*!
 *  Exit the library and release memory, which must be called before programe exit,
 *  after this funciton called,you must not call any other funcitons in the library.
 * \param none.
 * \return Function execution result，see ErrorDefine.h defined.
 * */
int SDEV_XCPLIB_EXPORT xcpDllExit();
/*!
 *  set a callback to recieve error msg or debug msg from dll.
 * \param none.
 * \return Function execution result，see ErrorDefine.h defined.
 * */
void SDEV_XCPLIB_EXPORT setXcpDebugOutputFunction(callbk);
//查询CAN通道，通道名称列表以","分隔
int SDEV_XCPLIB_EXPORT getXcpCanChannels(char* buffer,uint32_t bufferLen);
void SDEV_XCPLIB_EXPORT setCanchnsCallback(CanPortInfoFunction func);

// 打开 A2L文件
int SDEV_XCPLIB_EXPORT openA2LFile(const char* filePath);
//获取A2L文件中定义的ECU列表,一般只有1个，如果多个的话用";"分隔
int SDEV_XCPLIB_EXPORT getECUListInA2L(char* buffer,uint32_t bufferLen);
//在调用getECUInfoOfCAN函数获取ECU信息前，先设定将要使用的ECU
int SDEV_XCPLIB_EXPORT setA2LUsedEcuName(const char* name);
//获取ECU的信息，功能同getECUInfoOfCAN
int SDEV_XCPLIB_EXPORT getECUInfoOfCANExt(EcuParamit* info);
// 查看A2L中所有标定量名称,名字以 ";"分隔
int SDEV_XCPLIB_EXPORT getCalibrationListNameLen(uint32_t* nameLen);
int SDEV_XCPLIB_EXPORT getCalibrationList(char* buffer,uint32_t bufferLen);
// 查看A2L中所有测量量，名字以 ";"分隔
int SDEV_XCPLIB_EXPORT getMeasurementListNameLen(uint32_t* nameLen);
int SDEV_XCPLIB_EXPORT getMeasurementList(char* buffer,uint32_t bufferLen);
//读取一个标定量的类型
int SDEV_XCPLIB_EXPORT getElementDemitition(const char* name,CalibrationValueDimention* dimetion);
//查看标定量的详细信息，功能同viewCaliOption，此函数使用自定义结构体类型
int SDEV_XCPLIB_EXPORT viewCaliOptionExt(const char* name,CharactorInfo* option);
//查看测量量详细信息，功能同viewMeasureOption
int SDEV_XCPLIB_EXPORT viewMeasureOptionExt(const char* name,MeasuredInfo* option);
//valid commands related
int SDEV_XCPLIB_EXPORT getOptionCmd(QMap<quint8,QPair<QString,bool>> &optionanCmd);
int SDEV_XCPLIB_EXPORT getElementCompuMethod(const char* name,bool isMeasurement,ElementCompuMethod* method);
int SDEV_XCPLIB_EXPORT createXcpHandle(XCPHandle*);
int SDEV_XCPLIB_EXPORT destroyXcpHandle(XCPHandle);
//设定CAN通道的XCP通信参数，功能同setXcpCommParamit
int SDEV_XCPLIB_EXPORT setXcpCommParamitExt(XCPHandle h,
                                         const char* port,
                                         bool useCanFd,
                                         bool isBrs,
                                         const EcuParamit* info
                                                );
//当下位机有些功能锁住时，设定用来计算key的dll路径
int SDEV_XCPLIB_EXPORT setXcpCalcKeyDllPath(XCPHandle h, const char* dllPath);
//解锁功能,level取值，见UnlockLevel
int SDEV_XCPLIB_EXPORT unlockXcpOption(XCPHandle h, char level);
//连接设备
int SDEV_XCPLIB_EXPORT connectXcpDevice(XCPHandle h);
//与设备断开连接
int SDEV_XCPLIB_EXPORT disConnectXcpDevice(XCPHandle h);
//测试与下位机是否正常连接
int SDEV_XCPLIB_EXPORT testDeviceConnectState(XCPHandle h);

int SDEV_XCPLIB_EXPORT getSlaveStatus(XCPHandle h,SlaveStatus* status);

int SDEV_XCPLIB_EXPORT readCalibrationValueExt(XCPHandle h,const char* name,Variant* valuePtr,uint32_t* valueNumber,CalibrationValueDimention* dimetion);
int SDEV_XCPLIB_EXPORT readCalibrationValueByIndexExt(XCPHandle h,const char* name,Variant* valuePtr,uint32_t* valueNumber,CalibrationValueDimention* dimetion,uint32_t fromIndex,uint32_t readNumber);
//根据地址读取标定量的值
int SDEV_XCPLIB_EXPORT readCalibrationValueByAddr(XCPHandle h,int addr,uint8_t extAddr,ElementsType type,Variant* valuesPtr,uint32_t varNumber);
//读取一次测量量的值
/// @date: 2025.03.05 change by mahg
/// @brief:添加功能，当测量量是一个数组时，通过arrIndex 指定读取数组的第几个元素
int SDEV_XCPLIB_EXPORT readMeasurementValue(XCPHandle h,const char* name,Variant* valuesPtr,uint32_t arrIndex=0);
/// @date: 2025.03.05 change by mahg
/// @brief:添加：读取一个测量量的所有值，当测量量是数组时，会读取多个值
int SDEV_XCPLIB_EXPORT readMeasurementAllValue(XCPHandle h,const char* name,Variant* valuesPtr,uint32_t valuesSize,uint32_t* realValueNumber);
/// @date: 2025.03.05 change by mahg
/// @brief:添加可以读取多个元素功能，valuesPtr 第一个元素必须指定类型
int SDEV_XCPLIB_EXPORT readMeasurementValueByAddr(XCPHandle h,uint32_t addr,uint8_t extAddr, Variant* valuesPtr,uint32_t readNumber=1);

//设定标定量值
int SDEV_XCPLIB_EXPORT setCalibrationValue(XCPHandle h,const char* name,const Variant* values,int count);
int SDEV_XCPLIB_EXPORT setCalibrationValueExt(XCPHandle h,const char* name,const Variant* values,int count,uint32_t startIndex);
int SDEV_XCPLIB_EXPORT setCalibrationValueByAddr(XCPHandle h,int addr,uint8_t extAddr,const Variant* values,int count);
//获取下位机Segment和Page信息
int SDEV_XCPLIB_EXPORT getDeviceSegmentInfo(XcpSegment* segBuffer,uint8_t bufferNumber,uint8_t* realSegNumber);
int SDEV_XCPLIB_EXPORT setXcpCalPage(XCPHandle h,uint8_t mode, uint8_t segmentNum, uint8_t pageNum);
int SDEV_XCPLIB_EXPORT getXcpCalPage(XCPHandle h,uint8_t mode, uint8_t segmentNum, uint8_t *pageNum);
int SDEV_XCPLIB_EXPORT setXcpCalPageFromA2l(XCPHandle h);
//DAQ测量操作部分
//获取下位机的daq通道数
int SDEV_XCPLIB_EXPORT getDaqChannels(int* channels);
//获取某一个daq通道的参数信息，功能同getDaqChannelInfo
int SDEV_XCPLIB_EXPORT getDaqChannelInfoExt(int chanelIndex,char *channelName,uint8_t nameLen,char *channelNumber,uint64_t* cycle);
//清空daq测量列表信息并停止daq采集，在每一次配置（增加或减少）daq测量元素前必须调用此函数
//影响 daqhe stim
void SDEV_XCPLIB_EXPORT clearAndStopAllDaq(XCPHandle h,bool alsoStop=false);

//type:0:daq,1；stim
int SDEV_XCPLIB_EXPORT getAvaliableDaqChannelList(XCPHandle h,uint8_t type,int* chnList,uint32_t* number);
//Stimulation
//添加一个标定量到 stim 列表中
int SDEV_XCPLIB_EXPORT addCalToStimByName(XCPHandle h,int channelIndex,const char* name,double initValue=0.0,uint32_t arrayIndex=0);

//添加一个标定量信息到stim 列表中int SDEV_XCPLIB_EXPORT addCalInfoToStim(XCPHandle h,int channel, const char* name, uint32_t addr, uint8_t extAddr, const Variant* initValue)

//修改 stim 中的标定量的值,当addCalToStimByName时arrayIndex不为0，则名称为 name[arrayIndex] 格式
int SDEV_XCPLIB_EXPORT updateCalValueInStim(XCPHandle h,int channelIndex, const char* name, double Value);
//通过回调函数，DLL每次发送Stim时向应用层获取最新数据发送，当addCalToStimByName时arrayIndex不为0，则名称为 name[arrayIndex] 格式
typedef void(*StimElementValueCallback)(const char* name,uint64_t timeMs, double* Value);
int SDEV_XCPLIB_EXPORT SetStimElementValueCallback(XCPHandle h, int channelIndex, StimElementValueCallback);
//添加A2L中的一个测量量到待测列表中，channel不得大于(getDaqChannels获取的通道数-1);
/// @date: 2025.03.05 change by mahg
/// @brief:添加一个arrayIndex 参数，当测量量为数组时，为数组的下标。测量输出的名字为 name[arrayIndex]
/// 当测量量不是数组时，输出的名字无下标
int SDEV_XCPLIB_EXPORT addMeasuredToDaqByName(XCPHandle h,int channelIndex,const char* name,uint32_t arrayIndex=0);
//添加一个自定义测量量到 测量列表,采集到值时用用户给的名称区分测量值
int SDEV_XCPLIB_EXPORT addMeasureInfoToDaq(XCPHandle h,
                                        int channelIndex,
                                        const char* name,
                                        uint32_t addr,
                                        uint8_t extAddr,
                                        ElementsType type);


//添加一个自定义测量量到 测量列表,采集到值时用用户给的名称区分测量值
int SDEV_XCPLIB_EXPORT addMeasureInfoToDaqExt(XCPHandle h,
                                        int channelIndex,
                                        const char* name,
                                        uint32_t addr,
                                        uint8_t extAddr,
                                        ElementsType type,
                                        const ElementCompuMethod& compuMethod);
//获取实际的Daq 采集序列的顺序
int SDEV_XCPLIB_EXPORT getRealDaqElementsNamesOrder(XCPHandle h,int channel,char* nameOrder,uint32_t size);
//配置测量量表中的参数到下位机，如果startAtNow为true，同时发送命令让下位机开始测量
//如果有stim ，同时配置stim到下位机
int SDEV_XCPLIB_EXPORT configDaqConfigToDevice(XCPHandle h,bool startAtNow=true);

//开始某一个通道的DAQ测量（一般情况无需调用，除非在调用configDaqConfigToDevice时参数为false）
int SDEV_XCPLIB_EXPORT startDaqlist(XCPHandle h,int channel);
//停止某一个通道的daq测量
int SDEV_XCPLIB_EXPORT stopDaqlist(XCPHandle h,int channel);
//开始/停止所有通道daq测量
int SDEV_XCPLIB_EXPORT startAllDaqList(XCPHandle h);
int SDEV_XCPLIB_EXPORT stopAllDaqList(XCPHandle h);
int SDEV_XCPLIB_EXPORT getDaqState(XCPHandle h, int *state);

//读取daq 的测量值
int SDEV_XCPLIB_EXPORT clearDaqRecvBuffer(XCPHandle h);
int SDEV_XCPLIB_EXPORT setDaqValueBufferSize(XCPHandle handle,uint32_t maxCount=20000);
int SDEV_XCPLIB_EXPORT getDaqReadValueCount(XCPHandle handle,uint32_t* count);
int SDEV_XCPLIB_EXPORT readDaqMeasuredValue(XCPHandle h,DaqMeasuredValue* values,int* count);
int SDEV_XCPLIB_EXPORT readDaqMeasuredValueExt(XCPHandle h,DaqMeasuredValue* values,int* count,uint32_t maxReadTime);
//使能Daq收到的数据按通道放在不同的队列，并且可以按照通道读取
int SDEV_XCPLIB_EXPORT setEnableDaqMeasuredSingleQueue(XCPHandle h,int maxChnNumber);
int SDEV_XCPLIB_EXPORT readDaqMeasuredValueByDaqChn(XCPHandle h,int chnIndex,DaqMeasuredValue* values,int* count,uint32_t maxReadTime);


//读取当前Daq测量状态，state:见DaqMeasureState 枚举定义
int SDEV_XCPLIB_EXPORT getDaqRecvState(XCPHandle h,uint32_t* state);
//通过回调函数读取daq测量值，功能同setMeasuredDaqValueCallbackObj
typedef void (*DaqMeasureValue)(const char* name,const Variant* value,uint64_t time);
void SDEV_XCPLIB_EXPORT setMeasuredDaqValueCallback(XCPHandle h,DaqMeasureValue function);


int SDEV_XCPLIB_EXPORT setRawDataCallback(XCPHandle h,RawDataCallback);

int SDEV_XCPLIB_EXPORT startWriteLog(XCPHandle h,const char* path);
int SDEV_XCPLIB_EXPORT stopWirteLog(XCPHandle h);


//functions only for C++

void SDEV_XCPLIB_EXPORT setCanchnsCallbackObj(PortInfoCbObj obj);
int  SDEV_XCPLIB_EXPORT getDaqParameter(Daq& daq);
int  SDEV_XCPLIB_EXPORT getEventInfomation(QList<Event>& event);
void SDEV_XCPLIB_EXPORT setXcpDebugOutputFunctionObj(callbkobj);
int SDEV_XCPLIB_EXPORT getGroupListInA2L(QList<Group>& group);
int SDEV_XCPLIB_EXPORT viewCaliOption(const char* name,Characteristic* option);
int SDEV_XCPLIB_EXPORT viewMeasureOption(const char* name,Measurement* option);
int SDEV_XCPLIB_EXPORT getECUInfoOfCAN(CanParameters* info);
int SDEV_XCPLIB_EXPORT getDaqMeasureInfo(Daq* daqInfo);
int SDEV_XCPLIB_EXPORT setXcpCommParamit(XCPHandle h, char* port, bool useCanFd, bool isBrs,const CanParameters* canPara,const Daq* daqInfo);
int SDEV_XCPLIB_EXPORT getDaqChannelInfo(int chanel,QString &channelName,QString &channelNumber,uint64_t &cycle);
int SDEV_XCPLIB_EXPORT readCalibrationValue(XCPHandle h,const char* name,std::vector<Variant>&,CalibrationValueDimention* dimetion);
int SDEV_XCPLIB_EXPORT readCalibrationValueByIndex(XCPHandle h,const char* name, std::vector<Variant>&, CalibrationValueDimention* dimetion, uint32_t fromIndex, uint32_t readNumber);
int SDEV_XCPLIB_EXPORT getA2lSegmentInfomation(QList<QPair<QString,QList<Page>>> & segList);
void SDEV_XCPLIB_EXPORT setMeasuredDaqValueCallbackObj(XCPHandle h,DaqCalcValueCallBack function);

int  SDEV_XCPLIB_EXPORT SetStimElementValueCallbackObj(XCPHandle h, int channel, StimElementValueCallbackObj);
int  SDEV_XCPLIB_EXPORT getA2lVersion(QString& version);
int  SDEV_XCPLIB_EXPORT getEcuVersion(QMap<QString,QString> &versionAndProjectNo);
int  SDEV_XCPLIB_EXPORT getA2lCreateDateTime(QString &dateTime);
int  SDEV_XCPLIB_EXPORT setRawDataCallbackObj(XCPHandle h,RawDataCallbackObj);
int  SDEV_XCPLIB_EXPORT getXcpAg(XCPHandle h,int &ag);
int  SDEV_XCPLIB_EXPORT getBytesOrders(XCPHandle h,bool &isBigOrder);
#ifdef __cplusplus
}
#endif

//declare funcitons import from other dll.
extern "C" int __declspec(dllimport) readDataFromDevice(XCPHandle,uint32_t bytes, uint32_t addr, uint8_t externAddr, ByteArray &data);
extern "C" int __declspec(dllimport) downloadDataToDevice(XCPHandle,const std::vector<XcpElements>& data,uint32_t addr,uint8_t externAddr);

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
    if(sizeof(T)>ElementsType::E_DOUBLE)
        return XCP_VALUE_TYPE_NOT_SUPPORT;
    XcpElements elements;
    elements.fillTypeByLen(sizeof(T));
    memcpy(&elements.Data,&value,sizeof(T));
    std::vector<XcpElements> vec;
    vec.push_back(elements);
    return downloadDataToDevice(h,vec,addr,externAddr);
}

//not used
class SDEV_XCPLIB_EXPORT DyXcplib
{
public:
    DyXcplib();
};

#endif // DYXCPLIB_H
