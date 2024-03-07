#ifndef BUSDATAFRAME_H
#define BUSDATAFRAME_H

#include <QString>
#include "wizbus_basic_c++.h"
#include "framedata.h"

//总线数据帧
struct BusDataFrame
{
public:
    BusDataFrame();
    BusDataFrame(const std::shared_ptr<RxDataMessage> &msg);

    static void clearLastTime() { m_startTime = 0; m_lastTime.clear(); }
    void fillDbInfo();
    quint32 getId();
    QString getIdStr();
    QString getFrameTypeStr();
    bool isBrs();
    QString getBrsStr();
    QString getCycleStr();
    QString getInfo();

    std::shared_ptr<RxDataMessage> rxMsg;
    QMap<QString,SigValueInfo> sigMap;

    QString vChnName;
    QString nodeName;   //消息所在数据库的节点名称
    //时间都精确到毫秒
    qint64 absolutTime;
    qint64 relativeTime;
    qint64 currentTime = 0;

private:
    void fillCanDbInfo();
    void fillLinDbInfo();
    void fillFxrDbInfo();
    qint64 calAbsoluteTime();
    qint64 calRelativeTime();

    static qint64 m_startTime;              //项目开始的时间(收到第一帧算开始)
    static QMap<QString,qint64> m_lastTime; //每个vname:id最后收到的时间
};

#endif // BUSDATAFRAME_H
