#ifndef REPLAYFILTER_H
#define REPLAYFILTER_H

#include <QObject>
#include "xcommdefine.h"
//#include "libqtdbc/inc/Network.h"
#include <QSet>
#include "libqtfibex/inc/FibexKey.h"

#include "xtrigger.h"

class SimulationReplayFrame;
class QStandardItemModel;
class IProject;
class XDialogNodeSelect;
class FilterMsgsSet;

enum ReplayMode {
    ReplayRx,
    ReplayTx,
    ReplayRxAndTx
};

class FilterMsgsSet {
public:
    explicit FilterMsgsSet(){}
    bool contains(quint32 id) {
        return onlyID.contains(id);
    }

    bool contains(FibexFrameKey msgKey)
    {
        return m_FRSet.contains(msgKey);
    }

    void clear() {
        onlyID.clear();
        m_FRSet.clear();
    }

    void remove(quint32 id) {
        onlyID.remove(id);
    }

    void remove(FibexFrameKey msgKey) {
        m_FRSet.remove(msgKey);
    }

    void insertOnlyId(quint32 id) {
        onlyID.insert(id);
    }

    void insert(FibexFrameKey msgKey)
    {
        m_FRSet.insert(msgKey);
    }
private:    
    QSet<quint32> onlyID;  //当Flexray过滤包含该ID的所有帧时，也存在这里
    QSet<FibexFrameKey> m_FRSet;  //过滤Flexray普通帧 ID,OFFSET REPETITION
};

class ReplayConfig
{
public:
    explicit ReplayConfig();
    void addMsg(quint32 id);
    void addMsg(FibexFrameKey msgKey);
    void removeMsg(quint32 id);
    void removeMsg(FibexFrameKey msgKey);
    void clear();
    bool contains(quint32 id);
    bool contains(const FibexFrameKey& msgKey);
    void setReplayMode(const ReplayMode &replayMode);
    bool isValidMsg(quint32 id, int bus, ReplayMode dir);
    bool isValidMsg(FibexFrameKey msgKey, ReplayMode dir);
    void setIsExCluded(bool isExCluded);
    bool getIsOnLine()const{return m_isOnLine;}
    void setIsOneLine(bool b){m_isOnLine=b;}

    qint16 getReplayCycles()const{return m_replayCyclys;}
    void setReplayCycles(qint16 times){m_replayCyclys=times;}

    quint32 getTimeBetwenTwoCycle()const{return m_timeBetwonTwoCycle;}
    void setTimeBetwenTwoCycle(quint32 value){ m_timeBetwonTwoCycle=value;}

    quint8 getSpeed()const{return m_speed;}
    void setSpeed(quint8 spd){
        if(spd)
            m_speed=spd;}

    bool ifNeedSend(const XFrameData& data);

    void setLogPath(const QString& path){m_logPath=path;}
    const QString& getLogPath()const{return m_logPath;}

signals:

public slots:

private:

    bool checkModeOk(bool isRx);
    bool m_isOnLine;      //是否在线回放
    qint16 m_replayCyclys;  //循环次数
    quint32 m_timeBetwonTwoCycle;//2次循环之间间隔
    quint8  m_speed=1; //倍速

    bool m_isExCluded;
    FilterMsgsSet m_filterSet;
    ReplayMode m_replayMode;
    QString m_logPath;


};
#endif // REPLAYFILTER_H
