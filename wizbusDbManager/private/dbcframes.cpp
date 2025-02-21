#include "dbcframes.h"
#include "wizbus_error.h"


DbcFrames::DbcFrames(const QString &chnName):m_chnName(chnName)
{

}

DbcFrames::~DbcFrames()
{
    if(!isUserDbc&&pDbcFile)
        delete pDbcFile;
}

bool DbcFrames::loadDbc(const char *dbcPath)
{
    if(!pDbcFile)
    {
        pDbcFile=new Vector::DBC::DbcFile();
        isUserDbc=false;
    }
    auto ret=  pDbcFile->load(QString(dbcPath));
    if((int)ret<0)
        return false;
    return true;
}

std::function<void (int,wizbus::MessageID &, std::string &)> DbcFrames::getCalcIdFunc()
{
    return std::bind(&DbcFrames::CalcCanMsgById,this,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3);
}

Vector::DBC::DbcFile *DbcFrames::getDbc() const
{
    return pDbcFile;
}

void DbcFrames::setDbc(Vector::DBC::DbcFile *file)
{
    if(pDbcFile)
        return;
    pDbcFile=file;
    isUserDbc=true;
}

int DbcFrames::calSignalRawValue(const QString &frameName, const QString& sigName, const uint8_t *data, const uint16_t len, wb_uint64_t &ret)
{
    if(!pDbcFile)
        return DATABASE_NOT_LOADED;
    auto frm=pDbcFile->network()->findMsgByName(frameName);
    if(!frm)
        return NAME_NOT_FOUND_IN_DATABASE;
    if(len<frm->size)
        return ERR_FUNCTION_WRONG_PARAMIT;
    if(!frm->m_signals.contains(sigName))
            return SIGNAL_NAME_NOT_FOUND;
    auto& sig=frm->m_signals[sigName];
    ret=sig.decode(data);
    return SUCCESS;
}

int DbcFrames::calSignalPhyValue(const QString &frameName, const QString& sigName, const uint8_t *data, const uint16_t len, double &ret)
{
    if(!pDbcFile)
        return DATABASE_NOT_LOADED;
    auto frm=pDbcFile->network()->findMsgByName(frameName);
    if(!frm)
        return NAME_NOT_FOUND_IN_DATABASE;
    if(len<frm->size)
        return ERR_FUNCTION_WRONG_PARAMIT;
    if(!frm->m_signals.contains(sigName))
        return SIGNAL_NAME_NOT_FOUND;
    auto& sig=frm->m_signals[sigName];
    ret=sig.decodePhy(data);
    return SUCCESS;
}

int DbcFrames::getSignalRawValue(const QString& frameName, const QString& sigName, wb_uint64_t &ret)
{
    if(!pDbcFile)
        return DATABASE_NOT_LOADED;
    auto frm=pDbcFile->network()->findMsgByName(frameName);
    if(!frm)
        return NAME_NOT_FOUND_IN_DATABASE;
    if(!frm->m_signals.contains(sigName))
        return SIGNAL_NAME_NOT_FOUND;
    auto& sig=frm->m_signals[sigName];
    ret=sig.m_rawValue;
    return SUCCESS;
}

int DbcFrames::getSignalPhyValue(const QString& frameName, const QString& sigName, double &ret)
{
    if(!pDbcFile)
        return DATABASE_NOT_LOADED;
    auto frm=pDbcFile->network()->findMsgByName(frameName);
    if(!frm)
        return NAME_NOT_FOUND_IN_DATABASE;
    if(!frm->m_signals.contains(sigName))
        return SIGNAL_NAME_NOT_FOUND;
    auto& sig=frm->m_signals[sigName];
    ret=sig.rawToPhysicalValue(sig.m_rawValue);
    return SUCCESS;
}

int DbcFrames::generateData(const QString &frameName, uint32_t &id, std::vector<uint8_t> &data)
{
    if(!pDbcFile)
        return DATABASE_NOT_LOADED;
    auto frm=pDbcFile->network()->findMsgByName(frameName);
    if(!frm)
        return NAME_NOT_FOUND_IN_DATABASE;
    id=frm->id;
    data.resize(frm->size,0);

    for(auto& sig:frm->m_signals)
    {
        sig.encode(data.data());
    }

    return SUCCESS;

}

int DbcFrames::setSigRawValue(const QString &frameName, const QString &sigName, wb_uint64_t value)
{
    if(!pDbcFile)
        return DATABASE_NOT_LOADED;
    auto frm=pDbcFile->network()->findMsgByName(frameName);
    if(!frm)
        return NAME_NOT_FOUND_IN_DATABASE;
    if(!frm->m_signals.contains(sigName))
        return SIGNAL_NAME_NOT_FOUND;
    auto& sig=frm->m_signals[sigName];
    sig.m_rawValue= value;
    return SUCCESS;
}

int DbcFrames::setSigPhyValue(const QString &frameName, const QString &sigName, double value)
{
    if(!pDbcFile)
        return DATABASE_NOT_LOADED;
    auto frm=pDbcFile->network()->findMsgByName(frameName);
    if(!frm)
        return NAME_NOT_FOUND_IN_DATABASE;
    if(!frm->m_signals.contains(sigName))
        return SIGNAL_NAME_NOT_FOUND;
    auto& sig=frm->m_signals[sigName];
    sig.setPhyValue(value);
    return SUCCESS;
}

int DbcFrames::setSigPhyValueToFrameRaw(const QString &frameName, const QString &sigName, double value, uint8_t *data, const uint16_t len)
{
    if(!pDbcFile)
        return DATABASE_NOT_LOADED;
    auto frm=pDbcFile->network()->findMsgByName(frameName);
    if(!frm)
        return NAME_NOT_FOUND_IN_DATABASE;
    if(len<frm->size)
        return ERR_FUNCTION_WRONG_PARAMIT;
    if(!frm->m_signals.contains(sigName))
        return SIGNAL_NAME_NOT_FOUND;
    auto& sig=frm->m_signals[sigName];
    sig.encodePhy(data,value);
    return SUCCESS;
}

int DbcFrames::setSigRawValueToFrameRaw(const QString &frameName, const QString &sigName, wb_uint64_t value, uint8_t *data, const uint16_t len)
{
    if(!pDbcFile)
        return DATABASE_NOT_LOADED;
    auto frm=pDbcFile->network()->findMsgByName(frameName);
    if(!frm)
        return NAME_NOT_FOUND_IN_DATABASE;
    if(len<frm->size)
        return ERR_FUNCTION_WRONG_PARAMIT;
    if(!frm->m_signals.contains(sigName))
        return SIGNAL_NAME_NOT_FOUND;
    auto& sig=frm->m_signals[sigName];
    sig.encode(data,value);
    return SUCCESS;
}

void DbcFrames::CalcCanMsgById(int,const wizbus::MessageID & id, std::string &msgName)
{
    if(!pDbcFile)
        return;
    const auto & frm=pDbcFile->network()->messages.value(id.canId);
    msgName=frm.name.toStdString();
}

