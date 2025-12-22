#ifndef SDEVXCPLIB_CH
#define SDEVXCPLIB_CH

#include "DebusXcplib_global.h"
#include "XcpA2lLib.h"
#include "DebusXcpGlobalDefine.h"
#include "DebusXcpErrorDefine.h"

using namespace  std;
#ifdef __cplusplus
extern "C"{
#endif

//functions only for C++
int DEBUS_XCPLIB_EXPORT getOptionCmd(QMap<quint8,QPair<QString,bool>> &optionanCmd);
void DEBUS_XCPLIB_EXPORT setCanchnsCallbackObj(PortInfoCbObj obj);
int  DEBUS_XCPLIB_EXPORT getDaqParameter(Daq& daq);
int  DEBUS_XCPLIB_EXPORT getEventInfomation(QList<Event>& event);
void DEBUS_XCPLIB_EXPORT setXcpDebugOutputFunctionObj(callbkobj);
int DEBUS_XCPLIB_EXPORT getGroupListInA2L(QList<Group>& group);
int DEBUS_XCPLIB_EXPORT viewCaliOption(const char* name,Characteristic* option);
int DEBUS_XCPLIB_EXPORT viewMeasureOption(const char* name,Measurement* option);
int DEBUS_XCPLIB_EXPORT getECUInfoOfCAN(CanParameters* info);
int DEBUS_XCPLIB_EXPORT getDaqMeasureInfo(Daq* daqInfo);
int DEBUS_XCPLIB_EXPORT setXcpCommParamit(XCPHandle h, char* port, bool useCanFd, bool isBrs,const CanParameters* canPara,const Daq* daqInfo);
int DEBUS_XCPLIB_EXPORT getDaqChannelInfo(int chanel,QString &channelName,QString &channelNumber,uint64_t &cycle);
int DEBUS_XCPLIB_EXPORT readCalibrationValue(XCPHandle h,const char* name,std::vector<Variant>&,CalibrationValueDimention* dimetion);
int DEBUS_XCPLIB_EXPORT readCalibrationValueByIndex(XCPHandle h,const char* name, std::vector<Variant>&, CalibrationValueDimention* dimetion, uint32_t fromIndex, uint32_t readNumber);
int DEBUS_XCPLIB_EXPORT getA2lSegmentInfomation(QList<QPair<QString,QList<Page>>> & segList);
void DEBUS_XCPLIB_EXPORT setMeasuredDaqValueCallbackObj(XCPHandle h,DaqCalcValueCallBack function);

int  DEBUS_XCPLIB_EXPORT SetStimElementValueCallbackObj(XCPHandle h, int channel, StimElementValueCallbackObj);
int  DEBUS_XCPLIB_EXPORT getA2lVersion(QString& version);
int  DEBUS_XCPLIB_EXPORT getEcuVersion(QMap<QString,QString> &versionAndProjectNo);
int  DEBUS_XCPLIB_EXPORT getA2lCreateDateTime(QString &dateTime);
int  DEBUS_XCPLIB_EXPORT setRawDataCallbackObj(XCPHandle h,RawDataCallbackObj);
int  DEBUS_XCPLIB_EXPORT getXcpAg(XCPHandle h,int &ag);
int  DEBUS_XCPLIB_EXPORT getBytesOrders(XCPHandle h,bool &isBigOrder);

#ifdef __cplusplus
}
#endif
#endif // SDEVXCPLIB_C___H
