#ifndef FBFRAMES_H
#define FBFRAMES_H
#include <QMap>
#include "FibexFile.h"
#include "wizbus_message.h"
#include "arxmlhandle.h"
#include "wizbus_FixbexType.h"


struct FramesInNode
{
    QMap<QString, ASAM::FIBEX::FBFrame*> inputFrames;
    QMap<QString, ASAM::FIBEX::FBFrame*> outputFrames;
};

class ChnFibex
{
public://funcitons
     ChnFibex(const std::string& chname);
    ~ChnFibex();
     bool loadFibex(const char *fibexPath);
     std::function<void (int, wizbus::MessageID &, std::string &)> getCalcIdFunc();

     int calSignalRawValue(const QString& frameName, const QString& sigName, const uint8_t *data,uint16_t dataLen,uint64_t& ret);
     int calSignalPhyValue(const QString& frameName, const QString& sigName, const uint8_t *data,uint16_t dataLen,double& ret);
     void setFibex(ASAM::FIBEX::File * file);
     void setArxmlHandle(ArxmlHandle * file);
     ASAM::FIBEX::File* fibexHandle();
     void getFrEcuList(QStringList &list);
     int  mkSendFrameCmd(const QString& frameName,int index,wb_uint8_t option,std::vector<wbByteArray>& cmdList);
     int  mkSendFrameCmd(const FibexFrameKey& key,int index,wb_uint8_t option,const wbByteArray& data,std::vector<wbByteArray>& cmdList);
     int  mkSendFrameCmd(const FibexFrameKey& key,int index,wb_uint8_t option,std::vector<wbByteArray>& cmdList);
     int generateData(const QString& frameName, wbByteArray &arr);

     int setSigPhyValueToFrameRaw(const QString& frameName, const QString& sigName, double value,uint8_t *data,const uint16_t len);
     int setSigRawValueToFrameRaw(const QString& frameName, const QString& sigName, uint64_t value,uint8_t *data,const uint16_t len);
     int setSigPhyValue(const QString& frameName, const QString& sigName, double value);
     int setSigRawValue(const QString& frameName, const QString& sigName, uint64_t value);
     int getSigPhyValue(const QString& frameName, const QString& sigName, double* value);
     int getSigRawValue(const QString& frameName, const QString& sigName, uint64_t* value);
     void getAllFrameNames(QStringList& list);
     void getAllFrameNamesInEcu(const QString& ecuname,QStringList& list,bool idOut);
     void getAllSignalNames(QStringList& list);
     int getSigsInFrame(const QString& frameName,QStringList& list);
     int getFrFrameInfo(const QString& frameName, FibexFrameInfo *info);
     int getFrSignalInfo(const QString& sigName, FibexSignalInfo *info);
     int getFrMsgIdByName(const QString& frameName,wizbus::MessageID &id);

private:
     void CalcFrMesageId(int,wizbus::MessageID& id,std::string& framename);
     QMap<QString, ASAM::FIBEX::FBFrame*> FBFramesInfoMap;
     QMap<QString, FramesInNode> FBFrmsInNodeMap;
     //同一时间最多只会有地址
     ASAM::FIBEX::File* fibexFile;
     ArxmlHandle* arxmlFile;


     std::string m_ChnName;

     bool isUserFibex=false;
     std::vector<uint8_t> mkNoCounterMsgCmd(ASAM::FIBEX::FBFrame *fbFrame,int index,wb_uint8_t option);
     std::vector<uint8_t> mkNoCounterMsgCmd(const FibexFrameKey& key,int index,wb_uint8_t option,const wbByteArray& data);
     std::vector<uint8_t> mkCounterMsgCmd(ASAM::FIBEX::FBFrame *fbFrame, int index, int counter, wb_uint8_t option, const std::vector<uint8_t>& data);

};

#endif // FBFRAMES_H
