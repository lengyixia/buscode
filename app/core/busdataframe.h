#ifndef BUSDATAFRAME_H
#define BUSDATAFRAME_H

#include <QString>
#include "wizbus_basic_c++.h"
#include "framedata.h"

//总线数据帧
struct BusDataFrame
{
public:
    enum class FrameType {Can,Lin,Fxr,Eth};
    BusDataFrame() = default;
    BusDataFrame(BusDataFrame::FrameType type,const std::shared_ptr<RxDataMessage> &msg);

    QString getFrameTypeStr();
    void fillSigInfo();

    quint64 time;
    QString vname;
    QString msgname;
    quint32 id;
    FrameType frametype;
    bool iscanfd;
    bool isbrs;
    bool istx;
    QString info;
    int datalen;
    QByteArray data;

    double showTime = 0.0; //显示时间
    QMap<QString,SigValueInfo> sigmap;

private:
    void fillCanSigInfo();
};

#endif // BUSDATAFRAME_H
