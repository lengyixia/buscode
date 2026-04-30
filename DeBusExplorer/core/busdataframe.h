#ifndef BUSDATAFRAME_H
#define BUSDATAFRAME_H

#include <QString>
#include "Debus_Types.h"
#include "framedata.h"

using namespace DeBusDevice;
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
    bool isDiagnoseData();
    QString getFrameKey();
    QString getFlexrayChannel();
    BUSPROTOCOL getProtocol()const;
    const QMap<QString, SigValueInfo> &getSigMap();
    QString getFrameName();
    void sendMessage();
    QString getLinChecksum();
    QString vChnName;
    std::shared_ptr<RxDataMessage> rxMsg;
    //时间都精确到微秒
    qint64 absolutTime;         //项目的时间
    //用于 folder模式
    qint64 relativeTime;        //相对上一个id相同帧的时间间隔
    qint64 currentTime = 0;     //下位机回上来的时间戳
    c_uint8_t m_linChecksum{0};

private:
    void fillCanDbFrameNameInfo();
    void fillLinDbFrameNameInfo();
    void fillFxrDbFrameNameInfo();

    void fillDbSigInfo();
    void fillCanDbSigInfo();
    void fillLinDbSigInfo();
    void fillFxrDbSigInfo();

    void sendCanMessage();
    void sendLinMessage();
    void sendFxrMessage();

    QMap<QString,SigValueInfo> sigMap;
    bool frameNameHasAnlasis=false;
    bool sigMapHasAnlysis=false;
};
typedef BusDataFrame* BusDataFrameptr;

typedef QSharedPointer<std::vector<std::shared_ptr<BusDataFrame>>> PDataFrames;
Q_DECLARE_METATYPE(BusDataFrame);
Q_DECLARE_METATYPE(BusDataFrameptr);

#endif // BUSDATAFRAME_H
