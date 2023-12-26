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
    double showTime = 0.0; //显示时间
    QString msgname;
    QString vname;
    quint32 id;
    FrameType frametype;
    bool istx;
    int datalen;
    QByteArray data;
    QString info;

    QMap<QString,SigValueInfo> sigmap;

    //can独有
    bool iscanfd;
    bool isbrs;

private:
    void fillCanSigInfo();
};

#endif // BUSDATAFRAME_H
