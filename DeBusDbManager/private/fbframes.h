#ifndef FBFRAMES_H
#define FBFRAMES_H
#include <QMap>
#include "FibexFile.h"
#include "Debus_Types.h"
#include "autosarArxmlHandle.h"


struct FramesInNode
{
    QMap<QString, ASAM::FIBEX::FBFrame*> inputFrames;
    QMap<QString, ASAM::FIBEX::FBFrame*> outputFrames;
};

using namespace DeBusDevice;
class ChnFibex
{
public://funcitons
     ChnFibex(const std::string& chname);
    ~ChnFibex();
     bool loadFibex(const char *fibexPath);
     std::function<void (int, MessageID &, std::string &)> getCalcIdFunc();

     int calSignalRawValue(const QString& frameName, const QString& sigName, const uint8_t *data,uint16_t dataLen,c_uint64_t& ret);
     int calSignalPhyValue(const QString& frameName, const QString& sigName, const uint8_t *data,uint16_t dataLen,double& ret);
     void setFibex(ASAM::FIBEX::File * file);
     void setAutosarArxmlHandle(AutosarArxmlHandle * file);
     ASAM::FIBEX::File* fibexHandle();
     void getFrEcuList(QStringList &list);
     int  mkSendFrameCmd(const QString& frameName,int index,c_uint8_t option,c_uint8_t operateCode,c_uint8_t canBeSaved,std::vector<uByteArray>& cmdList);
     int  mkSendFrameCmd(const FibexFrameKey& key, int index, c_uint8_t option, c_uint8_t operateCode,c_uint8_t canBeSaved, const uByteArray& data, std::vector<uByteArray>& cmdList);
     int generateData(const QString& frameName, uByteArray &arr);

     int setSigPhyValueToFrameRaw(const QString& frameName, const QString& sigName, double value,uint8_t *data,const uint16_t len);
     int setSigRawValueToFrameRaw(const QString& frameName, const QString& sigName, uint64_t value,uint8_t *data,const uint16_t len);
     int setSigPhyValue(const QString& frameName, const QString& sigName, double value);
     int setSigRawValue(const QString& frameName, const QString& sigName, c_uint64_t value);
     int getSigPhyValue(const QString& frameName, const QString& sigName, double* value);
     int getSigRawValue(const QString& frameName, const QString& sigName, c_uint64_t *value);
     void getAllFrameNames(QStringList& list);
     void getAllFrameNamesInEcu(const QString& ecuname,QStringList& list,bool idOut);
     void getAllSignalNames(QStringList& list);
     int getSigsInFrame(const QString& frameName,QStringList& list);
     int getFrFrameInfo(const QString& frameName, FibexFrameInfo *info);
     int getFrSignalInfo(const QString& sigName, FibexSignalInfo *info);
     int getFrMsgIdByName(const QString& frameName,MessageID &id);

private:
     void CalcFrMesageId(int,DeBusDevice::MessageID& id,std::string& framename);
     QMap<QString, ASAM::FIBEX::FBFrame*> FBFramesInfoMap;
     QMap<QString, FramesInNode> FBFrmsInNodeMap;
     //同一时间最多只会有地址
     ASAM::FIBEX::File* fibexFile;
     AutosarArxmlHandle* autosarArxmlFile;


     std::string m_ChnName;

     bool isUserFibex=false;
     std::vector<uint8_t> mkNoCounterMsgCmd(ASAM::FIBEX::FBFrame *fbFrame,int index,c_uint8_t option,c_uint8_t operateCode,c_uint8_t canBeSaved);
     std::vector<uint8_t> mkNoCounterMsgCmd(const FibexFrameKey& key,int index,c_uint8_t option,c_uint8_t operateCode,c_uint8_t canBeSaved,const uByteArray& data);
     std::vector<uint8_t> mkCounterMsgCmd(ASAM::FIBEX::FBFrame *fbFrame, int index, int counter, c_uint8_t option,c_uint8_t operateCode,c_uint8_t canBeSaved, const std::vector<uint8_t>& data);

};

#endif // FBFRAMES_H
