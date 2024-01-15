#ifndef FRFEXBEXTYPE_H
#define FRFEXBEXTYPE_H
#include "wizbus_types.h"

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
    wb_uint8_t valueRangeNum;
    double minPhyValue;
    double maxPhyValue;
    char unit[SIGUNIT_LEN];
    double factor;
    double offset;
    char transmitter[SIGNNODE_LEN];
    char receivers[FRAMERCV_NUM][SIGNNODE_LEN];
    wb_uint8_t receiversNum;
};

struct FibexFrameInfo
{
    wb_uint32_t slotId;
    wb_uint16_t baseCycle;
    wb_uint16_t cycleRepetition;
    wb_uint16_t cycleCounter;
    wb_uint32_t cycleTime;
    bool isTimeTriggered;
    char name[FRAMENAME_LEN];
    char transmitter[FRAMENODE_LEN];
    char receivers[FRAMERCV_NUM][FRAMENODE_LEN];
    wb_uint8_t receiverNum;
    FibexSignalInfo signalsList[FRAMESIG_NUM];
    wb_uint8_t signalsNum;
};
#endif // FRFEXBEXTYPE_H
