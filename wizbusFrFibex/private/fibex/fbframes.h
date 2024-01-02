#ifndef FBFRAMES_H
#define FBFRAMES_H
#include <QMap>
#include "FibexFile.h"

//struct FBFramesInfo
//{
//    xl_device_t *device;
//    QMap<QString, ASAM::FIBEX::FBFrame*> FBFramesMap;
//};


#define SIGNAME_LEN      120
#define SIGDESP_LEN      500
#define SIGVALUE_LEN     200
#define SIGVALRANGE_NUM  100
#define SIGUNIT_LEN      80
#define SIGNNODE_LEN     80

#define FRAMENAME_LEN    120
#define FRAMENODE_LEN    80
#define FRAMESIG_NUM     500
#define FRAMERCV_NUM     30

struct FibexSignalInfo
{
    char name[SIGNAME_LEN];
    char description[SIGDESP_LEN];
    double defaultValue;
    char valueRange[SIGVALRANGE_NUM][SIGVALUE_LEN];
    quint8 valueRangeNum;
    double minPhyValue;
    double maxPhyValue;
    char unit[SIGUNIT_LEN];
    double factor;
    double offset;
    char transmitter[SIGNNODE_LEN];
    char receivers[FRAMERCV_NUM][SIGNNODE_LEN];
    quint8 receiversNum;
};

struct FibexFrameInfo
{
    qint32 slotId;
    qint16 baseCycle;
    qint16 cycleRepetition;
    qint16 cycleCounter;
    quint32 cycleTime;
    bool isTimeTriggered;
    char name[FRAMENAME_LEN];
    char transmitter[FRAMENODE_LEN];
    char receivers[FRAMERCV_NUM][FRAMENODE_LEN];
    quint8 receiverNum;
    FibexSignalInfo signalsList[FRAMESIG_NUM];
    quint8 signalsNum;
};

struct FramesInNode
{
    QMap<QString, ASAM::FIBEX::FBFrame*> inputFrames;
    QMap<QString, ASAM::FIBEX::FBFrame*> outputFrames;
};

class FBFrames
{
public:
    FBFrames();
     QMap<QString, ASAM::FIBEX::FBFrame*> FBFramesInfoMap;
     QMap<QString, FramesInNode> FBFrmsInNodeMap;   //node name; FramesInNode
     uint64_t getSignalRawValue(const QString frameName, const QString sigName, const uint8_t *data);
     double getSignalPhyValue(const QString frameName, const QString sigName, const uint8_t *data);
};

#endif // FBFRAMES_H
