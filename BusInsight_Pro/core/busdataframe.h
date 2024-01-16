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
    ~BusDataFrame() {qDebug() << __func__;}

    static void clearLastTime() { m_startTime = 0; m_lastTime.clear(); }
    QString getFrameTypeStr();
    void fillSigInfo();

    //时间都精确到毫秒
    qint64 absolutTime;
    qint64 relativeTime;
    qint64 currentTime = 0;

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
    qint64 calAbsoluteTime();
    qint64 calRelativeTime();

    static qint64 m_startTime;              //项目开始的时间(收到第一帧算开始)
    static QMap<QString,qint64> m_lastTime; //每个vname:id最后收到的时间
};

#endif // BUSDATAFRAME_H
