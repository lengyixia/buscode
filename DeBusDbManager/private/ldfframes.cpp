#include "ldfframes.h"
#include "Debus_Types.h"
LdfFrames::LdfFrames(){

}

LdfFrames::~LdfFrames()
{
    if(ldfFile)
        delete ldfFile;
}

bool LdfFrames::loadLdf(const char *ldfPath)
{
    QString filename(ldfPath);
    if(filename.endsWith(".ldf"))
    {
        if(autosarArxmlFile)
        {
            delete autosarArxmlFile;
            autosarArxmlFile=nullptr;
        }
        if(!ldfFile)
        {
            ldfFile=new ASAM::LDF::File();
        }
        auto ret=  ldfFile->load(QString(ldfPath));
        if((int)ret<0)
            return false;
        return true;
    }
    else if(filename.endsWith(".arxml"))
    {
        if(ldfFile)
        {
            delete ldfFile;
            ldfFile=nullptr;
        }
        if(!autosarArxmlFile)
            autosarArxmlFile=new AutosarArxmlHandle;
        return autosarArxmlFile->parse(ldfPath)?false:true;
    }
    return false;
}


ASAM::LDF::File *LdfFrames::getLdf() const
{
    return ldfFile;
}


int LdfFrames::calSignalRawValue(const QString frameName, const QString sigName, const uint8_t *data, const uint16_t len, c_uint64_t &ret)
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

int LdfFrames::getSignalRawValue(const QString frameName, const QString sigName, c_uint64_t &ret)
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

int LdfFrames::setSigRawValue(const QString frameName, const QString sigName, c_uint64_t value)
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

void LdfFrames::CalcLinMsgById(int, const MessageID &id, std::string &msgName)
{
    if(!ldfFile)
        return;
    auto msg=ldfFile->network()->frames().value(id.linId.linId,nullptr);
    if(!msg)
        return;
    msgName=msg->name().toStdString();
}

int LdfFrames::getFrameInfo(const QString &, DbFrameInfo *msgInfo)
{

    return TEMPORARILY_UNSUPPORTED_FEATURE;

}

int LdfFrames::getSignalInfo(const QString &, const QString &, DbSignalInfo *msgInfo)
{

    return TEMPORARILY_UNSUPPORTED_FEATURE;

}
