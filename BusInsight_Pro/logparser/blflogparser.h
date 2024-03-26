#ifndef BLFLOGPARSER_H
#define BLFLOGPARSER_H

#include "binlog.h"

#include <memory>
#include <QString>
#include <QMap>
class BusDataFrame;

class BlfLogParser
{
public:
    BlfLogParser(qint64 recordTime);

    std::shared_ptr<BusDataFrame> parseObjectToCanFrame(const VBLCANMessage1 &canMsg);
    std::shared_ptr<BusDataFrame> parseObjectToCanFdFrame(const VBLCANFDMessage64_1 &canFdMsg);
    std::shared_ptr<BusDataFrame> parseObjectToLinFrame(const VBLLINMessage2 &linMsg);
    std::shared_ptr<BusDataFrame> parseObjectToFxrFrame(const VBLFLEXRAYVFrReceiveMsgEx &fxrMsg);

private:
    qint64 calRelativeTime(const QString &key,qint64 absolutTime);
    qint64 calCurrentTime(qint64 absolutTime);
    qint64 m_recordTime;    //文件录制时间
    qint64 m_firstTime;     //第一帧的时间
    QMap<QString,qint64> m_lastTimeMap;
    bool m_isFirst;
};

#endif // BLFLOGPARSER_H
