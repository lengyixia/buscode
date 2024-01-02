#include "wizbusfrfibex.h"

#include <QTextStream>
#include <QDomDocument>
#include <QtXml>
#include "utils.h"
#include <QPair>
typedef QSharedPointer<ASAM::FIBEX::File> pFile;
typedef QSharedPointer<FBFrames> pFbFrames;
typedef QPair<pFile,pFbFrames> fPair;
QMap<QString,fPair> ChnFibex;

int wbGetFibexEcuList(const char *chnName, char *ecuname, wb_uint16_t length)
{
    QString name(chnName);
    if(!ChnFibex.contains(name))
        return -2;
    pFile &file =ChnFibex[name].first ;
    if(file->filename().isEmpty())
        return -1;
    auto channel=file->fibex()->getChannelByName();
    if(!channel)
        return -2;
    QStringList list;
    for(auto ecu:channel->m_ecus)
    {
        list<<ecu->name();
    }
    QString ecustr=list.join(",");
    if(length<ecustr.size()+1)
        return -3;
    strcpy(ecuname,ecustr.toLatin1().data());
    return 0;
}

int wbExportControllerOptiontToFile(const char *chnName, const char *ecuname, const char *filePath)
{
    QString name(chnName);
    if(!ChnFibex.contains(name))
        return -2;
    pFile &file =ChnFibex[name].first ;
    if(file->fibex()==nullptr)
        return -1;
    auto cluster=file->fibex()->getFirstCluster();
    if(!cluster||!cluster->m_frCluster)
        return -2;

    auto channel=file->fibex()->getChannelByName();
    QMap<QString,ASAM::FIBEX::FBEcu *> ecuNameList;
    for(auto ecu:channel->m_ecus)
    {
        ecuNameList.insert(ecu->name(),ecu);
    }
    QString NodeName(ecuname);
    if(!ecuNameList.contains(NodeName))
        return -3;

    QString path(filePath);
    if(!path.endsWith(".xml"))
        path+=".xml";

    QFile xmlfile(path);
    if(!xmlfile.open(QIODevice::WriteOnly | QIODevice::Truncate))
    {
        return -4;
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

    auto ecu=ecuNameList.value(QString(ecuname));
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

    return 0;
}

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
    char action = 0x03;

    if(toSlave)
    {
        raw.emplace_back(0xe4);
        raw.emplace_back(0xee);
    }

    raw.emplace_back(action);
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

int wbSetFrControllerOption(const char *portname, const char *ecuname, wb_uint8_t toSlave)
{
    QString name(portname);
    if(!ChnFibex.contains(name))
        return -2;
    pFile &file=ChnFibex[name].first;
    if(file->filename().isEmpty())
        return -1;
    auto cluster=file->fibex()->getFirstCluster();
    if(!cluster||!cluster->m_frCluster)
        return -2;
    auto frCluster=cluster->m_frCluster;

    std::vector<uint8_t> cmd;
    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gColdstartAttempts,frCluster->m_coldStartAttempts,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdActionPointOffset,frCluster->m_actionPointOffset,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdCASRxLowMax,frCluster->m_casRxLowMax,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdDynamicSlotIdlePhase,frCluster->m_dynamicSlotIdlePhase,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdMinislot,frCluster->m_miniSlot,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdMinislotActionPointOffset,frCluster->m_minislotActionPointOffset,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdStaticSlot,frCluster->m_staticSlot,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdSymbolWindow,frCluster->m_symbolWindow,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdTSSTransmitter,frCluster->m_TSSTransmitter,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdWakeupSymbolRxIdle,frCluster->m_wakeUp?frCluster->m_wakeUp->m_wakeUpSymbolRxIdle:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdWakeupSymbolRxLow,frCluster->m_wakeUp?frCluster->m_wakeUp->m_wakeUpSymbolRxLow:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdWakeupSymbolRxWindow,frCluster->m_wakeUp?frCluster->m_wakeUp->m_wakeUpSymbolRxWindow:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    uint64_t tt=frCluster->m_wakeUp?(frCluster->m_wakeUp->m_wakeUpSymbolTxIdle?(*frCluster->m_wakeUp->m_wakeUpSymbolTxIdle):0):0;
    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdWakeupSymbolTxIdle,tt,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    tt=frCluster->m_wakeUp?(frCluster->m_wakeUp->m_wakeUpSymbolTxLow?(*frCluster->m_wakeUp->m_wakeUpSymbolTxLow):0):0;
    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gdWakeupSymbolTxLow,tt,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gListenNoise,frCluster->m_listenNoise,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gMacroPerCycle,frCluster->m_macroPerCycle,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gMaxWithoutClockCorrectionFatal,frCluster->m_maxWithoutClockCorrectionFatal,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gMaxWithoutClockCorrectionPassive,frCluster->m_maxWithoutClockCorrectionPassive,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gNumberOfMinislots,frCluster->m_numberOfMinislots,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gNumberOfStaticSlots,frCluster->m_numberOfStaticSlots,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gOffsetCorrectionStart,frCluster->m_offsetCorrectionStart,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gPayloadLengthStatic,frCluster->m_payloadLengthStatic,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gSyncNodeMax,frCluster->m_syncNodeMax,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcCluster,eFrCp_gNetworkManagementVectorLength,frCluster->m_networkManagementVectorLength,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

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
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pAllowPassiveToActive,controller?controller->m_allowPassiveToActive:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pdAcceptedStartupRange,controller?controller->m_acceptedStartupRange:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pClusterDriftDamping,controller?controller->m_clusterDriftDamping:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pDecodingCorrection,controller?controller->m_decodingCorrection:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pDelayCompensation_A,controller?controller->m_delayCompensationA:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pDelayCompensation_B,controller?controller->m_delayCompensationB:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pdListenTimeout,controller?controller->m_listenTimeout:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pExternOffsetCorrection,controller?controller->m_externOffsetCorrection:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pExternRateCorrection,controller?controller->m_externRateCorrection:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pKeySlotId,controller?controller->m_keySlotUsage.m_keySlotId:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pKeySlotUsedForStartup,controller?(controller->m_keySlotUsage.m_keySlotUsage==ASAM::FIBEX::FibexTypes::FRKeySlotUsageSt::STARTUP_SYNC?1:0):0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    tt=controller?(controller->m_keySlotUsage.m_keySlotUsage != ASAM::FIBEX::FibexTypes::FRKeySlotUsageSt::NONE?1:0):0;
    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pKeySlotUsedForSync,tt,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pLatestTx,controller?controller->m_latestTx:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pMacroInitialOffset_A,controller?controller->m_macroInitialOffsetA:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pMacroInitialOffset_B,controller?controller->m_macroInitialOffsetB:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pMicroInitialOffset_A,controller?controller->m_microInitialOffsetA:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pMicroInitialOffset_B,controller?controller->m_microInitialOffsetB:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pMicroPerCycle,controller?controller->m_microPerCycle:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pOffsetCorrectionOut,controller?controller->m_offsetCorrectionOut:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pRateCorrectionOut,controller?controller->m_rateCorrectionOut:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pSingleSlotEnabled,controller?controller->m_singleSlotEnabled:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    if(ecu->m_fxEcu->m_connectors.isEmpty())
        return -6;
    ASAM::FIBEX::FRConnectorType *frConnector=ecu->m_fxEcu->m_connectors.constBegin().value();

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pWakeupChannel,frConnector?frConnector->m_wakeUpChannel:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pWakeupPattern,controller?controller->m_wakeUpPattern:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    cmd=buildFlexRayCmdSetParam(eFrPcNode,eFrNp_pPayloadLengthDynMax,controller?controller->m_maxDynamicPayloadLength:0,toSlave);
    wbSendSetFrOptionCmd(portname,cmd.data(),cmd.size());

    return 0;
}

int wbOpenFibexFile(const char *chnName, const char *fibexPath)
{
    ASAM::FIBEX::File *file = new ASAM::FIBEX::File;
    file->lockFibex();
    bool res = file->load(fibexPath,"");
    file->unlockFibex();
    if (!res) {
        delete file;
        return -1;
    }
    FBFrames* frame=new FBFrames;
    for (auto& node : file->fibex()->m_ecus) {
        for (auto& pFrame : node->m_inputFrames) {
            frame->FBFrmsInNodeMap[node->name()].inputFrames.insert(pFrame->name(), pFrame);
        }
        for (auto& pFrame : node->m_outputFrames) {
            frame->FBFrmsInNodeMap[node->name()].outputFrames.insert(pFrame->name(), pFrame);
        }
    }
    for (auto& pFrame : file->fibex()->m_frames) {
        frame->FBFramesInfoMap.insert(pFrame->name(), pFrame);
    }
    ChnFibex[QString(chnName)]=qMakePair(pFile(file),pFbFrames(frame));
    return 0;
}

int wbCloseFibexFile(const char *chnName)
{
    ChnFibex.remove(QString(chnName)) ;
    return 0;
}

int wdChangeFrFignalRawValue(const char *chnName, const char *frame_name, const char *signal_name, wb_uint64_t raw_value)
{
    SPDLOG_DEBUG("LOG ********change raw value {}  {} {}", std::string(frame_name), std::string(signal_name), raw_value);
    xl_msg_fr *frMsg = getFrameByName(device, QString(frame_name));
    if (frMsg == nullptr) {
        SPDLOG_DEBUG("LOG can not get fr msg");
        return -1;
    }
    ASAM::FIBEX::FBFrame *fbFrame = FBFrames::FBFramesInfoMap[QString(frMsg->name)];
    ASAM::FIBEX::FBSignal *pSignal;
    pSignal = getSignalFromFrame(fbFrame, signal_name);
    if (pSignal == nullptr) {
        SPDLOG_DEBUG("LOG can not get fr signal in the frame");
        return -1;
    }
    double rawValue = static_cast<double>(raw_value);
    if (rawValue < pSignal->minimumRawValue() || rawValue > pSignal->maximumRawValue())
        return -1;
    pSignal->m_rawValue = rawValue;
    pSignal->m_phyValue = pSignal->rawToPhysicalValue(pSignal->m_rawValue);
    pSignal->encode(frMsg->data, rawValue);
    pSignal->setFrameUpdateBit(reinterpret_cast<char*>(frMsg->data));

    return 0;
}

int wdChangeFrFignalSignedRawValue(const char *chnName, const char *frame_name, const char *signal_name, wb_int64_t raw_value)
{
    SPDLOG_DEBUG("LOG ********change raw value {}  {} {}", std::string(frame_name), std::string(signal_name), raw_value);
    xl_msg_fr *frMsg = getFrameByName(device, QString(frame_name));
    if (frMsg == nullptr) {
        SPDLOG_DEBUG("LOG can not get fr msg");
        return -1;
    }
    ASAM::FIBEX::FBFrame *fbFrame = FBFrames::FBFramesInfoMap[QString(frMsg->name)];
    ASAM::FIBEX::FBSignal *pSignal;
    pSignal = getSignalFromFrame(fbFrame, signal_name);
    if (pSignal == nullptr) {
        SPDLOG_DEBUG("LOG can not get fr signal in the frame");
        return -1;
    }
    double rawValue = static_cast<double>(raw_value);
    if (rawValue < pSignal->minimumRawValue() || rawValue > pSignal->maximumRawValue())
        return -1;
    pSignal->m_rawValue = rawValue;
    pSignal->m_phyValue = pSignal->rawToPhysicalValue(pSignal->m_rawValue);
    pSignal->encode(frMsg->data, rawValue);
    pSignal->setFrameUpdateBit(reinterpret_cast<char*>(frMsg->data));
    SPDLOG_DEBUG("LOG ********change raw value success: {} :{}", std::string(frMsg->name), pSignal->m_rawValue);
    return 0;
}
