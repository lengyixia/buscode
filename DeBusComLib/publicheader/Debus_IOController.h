#ifndef DEBUS_IOCONTROLLER_H
#define DEBUS_IOCONTROLLER_H
#include "Debus_Types.h"


using namespace DeBusDevice;
#ifdef __cplusplus
extern "C" {
#endif
//查找IO端口
DEBUS_EXPORT int     getIOChns(c_int8_t *chns,
                           c_uint16_t len);
//打开IO设备
DEBUS_EXPORT int     openIO(const char* ioname);
DEBUS_EXPORT int     closeIO(const char* ioname);
//获取一个IO设备中各类型端口数量
DEBUS_EXPORT int     getIOPortNumber(const char* ioname,c_uint16_t* DIONumber,
                                 c_uint16_t* AINumber,
                                 c_uint16_t* AONumber);
//设定N路的DIO的模式
DEBUS_EXPORT int     setDIOMode(const char* ioname,const tagDIOMode* mode,c_uint16_t number);
//读取前number路的DIO的模式
DEBUS_EXPORT int     getDIOMode(const char* ioname,c_uint8_t* mode,c_uint16_t* number);
DEBUS_EXPORT int     getDIOModeByIndex(const char* ioname,c_uint8_t* mode,c_uint16_t index);

//设定DI的采集方式，mode:0 上位机采集,1:下位机自动采集，frequency：下位机采集时为频率，1-100
DEBUS_EXPORT int     setEnableDIAutoAcquisition(const char* ioname,c_uint8_t enable,c_uint16_t frequency);
DEBUS_EXPORT int     getEnableDIAutoAcquisition(const char* ioname,c_uint8_t* enable,c_uint16_t* frequency);

//设置DO的驱动参数,index:0-(Number-1)
DEBUS_EXPORT int     setDODrvPara(const char* ioname,const tagSDoDrivePara* para,c_uint16_t number);
//读取DO的驱动参数,读取前paraLen个，当paraLen>=Number时，读取全部
DEBUS_EXPORT int     getDODrvPara(const char* ioname,DoDrivePara* para,c_uint16_t* number);

//设定/读取 AI采集参数
DEBUS_EXPORT int     setAIVoltageRange(const char* ioname,const tagSAIVolRange* range,c_uint16_t number);
DEBUS_EXPORT int     getAIVoltageRange(const char* ioname,AIVolRange* range,c_uint16_t* number);

//设置AI采集否使能
DEBUS_EXPORT int     setAIEnable(const char* ioname,const tagAIEnable* enable,c_uint16_t number);
//读取
DEBUS_EXPORT int     getAIEnable(const char* ioname,c_uint8_t* enable,c_uint16_t* number);

//设置AI采集频率：0-10K
DEBUS_EXPORT int     setAIAcquisitionFrq(const char* ioname,c_uint16_t frequency);
DEBUS_EXPORT int     getAIAcquisitionFrq(const char* ioname,c_uint16_t* frequency);
//设置AI自动采集参数    segNumber:段个数，0代表无限，segLen：每段数据个数
DEBUS_EXPORT int     setAIAutoAcquisitionPara(const char* ioname,c_uint16_t segNumber,c_uint16_t segLen);
DEBUS_EXPORT int     getAIAutoAcquisitionPara(const char* ioname,c_uint16_t* segNumber,c_uint16_t* segLen);

//设置是否启动AI 段自动采集
DEBUS_EXPORT int     setEnableAIAutoAcquisition(const char* ioname,const tagAIEnable* enable,c_uint16_t number);
DEBUS_EXPORT int     getEnableAIAutoAcquisition(const char* ioname,c_uint8_t* enable,c_uint16_t* paraLen);

//设置AI通道的校准KB值
DEBUS_EXPORT int     setAICalcCoeff(const char* ioname,c_uint8_t index,AIVolRange range,float K,float B);
DEBUS_EXPORT int     getAICalcCoeff(const char* ioname,c_uint8_t index,AIVolRange range,float* K,float* B);

//设置A0的输出参数
DEBUS_EXPORT int     setAoOutPutPara(const char* ioname,const tagSAOOutputPara* para,c_uint16_t number);
DEBUS_EXPORT int     getAoOutPutPara(const char* ioname,AOOutputPara* para,c_uint16_t* number);

DEBUS_EXPORT int     setAoOutPutState(const char* ioname,const tagAOEnable* enable,c_uint16_t number);
DEBUS_EXPORT int     getAoOutPutState(const char* ioname,c_uint8_t* enable,c_uint16_t* number);

//设置AO通道的校准值
DEBUS_EXPORT int     setAoCalcPara(const char* ioname,c_uint8_t index,c_uint8_t range,c_uint32_t fullRangeOffset,c_uint32_t zeroOffset);
DEBUS_EXPORT int     getAoCalcPara(const char* ioname,c_uint8_t index,c_uint8_t range,c_uint32_t* fullRangeOffset,c_uint32_t* zeroOffset);
//写AO通道寄存器值，校准用
DEBUS_EXPORT int     writeAoOutputValue(const char* ioname,c_uint8_t index,c_uint16_t value);
DEBUS_EXPORT int     readAoOutputValue(const char* ioname,c_uint8_t index,c_uint16_t* value);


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
DEBUS_EXPORT int     setMsgAutoTxConfig(const char* ioname,const MsgCycleConfig* config,c_uint8_t number);
DEBUS_EXPORT int     getMsgAutoTxConfig(const char* ioname,MsgCycleConfig* config,c_uint8_t* number);
//开始/停止自动发送msg, index=0xff操作所有
DEBUS_EXPORT int     setMsgAutoTxEnable(const char* ioname,c_uint8_t msgIndex,c_uint8_t enable);
DEBUS_EXPORT int     getMsgAutoTxEnable(const char* ioname,c_uint8_t msgIndex,c_uint8_t* enable);

//配置信号和消息的关联
DEBUS_EXPORT int     setMsgSignalMapping(const char* ioname,const IOSignalInMsg* configs,c_uint8_t number);
DEBUS_EXPORT int     getMsgSignalMapping(const char* ioname,IOSignalInMsg* configs,c_uint8_t* number);

DEBUS_EXPORT int     delMsgSignalMapping(const char* ioname,c_uint8_t msgIndex);

//驱动DO输出
DEBUS_EXPORT int     DoOutput(const char* ioname,const tagDIOState* output,c_uint16_t number);
//驱动AO输出
DEBUS_EXPORT int     AoOutput(const char* ioname,const tagAOValue* output,c_uint16_t number);
//修改信号值
DEBUS_EXPORT int     WriteSigValue(const char* ioname,const SigValue* value,c_uint16_t number);
//发送消息
DEBUS_EXPORT int     SendMsgByIndex(const char* ioname,const c_uint8_t* index,c_uint16_t number);

//上传一次选中的端口/信号的的值（对于DIO会整体上传，index无用）,iotype为MsgType，接口不做任何事情直接返回。
DEBUS_EXPORT int     UpLoadValue(const char* ioname,Type iotype,const c_uint8_t* index,c_uint16_t number);

//设置用于接收IO数据的回调函数
DEBUS_EXPORT int     setIODataCallbacker(const char* ioname,IOValueCallBacker cbs);

#ifdef __cplusplus
}
#endif




#endif // DEBUS_IOCONTROLLER_H
