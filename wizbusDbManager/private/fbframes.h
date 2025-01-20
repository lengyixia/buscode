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
     int calSignalRawValue(const QString frameName, const QString sigName, const uint8_t *data,uint16_t dataLen,uint64_t& ret);
     int calSignalPhyValue(const QString frameName, const QString sigName, const uint8_t *data,uint16_t dataLen,double& ret);
     ASAM::FIBEX::File *getFibex()const;
     void setFibex(ASAM::FIBEX::File * file);
     int  mkSendFrameCmd(const QString& frameName,int index,wb_uint8_t option,std::vector<wbByteArray>& cmdList);
     int  mkSendFrameCmd(const FibexFrameKey& key,int index,wb_uint8_t option,const wbByteArray& data,std::vector<wbByteArray>& cmdList);
     int  mkSendFrameCmd(const FibexFrameKey& key,int index,wb_uint8_t option,std::vector<wbByteArray>& cmdList);
     std::vector<uint8_t> generateData(ASAM::FIBEX::FBFrame *fbFrame);

     int setSigPhyValueToFrameRaw(const QString frameName, const QString sigName, double value,uint8_t *data,const uint16_t len);
     int setSigRawValueToFrameRaw(const QString frameName, const QString sigName, uint64_t value,uint8_t *data,const uint16_t len);

 private:
     void CalcFrMesageId(int,wizbus::MessageID& id,std::string& framename);
     ASAM::FIBEX::File* fibexFile;
     std::string m_ChnName;

     bool isUserFibex=false;
     std::vector<uint8_t> mkNoCounterMsgCmd(ASAM::FIBEX::FBFrame *fbFrame,int index,wb_uint8_t option);
     std::vector<uint8_t> mkNoCounterMsgCmd(const FibexFrameKey& key,int index,wb_uint8_t option,const wbByteArray& data);
     std::vector<uint8_t> mkCounterMsgCmd(ASAM::FIBEX::FBFrame *fbFrame, int index, int counter, wb_uint8_t option, const std::vector<uint8_t>& data);

};

#endif // FBFRAMES_H
