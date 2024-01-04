#ifndef FBFRAMES_H
#define FBFRAMES_H
#include <QMap>
#include "FibexFile.h"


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
