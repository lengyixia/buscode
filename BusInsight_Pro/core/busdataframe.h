#ifndef BUSDATAFRAME_H
#define BUSDATAFRAME_H

#include <QString>
#include "wizbus_basic_c++.h"
#include "framedata.h"

//总线数据帧
//主要功能：扩充从sdk中收到的RxDataMessage数据，添加了程序中会用到的3种时间，以及该帧对应的数据库中的信号信息
struct BusDataFrame
{
public:
    BusDataFrame();
    BusDataFrame(const std::shared_ptr<RxDataMessage> &msg);

    quint32 getId();
    QString getIdStr();
    QString getFrameTypeStr();
    bool isBrs();
    QString getBrsStr();
    QString getCycleStr();
    QString getInfo();
    QString getFrameKey();


    void fillDbInfo();
    void sendMessage();

    std::shared_ptr<RxDataMessage> rxMsg;
    QMap<QString,SigValueInfo> sigMap;

    QString vChnName;
    QString nodeName;   //消息所在数据库的节点名称
    //时间都精确到微秒
    qint64 absolutTime;         //项目的时间
    qint64 relativeTime;        //相对上一个id相同帧的时间间隔
    qint64 currentTime = 0;     //下位机回上来的时间戳

private:
    void fillCanDbInfo();
    void fillLinDbInfo();
    void fillFxrDbInfo();

    void sendCanMessage();
    void sendLinMessage();
    void sendFxrMessage();
};
typedef BusDataFrame* BusDataFrameptr;
Q_DECLARE_METATYPE(BusDataFrame);
Q_DECLARE_METATYPE(BusDataFrameptr);

#endif // BUSDATAFRAME_H
