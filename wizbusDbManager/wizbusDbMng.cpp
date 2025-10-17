#include "wizbusDbMng.h"
#include <QTextStream>
#include <QDomDocument>
#include <QtXml>
#include "utils.h"
#include <QPair>
#include "FibexFile.h"
#include "fbframes.h"
#include "wizbus_types.h"
#include "wizbus_error.h"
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



static inline ASAM::FIBEX::FBSignal *getSignalFromFrame(const ASAM::FIBEX::FBFrame *pFrame, const std::string &sigName)
{
    if (pFrame == nullptr || sigName.empty()) return nullptr;

    for (auto iter = pFrame->m_signals.begin(); iter != pFrame->m_signals.end(); iter++)
    {
        if (iter.value()->name().toStdString() == sigName) {
            return iter.value();
        }
    }
    return nullptr;
}



int LoadFibexFile(const char *chnName, const char *fibexPath)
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

int getChnCalcIdFunc(const char *chnName,std::function<void (int,wizbus::MessageID &id, std::string &framename)>& func)
{
    QString name(chnName);
    if(!ChnFibexMap.contains(name))
        return DATABASE_NOT_LOADED;
    func= ChnFibexMap[name]->getCalcIdFunc();
    return SUCCESS;
}

int UnloadFibexFile(const char *chnName)
{
    ChnFibexMap.remove(QString(chnName)) ;
    return SUCCESS;
}

int GetFibexByChn(const char *chnName, PFibex *pfibex)
{
    if(!pfibex)
        return ERR_FUNCTION_WRONG_PARAMIT;
    if(!ChnFibexMap.contains(chnName))
    {
        *pfibex=nullptr;
        return DATABASE_NOT_LOADED;
    }
    *pfibex= ChnFibexMap[chnName]->getFibex();
    return SUCCESS;
}

int GetFibexEcuList(const char *chnName, char *ecuName, wb_uint16_t length)
{
    QString name(chnName);
    if(!ChnFibexMap.contains(name))
        return DATABASE_NOT_LOADED;
    auto file =ChnFibexMap[name]->getFibex() ;
    if(file->filename().isEmpty())
        return OPEN_DATABASE_FILE_FAIL;
    auto channel=file->fibex()->getChannelByName();
    if(!channel)
        return OPEN_DATABASE_FILE_FAIL;
    QStringList list;
    for(auto ecu:channel->m_ecus)
    {
        list<<ecu->name();
    }
    QString ecustr=list.join(",");
    if(length<ecustr.size()+1)
        return ERR_NO_ENOUGH_SPACE;
    strcpy(ecuName,ecustr.toLatin1().data());
    return SUCCESS;
}

int ExportEcuParaToFile(const char *chnName, const char *ecuName, const char *filePath)
{
    QString name(chnName);
    if(!ChnFibexMap.contains(name))
        return DATABASE_NOT_LOADED;
    auto file =ChnFibexMap[name]->getFibex() ;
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

int ImportEcuParaFromFile(const char *chnName, const char *filePath)
{
    return 0;
}

int mkSetFrProtocolParaCmd(const char *portname, const char *ecuname, wb_uint8_t toSlave,std::vector<wbByteArray>& cmdlist)
{
    QString name(portname);
    if(!ChnFibexMap.contains(name))
        return DATABASE_NOT_LOADED;
    auto file =ChnFibexMap[name]->getFibex() ;
    if(file->filename().isEmpty())
        return OPEN_DATABASE_FILE_FAIL;
    auto cluster=file->fibex()->getFirstCluster();
    if(!cluster||!cluster->m_frCluster)
        return DATABASE_PARSE_FAIL;
    auto frCluster=cluster->m_frCluster;

    wbByteArray cmd;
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

int ChangeFrSignalRawValue(const char *chnName, const char *frameName, const char *signalName, wb_int64_t raw_Value)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    ASAM::FIBEX::FBFrame *fbFrame = pf->FBFramesInfoMap[QString(frameName)];
    ASAM::FIBEX::FBSignal *pSignal;
    pSignal = getSignalFromFrame(fbFrame, signalName);
    if (pSignal == nullptr) {
        return SIGNAL_NAME_NOT_FOUND;
    }
    double rawValue = static_cast<double>(raw_Value);
    if (rawValue < pSignal->minimumRawValue() || rawValue > pSignal->maximumRawValue())
        return VALUE_OVER_RANGE;
    pSignal->setSigRawValue(rawValue);
    pSignal->setSigPhyValue(pSignal->rawToPhysicalValue(rawValue));

    return 0;
}

int ChangeFrSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double phy_Nalue)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    ASAM::FIBEX::FBFrame *fbFrame = pf->FBFramesInfoMap[QString(frameName)];
    ASAM::FIBEX::FBSignal *pSignal;
    pSignal = getSignalFromFrame(fbFrame, signalName);
    if (pSignal == nullptr) {
        return SIGNAL_NAME_NOT_FOUND;
    }
    double raw_value = pSignal->physicalToRawValue(phy_Nalue);
    if (raw_value < pSignal->minimumRawValue() || raw_value > pSignal->maximumRawValue())
        return VALUE_OVER_RANGE;
    pSignal->setSigRawValue(raw_value);
    pSignal->setSigPhyValue(pSignal->rawToPhysicalValue(raw_value));

    return SUCCESS;
}

int mkStartSendFrFrameCmd(const char *chnName, const char *frameName, int index, wb_uint8_t option, std::vector<wbByteArray> &cmdList)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->mkSendFrameCmd(frameName,index,option,cmdList);
}


int GetFrSignalRawValue(const char *chnName, const char *frameName, const char *signalName, wb_uint64_t *rawValue)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    ASAM::FIBEX::FBFrame *fbFrame = pf->FBFramesInfoMap[QString(frameName)];
    ASAM::FIBEX::FBSignal *pSignal;
    pSignal = getSignalFromFrame(fbFrame, signalName);
    if (pSignal == nullptr) {
        return SIGNAL_NAME_NOT_FOUND;
    }
    double raw;
    pSignal->getSigCurRawValue(raw);
    *rawValue=raw;
    return SUCCESS;
}

int GetFrSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double *phyValue)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    ASAM::FIBEX::FBFrame *fbFrame = pf->FBFramesInfoMap[QString(frameName)];
    ASAM::FIBEX::FBSignal *pSignal;
    pSignal = getSignalFromFrame(fbFrame, signalName);
    if (pSignal == nullptr) {
        return SIGNAL_NAME_NOT_FOUND;
    }
    double raw;
    pSignal->getSigCurRawValue(raw);
    *phyValue=pSignal->getSigCurPhyValue();
    return SUCCESS;
}

int GetAllFrFrameNames(const char *chnName, char msgsName[][FRAMENAME_LEN], int *length)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    memset(msgsName, 0, FRAMENAME_LEN* *length);
    int i = 0;
    for (auto& FBFrame : pf->FBFramesInfoMap) {
        if(i>=*length)
            return ERR_NO_ENOUGH_SPACE;
        memcpy(msgsName[i], FBFrame->name().toUtf8().data(), FBFrame->name().size() + 1);
        i++;
    }
    *length = i;
    return SUCCESS;
}

int GetAllFrSignalNames(const char *chnName, char signalNames[][SIGNAME_LEN], int *length)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    memset(signalNames, 0, SIGNAME_LEN**length);
    int i = 0;
    for (auto& FBFrame : pf->FBFramesInfoMap) {
        for (auto& FBSig : FBFrame->m_signals) {
            if(i>=*length)
                return ERR_NO_ENOUGH_SPACE;
            memcpy(signalNames[i], FBSig->name().toUtf8().data(), FBSig->name().size() + 1);
            i++;
        }
    }
    *length = i;
    return SUCCESS;
}

int GetFrSignalsInFrame(const char *chnName, const char *frameName, char signalNames[][SIGNAME_LEN], int *length)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    auto f=pf->FBFramesInfoMap.value(frameName);
    if(!f)
        return SIGNAL_NAME_NOT_FOUND;
    memset(signalNames, 0, SIGNAME_LEN**length);
    int i=0;
    for (auto& FBSig : f->m_signals) {
        if(i>=*length)
            return ERR_NO_ENOUGH_SPACE;
        memcpy(signalNames[i], FBSig->name().toUtf8().data(), FBSig->name().size() + 1);
        i++;
    }

    *length = i;
    return SUCCESS;
}

int GetFrFrameInfo(const char *chnName, const char *frameName, FibexFrameInfo *msgInfo)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    bool isInOneNode = false;
    quint8 i = 0;
    for (auto iter = pf->FBFrmsInNodeMap.cbegin(); iter != pf->FBFrmsInNodeMap.cend(); iter++) {
        if (iter.value().outputFrames.contains(frameName)) {
            isInOneNode = true;
            ASAM::FIBEX::FBFrame* FbFrame = iter.value().outputFrames[frameName];
            msgInfo->baseCycle = FbFrame->m_baseCycle;
            msgInfo->cycleCounter = FbFrame->m_cycleCounter;
            msgInfo->cycleRepetition = FbFrame->m_cycleRepetition;
            msgInfo->cycleTime = FbFrame->m_cycleTime;

            memset(msgInfo->name, 0, sizeof(msgInfo->name));
            memcpy(msgInfo->name, FbFrame->name().toUtf8().data(), FbFrame->name().size() + 1);
            msgInfo->slotId = FbFrame->m_slotId;
            msgInfo->isTimeTriggered = FbFrame->m_isTimeTriggered;
            memset(msgInfo->transmitter, 0, sizeof(msgInfo->transmitter));
            memcpy(msgInfo->transmitter, iter.key().toUtf8().data(), iter.key().size() + 1);
            quint8 signalNum = 0;
            for (auto& pSignal : FbFrame->m_signals) {
                FibexSignalInfo sigInfo;
                pSignal->getSigCurRawValue(sigInfo.defaultValue);
                memset(sigInfo.description, 0, sizeof(sigInfo.description));
                memcpy(sigInfo.description, pSignal->description().toUtf8().data(), pSignal->description().size() + 1);
                sigInfo.factor = pSignal->m_factor;
                sigInfo.offset = pSignal->m_offset;
                sigInfo.maxPhyValue = pSignal->m_maximumPhysicalValue;
                sigInfo.minPhyValue = pSignal->m_minimumPhysicalValue;
                memset(sigInfo.name, 0, sizeof(sigInfo.name));
                memcpy(sigInfo.name, pSignal->name().toUtf8().data(), pSignal->name().size() + 1);
                quint8 j = 0;
                for (QString& text : pSignal->getValueDescriptionTextAll()) {
                    memset(sigInfo.valueRange[j], 0, sizeof(sigInfo.valueRange[j]));
                    memcpy(sigInfo.valueRange[j], text.toUtf8().data(), text.size() + 1);
                    j++;
                }
                sigInfo.valueRangeNum = j;
                memset(sigInfo.transmitter, 0, sizeof(sigInfo.transmitter));
                memcpy(sigInfo.transmitter, iter.key().toUtf8().data(), iter.key().size() + 1);
                quint8 k = 0;
                for (QString& receiver : pSignal->m_receivers) {
                    memset(sigInfo.receivers[k], 0, sizeof(sigInfo.receivers[k]));
                    memcpy(sigInfo.receivers[k], receiver.toUtf8().data(), receiver.size() + 1);
                    k++;
                }
                sigInfo.receiversNum = k;
                msgInfo->signalsList[signalNum] = sigInfo;
                signalNum++;
            }
            msgInfo->signalsNum = signalNum;
        } else if (iter.value().inputFrames.contains(frameName)) {
            memset(msgInfo->receivers[i], 0, sizeof(msgInfo->receivers[i]));
            memcpy(msgInfo->receivers[i], iter.key().toUtf8().data(), iter.key().size() + 1);
            i++;
        }
    }
    msgInfo->receiverNum = i;
    if (!isInOneNode) {
        if (pf->FBFramesInfoMap.contains(frameName)) {
            ASAM::FIBEX::FBFrame* FbFrame = pf->FBFramesInfoMap[frameName];
            msgInfo->baseCycle = FbFrame->m_baseCycle;
            msgInfo->cycleCounter = FbFrame->m_cycleCounter;
            msgInfo->cycleRepetition = FbFrame->m_cycleRepetition;
            msgInfo->cycleTime = FbFrame->m_cycleTime;

            memset(msgInfo->name, 0, sizeof(msgInfo->name));
            memcpy(msgInfo->name, FbFrame->name().toUtf8().data(), FbFrame->name().size() + 1);
            msgInfo->slotId = FbFrame->m_slotId;
            msgInfo->isTimeTriggered = FbFrame->m_isTimeTriggered;
            memset(msgInfo->transmitter, 0, sizeof(msgInfo->transmitter));
            //memcpy(msgInfo->transmitter, iter.key().toUtf8().data(), iter.key().size() + 1);  //未定义在结点内的消息，没有tx
            quint8 signalNum = 0;
            for (auto& pSignal : FbFrame->m_signals) {
                FibexSignalInfo sigInfo;
                pSignal->getSigCurRawValue(sigInfo.defaultValue);
                memset(sigInfo.description, 0, sizeof(sigInfo.description));
                memcpy(sigInfo.description, pSignal->description().toUtf8().data(), pSignal->description().size() + 1);
                sigInfo.factor = pSignal->m_factor;
                sigInfo.offset = pSignal->m_offset;
                sigInfo.maxPhyValue = pSignal->m_maximumPhysicalValue;
                sigInfo.minPhyValue = pSignal->m_minimumPhysicalValue;
                memset(sigInfo.name, 0, sizeof(sigInfo.name));
                memcpy(sigInfo.name, pSignal->name().toUtf8().data(), pSignal->name().size() + 1);
                quint8 j = 0;
                for (QString& text : pSignal->getValueDescriptionTextAll()) {
                    memset(sigInfo.valueRange[j], 0, sizeof(sigInfo.valueRange[j]));
                    memcpy(sigInfo.valueRange[j], text.toUtf8().data(), text.size() + 1);
                    j++;
                }
                sigInfo.valueRangeNum = j;
                memset(sigInfo.transmitter, 0, sizeof(sigInfo.transmitter));
                //memcpy(sigInfo.transmitter, iter.key().toUtf8().data(), iter.key().size() + 1);
                quint8 k = 0;
                for (QString& receiver : pSignal->m_receivers) {
                    memset(sigInfo.receivers[k], 0, sizeof(sigInfo.receivers[k]));
                    memcpy(sigInfo.receivers[k], receiver.toUtf8().data(), receiver.size() + 1);
                    k++;
                }
                sigInfo.receiversNum = k;
                msgInfo->signalsList[signalNum] = sigInfo;
                signalNum++;
            }
            msgInfo->signalsNum = signalNum;
        }
    }
    return SUCCESS;
}

int GetFrSignalInfo(const char *chnName, const char *signalName, FibexSignalInfo *sigInfo)
{
    quint8 k = 0;
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    for (auto iter = pf->FBFrmsInNodeMap.cbegin(); iter != pf->FBFrmsInNodeMap.cend(); iter++) {
        for (auto pFrame : iter.value().outputFrames) {
            for (auto& pSignal : pFrame->m_signals) {
                if (pSignal->name().toStdString() == std::string(signalName)) {
                    pSignal->getSigCurRawValue(sigInfo->defaultValue);

                    memset(sigInfo->description, 0, sizeof(sigInfo->description));
                    memcpy(sigInfo->description, pSignal->description().toUtf8().data(), pSignal->description().size() + 1);
                    sigInfo->factor = pSignal->m_factor;
                    sigInfo->offset = pSignal->m_offset;
                    sigInfo->maxPhyValue = pSignal->m_maximumPhysicalValue;
                    sigInfo->minPhyValue = pSignal->m_minimumPhysicalValue;
                    memset(sigInfo->unit, 0, sizeof(sigInfo->unit));
                    memcpy(sigInfo->unit, pSignal->m_unit.toUtf8().data(), pSignal->m_unit.size() + 1);
                    memset(sigInfo->name, 0, sizeof(sigInfo->name));
                    memcpy(sigInfo->name, pSignal->name().toUtf8().data(), pSignal->name().size() + 1);
                    quint8 j = 0;
                    for (QString& text : pSignal->getValueDescriptionTextAll()) {
                        memset(sigInfo->valueRange[j], 0, sizeof(sigInfo->valueRange[j]));
                        memcpy(sigInfo->valueRange[j], text.toUtf8().data(), text.size() + 1);
                        j++;
                    }
                    sigInfo->valueRangeNum = j;
                    memset(sigInfo->transmitter, 0, sizeof(sigInfo->transmitter));
                    memcpy(sigInfo->transmitter, iter.key().toUtf8().data(), iter.key().size() + 1);

                    break;
                }
            }
        }
        for (auto& pFrame : iter.value().inputFrames) {
            for (auto& pSignal : pFrame->m_signals) {
                if (pSignal->name().toStdString() == std::string(signalName)) {
                    memset(sigInfo->receivers[k], 0, sizeof(sigInfo->receivers[k]));
                    memcpy(sigInfo->receivers[k], iter.key().toUtf8().data(), iter.key().size() + 1);
                    k++;
                }
            }
        }
    }
    sigInfo->receiversNum = k;
    return SUCCESS;
}

int getMsgIdByName(const char *chnName, const char *frameName, wizbus::MessageID &id)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    ASAM::FIBEX::FBFrame *fbFrame = pf->FBFramesInfoMap[QString(frameName)];
    if (fbFrame == nullptr) {
        return NAME_NOT_FOUND_IN_DATABASE;
    }

    id.flexrayId.slotId=fbFrame->m_slotId;
    id.flexrayId.offset=fbFrame->m_baseCycle;
    id.flexrayId.repetition=fbFrame->m_cycleRepetition;

    return SUCCESS;
}


int getFrameRawData(const char *chnName, const char *frameName, wbByteArray &data)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    ASAM::FIBEX::FBFrame *fbFrame = pf->FBFramesInfoMap[QString(frameName)];
    if(!fbFrame)
        return NAME_NOT_FOUND_IN_DATABASE;
    data=pf->generateData(fbFrame);
    return SUCCESS;
}

int SetFibexByChn(const char *chnName, PFibex pfibex)
{
    QString name(chnName);
    if(ChnFibexMap.contains(name))
        return DATABASE_ALREADY_LOADED;
    pFbFrames frame(new ChnFibex(chnName));
    frame->setFibex((ASAM::FIBEX::File*)pfibex);
    ChnFibexMap[QString(chnName)]=frame;
    return SUCCESS;
}

int mkStartSendFrameDataCmd(const char *chnName,
                          int slotid,
                          wb_uint8_t offset,
                          wb_uint8_t repetition,
                          int index,
                          wb_uint8_t option,
                          const wbByteArray &data,
                          std::vector<wbByteArray> &cmdList
                          )
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    FibexFrameKey key;
    key.m_slotId=slotid;
    key.m_baseCycle=offset;
    key.m_cycleRepetition=repetition;
    return pf->mkSendFrameCmd(key,index,option,data,cmdList);
}

int GetAllFrFrameNamesInEcu(const char *chnName, const char *ecuName, char msgsName[][FRAMENAME_LEN], int *number, bool isOutput)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    memset(msgsName, 0, FRAMENAME_LEN* *number);
    int i = 0;
    auto frmes=pf->FBFrmsInNodeMap.value(QString(ecuName));
    if(isOutput)
    {
        for (auto& FBFrame : frmes.outputFrames) {
            memcpy(msgsName[i], FBFrame->name().toUtf8().data(), FBFrame->name().size() + 1);
            i++;
        }
    }
    else
    {
        for (auto& FBFrame : frmes.inputFrames) {
            memcpy(msgsName[i], FBFrame->name().toUtf8().data(), FBFrame->name().size() + 1);
            i++;
        }
    }
    *number = i;
    return SUCCESS;
}

int LoadDbcFile(const char *chnName, const char *dbcPath)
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

int SetDbcByChn(const char *chnName, PDbc pdbc)
{
    QString name(chnName);
    if(ChnDbcMap.contains(name))
        return DATABASE_ALREADY_LOADED;
    pDbcFrames frame(new DbcFrames(chnName));
    frame->setDbc(static_cast<Vector::DBC::DbcFile*>(pdbc));
    ChnDbcMap[QString(chnName)]=frame;
    return SUCCESS;
}

int UnloadDbcFile(const char *chnName)
{
    ChnDbcMap.remove(QString(chnName));
    return SUCCESS;
}

int GetDbcByChn(const char *chnName, PDbc *pdbc)
{
    if(!pdbc)
        return ERR_FUNCTION_WRONG_PARAMIT;
    if(!ChnDbcMap.contains(chnName))
    {
        *pdbc=nullptr;
        return DATABASE_NOT_LOADED;
    }
    *pdbc= ChnDbcMap[chnName]->getDbc();
    return SUCCESS;
}


int GetDbcEcuList(const char *chnName, char *ecuName, wb_uint16_t length)
{
    QString name(chnName);
    if(!ChnDbcMap.contains(name))
        return DATABASE_NOT_LOADED;
    auto file =ChnDbcMap[name]->getDbc() ;
    if(file->filename().isEmpty())
        return OPEN_DATABASE_FILE_FAIL;
    auto list=file->network()->nodes.keys();
    QString ecustr=list.join(",");
    if(length<ecustr.size()+1)
        return ERR_NO_ENOUGH_SPACE;
    strncpy(ecuName,ecustr.toLatin1().data(),length);
    return SUCCESS;
}


int ChangeCanSignalRawValue(const char *chnName, const char *frameName, const char *signalName, wb_int64_t rawValue)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->setSigRawValue(frameName,signalName,rawValue);
}

int ChangeCanSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double phyNalue)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->setSigPhyValue(frameName,signalName,phyNalue);
}

int GetCanSignalRawValue(const char *chnName, const char *frameName, const char *signalName, wb_uint64_t *rawValue)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->getSignalRawValue(frameName,signalName,*rawValue);
}


int GetCanSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double *phyValue)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->getSignalPhyValue(frameName,signalName,*phyValue);
}


int CalcCanSignalPhyValueFromRaw(const char *chnName, const char *frameName, const char *signalName, const uint8_t *rawData, const uint16_t rawDataLen, double *phyValue)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->calSignalPhyValue(frameName,signalName,rawData,rawDataLen,*phyValue);
}

int GetAllCanFrameNames(const char *chnName, char msgsName[][120], int *number)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    auto file =ChnDbcMap[chnName]->getDbc() ;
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

int GetAllCanFrameNamesInEcu(const char *chnName, const char *ecuName, char msgsName[][120], int *number)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    auto file =ChnDbcMap[chnName]->getDbc() ;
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

int GetAllCanSignalNames(const char *chnName, char signalNames[][120], int *number)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    auto file =ChnDbcMap[chnName]->getDbc() ;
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

int GetCanSignalsInFrame(const char *chnName, const char *frameName, char signalNames[][120], int *length)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    auto file =ChnDbcMap[chnName]->getDbc() ;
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

int getCanChnCalcIdFunc(const char *chnName, std::function<void (int, wizbus::MessageID &, std::string &)> &func)
{
    QString name(chnName);
    if(!ChnDbcMap.contains(name))
        return DATABASE_NOT_LOADED;
    func= ChnDbcMap[name]->getCalcIdFunc();
    return SUCCESS;
}

int MakeCanMsgByName(const char *chnName, const char *frameName,wizbus::MessageID &id, wbByteArray& data)
{
    QString name(chnName);
    if(!ChnDbcMap.contains(name))
        return DATABASE_NOT_LOADED;
    return  ChnDbcMap[name]->generateData(frameName,id.canId,data);
}




int LoadLdfFile(const char *chnName, const char *ldfPath)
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

int UnloadLdfFile(const char *chnName)
{
    ChnLdfMap.remove(QString(chnName));
    return SUCCESS;
}

int GetLdfEcuList(const char *chnName, char *ecuName, wb_uint16_t length)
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

int SetLdfHandle(const char *chnName, PLdf handle)
{
    QString name(chnName);
    if(ChnLdfMap.contains(name))
        return DATABASE_ALREADY_LOADED;
    pLdfFrames frame(new LdfFrames(chnName));
    frame->setLdf(static_cast<ASAM::LDF::File*>(handle));
    ChnLdfMap[QString(chnName)]=frame;
    return SUCCESS;
}

int GetLdfHandle(const char *chnName, PLdf *handle)
{
    if(!handle)
        return ERR_FUNCTION_WRONG_PARAMIT;
    if(!ChnLdfMap.contains(chnName))
    {
        *handle=nullptr;
        return DATABASE_NOT_LOADED;
    }
    *handle= ChnLdfMap[chnName]->getLdf();
    return SUCCESS;
}

int ChangeLinSignalRawValue(const char *chnName, const char *frameName, const char *signalName, wb_int64_t rawValue)
{
    auto pf=ChnLdfMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->setSigRawValue(frameName,signalName,rawValue);
}

int ChangeLinSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double phyNalue)
{
    auto pf=ChnLdfMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->setSigPhyValue(frameName,signalName,phyNalue);
}

int GetLinSignalRawValue(const char *chnName, const char *frameName, const char *signalName, wb_uint64_t *rawValue)
{
    auto pf=ChnLdfMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->getSignalRawValue(frameName,signalName,*rawValue);
}

int GetLinSignalPhyValue(const char *chnName, const char *frameName, const char *signalName, double *phyValue)
{
    auto pf=ChnLdfMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->getSignalPhyValue(frameName,signalName,*phyValue);
}

int GetLinSignalPhyValueFromRaw(const char *chnName, const char *frameName, const char *signalName,
                                const uint8_t *rawData, uint16_t dataLen, double *phyValue)
{
    auto pf=ChnLdfMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    int ret= pf->calSignalPhyValue(frameName,signalName,rawData,dataLen,*phyValue);
    return ret;
}

int GetAllLinFrameNames(const char *chnName, char msgsName[][120], int *number)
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

int GetAllLinFrameNamesInEcu(const char *chnName, const char *ecuName, char msgsName[][120], int *number)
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

int GetAllLinSignalNames(const char *chnName, char signalNames[][120], int *number)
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

int GetLinSignalsInFrame(const char *chnName, const char *frameName, char signalNames[][120], int *length)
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

int getLinChnCalcIdFunc(const char *chnName, std::function<void (int, wizbus::MessageID &, std::string &)> &func)
{
    QString name(chnName);
    if(!ChnLdfMap.contains(name))
        return DATABASE_NOT_LOADED;
    func= ChnLdfMap[name]->getCalcIdFunc();
    return SUCCESS;
}

int MakeLinMsgByName(const char *chnName, const char *frameName, wizbus::MessageID &id, wbByteArray &data)
{
    QString name(chnName);
    if(!ChnLdfMap.contains(name))
        return DATABASE_NOT_LOADED;
    return  ChnLdfMap[name]->generateData(frameName,id.canId,data);
}

int CalcFrSignalPhyValueFromRaw(const char *chnName, const char *frameName, const char *signalName, const uint8_t *rawData, const uint16_t rawDataLen, double *phyValue)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->calSignalPhyValue(frameName,signalName,rawData,rawDataLen,*phyValue);
}

int SetCanSignalPhyValueToFrameRaw(const char *chnName, uint8_t *rawData, wb_uint16_t dataLen, const char *frameName, const char *signalName, double phyValue)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->setSigPhyValueToFrameRaw(frameName,signalName,phyValue,rawData,dataLen);
}

int SetCanSignalRawValueToFrameRaw(const char *chnName, uint8_t *rawData, wb_uint16_t dataLen, const char *frameName, const char *signalName, wb_uint64_t phyValue)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->setSigRawValueToFrameRaw(frameName,signalName,phyValue,rawData,dataLen);
}

int SetFrSignalPhyValueToFrameRaw(const char *chnName, uint8_t *rawData, wb_uint16_t dataLen, const char *frameName, const char *signalName, double phyValue)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->setSigPhyValueToFrameRaw(frameName,signalName,phyValue,rawData,dataLen);
}

int SetFrSignalRawValueToFrameRaw(const char *chnName, uint8_t *rawData, wb_uint16_t dataLen, const char *frameName, const char *signalName, wb_uint64_t rawValue)
{
    auto pf=ChnFibexMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->setSigRawValueToFrameRaw(frameName,signalName,rawValue,rawData,dataLen);
}

int SetLinSignalPhyValueToFrameRaw(const char *chnName, uint8_t *rawData, wb_uint16_t dataLen, const char *frameName, const char *signalName, double phyValue)
{
    auto pf=ChnLdfMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    int ret= pf->setSigPhyValueToFrameRaw(frameName,signalName,phyValue,rawData,dataLen);
    return ret;
}

int SetLinSignalRawValueToFrameRaw(const char *chnName, uint8_t *rawData, wb_uint16_t dataLen, const char *frameName, const char *signalName, wb_uint64_t rawValue)
{
    auto pf=ChnLdfMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    int ret= pf->setSigRawValueToFrameRaw(frameName,signalName,rawValue,rawData,dataLen);
    return ret;
}



int setCalcE2eOption(const char *chnName, const char *frameName, const CanE2EOption *option)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->setFrameE2eOption(QString(frameName),option);
}

int calCanE2eData(const char *chnName, const char *frameName, wb_uint8_t *data, wb_uint32_t dataLen, int rollingCounter)
{
    auto pf=ChnDbcMap.value(QString(chnName));
    if(!pf)
        return DATABASE_NOT_LOADED;
    return pf->calcFrameE2eData(QString(frameName),rollingCounter,data,dataLen);
}
