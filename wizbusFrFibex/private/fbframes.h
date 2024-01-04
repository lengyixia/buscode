#ifndef FBFRAMES_H
#define FBFRAMES_H
#include <QMap>
#include "FibexFile.h"
#include <QSharedPointer>
#include "wizbus_message.h"


struct FramesInNode
{
    QMap<QString, ASAM::FIBEX::FBFrame*> inputFrames;
    QMap<QString, ASAM::FIBEX::FBFrame*> outputFrames;
};

class ChnFibex
{
public:
     ChnFibex(const std::string& chname);
    ~ChnFibex();
     bool loadFibex(const char *fibexPath);
     QMap<QString, ASAM::FIBEX::FBFrame*> FBFramesInfoMap;
     QMap<QString, FramesInNode> FBFrmsInNodeMap;   //node name; FramesInNode
     uint64_t getSignalRawValue(const QString frameName, const QString sigName, const uint8_t *data);
     double getSignalPhyValue(const QString frameName, const QString sigName, const uint8_t *data);
     QSharedPointer<ASAM::FIBEX::File> getFibex()const;

     int  startSendFrame(const QString& frameName);
     int  stopSendFrame(const QString& frameName);
     int  delFrame(const QString& frameName);
     int  saveFrame(const QString& frameName);

 private:
     void CalcFrMesageId(wizbus::MessageID& id,std::string& framename);
     QSharedPointer<ASAM::FIBEX::File> fibexFile=nullptr;
     std::string m_ChnName;

     std::vector<std::vector<uint8_t>> makeSendFrMsgCmd(const QString& frameName);

     int  requesetMsgIndex(ASAM::FIBEX::FBFrame *fbFrame,bool willdel=false);
     int  requesetMsgIndex(const wizbus::MessageID& id,bool willdel=false);

     std::vector<uint8_t> mkNoCounterMsgCmd(ASAM::FIBEX::FBFrame *fbFrame,int index);
     std::vector<uint8_t> mkCounterMsgCmd(ASAM::FIBEX::FBFrame *fbFrame,int index,int counter,const std::vector<uint8_t>& data);

     std::vector<uint8_t> generateData(ASAM::FIBEX::FBFrame *fbFrame);
};

#endif // FBFRAMES_H
