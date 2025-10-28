#ifndef BLFLOGPARSER_H
#define BLFLOGPARSER_H


#include <memory>
#include <QString>
#include <QMap>
#include "binlog.h"
class BusDataFrame;

//解析BLF日志的类
//主要功能：提供解析各种帧的函数，可以方便的计算出界面中需要显示的3种时间
class BlfLogParser
{
public:
    BlfLogParser(qint64 recordTime);

    std::shared_ptr<BusDataFrame> parseObjectToCanFrame(const VBLCANMessage1 &canMsg);
    std::shared_ptr<BusDataFrame> parseObject2ToCanFrame(const VBLCANMessage2_t &canMsg);
    std::shared_ptr<BusDataFrame> parseErrObjectToCanFrame(const VBLCANErrorFrameExt &canMsg);
    std::shared_ptr<BusDataFrame> parseObjectToCanFdFrame(const VBLCANFDMessage64_1 &canFdMsg);
    std::shared_ptr<BusDataFrame> parseObjectToCanFdFrame(const VBLCANFDMessage64_2 &canFdMsg);
    std::shared_ptr<BusDataFrame> parseObjectToCanFdFrame(const VBLCANFDMessage &canFdMsg);
    std::shared_ptr<BusDataFrame> parseErrObjectToCanFdFrame(const VBLCANFDErrorFrame64 &canFdMsg);
    std::shared_ptr<BusDataFrame> parseObjectToLinFrame(const VBLLINMessage &linMsg);
    std::shared_ptr<BusDataFrame> parseObject2ToLinFrame(const VBLLINMessage2 &linMsg);
    std::shared_ptr<BusDataFrame> parseObjectToFxrFrame(const VBLFLEXRAYVFrReceiveMsg &fxrMsg);
    std::shared_ptr<BusDataFrame> parseObjectExToFxrFrame(const VBLFLEXRAYVFrReceiveMsgEx &fxrMsg);

private:
    qint64 calRelativeTime(const QString &key,qint64 absolutTime);
    qint64 calCurrentTime(qint64 absolutTime);
    qint64 m_recordTime;  //文件录制时间(目前也是第一帧的时间)
    QMap<QString,qint64> m_lastTimeMap;
};

class AscLogParser
{
public:
    AscLogParser();
    std::shared_ptr<BusDataFrame> parseObjectToFrame(QString &line);
    quint64 getTimeStamp();
    void setTimeStamp(quint64 &time);

private:
    qint64 calRelativeTime(const QString &key, qint64 absolutTime);
    qint64 calCurrentTime(qint64 absolutTime);
    QMap<QString,qint64> m_lastTimeMap;

    quint64 m_originalTimeStamp = 0;
    QMap<QString, int> monthMap;
};

#endif // BLFLOGPARSER_H
