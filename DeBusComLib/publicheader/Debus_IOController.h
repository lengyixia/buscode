#ifndef DEBUS_IOCONTROLLER_H
#define DEBUS_IOCONTROLLER_H
#include "Debus_Types.h"


using namespace DeBusDevice;
#ifdef __cplusplus
extern "C" {
#endif

DEBUS_EXPORT int     openIO(const char* ioname);
//mode:bit0-bit15 每一路代表一个DI/DO，0：DI,1:DO
DEBUS_EXPORT int     setDIOMode(const char* ioname,int mode);
DEBUS_EXPORT int     getDIOMode(const char* ioname,int* mode);

//设定DI的采集方式，mode:0 上位机采集,1:下位机自动采集，frequency：下位机采集时为频率，1-100
DEBUS_EXPORT int     setEnableDIAutoAcquisition(const char* ioname,bool enable,c_uint16_t frequency);
DEBUS_EXPORT int     getEnableDIAutoAcquisition(const char* ioname,bool* enable,c_uint16_t* frequency);

//设置DO的驱动参数,index:0-15
DEBUS_EXPORT int     setDODrvPara(const char* ioname,c_uint8_t index,DoDrivePara* para);
//读取DO的驱动参数,读取前paraLen个，当paraLen>=16时，读取全部
DEBUS_EXPORT int     getDODrvPara(const char* ioname,DoDrivePara* para,c_uint8_t* paraLen);

//设定/读取 AI采集参数
DEBUS_EXPORT int     setAIVoltageRange(const char* ioname,c_uint8_t index,AIVolRange range);
DEBUS_EXPORT int     getAIVoltageRange(const char* ioname,AIVolRange* range,c_uint8_t* rangLen);

//设置是否使能AI,每bit代表一路
DEBUS_EXPORT int     setAIEnable(const char* ioname,c_uint32_t enable);
DEBUS_EXPORT int     getAIEnable(const char* ioname,c_uint32_t* enable);
//设置AI采集频率：0-10K
DEBUS_EXPORT int     setAIAcquisitionFrq(const char* ioname,c_uint32_t frequency);
DEBUS_EXPORT int     getAIAcquisitionFrq(const char* ioname,c_uint32_t* frequency);
//设置AI自动采集参数    segNumber:段个数，0代表无限，segLen：每段数据个数
DEBUS_EXPORT int     setAIAutoAcquisitionPara(const char* ioname,c_uint32_t segNumber,c_uint32_t segLen);
DEBUS_EXPORT int     getAIAutoAcquisitionPara(const char* ioname,c_uint32_t* segNumber,c_uint32_t* segLen);

//设置是否启动AI 段自动采集：chnMask：每个bit代表一路AI
DEBUS_EXPORT int     setEnableAIAutoAcquisition(const char* ioname,c_uint64_t chnMask,bool enable);
DEBUS_EXPORT int     getEnableAIAutoAcquisition(const char* ioname,bool* enable,c_uint8_t* paraLen);

//设置AI通道的校准KB值
DEBUS_EXPORT int     setAICalcCoeff(const char* ioname,c_uint8_t index,AIVolRange range,float K,float B);
DEBUS_EXPORT int     getAICalcCoeff(const char* ioname,c_uint8_t index,AIVolRange range,float* K,float* B);

//设置A0的输出参数
DEBUS_EXPORT int     setAoOutPutPara(const char* ioname,c_uint8_t index,AOOutputPara para);
DEBUS_EXPORT int     getAoOutPutPara(const char* ioname,AOOutputPara* para,c_uint8_t* number);

DEBUS_EXPORT int     setAoOutPutState(const char* ioname,c_uint64_t chnMask,bool enable);
DEBUS_EXPORT int     getAoOutPutState(const char* ioname,bool* enable,c_uint8_t* number);

//设置AO通道的校准值
DEBUS_EXPORT int     setAoCalcPara(const char* ioname,c_uint8_t index,c_uint8_t range,c_uint32_t fullRangeOffset,c_uint32_t zeroOffset);
DEBUS_EXPORT int     getAoCalcPara(const char* ioname,c_uint8_t index,c_uint8_t range,c_uint32_t* fullRangeOffset,c_uint32_t* zeroOffset);
//写AO通道寄存器值，校准用
DEBUS_EXPORT int     writeAoOutputValue(const char* ioname,c_uint8_t index,c_uint32_t value);
DEBUS_EXPORT int     readAoOutputValue(const char* ioname,c_uint8_t index,c_uint32_t* value);


//信号表配置
DEBUS_EXPORT int     setSignalToSigTable(const char* ioname,const IOSigConfig* config,c_uint8_t number);
DEBUS_EXPORT int     getSignalInSigTable(const char* ioname,IOSigConfig* config,c_uint8_t* number);
DEBUS_EXPORT int     delSignalFromSigTable(const char* ioname,c_uint8_t index);

//关联信号到IO
DEBUS_EXPORT int     setIOPortSignalMapping(const char* ioname,const IOSignalConnector* conn,c_uint8_t number);
DEBUS_EXPORT int     getIOPortSignalMapping(const char* ioname,IOSignalConnector* conn,c_uint8_t* number);
//sigIndex=0xff 删除所有
DEBUS_EXPORT int     delIOPortSignalMapping(const char* ioname,c_uint8_t sigIndex);

//消息表配置
DEBUS_EXPORT int     setMsgToMsgTable(const char* ioname,const IOMsgConfig* config,c_uint8_t number);
DEBUS_EXPORT int     getMsgInMsgTable(const char* ioname,IOMsgConfig* config,c_uint8_t* number);
//删除消息配置,0xff:删除所有
DEBUS_EXPORT int     delMsgFromMsgTable(const char* ioname,c_uint8_t msgIndex);
//配置消息发送周期
DEBUS_EXPORT int     setMsgAutoSendCycle(const char* ioname,c_uint8_t msgIndex,c_uint32_t delay,c_uint32_t cycle);
//开始/停止自动发送msg, index=0xff操作所有
DEBUS_EXPORT int     setMsgAutoSendEnable(const char* ioname,c_uint8_t msgIndex,bool enable);

//配置信号和消息的关联
DEBUS_EXPORT int     setMsgSignalMapping(const char* ioname,c_uint8_t msgIndex,const IOSignalInMsg* signals,c_uint8_t sigNum);
DEBUS_EXPORT int     getMsgSignalMapping(const char* ioname,c_uint8_t msgIndex,IOSignalInMsg* signals,c_uint8_t* sigNum);
DEBUS_EXPORT int     delMsgSignalMapping(const char* ioname,c_uint8_t msgIndex);


#ifdef __cplusplus
}
#endif




#endif // DEBUS_IOCONTROLLER_H
