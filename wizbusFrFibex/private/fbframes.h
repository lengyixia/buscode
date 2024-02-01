#ifndef FBFRAMES_H
#define FBFRAMES_H
#include <QMap>
#include "FibexFile.h"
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
     std::function<void (int, wizbus::MessageID &, std::string &)> getCalcIdFunc();
     QMap<QString, ASAM::FIBEX::FBFrame*> FBFramesInfoMap;
     QMap<QString, FramesInNode> FBFrmsInNodeMap;   //node name; FramesInNode
     uint64_t getSignalRawValue(const QString frameName, const QString sigName, const uint8_t *data);
     double getSignalPhyValue(const QString frameName, const QString sigName, const uint8_t *data);
     ASAM::FIBEX::File *getFibex()const;
     void setFibex(ASAM::FIBEX::File * file);
     int  mkSendFrameCmd(const QString& frameName,int index,std::vector<wbByteArray>& cmdList);
     std::vector<uint8_t> generateData(ASAM::FIBEX::FBFrame *fbFrame);

 private:
     void CalcFrMesageId(int,wizbus::MessageID& id,std::string& framename);
     ASAM::FIBEX::File* fibexFile;
     std::string m_ChnName;

     bool isUserFibex=false;
     std::vector<uint8_t> mkNoCounterMsgCmd(ASAM::FIBEX::FBFrame *fbFrame,int index);
     std::vector<uint8_t> mkCounterMsgCmd(ASAM::FIBEX::FBFrame *fbFrame,int index,int counter,const std::vector<uint8_t>& data);

};

#endif // FBFRAMES_H
