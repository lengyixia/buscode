#ifndef STATISTICSDATA_H
#define STATISTICSDATA_H

#include <QtGlobal>

struct CanStatisticsData
{
    double busLoad = 0.0;           //负载率
    quint32 allSendCount = 0;       //所有发送的帧
    quint32 allRecvCount = 0;       //所有接收的帧
    quint32 stdFrameCount = 0;      //标准帧
    quint32 fdFrmaeCount = 0;       //fd帧
    quint32 standardFrameCount = 0; //标准帧
    quint32 extendedFrameCount = 0; //扩展帧
    quint32 errorFrameCount = 0;    //错误帧
    quint32 discardFrameCount = 0;  //丢弃帧
};

#endif // STATISTICSDATA_H
