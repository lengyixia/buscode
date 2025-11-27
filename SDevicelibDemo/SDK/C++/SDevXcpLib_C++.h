#ifndef SDEVXCPLIB_CH
#define SDEVXCPLIB_CH

#include "SDevXcplib_global.h"
#include "SDevXcpA2lLib.h"
#include "SDevXcpGlobalDefine.h"
#include "SDevXcpErrorDefine.h"

using namespace  std;
#ifdef __cplusplus
extern "C"{
#endif

//functions only for C++
int SDEV_XCPLIB_EXPORT getOptionCmd(QMap<quint8,QPair<QString,bool>> &optionanCmd);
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
#endif // SDEVXCPLIB_C___H
