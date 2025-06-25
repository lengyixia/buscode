#include "dbcframes.h"
#include "wizbus_error.h"
#include "SignalDbc.h"
#include "CalcChecksum.h"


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

int DbcFrames::setFrameE2eOption(const QString & fname, const CanE2EOption * option)
{
    if(!pDbcFile)
        return DATABASE_NOT_LOADED;

    if(QString(option->e2eSignalName).isEmpty())
        return ERR_FUNCTION_WRONG_PARAMIT;
    //当为E2E_PROFILE 信号列表和comment不能为空
    if(option->e2eType==E2E_PROFILE)
      if(QString(option->calE2eSignalsKey).isEmpty()
        ||QString(option->e2eSignalKeyPosition).isEmpty())
            return ERR_FUNCTION_WRONG_PARAMIT;

    auto Msg=pDbcFile->network()->findMsgByName(fname);
    if(!Msg)
        return NAME_NOT_FOUND_IN_DATABASE;
    int ret=0;
    PQCanE2EOption op(new QCanE2EOption{option->e2eSignalName,
                                        option->calE2eSignalsKey,
                                        option->e2eSignalKeyPosition,
                                        option->e2eType,
                                        option->e2eOption,Msg,ret});
    if(ret)
        return ret;

    FrameE2eOption.insert(fname,op);
    return SUCCESS;
}

struct Comparer{
    bool operator()(const DyDbcSignal& a,const DyDbcSignal& b){
        //在同一个字节时，起始bit高的在前面,降序
        if(a.getSignalRealStartBit()/8==b.getSignalRealStartBit()/8)
            return a.getSignalRealStartBit()>b.getSignalRealStartBit();
        else  //不在同一个字节时，bit高的在后面,升序
            return a.getSignalRealStartBit()/8<b.getSignalRealStartBit()/8;
    }
    bool operator()(const DyDbcSignal* a,const DyDbcSignal* b)
    {
        //在同一个字节时，起始bit高的在前面,降序
        if(a->getSignalRealStartBit()/8==b->getSignalRealStartBit()/8)
            return a->getSignalRealStartBit()>b->getSignalRealStartBit();
        else  //不在同一个字节时，bit高的在后面,升序
            return a->getSignalRealStartBit()/8<b->getSignalRealStartBit()/8;
    }
};

QByteArray sigValueToByte(uint64_t value,int bitSize){
    int bytes=bitSize/8+((bitSize%8==0)?0:1); //信号一共占几字节
    QByteArray ret;
    for(int i=0;i<bytes;i++){
        ret.prepend((value>>(i*8))&0xff);
    }
    return ret;
}

int DbcFrames::calcFrameE2eData(const QString & fname, int rollCount, uint8_t *data, int dataLen)
{
    if(!pDbcFile)
        return DATABASE_NOT_LOADED;
    if(!FrameE2eOption.contains(fname))
        return FRAME_E2E_OPTION_NOT_CONFIG;
    auto& option=FrameE2eOption[fname];

    //计算CRC字段在那个字节
    int crcPos=option->checkSumSignal->getSignalRealStartBit()/8;
    //更新 Rolling couter 值
    setSigRawValueToFrameRaw(fname,option->rollCounterSig->name,rollCount,data,dataLen);
    switch (option->e2eType) {
    case E2E_XOR:
    {
        //CRC字节前面的所有数据参与计算,得到校验值
        auto csum=calcXorValue(option->e2eOption.e2eXorOption.startValue,data,crcPos,option->e2eOption.e2eXorOption.endXorValue);
        //把校验值填充到数据中
        setSigRawValueToFrameRaw(fname,option->checkSumSignal->name,csum,data,dataLen);
    }
        break;
    case E2E_CRC8:
    {
        auto& op=option->e2eOption.e2eCrc8Option;
        auto crc8=calcCRC8Value(op.startValue,op.poly,data,crcPos,op.endXorValue);
        setSigRawValueToFrameRaw(fname,option->checkSumSignal->name,crc8,data,dataLen);
    }

        break;
    case E2E_CRC16:
    {
        auto &op=option->e2eOption.e2eCrc16Option;
        //CRC16 校验码占2个字节
        auto cec16=calcCRC16Value(op.startValue,op.poly,data,crcPos-1,op.endXorValue);
        setSigRawValueToFrameRaw(fname,option->checkSumSignal->name,cec16,data,dataLen);
    }

        break;
    case E2E_PROFILE:
    {

        QByteArray srcData,dataIdUsed;
        auto &op=option->e2eOption.e2eProfileOption;
        switch (op.dataIdUsedType) {
        case UseAll:
            dataIdUsed.append(op.dataIdHigh).append(op.dataIdLow);
            break;
        case DependOnRollCounterLow:
            if(rollCount%2==0)
                dataIdUsed.append(op.dataIdLow);
            else
                dataIdUsed.append(op.dataIdHigh);
            break;
        case DependOnRollCounterHigh:
            if(rollCount%2==0)
                dataIdUsed.append(op.dataIdHigh);
            else
                dataIdUsed.append(op.dataIdLow);
            break;
        case UseLow:
                dataIdUsed.append(op.dataIdLow);
            break;
        case UseHigh:
            dataIdUsed.append(op.dataIdHigh);
            break;
        default:
            break;
        }

        auto& calsiglist=option->calSigsList;
        for(auto& sig:calsiglist)
        {
            auto value=sig->decode(data);
            srcData.append(sigValueToByte(value,sig->bitSize));//把需要计算信号的值生成字节序
        }
        //rollcounter
        srcData.append(sigValueToByte(option->rollCounterSig->decode(data),option->rollCounterSig->bitSize));

        if(op.dataIdPosittion==AtHead)
            srcData.prepend(dataIdUsed);
        else
            srcData.append(dataIdUsed);
        int checksumValue=0;
        if(op.crcType==PROFILE_CRC8)
        {
            checksumValue=calcCRC8Value(op.ProfileCrcOption.profileCrc8_Option.startValue,
                                          op.ProfileCrcOption.profileCrc8_Option.poly,
                                          (uint8_t*)srcData.data(),
                                          srcData.size(),
                                          op.ProfileCrcOption.profileCrc8_Option.endXorValue);
        }
        else
        checksumValue=calcCRC16Value(op.ProfileCrcOption.profileCrc16_option.startValue,
                                           op.ProfileCrcOption.profileCrc16_option.poly,
                                           (uint8_t*)srcData.data(),
                                           srcData.size(),
                                           op.ProfileCrcOption.profileCrc16_option.endXorValue
                                           );
        setSigRawValueToFrameRaw(fname,option->checkSumSignal->name,checksumValue,data,dataLen);
    }

        break;
    default:
        break;
    }
    return SUCCESS;
}

void DbcFrames::CalcCanMsgById(int,const wizbus::MessageID & id, std::string &msgName)
{
    if(!pDbcFile)
        return;
    const auto & frm=pDbcFile->network()->messages.value(id.canId);
    msgName=frm.name.toStdString();
}


QCanE2EOption::QCanE2EOption(const char *sname,
                             const char *sigkey,
                             const char *sigPos,
                             const E2EType &tp,
                             const E2eOption &op,
                             Vector::DBC::Message* Msg, int &ret):
    e2eType(tp),e2eOption(op){
    QString pos(sigPos);
    QString ckSigName(sname);
    QString sKey(sigkey);
    auto&& sigList=Msg->m_signals.values();

    std::sort(sigList.begin(),sigList.end(),Comparer()); //给信号排序
    QString rollName;
    QString realE2eSigName;
    for(auto& sig:sigList)
    {
        if(sig.name.contains(ckSigName))
        {
            realE2eSigName=sig.name;
            break;
        }
        rollName=sig.name;
    }
    if(realE2eSigName.isEmpty())
    {
        ret=FRAME_E2ESIG_NAME_NOT_FOUND;
        return;
    }
    rollCounterSig=Msg->findSignalByName(rollName);
    checkSumSignal=Msg->findSignalByName(realE2eSigName);

    //根据key和position来确定要参与计算E2E的信号
    if(e2eType==E2E_PROFILE)
    {
        //找要参与计算E2E的信号
        if(pos=="Comment") //从comment中找
        {
            for(auto& sig:sigList)
            {
                if(sig.comment.contains(sKey)) //包含key字段
                {
                    //把需要参与计算的信号存在列表里
                    calSigsList.append(Msg->findSignalByName(sig.name));
                }
            }
        }
        else
        {
          ret=FIND_SIGS_TO_CAL_FAIL;
          return;
        }
    }
    ret= SUCCESS;
}
