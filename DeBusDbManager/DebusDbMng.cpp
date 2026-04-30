#include "DebusDbMng.h"
#include <QTextStream>
#include <QDomDocument>
#include <QFile>
#include "utils.h"
#include <QPair>
#include "FibexFile.h"
#include "fbframes.h"
#include "Debus_Types.h"
#include "FibexKey.h"
#include "dbcframes.h"
#include "ldfframes.h"

enum Protocl{
    CAN=0xa0,
    LIN=0xa3,
    FR=0xa5,
    UNRESPECT=0xff
};
QMap<FileHandle,Protocl> DatabaseMap;

enum FlexRayParamCategory {
    eFrPcCluster    = 0,
    eFrPcNode
};


enum FlexRayClusterParamIndex {
    eFrCp_gColdstartAttempts                = 0x00,
    eFrCp_gdActionPointOffset               = 0x01,
    eFrCp_gdCASRxLowMax                     = 0x02,
    eFrCp_gdDynamicSlotIdlePhase            = 0x03,
    eFrCp_gdMinislot                        = 0x04,
    eFrCp_gdMinislotActionPointOffset       = 0x05,
    eFrCp_gdStaticSlot                      = 0x06,
    eFrCp_gdSymbolWindow                    = 0x07,
    eFrCp_gdTSSTransmitter                  = 0x08,
    eFrCp_gdWakeupSymbolRxIdle              = 0x09,
    eFrCp_gdWakeupSymbolRxLow               = 0x10,
    eFrCp_gdWakeupSymbolRxWindow            = 0x11,
    eFrCp_gdWakeupSymbolTxIdle              = 0x12,
    eFrCp_gdWakeupSymbolTxLow               = 0x13,
    eFrCp_gListenNoise                      = 0x14,
    eFrCp_gMacroPerCycle                    = 0x15,
    eFrCp_gMaxWithoutClockCorrectionFatal   = 0x16,
    eFrCp_gMaxWithoutClockCorrectionPassive = 0x17,
    eFrCp_gNumberOfMinislots                = 0x18,
    eFrCp_gNumberOfStaticSlots              = 0x19,
    eFrCp_gOffsetCorrectionStart            = 0x20,
    eFrCp_gPayloadLengthStatic              = 0x21,
    eFrCp_gSyncNodeMax                      = 0x22,
    eFrCp_gNetworkManagementVectorLength    = 0x23,
};

enum FlexRayNodeParamIndex {
    eFrNp_pAllowHaltDueToClock              = 0x00,
    eFrNp_pAllowPassiveToActive             = 0x01,
    eFrNp_pdAcceptedStartupRange            = 0x02,
    eFrNp_pClusterDriftDamping              = 0x03,
    eFrNp_pDecodingCorrection               = 0x04,
    eFrNp_pDelayCompensation_A              = 0x05,
    eFrNp_pDelayCompensation_B              = 0x06,
    eFrNp_pdListenTimeout                   = 0x07,
    eFrNp_pdMaxDrift                        = 0x08,
    eFrNp_pExternOffsetCorrection           = 0x09,
    eFrNp_pExternRateCorrection             = 0x10,
    eFrNp_pKeySlotId                        = 0x11,
    eFrNp_pKeySlotUsedForStartup            = 0x12,
    eFrNp_pKeySlotUsedForSync               = 0x13,
    eFrNp_pLatestTx                         = 0x14,
    eFrNp_pMacroInitialOffset_A             = 0x15,
    eFrNp_pMacroInitialOffset_B             = 0x16,
    eFrNp_pMicroInitialOffset_A             = 0x17,
    eFrNp_pMicroInitialOffset_B             = 0x18,
    eFrNp_pMicroPerCycle                    = 0x19,
    eFrNp_pOffsetCorrectionOut              = 0x20,
    eFrNp_pRateCorrectionOut                = 0x21,
    eFrNp_pSingleSlotEnabled                = 0x22,
    eFrNp_pWakeupChannel                    = 0x23,
    eFrNp_pWakeupPattern                    = 0x24,
    eFrNp_pPayloadLengthDynMax              = 0x26,
};

std::vector<uint8_t> buildFlexRayCmdSetParam(quint8 category, quint8 id, quint64 value,bool toSlave)
{
    std::vector<uint8_t> raw;

    if(toSlave)
    {
        raw.emplace_back(0xEE);
        raw.emplace_back(0xe4);
        raw.emplace_back(0x03);
    }
    else{
        raw.emplace_back(0x03);
    }

    raw.emplace_back(category);
    raw.emplace_back(id);



    if (category == eFrPcCluster) {
        switch (id)
        {
        case eFrCp_gColdstartAttempts:
        case eFrCp_gdActionPointOffset:
        case eFrCp_gdCASRxLowMax:
        case eFrCp_gdDynamicSlotIdlePhase:
        case eFrCp_gdMinislot:
        case eFrCp_gdMinislotActionPointOffset:
        case eFrCp_gdSymbolWindow:
        case eFrCp_gdTSSTransmitter:
        case eFrCp_gdWakeupSymbolRxIdle:
        case eFrCp_gdWakeupSymbolRxLow:
        case eFrCp_gdWakeupSymbolTxIdle:
        case eFrCp_gdWakeupSymbolTxLow:
        case eFrCp_gListenNoise:
        case eFrCp_gMaxWithoutClockCorrectionFatal:
        case eFrCp_gMaxWithoutClockCorrectionPassive:
        case eFrCp_gPayloadLengthStatic:
        case eFrCp_gSyncNodeMax:
        case eFrCp_gNetworkManagementVectorLength:
            raw.emplace_back(static_cast<quint8>(value));
            break;
        case eFrCp_gdStaticSlot:
        case eFrCp_gdWakeupSymbolRxWindow:
        case eFrCp_gMacroPerCycle:
        case eFrCp_gNumberOfMinislots:
        case eFrCp_gNumberOfStaticSlots:
        case eFrCp_gOffsetCorrectionStart:
        {
            auto cmd=wizbus::utils::ux2ByteArray(value, 2);
            raw.insert(raw.end(),cmd.begin(),cmd.end());
            break;
        }
        default:
            qDebug() << "buildFlexRayCmdSetParam: unsupport clustere id";
            break;
        }
    } else { // eFrPcNode
        switch (id)
        {
        case eFrNp_pAllowHaltDueToClock:
        case eFrNp_pAllowPassiveToActive:
        case eFrNp_pClusterDriftDamping:
        case eFrNp_pDecodingCorrection:
        case eFrNp_pDelayCompensation_A:
        case eFrNp_pDelayCompensation_B:
        case eFrNp_pExternOffsetCorrection:
        case eFrNp_pExternRateCorrection:
        case eFrNp_pKeySlotUsedForStartup:
        case eFrNp_pKeySlotUsedForSync:
        case eFrNp_pMacroInitialOffset_A:
        case eFrNp_pMacroInitialOffset_B:
        case eFrNp_pMicroInitialOffset_A:
        case eFrNp_pMicroInitialOffset_B:
        case eFrNp_pSingleSlotEnabled:
        case eFrNp_pWakeupChannel:
        case eFrNp_pWakeupPattern:
        case eFrNp_pPayloadLengthDynMax:
            raw.emplace_back(static_cast<quint8>(value));
            break;
        case eFrNp_pdAcceptedStartupRange:
        case eFrNp_pKeySlotId:
        case eFrNp_pLatestTx:
        case eFrNp_pOffsetCorrectionOut:
        case eFrNp_pRateCorrectionOut:
        {
            auto cmd=wizbus::utils::ux2ByteArray(value, 2);
            raw.insert(raw.end(),cmd.begin(),cmd.end());
            break;
        }
        case eFrNp_pdListenTimeout:
        case eFrNp_pMicroPerCycle:
        {
            auto cmd=wizbus::utils::ux2ByteArray(value, 4);
            raw.insert(raw.end(),cmd.begin(),cmd.end());
        }
        break;
        default:
            qDebug() << "buildFlexRayCmdSetParam: unsupport node id";
            break;
        }
    }
    return raw;
}


int dbGetFilePtr(FileHandle handle, PFibex *pfibex, int *type)
{
    if(!pfibex)
        return ERR_FUNCTION_WRONG_PARAMIT;
    auto protocl=DatabaseMap.value(handle,UNRESPECT);
    switch(protocl)
    {
    case CAN:
        return static_cast<DbcFrames*>(handle)->getDbc(pfibex,*type);
    case LIN:
        *pfibex= static_cast<LdfFrames*>(handle)->getLdf();
        *type=0;
        return SUCCESS;
    case FR:
        return static_cast<ChnFibex*>(handle)->fibexHandle(pfibex,*type);
        break;

    default: break;
    }

    return DATABASE_NOT_LOADED;

}

int dbGetDatabaseEcuList(FileHandle handle, char *ecuName, c_uint16_t length)
{
    auto protocl=DatabaseMap.value(handle,UNRESPECT);
    QStringList list;
    switch(protocl)
    {
    case CAN:
    {
        PDbc p;
        int type;
        int ret=static_cast<DbcFrames*>(handle)->getDbc(&p,type) ;
        if(ret)
            return ret;
        if(type)
            return TEMPORARILY_UNSUPPORTED_FEATURE;
        Vector::DBC::DbcFile* file=static_cast<Vector::DBC::DbcFile*>(p);
        if(file->filename().isEmpty())
            return OPEN_DATABASE_FILE_FAIL;
        list=file->network()->nodes.keys();
    }
    break;
    case LIN:
        {
        auto file =static_cast<LdfFrames*>(handle)->getLdf() ;
        if(file->fileName().isEmpty())
            return OPEN_DATABASE_FILE_FAIL;
        list=file->network()->nodes().keys();
        }
    break;
    case FR:
        static_cast<ChnFibex*>(handle)->getFrEcuList(list) ;
        break;

    default:
            return DATABASE_NOT_LOADED;
        break;
    }

    QString ecustr=list.join(",");
    if(length<ecustr.size()+1)
        return ERR_NO_ENOUGH_SPACE;
    strncpy(ecuName,ecustr.toLatin1().data(),length);
    return SUCCESS;
}

int dbSetSignalRawValueInDb(FileHandle handle, const char *frameName, const char *signalName, c_int64_t raw_Value)
{
    auto protocl=DatabaseMap.value(handle,UNRESPECT);
    switch(protocl)
    {
    case CAN:
    {
        return static_cast<DbcFrames*>(handle)->setSigRawValue(frameName,signalName,raw_Value);
    }
    break;
    case LIN:
    {
        return static_cast<LdfFrames*>(handle)->setSigRawValue(frameName,signalName,raw_Value);
    }
    break;
    case FR:
        return static_cast<ChnFibex*>(handle)->setSigRawValue(frameName,signalName,raw_Value);
        break;

    default:
        return DATABASE_NOT_LOADED;
        break;
    }

}


int dbSetSignalPhyValueInDb(FileHandle handle, const char *frameName, const char *signalName, double phy_Nalue)
{
    auto protocl=DatabaseMap.value(handle,UNRESPECT);
    switch(protocl)
    {
    case CAN:
    {
        return static_cast<DbcFrames*>(handle)->setSigPhyValue(frameName,signalName,phy_Nalue);
    }
    break;
    case LIN:
    {
        return static_cast<LdfFrames*>(handle)->setSigPhyValue(frameName,signalName,phy_Nalue);
    }
    break;
    case FR:
        return static_cast<ChnFibex*>(handle)->setSigPhyValue(frameName,signalName,phy_Nalue);
        break;

    default:
        return DATABASE_NOT_LOADED;
        break;
    }

}

int dbGetSignalRawValueInDb(FileHandle handle, const char *frameName, const char *signalName, c_uint64_t *rawValue)
{
    auto protocl=DatabaseMap.value(handle,UNRESPECT);
    switch(protocl)
    {
    case CAN:
    {
        return static_cast<DbcFrames*>(handle)->getSignalRawValue(frameName,signalName,*rawValue);
    }
    break;
    case LIN:
    {
        return static_cast<LdfFrames*>(handle)->getSignalRawValue(frameName,signalName,*rawValue);
    }
    break;
    case FR:
        return static_cast<ChnFibex*>(handle)->getSigRawValue(frameName,signalName,rawValue);
        break;

    default:
        return DATABASE_NOT_LOADED;
        break;
    }

}

int dbCalcSignalPhyValueFromRaw(FileHandle handle, const char *frameName, const char *signalName, const uint8_t *rawData, const uint16_t rawDataLen, double *phyValue)
{
    auto protocl=DatabaseMap.value(handle,UNRESPECT);
    switch(protocl)
    {
    case CAN:
    {
        return static_cast<DbcFrames*>(handle)->calSignalPhyValue(frameName,signalName,rawData,rawDataLen,*phyValue);
    }
    break;
    case LIN:
    {
        return static_cast<LdfFrames*>(handle)->calSignalPhyValue(frameName,signalName,rawData,rawDataLen,*phyValue);
    }
    break;
    case FR:
        return static_cast<ChnFibex*>(handle)->calSignalPhyValue(frameName,signalName,rawData,rawDataLen,*phyValue);
        break;

    default:
        return DATABASE_NOT_LOADED;
        break;
    }

}

int dbGetSignalPhyValueInDb(FileHandle handle, const char *frameName, const char *signalName, double *phyValue)
{
    auto protocl=DatabaseMap.value(handle,UNRESPECT);
    switch(protocl)
    {
    case CAN:
    {
        return static_cast<DbcFrames*>(handle)->getSignalPhyValue(frameName,signalName,*phyValue);
    }
    break;
    case LIN:
    {
        return static_cast<LdfFrames*>(handle)->getSignalPhyValue(frameName,signalName,*phyValue);
    }
    break;
    case FR:
        return static_cast<ChnFibex*>(handle)->getSigPhyValue(frameName,signalName,phyValue);
        break;

    default:
        return DATABASE_NOT_LOADED;
        break;
    }
}

int dbCalcSignalRawValueFromRaw(FileHandle handle, const char *frameName, const char *signalName, const uint8_t *rawData, const uint16_t rawDataLen, c_uint64_t *rawValue)
{
    auto protocl=DatabaseMap.value(handle,UNRESPECT);
    switch(protocl)
    {
    case CAN:
    {
        return static_cast<DbcFrames*>(handle)->calSignalRawValue(frameName,signalName,rawData,rawDataLen,*rawValue);
    }
    break;
    case LIN:
    {
        return static_cast<LdfFrames*>(handle)->calSignalRawValue(frameName,signalName,rawData,rawDataLen,*rawValue);
    }
    break;
    case FR:
        return static_cast<ChnFibex*>(handle)->calSignalRawValue(frameName,signalName,rawData,rawDataLen,*rawValue);
        break;

    default:
        return DATABASE_NOT_LOADED;
        break;
    }
}

int dbSetSignalPhyValueToFrameRaw(FileHandle handle, uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, double phyValue)
{
    auto protocl=DatabaseMap.value(handle,UNRESPECT);
    switch(protocl)
    {
    case CAN:
    {
        return static_cast<DbcFrames*>(handle)->setSigPhyValueToFrameRaw(frameName,signalName,phyValue,rawData,dataLen);
    }
    break;
    case LIN:
    {
        return static_cast<LdfFrames*>(handle)->setSigPhyValueToFrameRaw(frameName,signalName,phyValue,rawData,dataLen);
    }
    break;
    case FR:
        return static_cast<ChnFibex*>(handle)->setSigPhyValueToFrameRaw(frameName,signalName,phyValue,rawData,dataLen);
        break;

    default:
        return DATABASE_NOT_LOADED;
        break;
    }

}

int dbSetSignalRawValueToFrameRaw(FileHandle handle, uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, c_uint64_t rawValue)
{
    auto protocl=DatabaseMap.value(handle,UNRESPECT);
    switch(protocl)
    {
    case CAN:
    {
        return static_cast<DbcFrames*>(handle)->setSigRawValueToFrameRaw(frameName,signalName,rawValue,rawData,dataLen);
    }
    break;
    case LIN:
    {
        return static_cast<LdfFrames*>(handle)->setSigRawValueToFrameRaw(frameName,signalName,rawValue,rawData,dataLen);
    }
    break;
    case FR:
        return static_cast<ChnFibex*>(handle)->setSigRawValueToFrameRaw(frameName,signalName,rawValue,rawData,dataLen);
        break;

    default:
        return DATABASE_NOT_LOADED;
        break;
    }
}

int dbGetAllFrameNamesInDb(FileHandle handle, char msgsName[][FRAMENAME_LEN], int *length)
{
    auto protocl=DatabaseMap.value(handle,UNRESPECT);
    QStringList lsit;
    switch(protocl)
    {
    case CAN:
    {
        PDbc p;
        int type;
        int ret=static_cast<DbcFrames*>(handle)->getDbc(&p,type) ;
        if(ret)
            return ret;
        if(type)
            return TEMPORARILY_UNSUPPORTED_FEATURE;
        Vector::DBC::DbcFile* file=static_cast<Vector::DBC::DbcFile*>(p);
        if(file->filename().isEmpty())
            return OPEN_DATABASE_FILE_FAIL;
        for(auto &msg:file->network()->messages)
        {
            lsit.append(msg->name);
        }
    }
    break;
    case LIN:
    {
        auto file =static_cast<LdfFrames*>(handle)->getLdf() ;
        if(file->fileName().isEmpty())
            return OPEN_DATABASE_FILE_FAIL;
        auto &&frames=file->network()->frames();
        for(auto &frame:frames)
        {
          lsit.append(frame->name());
        }
    }
    break;
    case FR:
        static_cast<ChnFibex*>(handle)->getAllFrameNames(lsit);
        break;

    default:
        return DATABASE_NOT_LOADED;
        break;
    }

    int i=0;
    for (auto& FBFrame : lsit) {
        if(i>=*length)
            return ERR_NO_ENOUGH_SPACE;
        memcpy(msgsName[i], FBFrame.toUtf8().data(), FBFrame.size() + 1);
        i++;
    }
    *length = i;
    return SUCCESS;
}

int dbGetAllFrameNamesInEcu(FileHandle handle, const char *ecuName, char msgsName[][FRAMENAME_LEN], int *number, bool isOutput)
{
    auto protocl=DatabaseMap.value(handle,UNRESPECT);
    QStringList list;
    switch(protocl)
    {
    case CAN:
    {
        PDbc p;
        int type;
        int ret=static_cast<DbcFrames*>(handle)->getDbc(&p,type) ;
        if(ret)
            return ret;
        if(type)
            return TEMPORARILY_UNSUPPORTED_FEATURE;
        Vector::DBC::DbcFile* file=static_cast<Vector::DBC::DbcFile*>(p);
        if(file->filename().isEmpty())
            return OPEN_DATABASE_FILE_FAIL;
        if(!file->network()->nodes.contains(ecuName))
            return NAME_NOT_FOUND_IN_DATABASE;
        auto& msgs=file->network()->nodes[ecuName].messages;
        for(auto &msg:msgs)
        {
            list.append(msg->name);
        }
    }
    break;
    case LIN:
    {
        auto file =static_cast<LdfFrames*>(handle)->getLdf() ;
        if(file->fileName().isEmpty())
            return OPEN_DATABASE_FILE_FAIL;
        if(!file->network()->nodes().contains(ecuName))
            return NAME_NOT_FOUND_IN_DATABASE;
        auto txList=file->network()->getTxFramesForNode(ecuName);
        auto rxList=file->network()->getRxFramesForNode(ecuName);
        txList.append(rxList);
        for(auto &frame:txList)
        {
            list.append(frame->name());
        }
    }
    break;
    case FR:
        static_cast<ChnFibex*>(handle)->getAllFrameNamesInEcu(ecuName,list,isOutput);
        break;

    default:
        return DATABASE_NOT_LOADED;
        break;
    }

    memset(msgsName, 0, FRAMENAME_LEN* *number);
    int i = 0;
    for (auto& FBFrame : list) {
        if(i>=*number)
            return ERR_NO_ENOUGH_SPACE;
        memcpy(msgsName[i], FBFrame.toUtf8().data(), FBFrame.size() + 1);
        i++;
    }
    *number = i;

    return SUCCESS;
}

int dbGetAllSignalNames(FileHandle handle, char signalNames[][SIGNAME_LEN], int *length)
{
    auto protocl=DatabaseMap.value(handle,UNRESPECT);
    QStringList list;
    switch(protocl)
    {
    case CAN:
    {
        PDbc p;
        int type;
        int ret=static_cast<DbcFrames*>(handle)->getDbc(&p,type) ;
        if(ret)
            return ret;
        if(type)
            return TEMPORARILY_UNSUPPORTED_FEATURE;
        Vector::DBC::DbcFile* file=static_cast<Vector::DBC::DbcFile*>(p);
        if(file->filename().isEmpty())
            return OPEN_DATABASE_FILE_FAIL;
        list=file->network()->pSignals.keys();
    }
    break;
    case LIN:
    {
        auto file =static_cast<LdfFrames*>(handle)->getLdf() ;
        if(file->fileName().isEmpty())
            return OPEN_DATABASE_FILE_FAIL;
        list=file->network()->ldfSignals().keys();
    }
    break;
    case FR:
        static_cast<ChnFibex*>(handle)->getAllSignalNames(list);
        break;

    default:
        return DATABASE_NOT_LOADED;
        break;
    }

    memset(signalNames, 0, SIGNAME_LEN**length);
    int i = 0;
    for (auto& FBFrame : list) {
        if(i>=*length)
            return ERR_NO_ENOUGH_SPACE;
        memcpy(signalNames[i], FBFrame.toUtf8().data(), FBFrame.size() + 1);
        i++;
    }
    *length = i;
    return SUCCESS;
}

int dbGetSignalsInFrame(FileHandle handle, const char *frameName, char signalNames[][SIGNAME_LEN], int *length)
{
    auto protocl=DatabaseMap.value(handle,UNRESPECT);
    QStringList list;
    int ret;
    switch(protocl)
    {
    case CAN:
    {
        PDbc p;
        int type;
        int ret=static_cast<DbcFrames*>(handle)->getDbc(&p,type) ;
        if(ret)
            return ret;
        if(type)
            return TEMPORARILY_UNSUPPORTED_FEATURE;
        Vector::DBC::DbcFile* file=static_cast<Vector::DBC::DbcFile*>(p);
        if(file->filename().isEmpty())
            return OPEN_DATABASE_FILE_FAIL;
        auto msg=file->network()->findMsgByName(frameName);
        if(!msg)
            return NAME_NOT_FOUND_IN_DATABASE;
        list=msg->m_signals.keys();
    }
    break;
    case LIN:
    {
        auto file =static_cast<LdfFrames*>(handle)->getLdf() ;
        if(file->fileName().isEmpty())
            return OPEN_DATABASE_FILE_FAIL;
        list=file->network()->ldfSignals().keys();
    }
    break;
    case FR:
        ret=static_cast<ChnFibex*>(handle)->getSigsInFrame(frameName,list);
        if(ret)
            return ret;
        break;

    default:
        return DATABASE_NOT_LOADED;
        break;
    }

    memset(signalNames, 0, SIGNAME_LEN**length);
    int i=0;
    for (auto& FBSig : list) {
        if(i>=*length)
            return ERR_NO_ENOUGH_SPACE;
        memcpy(signalNames[i], FBSig.toUtf8().data(), FBSig.size() + 1);
        i++;
    }

    *length = i;
    return SUCCESS;
}

int dbMakeMsgByName(FileHandle handle, const char *frameName, MessageID &id, uByteArray& data)
{
    auto protocl=DatabaseMap.value(handle,UNRESPECT);
    QStringList list;
    switch(protocl)
    {
    case CAN:
    {
        return  static_cast<DbcFrames*>(handle)->generateData(frameName,id.canId,data);
    }
    break;
    case LIN:
    {
        return  static_cast<LdfFrames*>(handle)->generateData(frameName,id.canId,data);
    }
    break;
    case FR:
        return static_cast<ChnFibex*>(handle)->generateFrameData(frameName,id,data);
        break;

    default:
        return DATABASE_NOT_LOADED;
        break;
    }

}



int dbSaveEcuParaToFile(FileHandle handle, const char *ecuName, const char *filePath)
{
    if(!DatabaseMap.contains(handle))
        return DATABASE_NOT_LOADED;
    /// @date: 2025.10.29 change by mahg
    /// @brief:后续需要添加支持autosar功能
    PFibex f;
    int type;
    int ret=static_cast<ChnFibex*>(handle)->fibexHandle(&f,type) ;
    if(ret)
        return ret;
    if(type)
        return TEMPORARILY_UNSUPPORTED_FEATURE;
    ASAM::FIBEX::File* file=static_cast<ASAM::FIBEX::File*>(f);
    if(file->fibex()==nullptr)
        return OPEN_DATABASE_FILE_FAIL;
    auto cluster=file->fibex()->getFirstCluster();
    if(!cluster||!cluster->m_frCluster)
        return OPEN_DATABASE_FILE_FAIL;

    auto channel=file->fibex()->getChannelByName();
    QMap<QString,ASAM::FIBEX::FBEcu *> ecuNameList;
    for(auto ecu:channel->m_ecus)
    {
        ecuNameList.insert(ecu->name(),ecu);
    }
    QString NodeName(ecuName);
    if(!ecuNameList.contains(NodeName))
        return NAME_NOT_FOUND_IN_DATABASE;

    QString path(filePath);
    if(!path.endsWith(".xml"))
        path+=".xml";

    QFile xmlfile(path);
    if(!xmlfile.open(QIODevice::WriteOnly | QIODevice::Truncate))
    {
        return WRITE_FILE_FAIL;
    }
    QTextStream out(&xmlfile);
    QDomDocument doc;

    QDomProcessingInstruction instruction = doc.createProcessingInstruction("xml", "version = \'1.0\' encoding = \'UTF-8\'");
    doc.appendChild(instruction);
    QDomElement RootNode=doc.createElement("WizbusFlexrayConfig"); //根节点
    doc.appendChild(RootNode);

    QDomElement Nodes=doc.createElement("Node");
    RootNode.appendChild(Nodes);
    Nodes.setAttribute("NodeName",NodeName);

    auto element=doc.createElement("ClusterInfo");
    Nodes.appendChild(element);

    auto frCluster=cluster->m_frCluster;

    auto info=doc.createElement("m_coldStartAttempts");
    auto text=doc.createTextNode(QString::number(frCluster->m_coldStartAttempts));
    info.appendChild(text);
    element.appendChild(info);

    info=doc.createElement("m_actionPointOffset");
    text=doc.createTextNode(QString::number(frCluster->m_actionPointOffset));
    info.appendChild(text);
    element.appendChild(info);

    info=doc.createElement("m_casRxLowMax");
    text=doc.createTextNode(QString::number(frCluster->m_casRxLowMax));
    info.appendChild(text);
    element.appendChild(info);

    info=doc.createElement("m_dynamicSlotIdlePhase");
    text=doc.createTextNode(QString::number(frCluster->m_dynamicSlotIdlePhase));
    info.appendChild(text);
    element.appendChild(info);

    info=doc.createElement("m_miniSlot");
    text=doc.createTextNode(QString::number(frCluster->m_miniSlot));
    info.appendChild(text);
    element.appendChild(info);

    info=doc.createElement("m_minislotActionPointOffset");
    text=doc.createTextNode(QString::number(frCluster->m_minislotActionPointOffset));
    info.appendChild(text);
    element.appendChild(info);

    info=doc.createElement("m_staticSlot");
    text=doc.createTextNode(QString::number(frCluster->m_staticSlot));
    info.appendChild(text);
    element.appendChild(info);

    info=doc.createElement("m_symbolWindow");
    text=doc.createTextNode(QString::number(frCluster->m_symbolWindow));
    info.appendChild(text);
    element.appendChild(info);

    info=doc.createElement("m_TSSTransmitter");
    text=doc.createTextNode(QString::number(frCluster->m_TSSTransmitter));
    info.appendChild(text);
    element.appendChild(info);

    info=doc.createElement("m_wakeUpSymbolRxIdle");
    text=doc.createTextNode(QString::number(frCluster->m_wakeUp?frCluster->m_wakeUp->m_wakeUpSymbolRxIdle:0));
    info.appendChild(text);
    element.appendChild(info);

    info=doc.createElement("m_wakeUpSymbolRxLow");
    text=doc.createTextNode(QString::number(frCluster->m_wakeUp?frCluster->m_wakeUp->m_wakeUpSymbolRxIdle:0));
    info.appendChild(text);
    element.appendChild(info);

    info=doc.createElement("m_wakeUpSymbolRxWindow");
    text=doc.createTextNode(QString::number(frCluster->m_wakeUp?frCluster->m_wakeUp->m_wakeUpSymbolRxWindow:0));
    info.appendChild(text);
    element.appendChild(info);

    uint64_t tt=frCluster->m_wakeUp?(frCluster->m_wakeUp->m_wakeUpSymbolTxIdle?(*frCluster->m_wakeUp->m_wakeUpSymbolTxIdle):0):0;
    info=doc.createElement("m_wakeUpSymbolTxIdle");
    text=doc.createTextNode(QString::number(tt));
    info.appendChild(text);
    element.appendChild(info);

    tt=frCluster->m_wakeUp?(frCluster->m_wakeUp->m_wakeUpSymbolTxLow?(*frCluster->m_wakeUp->m_wakeUpSymbolTxLow):0):0;
    info=doc.createElement("m_wakeUpSymbolTxLow");
    text=doc.createTextNode(QString::number(tt));
    info.appendChild(text);
    element.appendChild(info);

    info=doc.createElement("m_listenNoise");
    text=doc.createTextNode(QString::number(frCluster->m_listenNoise));
    info.appendChild(text);
    element.appendChild(info);

    info=doc.createElement("m_macroPerCycle");
    text=doc.createTextNode(QString::number(frCluster->m_macroPerCycle));
    info.appendChild(text);
    element.appendChild(info);

    info=doc.createElement("m_maxWithoutClockCorrectionFatal");
    text=doc.createTextNode(QString::number(frCluster->m_maxWithoutClockCorrectionFatal));
    info.appendChild(text);
    element.appendChild(info);

    info=doc.createElement("m_maxWithoutClockCorrectionPassive");
    text=doc.createTextNode(QString::number(frCluster->m_maxWithoutClockCorrectionPassive));
    info.appendChild(text);
    element.appendChild(info);

    info=doc.createElement("m_numberOfMinislots");
    text=doc.createTextNode(QString::number(frCluster->m_numberOfMinislots));
    info.appendChild(text);
    element.appendChild(info);

    info=doc.createElement("m_numberOfStaticSlots");
    text=doc.createTextNode(QString::number(frCluster->m_numberOfStaticSlots));
    info.appendChild(text);
    element.appendChild(info);

    info=doc.createElement("m_offsetCorrectionStart");
    text=doc.createTextNode(QString::number(frCluster->m_offsetCorrectionStart));
    info.appendChild(text);
    element.appendChild(info);

    info=doc.createElement("m_payloadLengthStatic");
    text=doc.createTextNode(QString::number(frCluster->m_payloadLengthStatic));
    info.appendChild(text);
    element.appendChild(info);

    info=doc.createElement("m_syncNodeMax");
    text=doc.createTextNode(QString::number(frCluster->m_syncNodeMax));
    info.appendChild(text);
    element.appendChild(info);

    info=doc.createElement("m_networkManagementVectorLength");
    text=doc.createTextNode(QString::number(frCluster->m_networkManagementVectorLength));
    info.appendChild(text);
    element.appendChild(info);

    auto ecu=ecuNameList.value(QString(ecuName));
    ASAM::FIBEX::FRControllerType * controller=ecu->m_fxEcu->m_controllers.begin().value();

    auto controllerinfo=doc.createElement("ControllerInfo");
    Nodes.appendChild(element);

    info=doc.createElement("m_allowHaltDueToClock");
    text=doc.createTextNode(QString::number(controller?controller->m_allowHaltDueToClock:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("m_allowPassiveToActive");
    text=doc.createTextNode(QString::number(controller?controller->m_allowPassiveToActive:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("m_acceptedStartupRange");
    text=doc.createTextNode(QString::number(controller?controller->m_acceptedStartupRange:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("m_clusterDriftDamping");
    text=doc.createTextNode(QString::number(controller?controller->m_clusterDriftDamping:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("m_decodingCorrection");
    text=doc.createTextNode(QString::number(controller?controller->m_decodingCorrection:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("m_delayCompensationA");
    text=doc.createTextNode(QString::number(controller?controller->m_delayCompensationA:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("m_delayCompensationB");
    text=doc.createTextNode(QString::number(controller?controller->m_delayCompensationB:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("m_listenTimeout");
    text=doc.createTextNode(QString::number(controller?controller->m_listenTimeout:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("m_externOffsetCorrection");
    text=doc.createTextNode(QString::number(controller?controller->m_externOffsetCorrection:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("m_externRateCorrection");
    text=doc.createTextNode(QString::number(controller?controller->m_externRateCorrection:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("m_keySlotId");
    text=doc.createTextNode(QString::number(controller?controller->m_keySlotUsage.m_keySlotId:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("pKeySlotUsedForStartup");
    text=doc.createTextNode(QString::number(controller?(controller->m_keySlotUsage.m_keySlotUsage == ASAM::FIBEX::FibexTypes::FRKeySlotUsageSt::STARTUP_SYNC?1:0):0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("pKeySlotUsedForSync");
    text=doc.createTextNode(QString::number(controller?(controller->m_keySlotUsage.m_keySlotUsage != ASAM::FIBEX::FibexTypes::FRKeySlotUsageSt::NONE?1:0):0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("m_latestTx");
    text=doc.createTextNode(QString::number(controller?controller->m_latestTx:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("m_macroInitialOffsetA");
    text=doc.createTextNode(QString::number(controller?controller->m_macroInitialOffsetA:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("m_macroInitialOffsetB");
    text=doc.createTextNode(QString::number(controller?controller->m_macroInitialOffsetB:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("m_microInitialOffsetA");
    text=doc.createTextNode(QString::number(controller?controller->m_microInitialOffsetA:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("m_microInitialOffsetB");
    text=doc.createTextNode(QString::number(controller?controller->m_microInitialOffsetB:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("m_microPerCycle");
    text=doc.createTextNode(QString::number(controller?controller->m_microPerCycle:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("m_offsetCorrectionOut");
    text=doc.createTextNode(QString::number(controller?controller->m_offsetCorrectionOut:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("m_rateCorrectionOut");
    text=doc.createTextNode(QString::number(controller?controller->m_rateCorrectionOut:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("m_singleSlotEnabled");
    text=doc.createTextNode(QString::number(controller?controller->m_singleSlotEnabled:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("m_singleSlotEnabled");
    text=doc.createTextNode(QString::number(controller?controller->m_singleSlotEnabled:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    ASAM::FIBEX::FRConnectorType *frConnector=ecu->m_fxEcu->m_connectors.constBegin().value();

    info=doc.createElement("m_wakeUpChannel");
    text=doc.createTextNode(QString::number(frConnector?frConnector->m_wakeUpChannel:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("m_wakeUpPattern");
    text=doc.createTextNode(QString::number(controller?controller->m_wakeUpPattern:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    info=doc.createElement("m_maxDynamicPayloadLength");
    text=doc.createTextNode(QString::number(controller?controller->m_maxDynamicPayloadLength:0));
    info.appendChild(text);
    controllerinfo.appendChild(info);

    //存储
    doc.save(out,2);
    xmlfile.close();

    return SUCCESS;
}


int dbMkSetFrProtocolParaCmd(FileHandle handle, const char *ecuname, c_uint8_t toSlave,std::vector<uByteArray>& cmdlist)
{
    if(!DatabaseMap.contains(handle))
        return DATABASE_NOT_LOADED;
    PFibex f;
    int type;
    int ret=static_cast<ChnFibex*>(handle)->fibexHandle(&f,type) ;
    if(ret)
        return ret;
    if(type)
        return TEMPORARILY_UNSUPPORTED_FEATURE;
    ASAM::FIBEX::File* file=static_cast<ASAM::FIBEX::File*>(f);
    auto cluster=file->fibex()->getFirstCluster();
    if(!cluster||!cluster->m_frCluster)
        return DATABASE_PARSE_FAIL;
    auto frCluster=cluster->m_frCluster;

    uByteArray cmd;
    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gColdstartAttempts,frCluster->m_coldStartAttempts,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdActionPointOffset,frCluster->m_actionPointOffset,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdCASRxLowMax,frCluster->m_casRxLowMax,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdDynamicSlotIdlePhase,frCluster->m_dynamicSlotIdlePhase,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdMinislot,frCluster->m_miniSlot,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdMinislotActionPointOffset,frCluster->m_minislotActionPointOffset,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdStaticSlot,frCluster->m_staticSlot,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdSymbolWindow,frCluster->m_symbolWindow,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdTSSTransmitter,frCluster->m_TSSTransmitter,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdWakeupSymbolRxIdle,frCluster->m_wakeUp?frCluster->m_wakeUp->m_wakeUpSymbolRxIdle:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdWakeupSymbolRxLow,frCluster->m_wakeUp?frCluster->m_wakeUp->m_wakeUpSymbolRxLow:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdWakeupSymbolRxWindow,frCluster->m_wakeUp?frCluster->m_wakeUp->m_wakeUpSymbolRxWindow:0,toSlave);
    cmdlist.emplace_back(cmd);

    uint64_t tt=frCluster->m_wakeUp?(frCluster->m_wakeUp->m_wakeUpSymbolTxIdle?(*frCluster->m_wakeUp->m_wakeUpSymbolTxIdle):0):0;
    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdWakeupSymbolTxIdle,tt,toSlave);
    cmdlist.emplace_back(cmd);

    tt=frCluster->m_wakeUp?(frCluster->m_wakeUp->m_wakeUpSymbolTxLow?(*frCluster->m_wakeUp->m_wakeUpSymbolTxLow):0):0;
    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdWakeupSymbolTxLow,tt,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gListenNoise,frCluster->m_listenNoise,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gMacroPerCycle,frCluster->m_macroPerCycle,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gMaxWithoutClockCorrectionFatal,frCluster->m_maxWithoutClockCorrectionFatal,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gMaxWithoutClockCorrectionPassive,frCluster->m_maxWithoutClockCorrectionPassive,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gNumberOfMinislots,frCluster->m_numberOfMinislots,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gNumberOfStaticSlots,frCluster->m_numberOfStaticSlots,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gOffsetCorrectionStart,frCluster->m_offsetCorrectionStart,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gPayloadLengthStatic,frCluster->m_payloadLengthStatic,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gSyncNodeMax,frCluster->m_syncNodeMax,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gNetworkManagementVectorLength,frCluster->m_networkManagementVectorLength,toSlave);
    cmdlist.emplace_back(cmd);

    auto channel=file->fibex()->getChannelByName();
    QMap<QString,ASAM::FIBEX::FBEcu *> ecuNameList;
    for(auto ecu:channel->m_ecus)
    {
        ecuNameList.insert(ecu->name(),ecu);
    }
    if(!ecuNameList.contains(QString(ecuname)))
        return -3;
    auto ecu=ecuNameList.value(QString(ecuname));
    auto fxEcu=ecu->m_fxEcu;
    if(fxEcu==nullptr)
        return -4;
    if(fxEcu->m_controllers.isEmpty())
        return -5;
    ASAM::FIBEX::FRControllerType * controller=fxEcu->m_controllers.begin().value();

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pAllowHaltDueToClock,controller?controller->m_allowHaltDueToClock:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pAllowPassiveToActive,controller?controller->m_allowPassiveToActive:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pdAcceptedStartupRange,controller?controller->m_acceptedStartupRange:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pClusterDriftDamping,controller?controller->m_clusterDriftDamping:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pDecodingCorrection,controller?controller->m_decodingCorrection:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pDelayCompensation_A,controller?controller->m_delayCompensationA:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pDelayCompensation_B,controller?controller->m_delayCompensationB:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pdListenTimeout,controller?controller->m_listenTimeout:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pExternOffsetCorrection,controller?controller->m_externOffsetCorrection:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pExternRateCorrection,controller?controller->m_externRateCorrection:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pKeySlotId,controller?controller->m_keySlotUsage.m_keySlotId:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pKeySlotUsedForStartup,controller?(controller->m_keySlotUsage.m_keySlotUsage==ASAM::FIBEX::FibexTypes::FRKeySlotUsageSt::STARTUP_SYNC?1:0):0,toSlave);
    cmdlist.emplace_back(cmd);

    tt=controller?(controller->m_keySlotUsage.m_keySlotUsage != ASAM::FIBEX::FibexTypes::FRKeySlotUsageSt::NONE?1:0):0;
    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pKeySlotUsedForSync,tt,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pLatestTx,controller?controller->m_latestTx:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pMacroInitialOffset_A,controller?controller->m_macroInitialOffsetA:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pMacroInitialOffset_B,controller?controller->m_macroInitialOffsetB:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pMicroInitialOffset_A,controller?controller->m_microInitialOffsetA:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pMicroInitialOffset_B,controller?controller->m_microInitialOffsetB:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pMicroPerCycle,controller?controller->m_microPerCycle:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pOffsetCorrectionOut,controller?controller->m_offsetCorrectionOut:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pRateCorrectionOut,controller?controller->m_rateCorrectionOut:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pSingleSlotEnabled,controller?controller->m_singleSlotEnabled:0,toSlave);
    cmdlist.emplace_back(cmd);

    if(ecu->m_fxEcu->m_connectors.isEmpty())
        return -6;
    ASAM::FIBEX::FRConnectorType *frConnector=ecu->m_fxEcu->m_connectors.constBegin().value();

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pWakeupChannel,frConnector?frConnector->m_wakeUpChannel:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pWakeupPattern,controller?controller->m_wakeUpPattern:0,toSlave);
    cmdlist.emplace_back(cmd);

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pPayloadLengthDynMax,controller?controller->m_maxDynamicPayloadLength:0,toSlave);
    cmdlist.emplace_back(cmd);

    return 0;
}




int dbMkStartSendFrFrameCmd(FileHandle handle, const char *frameName, int index, c_uint8_t option, std::vector<uByteArray> &cmdList, c_uint8_t operateCode, c_uint8_t canBeSaved)
{
    auto pf=DatabaseMap.contains(handle);
    if(!pf)
        return DATABASE_NOT_LOADED;
    return static_cast<ChnFibex*>(handle)->mkSendFrameCmd(frameName,index,option,operateCode,canBeSaved,cmdList);
}


int dbGetFrameInfo(FileHandle handle, const char *frameName, DbFrameInfo *msgInfo)
{
    auto protocl=DatabaseMap.value(handle,UNRESPECT);
    switch(protocl)
    {
    case CAN:
    {
        return static_cast<DbcFrames*>(handle)->getFrameInfo(frameName,msgInfo);
    }
    break;
    case LIN:
    {
        return static_cast<LdfFrames*>(handle)->getFrameInfo(frameName,msgInfo);
    }
    break;
    case FR:
        return static_cast<ChnFibex*>(handle)->getFrFrameInfo(frameName,msgInfo);
        break;

    default:
        return DATABASE_NOT_LOADED;
        break;
    }

    return DATABASE_NOT_LOADED;
}

int dbGetSignalInfo(FileHandle handle, const char* frameName,const char *signalName, DbSignalInfo *sigInfo)
{

    auto protocl=DatabaseMap.value(handle,UNRESPECT);
    switch(protocl)
    {
    case CAN:
    {
        return static_cast<DbcFrames*>(handle)->getSignalInfo(frameName,signalName,sigInfo);
    }
    break;
    case LIN:
    {
        return static_cast<LdfFrames*>(handle)->getSignalInfo(frameName,signalName,sigInfo);
    }
    break;
    case FR:
        return static_cast<ChnFibex*>(handle)->getFrSignalInfo(frameName,signalName,sigInfo);
        break;

    default:
        return DATABASE_NOT_LOADED;
        break;
    }

    return DATABASE_NOT_LOADED;
}



int dbMkStartSendFrameDataCmd(FileHandle handle,
                              int slotid,
                              c_uint8_t offset,
                              c_uint8_t repetition,
                              int index,
                              c_uint8_t option,
                              const uByteArray& data,
                              std::vector<uByteArray> &cmdList, //操作编码
                              c_uint8_t operateCode
                              , c_uint8_t canBeSaved)
{
    auto pf=DatabaseMap.contains(handle);
    if(!pf)
        return DATABASE_NOT_LOADED;
    FibexFrameKey key;
    key.m_slotId=slotid;
    key.m_baseCycle=offset;
    key.m_cycleRepetition=repetition;
    return static_cast<ChnFibex*>(handle)->mkSendFrameCmd(key,index,option,operateCode,canBeSaved,data,cmdList);
}



int dbSetCalcE2eOption(FileHandle handle, const char *frameName, const CanE2EOption *option)
{
    auto pf=DatabaseMap.contains(handle);
    if(!pf)
        return DATABASE_NOT_LOADED;
    return static_cast<DbcFrames*>(handle)->setFrameE2eOption(QString(frameName),option);
}

int dbCalCanE2eData(FileHandle handle, const char *frameName, c_uint8_t *data, c_uint32_t dataLen, int rollingCounter)
{
    auto pf=DatabaseMap.contains(handle);
    if(!pf)
        return DATABASE_NOT_LOADED;
    return static_cast<DbcFrames*>(handle)->calcFrameE2eData(QString(frameName),rollingCounter,data,dataLen);
}



int closeAllOpenedDb()
{
    auto mid=std::move(DatabaseMap);

    for(auto iter=mid.begin();iter!=mid.end();iter++)
    {
        switch ((Protocl)iter.value()) {
        case CAN:
        {
            auto fh=static_cast<DbcFrames*>(iter.key());
            delete fh;
        }
            break;
        case LIN:
        {
            auto fh=static_cast<LdfFrames*>(iter.key());
            delete fh;
        }
        break;
        case FR:
        {
            auto fh=static_cast<ChnFibex*>(iter.key());
            delete fh;
        }
        break;
        default:
            break;
        }
    }
    return SUCCESS;
}

int dbLoadDatabase(const char *path, c_uint8_t protocol, FileHandle *filehandle)
{
    switch((Protocl)protocol)
    {
    case CAN :
    {
        DbcFrames* frame(new DbcFrames());
        auto ret=frame->loadDbc(path);
        if(ret)
        {
            DatabaseMap.insert(frame,(Protocl)protocol);
            *filehandle=frame;
            return SUCCESS;
        }
        delete frame;
        return DATABASE_PARSE_FAIL;
    }

    case LIN:
    {
        LdfFrames* frame(new LdfFrames());
        auto ret=frame->loadLdf(path);
        if(ret)
        {
            DatabaseMap.insert(frame,(Protocl)protocol);
            *filehandle=frame;
            return SUCCESS;
        }
        delete frame;
        return DATABASE_PARSE_FAIL;
    }
    case FR:
        {
        ChnFibex* frame(new ChnFibex());
        auto ret=frame->loadFibex(path);
        if(ret)
        {
            DatabaseMap.insert(frame,(Protocl)protocol);
            *filehandle=frame;
            return SUCCESS;
        }
        delete frame;
        return DATABASE_PARSE_FAIL;
    }
    default: break;
    }
    return TEMPORARILY_UNSUPPORTED_FEATURE;
}

int dbUnloadDatabase(FileHandle handle)
{
    auto prot=DatabaseMap.value(handle,UNRESPECT);
    DatabaseMap.remove(handle);

    switch (prot) {
    case CAN:
        delete static_cast<DbcFrames*>(handle);
        break;
    case LIN:
        delete static_cast<LdfFrames*>(handle);
        break;
    case FR:
        delete static_cast<ChnFibex*>(handle);
        break;
    default:
        break;
    }

    return SUCCESS;
}

int calcMsgNameById(FileHandle handle, int cycleCount, MessageID &id, std::string &msgName)
{
    auto prot=DatabaseMap.value(handle,UNRESPECT);
    switch (prot) {
    case CAN:
        static_cast<DbcFrames*>(handle)->CalcCanMsgById(cycleCount,id,msgName);
        break;
    case LIN:
        static_cast<LdfFrames*>(handle)->CalcLinMsgById(cycleCount,id,msgName);
        break;
    case FR:
         static_cast<ChnFibex*>(handle)->CalcFrMesageId(cycleCount,id,msgName);
        break;
    default:
        break;
    }
    return SUCCESS;
}
