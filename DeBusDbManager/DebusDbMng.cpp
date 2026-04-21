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


typedef QSharedPointer<ChnFibex> pFbFrames;
typedef QSharedPointer<DbcFrames> pDbcFrames;
typedef QSharedPointer<LdfFrames> pLdfFrames;

QMap<QString,pFbFrames> ChnFibexMap;
QMap<QString,pDbcFrames> ChnDbcMap;
QMap<QString,pLdfFrames> ChnLdfMap;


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


int dbLoadFibexFile(const char *chnName, const char *fibexPath)
{
    QString name(chnName);
    if(ChnFibexMap.contains(name))
        return DATABASE_ALREADY_LOADED;
    pFbFrames frame(new ChnFibex(chnName));
    auto ret=frame->loadFibex(fibexPath);
    if(ret)
    {
        ChnFibexMap[QString(chnName)]=frame;
        return SUCCESS;
    }
    return DATABASE_PARSE_FAIL;
}

int dbGetChnCalcIdFunc(const char *chnName,std::function<void (int,MessageID &id, std::string &framename)>& func)
{
    QString name(chnName);
    if(!ChnFibexMap.contains(name))
        return DATABASE_NOT_LOADED;
    func= ChnFibexMap[name]->getCalcIdFunc();
    return SUCCESS;
}

int dbUnloadFibexFile(const char *chnName)
{
    ChnFibexMap.remove(QString(chnName)) ;
    return SUCCESS;
}

int dbGetFibexByChn(const char *chnName, PFibex *pfibex, int *type)
{
    if(!pfibex)
        return ERR_FUNCTION_WRONG_PARAMIT;
    if(!ChnFibexMap.contains(chnName))
    {
        *pfibex=nullptr;
        return DATABASE_NOT_LOADED;
    }
    return ChnFibexMap[chnName]->fibexHandle(pfibex,*type);
}

int dbGetFibexEcuList(const char *chnName, char *ecuName, c_uint16_t length)
{
    QString name(chnName);
    if(!ChnFibexMap.contains(name))
        return DATABASE_NOT_LOADED;
    QStringList list;
    ChnFibexMap[name]->getFrEcuList(list) ;

    QString ecustr=list.join(",");
    if(length<ecustr.size()+1)
        return ERR_NO_ENOUGH_SPACE;
    strncpy(ecuName,ecustr.toLatin1().data(),length);
    return SUCCESS;
}

int dbSaveEcuParaToFile(const char *chnName, const char *ecuName, const char *filePath)
{
    QString name(chnName);
    if(!ChnFibexMap.contains(name))
        return DATABASE_NOT_LOADED;
    /// @date: 2025.10.29 change by mahg
    /// @brief:后续需要添加支持autosar功能
    PFibex f;
    int type;
    int ret=ChnFibexMap[name]->fibexHandle(&f,type) ;
    if(ret)
        return ret;
    if(type)
        return TYPE_NOT_SUPPORT;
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

int dbReadEcuParaFromFile(const char *chnName, const char *filePath)
{
    return 0;
}

int dbMkSetFrProtocolParaCmd(const char *portname, const char *ecuname, c_uint8_t toSlave,std::vector<uByteArray>& cmdlist)
{
    QString name(portname);
    if(!ChnFibexMap.contains(name))
        return DATABASE_NOT_LOADED;
    PFibex f;
    int type;
    int ret=ChnFibexMap[name]->fibexHandle(&f,type) ;
    if(ret)
        return ret;
    if(type)
        return TYPE_NOT_SUPPORT;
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

int dbSetFrSignalRawValue(const char *chnName, const char *frameName, const char *signalName, c_int64_t raw_Value)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->setSigRawValue(frameName,signalName,raw_Value);
}

int dbSetFrSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double phy_Nalue)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->setSigPhyValue(frameName,signalName,phy_Nalue);
}

int dbMkStartSendFrFrameCmd(const char *chnName, const char *frameName, int index, c_uint8_t option, std::vector<uByteArray> &cmdList, c_uint8_t operateCode, c_uint8_t canBeSaved)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->mkSendFrameCmd(frameName,index,option,operateCode,canBeSaved,cmdList);
}

int dbGetFrSignalRawValue(const char *chnName, const char *frameName, const char *signalName, c_uint64_t *rawValue)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->getSigRawValue(frameName,signalName,rawValue);
}

int dbGetFrSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double *phyValue)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->getSigPhyValue(frameName,signalName,phyValue);
}

int dbGetAllFrFrameNames(const char *chnName, char msgsName[][FRAMENAME_LEN], int *length)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    QStringList lsit;
    pf->getAllFrameNames(lsit);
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

int dbGetAllFrSignalNames(const char *chnName, char signalNames[][SIGNAME_LEN], int *length)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    QStringList list;
    pf->getAllSignalNames(list);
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

int dbGetFrSignalsInFrame(const char *chnName, const char *frameName, char signalNames[][SIGNAME_LEN], int *length)
{
    auto pf=ChnFibexMap.value(QString(chnName),nullptr);
    if(!pf)
        return DATABASE_NOT_LOADED;
    QStringList list;
    int ret=pf->getSigsInFrame(frameName,list);
    if(ret)
        return ret;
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

int dbGetFrFrameInfo(const char *chnName, const char *frameName, FibexFrameInfo *msgInfo)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->getFrFrameInfo(frameName,msgInfo);
}

int dbGetFrSignalInfo(const char *chnName, const char *signalName, FibexSignalInfo *sigInfo)
{

    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->getFrSignalInfo(signalName,sigInfo);
}

int dbGetMsgIdByName(const char *chnName, const char *frameName, MessageID &id)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->getFrMsgIdByName(frameName,id);
}


int dbGetFrameRawData(const char *chnName, const char *frameName, uByteArray &data)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->generateData(frameName,data);
}


int dbMkStartSendFrameDataCmd(const char *chnName,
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
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    FibexFrameKey key;
    key.m_slotId=slotid;
    key.m_baseCycle=offset;
    key.m_cycleRepetition=repetition;
    return pf->mkSendFrameCmd(key,index,option,operateCode,canBeSaved,data,cmdList);
}

int dbGetAllFrFrameNamesInEcu(const char *chnName, const char *ecuName, char msgsName[][FRAMENAME_LEN], int *number, bool isOutput)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;

    memset(msgsName, 0, FRAMENAME_LEN* *number);
    int i = 0;
    QStringList list;
    pf->getAllFrameNamesInEcu(ecuName,list,isOutput);
    for (auto& FBFrame : list) {
        if(i>=*number)
            return ERR_NO_ENOUGH_SPACE;
        memcpy(msgsName[i], FBFrame.toUtf8().data(), FBFrame.size() + 1);
        i++;
    }
    *number = i;

    return SUCCESS;
}

int dbLoadDbcFile(const char *chnName, const char *dbcPath)
{
    QString name(chnName);
    if(ChnDbcMap.contains(name))
        return DATABASE_ALREADY_LOADED;
    pDbcFrames frame(new DbcFrames(chnName));
    auto ret=frame->loadDbc(dbcPath);
    if(ret)
    {
        ChnDbcMap[QString(chnName)]=frame;
        return SUCCESS;
    }
    return DATABASE_PARSE_FAIL;
}


int dbUnloadDbcFile(const char *chnName)
{
    ChnDbcMap.remove(QString(chnName));
    return SUCCESS;
}

int dbGetDbcByChn(const char *chnName, PDbc *pdbc,int* type)
{
    if(!pdbc)
        return ERR_FUNCTION_WRONG_PARAMIT;
    if(!ChnDbcMap.contains(chnName))
    {
        *pdbc=nullptr;
        return DATABASE_NOT_LOADED;
    }
    return ChnDbcMap[chnName]->getDbc(pdbc,*type);
    return SUCCESS;
}


int dbGetDbcEcuList(const char *chnName, char *ecuName, c_uint16_t length)
{
    QString name(chnName);
    if(!ChnDbcMap.contains(name))
        return DATABASE_NOT_LOADED;
    PDbc p;
    int type;
    int ret=ChnDbcMap[name]->getDbc(&p,type) ;
    if(ret)
        return ret;
    if(type)
        return TYPE_NOT_SUPPORT;
    Vector::DBC::DbcFile* file=static_cast<Vector::DBC::DbcFile*>(p);
    if(file->filename().isEmpty())
        return OPEN_DATABASE_FILE_FAIL;
    auto list=file->network()->nodes.keys();
    QString ecustr=list.join(",");
    if(length<ecustr.size()+1)
        return ERR_NO_ENOUGH_SPACE;
    strncpy(ecuName,ecustr.toLatin1().data(),length);
    return SUCCESS;
}


int dbChangeCanSignalRawValue(const char *chnName, const char *frameName, const char *signalName, c_int64_t rawValue)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->setSigRawValue(frameName,signalName,rawValue);
}

int dbChangeCanSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double phyNalue)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->setSigPhyValue(frameName,signalName,phyNalue);
}

int bdGetCanSignalRawValue(const char *chnName, const char *frameName, const char *signalName, c_uint64_t *rawValue)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->getSignalRawValue(frameName,signalName,*rawValue);
}


int dbGetCanSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double *phyValue)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->getSignalPhyValue(frameName,signalName,*phyValue);
}


int dbCalcCanSignalPhyValueFromRaw(const char *chnName, const char *frameName, const char *signalName, const uint8_t *rawData, const uint16_t rawDataLen, double *phyValue)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->calSignalPhyValue(frameName,signalName,rawData,rawDataLen,*phyValue);
}

int dbGetAllCanFrameNames(const char *chnName, char msgsName[][120], int *number)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    PDbc p;
    int type;
    int ret=ChnDbcMap[chnName]->getDbc(&p,type) ;
    if(ret)
        return ret;
    if(type)
        return TYPE_NOT_SUPPORT;
    Vector::DBC::DbcFile* file=static_cast<Vector::DBC::DbcFile*>(p);
    if(file->filename().isEmpty())
        return OPEN_DATABASE_FILE_FAIL;
    if(file->network()->messages.size()>*number)
    {
        *number=  file->network()->messages.size();
        return ERR_NO_ENOUGH_SPACE;
    }
    *number=  file->network()->messages.size();
    int i=0;
    for(auto& msg:file->network()->messages)
    {
        strncpy(msgsName[i],msg->name.toLatin1().data(),120);
        i++;
    }
    return SUCCESS;

}

int dbGetAllCanFrameNamesInEcu(const char *chnName, const char *ecuName, char msgsName[][120], int *number)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    PDbc p;
    int type;
    int ret=ChnDbcMap[chnName]->getDbc(&p,type) ;
    if(ret)
        return ret;
    if(type)
        return TYPE_NOT_SUPPORT;
    Vector::DBC::DbcFile* file=static_cast<Vector::DBC::DbcFile*>(p);
    if(file->filename().isEmpty())
        return OPEN_DATABASE_FILE_FAIL;
    if(!file->network()->nodes.contains(ecuName))
        return NAME_NOT_FOUND_IN_DATABASE;
    auto& msgs=file->network()->nodes[ecuName].messages;
    if(msgs.size()>*number)
    {
        *number=  msgs.size();
        return ERR_NO_ENOUGH_SPACE;
    }
    *number=  msgs.size();
    int i=0;
    for(auto& msg:msgs)
    {
        strncpy(msgsName[i],msg->name.toLatin1().data(),120);
        i++;
    }
    return SUCCESS;
}

int dbGetAllCanSignalNames(const char *chnName, char signalNames[][120], int *number)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    PDbc p;
    int type;
    int ret=ChnDbcMap[chnName]->getDbc(&p,type) ;
    if(ret)
        return ret;
    if(type)
        return TYPE_NOT_SUPPORT;
    Vector::DBC::DbcFile* file=static_cast<Vector::DBC::DbcFile*>(p);
    if(file->filename().isEmpty())
        return OPEN_DATABASE_FILE_FAIL;
    auto&& sigs=file->network()->pSignals.keys();
    if(sigs.size()>*number)
    {
        *number=  sigs.size();
        return ERR_NO_ENOUGH_SPACE;
    }
    *number=  sigs.size();
    int i=0;
    for(auto& sigName:sigs)
    {
        strncpy(signalNames[i],sigName.toLatin1().data(),120);
        i++;
    }
    return SUCCESS;
}

int dbGetCanSignalsInFrame(const char *chnName, const char *frameName, char signalNames[][120], int *length)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    PDbc p;
    int type;
    int ret=ChnDbcMap[chnName]->getDbc(&p,type) ;
    if(ret)
        return ret;
    if(type)
        return TYPE_NOT_SUPPORT;
    Vector::DBC::DbcFile* file=static_cast<Vector::DBC::DbcFile*>(p);
    if(file->filename().isEmpty())
        return OPEN_DATABASE_FILE_FAIL;
    auto msg=file->network()->findMsgByName(frameName);
    if(!msg)
        return NAME_NOT_FOUND_IN_DATABASE;
    auto sigs=msg->m_signals.keys();
    if(sigs.size()>*length)
    {
        *length=  sigs.size();
        return ERR_NO_ENOUGH_SPACE;
    }
    *length=  sigs.size();
    int i=0;
    for(auto& sig:sigs)
    {
        strncpy(signalNames[i],sig.toLatin1().data(),120);
        i++;
    }
    return SUCCESS;
}

int dbGetCanChnCalcIdFunc(const char *chnName, std::function<void (int, MessageID &, std::string &)> &func)
{
    QString name(chnName);
    if(!ChnDbcMap.contains(name))
        return DATABASE_NOT_LOADED;
    func= ChnDbcMap[name]->getCalcIdFunc();
    return SUCCESS;
}

int dbMakeCanMsgByName(const char *chnName, const char *frameName, MessageID &id, uByteArray& data)
{
    QString name(chnName);
    if(!ChnDbcMap.contains(name))
        return DATABASE_NOT_LOADED;
    return  ChnDbcMap[name]->generateData(frameName,id.canId,data);
}




int dbLoadLdfFile(const char *chnName, const char *ldfPath)
{
    QString name(chnName);
    if(ChnLdfMap.contains(name))
        return DATABASE_ALREADY_LOADED;
    pLdfFrames frame(new LdfFrames(chnName));
    auto ret=frame->loadLdf(ldfPath);
    if(ret)
    {
        ChnLdfMap[QString(chnName)]=frame;
        return SUCCESS;
    }
    return DATABASE_PARSE_FAIL;
}

int dbUnloadLdfFile(const char *chnName)
{
    ChnLdfMap.remove(QString(chnName));
    return SUCCESS;
}

int dbGetLdfEcuList(const char *chnName, char *ecuName, c_uint16_t length)
{
    QString name(chnName);
    if(!ChnLdfMap.contains(name))
        return DATABASE_NOT_LOADED;
    auto file =ChnLdfMap[name]->getLdf() ;
    if(file->fileName().isEmpty())
        return OPEN_DATABASE_FILE_FAIL;
    auto list=file->network()->nodes().keys();
    QString ecustr=list.join(",");
    if(length<ecustr.size()+1)
        return ERR_NO_ENOUGH_SPACE;
    strncpy(ecuName,ecustr.toLatin1().data(),length);
    return SUCCESS;
}



int dbGetLdfHandle(const char *chnName, PLdf *handl, int *type)
{
    if(!handl)
        return ERR_FUNCTION_WRONG_PARAMIT;
    if(!ChnLdfMap.contains(chnName))
    {
        *handl=nullptr;
        return DATABASE_NOT_LOADED;
    }
    *handl= ChnLdfMap[chnName]->getLdf();
    *type=0;
    return SUCCESS;
}

int dbChangeLinSignalRawValue(const char *chnName, const char *frameName, const char *signalName, c_int64_t rawValue)
{
    auto pf=ChnLdfMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->setSigRawValue(frameName,signalName,rawValue);
}

int dbChangeLinSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double phyNalue)
{
    auto pf=ChnLdfMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->setSigPhyValue(frameName,signalName,phyNalue);
}

int dbGetLinSignalRawValue(const char *chnName, const char *frameName, const char *signalName, c_uint64_t *rawValue)
{
    auto pf=ChnLdfMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->getSignalRawValue(frameName,signalName,*rawValue);
}

int dbGetLinSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double *phyValue)
{
    auto pf=ChnLdfMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->getSignalPhyValue(frameName,signalName,*phyValue);
}

int dbGetLinSignalPhyValueFromRaw(const char *chnName, const char *frameName, const char *signalName,
                                const uint8_t *rawData, uint16_t dataLen, double *phyValue)
{
    auto pf=ChnLdfMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    int ret= pf->calSignalPhyValue(frameName,signalName,rawData,dataLen,*phyValue);
    return ret;
}

int dbGetAllLinFrameNames(const char *chnName, char msgsName[][120], int *number)
{
    auto pf=ChnLdfMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    auto file =ChnLdfMap[chnName]->getLdf() ;
    if(file->fileName().isEmpty())
        return OPEN_DATABASE_FILE_FAIL;
    if(file->network()->frames().size()>*number)
    {
        *number=  file->network()->frames().size();
        return ERR_NO_ENOUGH_SPACE;
    }
    *number=  file->network()->frames().size();
    int i=0;
    for(auto& msg:file->network()->frames())
    {
        strncpy(msgsName[i],msg->name().toLatin1().data(),120);
        i++;
    }
    return SUCCESS;
}

int dbGetAllLinFrameNamesInEcu(const char *chnName, const char *ecuName, char msgsName[][120], int *number)
{
    auto pf=ChnLdfMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    auto file =ChnLdfMap[chnName]->getLdf() ;
    if(file->fileName().isEmpty())
        return OPEN_DATABASE_FILE_FAIL;
    if(!file->network()->nodes().contains(ecuName))
        return NAME_NOT_FOUND_IN_DATABASE;
    auto txList=file->network()->getTxFramesForNode(ecuName);
    auto rxList=file->network()->getRxFramesForNode(ecuName);
    txList.append(rxList);
    if(txList.size()>*number)
    {
        *number=  txList.size();
        return ERR_NO_ENOUGH_SPACE;
    }
    *number=  txList.size();
    int i=0;
    for(auto& msg:txList)
    {
        strncpy(msgsName[i],msg->name().toLatin1().data(),120);
        i++;
    }
    return SUCCESS;
}

int dbGetAllLinSignalNames(const char *chnName, char signalNames[][120], int *number)
{
    auto pf=ChnLdfMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    auto file =ChnLdfMap[chnName]->getLdf() ;
    if(file->fileName().isEmpty())
        return OPEN_DATABASE_FILE_FAIL;
    auto&& ldfSignals=file->network()->ldfSignals();
    if(ldfSignals.size()>*number)
    {
        *number=  ldfSignals.size();
        return ERR_NO_ENOUGH_SPACE;
    }
    *number=  ldfSignals.size();
    int i=0;
    for(auto& sigName:ldfSignals)
    {
        strncpy(signalNames[i],sigName->name().toLatin1().data(),120);
        i++;
    }
    return SUCCESS;
}

int dbGetLinSignalsInFrame(const char *chnName, const char *frameName, char signalNames[][120], int *length)
{
    auto pf=ChnLdfMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    auto file =ChnLdfMap[chnName]->getLdf() ;
    if(file->fileName().isEmpty())
        return OPEN_DATABASE_FILE_FAIL;
    auto msg=file->network()->getFrameByName(frameName);
    if(!msg)
        return NAME_NOT_FOUND_IN_DATABASE;
    auto sigs=msg->mySignals().keys();
    if(sigs.size()>*length)
    {
        *length=  sigs.size();
        return ERR_NO_ENOUGH_SPACE;
    }
    *length=  sigs.size();
    int i=0;
    for(auto& sig:sigs)
    {
        strncpy(signalNames[i],sig.toLatin1().data(),120);
        i++;
    }
    return SUCCESS;
}

int dbGetLinChnCalcIdFunc(const char *chnName, std::function<void (int, MessageID &, std::string &)> &func)
{
    QString name(chnName);
    if(!ChnLdfMap.contains(name))
        return DATABASE_NOT_LOADED;
    func= ChnLdfMap[name]->getCalcIdFunc();
    return SUCCESS;
}

int dbMakeLinMsgByName(const char *chnName, const char *frameName, MessageID &id, uByteArray &data)
{
    QString name(chnName);
    if(!ChnLdfMap.contains(name))
        return DATABASE_NOT_LOADED;
    return  ChnLdfMap[name]->generateData(frameName,id.canId,data);
}

int dbCalcFrSignalPhyValueFromRaw(const char *chnName, const char *frameName, const char *signalName, const uint8_t *rawData, const uint16_t rawDataLen, double *phyValue)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->calSignalPhyValue(frameName,signalName,rawData,rawDataLen,*phyValue);
}

int dbSetCanSignalPhyValueToFrameRaw(const char *chnName, uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, double phyValue)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->setSigPhyValueToFrameRaw(frameName,signalName,phyValue,rawData,dataLen);
}

int dbSetCanSignalRawValueToFrameRaw(const char *chnName, uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, c_uint64_t phyValue)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->setSigRawValueToFrameRaw(frameName,signalName,phyValue,rawData,dataLen);
}

int dbSetFrSignalPhyValueToFrameRaw(const char *chnName, uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, double phyValue)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->setSigPhyValueToFrameRaw(frameName,signalName,phyValue,rawData,dataLen);
}

int dbSetFrSignalRawValueToFrameRaw(const char *chnName, uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, c_uint64_t rawValue)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->setSigRawValueToFrameRaw(frameName,signalName,rawValue,rawData,dataLen);
}

int dbSetLinSignalPhyValueToFrameRaw(const char *chnName, uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, double phyValue)
{
    auto pf=ChnLdfMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    int ret= pf->setSigPhyValueToFrameRaw(frameName,signalName,phyValue,rawData,dataLen);
    return ret;
}

int dbSetLinSignalRawValueToFrameRaw(const char *chnName, uint8_t *rawData, c_uint16_t dataLen, const char *frameName, const char *signalName, c_uint64_t rawValue)
{
    auto pf=ChnLdfMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    int ret= pf->setSigRawValueToFrameRaw(frameName,signalName,rawValue,rawData,dataLen);
    return ret;
}


int dbSetCalcE2eOption(const char *chnName, const char *frameName, const CanE2EOption *option)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->setFrameE2eOption(QString(frameName),option);
}

int dbCalCanE2eData(const char *chnName, const char *frameName, c_uint8_t *data, c_uint32_t dataLen, int rollingCounter)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->calcFrameE2eData(QString(frameName),rollingCounter,data,dataLen);
}

int dbGetLinSignalRawValueFromRaw(const char *chnName, const char *frameName, const char *signalName, const uint8_t *rawData, uint16_t rawDataLen, c_uint64_t *rawValue)
{
    auto pf=ChnLdfMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    int ret= pf->calSignalRawValue(frameName,signalName,rawData,rawDataLen,*rawValue);
    return ret;
}

int dbCalcCanSignalRawValueFromRaw(const char *chnName, const char *frameName, const char *signalName, const uint8_t *rawData, const uint16_t rawDataLen, c_uint64_t *rawValue)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->calSignalRawValue(frameName,signalName,rawData,rawDataLen,*rawValue);
}

int dbCalcFrSignalRawValueFromRaw(const char *chnName, const char *frameName, const char *signalName, const uint8_t *rawData, const uint16_t rawDataLen, c_uint64_t *rawValue)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->calSignalRawValue(frameName,signalName,rawData,rawDataLen,*rawValue);
}

int dbGetCanSignalRawValue(const char *chnName, const char *frameName, const char *signalName, c_uint64_t *rawValue)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->getSignalRawValue(frameName,signalName,*rawValue);
}

int closeAllOpenedDb()
{
    ChnFibexMap.clear();
    ChnDbcMap.clear();
    ChnLdfMap.clear();
    return SUCCESS;
}
