#ifndef FRFEXBEXTYPE_H
#define FRFEXBEXTYPE_H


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

typedef unsigned char uint8;
typedef unsigned long uint32;
typedef unsigned long long uint64;
typedef long long int64;
typedef unsigned short uint16;

struct FibexSignalInfo
{
    char name[SIGNAME_LEN];
    char description[SIGDESP_LEN];
    double defaultValue;
    char valueRange[SIGVALRANGE_NUM][SIGVALUE_LEN];
    uint8 valueRangeNum;
    double minPhyValue;
    double maxPhyValue;
    char unit[SIGUNIT_LEN];
    double factor;
    double offset;
    char transmitter[SIGNNODE_LEN];
    char receivers[FRAMERCV_NUM][SIGNNODE_LEN];
    uint8 receiversNum;
};

struct FibexFrameInfo
{
    uint32 slotId;
    uint16 baseCycle;
    uint16 cycleRepetition;
    uint16 cycleCounter;
    uint32 cycleTime;
    bool isTimeTriggered;
    char name[FRAMENAME_LEN];
    char transmitter[FRAMENODE_LEN];
    char receivers[FRAMERCV_NUM][FRAMENODE_LEN];
    uint8 receiverNum;
    FibexSignalInfo signalsList[FRAMESIG_NUM];
    uint8 signalsNum;
};
#endif // FRFEXBEXTYPE_H
