#ifndef LDFFRAMES_H
#define LDFFRAMES_H

#include "Debus_Types.h"
#include "LdfFile.h"
#include "autosarArxmlHandle.h"

using namespace DeBusDevice;
class LdfFrames
{
public:
    LdfFrames();
    ~LdfFrames();
    bool loadLdf(const char* ldfPath);

    ASAM::LDF::File* getLdf()const;

    int calSignalRawValue(const QString frameName, const QString sigName, const uint8_t *data, const uint16_t len, c_uint64_t &ret);
    int calSignalPhyValue(const QString frameName, const QString sigName, const uint8_t *data,const uint16_t len,double& ret);

    int getSignalRawValue(const QString frameName, const QString sigName, c_uint64_t &ret);
    int getSignalPhyValue(const QString frameName, const QString sigName,double& ret);

    int generateData(const QString& frameName,uint32_t& id,std::vector<uint8_t>&);
    int setSigRawValue(const QString frameName, const QString sigName, c_uint64_t value);
    int setSigPhyValue(const QString frameName, const QString sigName, double value);

    int setSigPhyValueToFrameRaw(const QString frameName, const QString sigName, double value,uint8_t *data,const uint16_t len);
    int setSigRawValueToFrameRaw(const QString frameName, const QString sigName, uint64_t value,uint8_t *data,const uint16_t len);
    void CalcLinMsgById(int,const MessageID &, std::string & msgName);
    int getFrameInfo(const QString&,DbFrameInfo* msgInfo);
    int getSignalInfo(const QString&,const QString&,DbSignalInfo* msgInfo);
private:
    ASAM::LDF::File* ldfFile=nullptr;
    AutosarArxmlHandle* autosarArxmlFile=nullptr;


};

#endif // LDFFRAMES_H
