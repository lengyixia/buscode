#include "dbcframes.h"
#include "SignalDbc.h"
#include "CalcChecksum.h"
#include "utils.h"
#include <QDebug>
#include "DBCHelper.h"

DbcFrames::DbcFrames()
{

}

DbcFrames::~DbcFrames()
{
    if(pDbcFile)
        delete pDbcFile;
    if(autosarArxmlFile)
        delete autosarArxmlFile;
}

bool DbcFrames::loadDbc(const char *dbcPath)
{
    QString filename(dbcPath);
    if(filename.endsWith(".dbc"))
    {
        if(autosarArxmlFile)
        {
            delete autosarArxmlFile;
            autosarArxmlFile=nullptr;
        }
        if(!pDbcFile)
        {
            pDbcFile=new Vector::DBC::DbcFile();
        }
        auto ret=  pDbcFile->load(QString(dbcPath));
        if((int)ret<0)
            return false;
        return true;
    }
    else if(filename.endsWith(".arxml"))
    {
        if(pDbcFile)
        {
            delete pDbcFile;
            pDbcFile=nullptr;
        }
        if(!autosarArxmlFile)
            autosarArxmlFile=new AutosarArxmlHandle;
        return autosarArxmlFile->parse(dbcPath)?false:true;
    }

    return false;
}

int DbcFrames::getDbc(void **p, int &type) const
{
    if(pDbcFile)
    {
        *p=pDbcFile;
        type=0;
        return SUCCESS;
    }
    if(autosarArxmlFile)
    {
        *p=autosarArxmlFile;
        type=1;
        return SUCCESS;
    }
    return DATABASE_NOT_LOADED;
}


int DbcFrames::calSignalRawValue(const QString &frameName, const QString& sigName, const uint8_t *data, const uint16_t len, c_uint64_t &ret)
{
    if(pDbcFile)
    {
        auto frm=pDbcFile->network()->findMsgByName(frameName);
        if(!frm)
            return NAME_NOT_FOUND_IN_DATABASE;
        if(len<frm->frameSize)
            return ERR_FUNCTION_WRONG_PARAMIT;
        if(!frm->m_signals.contains(sigName))
            return SIGNAL_NAME_NOT_FOUND;
        auto& sig=frm->m_signals[sigName];
        ret=sig->decode(data);
        return SUCCESS;
    }
    else if(autosarArxmlFile)
    {
        auto sigptr=autosarArxmlFile->getCanSignalByName(sigName.toStdString());
        if(!sigptr)
            return SIGNAL_NAME_NOT_FOUND;
        if(auto pduptr=sigptr->belongPdu.lock())
        {
            auto pdudata=pduptr->decodeDataFromFrameData(std::vector<uint8_t>(data,data+len));
            ret=sigptr->decodeRawFromPduData(pdudata.data(),pdudata.size());
            return SUCCESS;
        }
        return PDU_OF_SIGNAL_PARSE_FAIL;
    }
    return OTHER_UNKNOWN_ERROR;
}

int DbcFrames::calSignalPhyValue(const QString &frameName, const QString& sigName, const uint8_t *data, const uint16_t len, double &ret)
{
    if(pDbcFile)
    {
        auto frm=pDbcFile->network()->findMsgByName(frameName);
        if(!frm)
            return NAME_NOT_FOUND_IN_DATABASE;
        if(len<frm->frameSize)
            return ERR_FUNCTION_WRONG_PARAMIT;
        if(!frm->m_signals.contains(sigName))
            return SIGNAL_NAME_NOT_FOUND;
        auto& sig=frm->m_signals[sigName];
        ret=sig->decodePhy(data);
        return SUCCESS;
    }
    else if(autosarArxmlFile)
    {
        auto sigptr=autosarArxmlFile->getCanSignalByName(sigName.toStdString());
        if(!sigptr)
            return SIGNAL_NAME_NOT_FOUND;
        if(auto pduptr=sigptr->belongPdu.lock())
        {
            auto pdudata=pduptr->decodeDataFromFrameData(std::vector<uint8_t>(data,data+len));
            auto raw=sigptr->decodeRawFromPduData(pdudata.data(),pdudata.size());
            ret=sigptr->convertRawToPhysical(raw);
            return SUCCESS;
        }
        return PDU_OF_SIGNAL_PARSE_FAIL;
    }
    return OTHER_UNKNOWN_ERROR;
}

int DbcFrames::getSignalRawValue(const QString& frameName, const QString& sigName, c_uint64_t &ret)
{
    if(pDbcFile)
    {
        auto frm=pDbcFile->network()->findMsgByName(frameName);
        if(!frm)
            return NAME_NOT_FOUND_IN_DATABASE;
        if(!frm->m_signals.contains(sigName))
            return SIGNAL_NAME_NOT_FOUND;
        auto& sig=frm->m_signals[sigName];
        ret=sig->m_rawValue;
        return SUCCESS;
    }
    else if(autosarArxmlFile){
        auto sig=autosarArxmlFile->getCanSignalByName(sigName.toStdString());
        if(!sig)
            return SIGNAL_NAME_NOT_FOUND;
        ret=sig->initRawValue.uintRaw;
        return SUCCESS;
    }
    return OTHER_UNKNOWN_ERROR;
}

int DbcFrames::getSignalPhyValue(const QString& frameName, const QString& sigName, double &ret)
{
    if(pDbcFile)
    {
        auto frm=pDbcFile->network()->findMsgByName(frameName);
        if(!frm)
            return NAME_NOT_FOUND_IN_DATABASE;
        if(!frm->m_signals.contains(sigName))
            return SIGNAL_NAME_NOT_FOUND;
        auto& sig=frm->m_signals[sigName];
        ret=sig->rawToPhysicalValue(sig->m_rawValue);
        return SUCCESS;
    }
    else if(autosarArxmlFile){
        auto sig=autosarArxmlFile->getCanSignalByName(sigName.toStdString());
        if(!sig)
            return SIGNAL_NAME_NOT_FOUND;
        ret=sig->convertRawToPhysical(sig->initRawValue.uintRaw);
        return SUCCESS;
    }
    return OTHER_UNKNOWN_ERROR;
}

int DbcFrames::generateData(const QString &frameName, uint32_t &id, std::vector<uint8_t> &data)
{
    if(pDbcFile)
    {
        auto frm=pDbcFile->network()->findMsgByName(frameName);
        if(!frm)
            return NAME_NOT_FOUND_IN_DATABASE;
        id=frm->id;
        data.resize(frm->frameSize,0);

        for(auto& sig:frm->m_signals)
        {
            sig->encode(data.data());
        }
        return SUCCESS;
    }
    else if(autosarArxmlFile){
        auto fb=autosarArxmlFile->getCanFrame(frameName.toStdString());
        if(!fb)
            return NAME_NOT_FOUND_IN_DATABASE;
        uByteArray fdata(fb->length,0);
        for(auto & pdu:fb->containPdus)
        {
            pdu->encodeToFrameData(fdata.data(),fdata.size());
        }
        data.swap(fdata);
        return SUCCESS;
    }
    return OTHER_UNKNOWN_ERROR;
}

int DbcFrames::setSigRawValue(const QString &frameName, const QString &sigName, c_uint64_t value)
{
    if(pDbcFile)
    {
        auto frm=pDbcFile->network()->findMsgByName(frameName);
        if(!frm)
            return NAME_NOT_FOUND_IN_DATABASE;
        if(!frm->m_signals.contains(sigName))
            return SIGNAL_NAME_NOT_FOUND;
        auto& sig=frm->m_signals[sigName];
        sig->m_rawValue= value;
        return SUCCESS;
    }
    else if(autosarArxmlFile){
        auto sig=autosarArxmlFile->getCanSignalByName(sigName.toStdString());
        if(!sig)
            return SIGNAL_NAME_NOT_FOUND;
        sig->initRawValue.uintRaw=value;
        return SUCCESS;
    }
    return OTHER_UNKNOWN_ERROR;
}

int DbcFrames::setSigPhyValue(const QString &frameName, const QString &sigName, double value)
{
    if(pDbcFile)
    {
        auto frm=pDbcFile->network()->findMsgByName(frameName);
        if(!frm)
            return NAME_NOT_FOUND_IN_DATABASE;
        if(!frm->m_signals.contains(sigName))
            return SIGNAL_NAME_NOT_FOUND;
        auto& sig=frm->m_signals[sigName];
        sig->setPhyValue(value);
        return SUCCESS;
    }
    else if(autosarArxmlFile){
        auto sig=autosarArxmlFile->getCanSignalByName(sigName.toStdString());
        if(!sig)
            return SIGNAL_NAME_NOT_FOUND;
        sig->initRawValue.uintRaw=sig->convertPhysicalToRaw(value);
        return SUCCESS;
    }
    return OTHER_UNKNOWN_ERROR;
}

int DbcFrames::setSigPhyValueToFrameRaw(const QString &frameName, const QString &sigName, double value, uint8_t *data, const uint16_t len)
{
    if(pDbcFile)
    {
        auto frm=pDbcFile->network()->findMsgByName(frameName);
        if(!frm)
            return NAME_NOT_FOUND_IN_DATABASE;
        if(len<frm->frameSize)
            return ERR_FUNCTION_WRONG_PARAMIT;
        if(!frm->m_signals.contains(sigName))
            return SIGNAL_NAME_NOT_FOUND;
        auto& sig=frm->m_signals[sigName];
        sig->encodePhy(data,value);
        return SUCCESS;
    }
    else if(autosarArxmlFile)
    {
        auto ptr= autosarArxmlFile->getCanSignalByName(sigName.toStdString());
        if(!ptr)
            return  SIGNAL_NAME_NOT_FOUND;
        auto pduptr=ptr->belongPdu.lock();
        if(!pduptr)
            return PDU_OF_SIGNAL_PARSE_FAIL;
        auto arr=pduptr->decodeDataFromFrameData(std::vector<uint8_t>(data,data+len));
        ptr->encodeRawToPduData(arr.data(),arr.size(),ptr->convertPhysicalToRaw(value));
        pduptr->encodeDataToFrameData(arr,data,len);
        return SUCCESS;
    }
    return OTHER_UNKNOWN_ERROR;
}

int DbcFrames::setSigRawValueToFrameRaw(const QString &frameName, const QString &sigName, c_uint64_t value, uint8_t *data, const uint16_t len)
{
    if(pDbcFile)
    {
        auto frm=pDbcFile->network()->findMsgByName(frameName);
        if(!frm)
            return NAME_NOT_FOUND_IN_DATABASE;
        if(len<frm->frameSize)
            return ERR_FUNCTION_WRONG_PARAMIT;
        if(!frm->m_signals.contains(sigName))
            return SIGNAL_NAME_NOT_FOUND;
        auto& sig=frm->m_signals[sigName];
        sig->encode(data,value);
        return SUCCESS;
    }
    else if(autosarArxmlFile)
    {
        auto ptr= autosarArxmlFile->getCanSignalByName(sigName.toStdString());
        if(!ptr)
            return  SIGNAL_NAME_NOT_FOUND;
        auto pduptr=ptr->belongPdu.lock();
        if(!pduptr)
            return PDU_OF_SIGNAL_PARSE_FAIL;
        auto arr=pduptr->decodeDataFromFrameData(std::vector<uint8_t>(data,data+len));
        ptr->encodeRawToPduData(arr.data(),arr.size(),value);
        pduptr->encodeDataToFrameData(arr,data,len);
        return SUCCESS;
    }
    return OTHER_UNKNOWN_ERROR;
}

int DbcFrames::setFrameE2eOption(const QString & fname, const CanE2EOption * option)
{
    if(pDbcFile)
    {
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
       else if(autosarArxmlFile)
    {
        return  DATABASE_DO_NOT_SUPPORT;
    }
    return OTHER_UNKNOWN_ERROR;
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
    bool operator()(const Vector::DBC::PSignal a,const Vector::DBC::PSignal b)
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
    if(pDbcFile)
    {
        if(!FrameE2eOption.contains(fname))
            return FRAME_E2E_OPTION_NOT_CONFIG;
        auto& option=FrameE2eOption[fname];

        //计算CRC字段在那个字节
        int crcPos=option->checkSumSignal->getSignalRealStartBit()/8;
        //更新 Rolling couter 值
        setSigRawValueToFrameRaw(fname,option->rollCounterSig->name,rollCount,data,dataLen);
        switch (option->e2eType) {
        case E2E_SUM:
        {
            uint8_t csum;
            if(crcPos==0) //crc在第一个字节
            {
                //CRC 后面的所有字节都参与计算
                csum=calcSumValue(option->e2eOption.e2eSumOption.startValue,data+1,dataLen-1,option->e2eOption.e2eSumOption.endXorValue);
            }
            else{//CRC在后面的某字节
                //CRC字节前面的所有数据参与计算,得到校验值
                csum=calcSumValue(option->e2eOption.e2eSumOption.startValue,data,crcPos,option->e2eOption.e2eSumOption.endXorValue);

            }
            //把校验值填充到数据中
            setSigRawValueToFrameRaw(fname,option->checkSumSignal->name,csum,data,dataLen);
        }
        break;
        case E2E_XOR:
        {
            uint8_t csum;
            if(crcPos==0)
            {
                //CRC 后面的所有字节都参与计算
                csum=calcXorValue(option->e2eOption.e2eSumOption.startValue,data+1,dataLen-1,option->e2eOption.e2eSumOption.endXorValue);
            }
            else
            {
                //CRC字节前面的所有数据参与计算,得到校验值
                csum=calcXorValue(option->e2eOption.e2eXorOption.startValue,data,crcPos,option->e2eOption.e2eXorOption.endXorValue);
            }
            if(option->e2eOption.e2eXorOption.high4bit_xor_low4bit)
                csum=(csum>>4)^csum;
            csum^=(char)rollCount;
            //把校验值填充到数据中
            setSigRawValueToFrameRaw(fname,option->checkSumSignal->name,csum,data,dataLen);
        }
        break;
        case E2E_CRC8:
        {
            auto& op=option->e2eOption.e2eCrc8Option;
            uint8_t crc8=0;
            if(crcPos==0)
            {
                //CRC后面的字节参与计算
                crc8=calcCRC8Value(op.startValue,op.poly,data+1,dataLen-1,op.endXorValue);
            }
            else
            {
                crc8=calcCRC8Value(op.startValue,op.poly,data,crcPos,op.endXorValue);
            }
            setSigRawValueToFrameRaw(fname,option->checkSumSignal->name,crc8,data,dataLen);
        }

        break;
        case E2E_CRC16:
        {
            /// @date: 2025.07.01 change by 有的公司crc在结尾，有的公司在头尾
            /// @brief:
            auto &op=option->e2eOption.e2eCrc16Option;
            uint16_t cec16;
            if(crcPos==0)
            {
                //CRC16 校验码占2个字节
                cec16=calcCRC16Value(op.startValue,op.poly,data+2,dataLen-2,op.endXorValue);
            }
            else
            {
                //CRC16 校验码占2个字节
                cec16=calcCRC16Value(op.startValue,op.poly,data,crcPos-1,op.endXorValue);
            }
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
    else if(autosarArxmlFile)
    {
        return DATABASE_DO_NOT_SUPPORT;
    }
    return OTHER_UNKNOWN_ERROR;
}

void DbcFrames::CalcCanMsgById(int,const MessageID & id, std::string &msgName)
{
    if(pDbcFile)
    {
        const auto && frm=pDbcFile->network()->messages.value(id.canId);
        if(!frm)
        {
            msgName="";
            return;
        }
        msgName=frm->name.toStdString();
    }
    else if(autosarArxmlFile)
    {
        auto ptr=autosarArxmlFile->getCanFrameById(id.canId);
        if(ptr)
            msgName=ptr->name;
    }
}


int DbcFrames::getFrameInfo(const QString & msgName, DbFrameInfo *msgInfo)
{
    return TEMPORARILY_UNSUPPORTED_FEATURE;
    if(pDbcFile)
    {
        auto network=pDbcFile->network();
        const auto msg=network->findMsgByName(msgName);
        if(msg)
        {
            msgInfo->id.canId=msg->id;
            QByteArray tmpdata(msg->frameSize,0);
            for(auto it = msg->m_signals.constBegin();it!=msg->m_signals.constEnd();++it)
            {
                const Vector::DBC::PSignal pSignal = it.value();
                bool ok = false;
                double rawvalue = DBCHelper::getDefaultSignalValue(pSignal.get(), network, &ok);
                pSignal->encode((uint8_t *)tmpdata.data(), rawvalue);
            }
            msgInfo->cycleTime=DBCHelper::getMessageCycleTime(msg,pDbcFile->network(),(quint8*)tmpdata.data());
            msgInfo->isTimeTriggered=false;
            strncpy(msgInfo->name,msg->name.toLatin1().data(),FRAMENAME_LEN);
            strncpy(msgInfo->transmitter,msg->transmitter.toLatin1().data(),FRAMENODE_LEN);
            msgInfo->receiverNum=0;
            msgInfo->signalsNum=msg->m_signals.size()>FRAMESIG_NUM?FRAMESIG_NUM:msg->m_signals.size();
            //填充信号信息
            auto iter=msg->m_signals.begin();
            for(int i=0;i<msgInfo->signalsNum;i++)
            {
                auto& msgsig=msgInfo->signalsList[i];
                auto& sig=iter.value();
                strncpy(msgsig.name,sig->name.toLatin1().data(),SIGNAME_LEN);

            }



        }
    }
    else if(autosarArxmlFile)
    {

    }

}

int DbcFrames::getSignalInfo(const QString &, const QString &, DbSignalInfo *msgInfo)
{

    return TEMPORARILY_UNSUPPORTED_FEATURE;

}


QCanE2EOption::QCanE2EOption(const char *sname,
                             const char *sigkey,
                             const char *sigPos,
                             const E2EType &tp,
                             const E2eOption &op,
                             Vector::DBC::Message* Msg, int &ret):
    e2eType(tp),e2eOption(op){

    QStringList crc_count_sig=QString(sname).split("/",QString::SkipEmptyParts);
    if(crc_count_sig.empty())
    {
        ret= FRAME_E2ESIG_NAME_NOT_FOUND;
        return;
    }

    auto&& sigList=Msg->m_signals.values();

    std::sort(sigList.begin(),sigList.end(),Comparer()); //给信号排序
    QString rollName;
    QString realE2eSigName;
    msgSize=Msg->frameSize;
    int checkSumSigIndex=0;

    for(int i=0,j=sigList.size();i<j;i++)
    {
        if(sigList.at(i)->name.contains(crc_count_sig.at(0)))
        {
            realE2eSigName=sigList.at(i)->name;
            checkSumSigIndex=i; //checksum 信号是第几个
            break;
        }
    }
    if(realE2eSigName.isEmpty())
    {
        ret=FRAME_E2ESIG_NAME_NOT_FOUND;
        return;
    }
    if(crc_count_sig.size()<2) //没配置Roll信号，找相邻的
    {
        if(checkSumSigIndex==0)
        {
            rollName= sigList.at(checkSumSigIndex+1)->name;
        }
        else
            rollName= sigList.at(checkSumSigIndex-1)->name;
    }
    else
    {
        for(int i=0,j=sigList.size();i<j;i++)
        {
            if(sigList.at(i)->name.contains(crc_count_sig.at(1)))
            {
                rollName=sigList.at(i)->name;
                break;
            }
        }
        if(rollName.isEmpty())
        {
            ret=FRAME_ROLLSIG_NAME_NOT_FOUND;
            return;
        }
    }

    rollCounterSig=Msg->findSignalByName(rollName);
    checkSumSignal=Msg->findSignalByName(realE2eSigName);

    //根据key和position来确定要参与计算E2E的信号
    if(e2eType==E2E_PROFILE)
    {
        QString sKey(sigkey);
        QString pos(sigPos);
        //找要参与计算E2E的信号
        if(pos=="Comment") //从comment中找
        {
            for(auto& sig:sigList)
            {
                if(sig->comment.contains(sKey)) //包含key字段
                {
                    //把需要参与计算的信号存在列表里
                    calSigsList.append(Msg->findSignalByName(sig->name));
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
