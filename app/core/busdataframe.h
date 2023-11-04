#ifndef BUSDATAFRAME_H
#define BUSDATAFRAME_H

#include <QString>
#include "wizbus_basic_c++.h"
#include "framedata.h"

//总线数据帧
struct BusDataFrame
{
public:
    enum class FrameType {Can,Lin};
    BusDataFrame() = default;
    BusDataFrame(BusDataFrame::FrameType type,const std::shared_ptr<RxDataMessage> &msg);


    quint64 time;
    QString vname;
    QString signame;
    quint32 id;
    FrameType frametype;
    bool iscanfd;
    bool isbrs;
    bool istx;
    QString info;
    QByteArray data;

    QMap<QString,SigValueInfo> sigmap;
};

#endif // BUSDATAFRAME_H
