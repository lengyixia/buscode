#include "ldfframes.h"
#include "wizbus_error.h"
LdfFrames::LdfFrames(const QString &chnName):m_chnName(chnName) {

}

LdfFrames::~LdfFrames()
{
    if(!isUserLdf&&ldfFile)
        delete ldfFile;
}

bool LdfFrames::loadLdf(const char *ldfPath)
{
    if(!ldfFile)
    {
        ldfFile=new ASAM::LDF::File();
        isUserLdf=false;
    }
    return ldfFile->load(QString(ldfPath));
}

std::function<void (int, wizbus::MessageID &, std::string &)> LdfFrames::getCalcIdFunc()
{
     return std::bind(&LdfFrames::CalcLinMsgById,this,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3);
}

ASAM::LDF::File *LdfFrames::getLdf() const
{
    return ldfFile;
}

void LdfFrames::setLdf(ASAM::LDF::File *file)
{
    if(ldfFile)
        return;
    ldfFile=file;
    isUserLdf=true;
}

int LdfFrames::calSignalRawValue(const QString frameName, const QString sigName, const uint8_t *data, const uint16_t len, uint64_t &ret)
{
    if(!ldfFile)
        return DATABASE_NOT_LOADED;
    auto frm=ldfFile->network()->getFrameByName(frameName);
    if(!frm)
        return NAME_NOT_FOUND_IN_DATABASE;
    if(len<frm->size())
        return ERR_FUNCTION_WRONG_PARAMIT;
    if(!frm->mySignals().contains(sigName))
        return SIGNAL_NAME_NOT_FOUND;
    ret=frm->decode(data,sigName);
    return SUCCESS;
}

int LdfFrames::calSignalPhyValue(const QString frameName, const QString sigName, const uint8_t *data, const uint16_t len, double &ret)
{
    if(!ldfFile)
        return DATABASE_NOT_LOADED;
    auto frm=ldfFile->network()->getFrameByName(frameName);
    if(!frm)
        return NAME_NOT_FOUND_IN_DATABASE;
    if(len<frm->size())
        return ERR_FUNCTION_WRONG_PARAMIT;
    if(!frm->mySignals().contains(sigName))
        return SIGNAL_NAME_NOT_FOUND;
    auto raw=frm->decode(data,sigName);
    ret=frm->mySignals()[sigName].signal->rawToPhysicalValue(raw);
    return SUCCESS;
}

int LdfFrames::getSignalRawValue(const QString frameName, const QString sigName, wb_uint64_t &ret)
{
    if(!ldfFile)
        return DATABASE_NOT_LOADED;
    auto frm=ldfFile->network()->getFrameByName(frameName);
    if(!frm)
        return NAME_NOT_FOUND_IN_DATABASE;
    if(!frm->mySignals().contains(sigName))
        return SIGNAL_NAME_NOT_FOUND;
    ret=frm->mySignals()[sigName].signal->rawValue;
    return SUCCESS;
}

int LdfFrames::getSignalPhyValue(const QString frameName, const QString sigName, double &ret)
{
    if(!ldfFile)
        return DATABASE_NOT_LOADED;
    auto frm=ldfFile->network()->getFrameByName(frameName);
    if(!frm)
        return NAME_NOT_FOUND_IN_DATABASE;
    if(!frm->mySignals().contains(sigName))
        return SIGNAL_NAME_NOT_FOUND;
    ret=frm->mySignals()[sigName].signal->getPhyValue();
    return SUCCESS;
}

int LdfFrames::generateData(const QString &frameName, uint32_t &id, std::vector<uint8_t> &data)
{
    if(!ldfFile)
        return DATABASE_NOT_LOADED;
    auto frm=ldfFile->network()->getFrameByName(frameName);
    if(!frm)
        return NAME_NOT_FOUND_IN_DATABASE;
    id=frm->id();
    data.resize(frm->size(),0);

    for(auto& sig:frm->mySignals())
    {
      frm->encode(data.data(),sig.signal->rawValue,sig.signal->name());
    }

    return SUCCESS;
}

int LdfFrames::setSigRawValue(const QString frameName, const QString sigName, wb_uint64_t value)
{
    if(!ldfFile)
        return DATABASE_NOT_LOADED;
    auto frm=ldfFile->network()->getFrameByName(frameName);
    if(!frm)
        return NAME_NOT_FOUND_IN_DATABASE;
    if(!frm->mySignals().contains(sigName))
        return SIGNAL_NAME_NOT_FOUND;
    frm->mySignals()[sigName].signal->rawValue=value;
    return SUCCESS;
}

int LdfFrames::setSigPhyValue(const QString frameName, const QString sigName, double value)
{
    if(!ldfFile)
        return DATABASE_NOT_LOADED;
    auto frm=ldfFile->network()->getFrameByName(frameName);
    if(!frm)
        return NAME_NOT_FOUND_IN_DATABASE;
    if(!frm->mySignals().contains(sigName))
        return SIGNAL_NAME_NOT_FOUND;
    frm->mySignals()[sigName].signal->setPhyValue(value);
    return SUCCESS;
}

int LdfFrames::setSigPhyValueToFrameRaw(const QString frameName, const QString sigName, double value, uint8_t *data, const uint16_t len)
{
    if(!ldfFile)
        return DATABASE_NOT_LOADED;
    auto frm=ldfFile->network()->getFrameByName(frameName);
    if(!frm)
        return NAME_NOT_FOUND_IN_DATABASE;
    if(len<frm->size())
        return ERR_FUNCTION_WRONG_PARAMIT;
    if(!frm->mySignals().contains(sigName))
        return SIGNAL_NAME_NOT_FOUND;
    auto raw=frm->mySignals()[sigName].signal->physicalToRawValue(value);
    frm->encode(data,raw,QString(sigName));
    return SUCCESS;
}

int LdfFrames::setSigRawValueToFrameRaw(const QString frameName, const QString sigName, uint64_t value, uint8_t *data, const uint16_t len)
{

    if(!ldfFile)
        return DATABASE_NOT_LOADED;
    auto frm=ldfFile->network()->getFrameByName(frameName);
    if(!frm)
        return NAME_NOT_FOUND_IN_DATABASE;
    if(len<frm->size())
        return ERR_FUNCTION_WRONG_PARAMIT;
    if(!frm->mySignals().contains(sigName))
        return SIGNAL_NAME_NOT_FOUND;
    frm->encode(data,value,QString(sigName));
    return SUCCESS;
}

void LdfFrames::CalcLinMsgById(int, const wizbus::MessageID & id, std::string &msgName)
{
    if(!ldfFile)
        return;
    auto msg=ldfFile->network()->frames().value(id.linId.linId,nullptr);
    if(!msg)
        return;
    msgName=msg->name().toStdString();
}
