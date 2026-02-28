#include "autosararxmlhandle.h"
#include <iostream>
#include <cmath>
#include "Utility.h"
#include "public_functions.h"
#include <sstream>
#include <iomanip>  // 包含此头文件以使用 std::setprecision
#include <limits>
#include "autosararxmllib.h"
#include "Debus_Types.h"

using namespace DeBusDevice;
int getDecimalPlace(double factor)
{
    // 将 double 转换为字符串
    std::ostringstream out;
    out << std::setprecision(16) << factor; // 设定精度为16位
    std::string factorStr = out.str();

    // 找到小数点的位置
    size_t decimalPos = factorStr.find('.');
    if (decimalPos == std::string::npos) {
        // 如果没有小数点，返回 0
        return 0;
    }

    // 计算小数点后面的位数
    size_t decimalPlaces = factorStr.length() - decimalPos - 1;

    // 去掉末尾的零
    while (factorStr.back() == '0') {
        factorStr.pop_back();
        decimalPlaces--;
    }

    return decimalPlaces;
}

AutosarArxmlHandle::AutosarArxmlHandle()
{

}

int AutosarArxmlHandle::parse(const std::string& path)
{
    p_autosarArxmlParser.reset(new AutosarArxmlLib);
    auto ret= p_autosarArxmlParser->parse(path);
    analysisCanModule();
    analysisLinModule();
    analysisFrModule();
    return ret;
}

std::unordered_map<std::string, AutosarEcuPtr> &AutosarArxmlHandle::getEcuCanMap()
{
    return m_ecuCanMap;
}

std::unordered_map<std::string, AutosarEcuPtr> &AutosarArxmlHandle::getEcuLinMap()
{
    return m_ecuLinMap;
}

std::unordered_map<std::string, AutosarEcuPtr> &AutosarArxmlHandle::getEcuFlexrayMap()
{
    return m_ecuFlexrayMap;
}

std::unordered_map<uint32_t, AutosarFramePtr> &AutosarArxmlHandle::getAllCanFrames()
{
    return m_canFrameMap;
}

std::unordered_map<uint32_t, AutosarFramePtr> &AutosarArxmlHandle::getAllLinFrames()
{
    return m_linFrameMap;
}

std::unordered_map<std::string, AutosarFramePtr> &AutosarArxmlHandle::getAllFlexrayFrames()
{
    return m_flexraynameFrameMap;
}

std::unordered_map<std::string, AutosarSignalGroupPtr> AutosarArxmlHandle::getAllFlexraySignalGroups()
{
    std::unordered_map<std::string, AutosarSignalGroupPtr> result;
    for(const auto &flexrayFrameMp:m_flexraynameFrameMap)
    {
        auto flexrayFrame=flexrayFrameMp.second;
        if(!flexrayFrame)
            continue;
        if(flexrayFrame->hasSignalGroup())
        {
            for(const auto &pdu:flexrayFrame->containPdus)
            {
                for(const auto &signalGroup:pdu->containSignalGroups)
                {
                    result.insert({signalGroup->name,signalGroup});
                }
            }
        }
    }
    return result;
}

AutosarFramePtr AutosarArxmlHandle::getCanFrameById(uint32_t id)
{
    if(m_canFrameMap.find(id)!=m_canFrameMap.end())
        return m_canFrameMap[id];
    return nullptr;
}

std::vector<uint32_t> AutosarArxmlHandle::getIdByDbNodeName(const std::string &nodeName)
{
    std::vector<uint32_t> result;
    if(m_ecuCanMap.find(nodeName)!=m_ecuCanMap.end())
    {
        auto ecu=m_ecuCanMap[nodeName];
        for(const auto &frame:ecu->txFrames)
            result.push_back(frame->identifier);
    }
    return result;
}

std::vector<uint32_t> AutosarArxmlHandle::getLinIdByDbNodeName(const std::string &nodeName)
{
    std::vector<uint32_t> result;
    if(m_ecuLinMap.find(nodeName)!=m_ecuLinMap.end())
    {
        auto ecu=m_ecuLinMap[nodeName];
        for(const auto &frame:ecu->txFrames)
            result.push_back(frame->identifier);
    }
    return result;
}

AutosarFramePtr AutosarArxmlHandle::getFbFrame(uint32_t slotId, uint16_t baseCycle, uint16_t cycleRepetition)
{
    MessageID messageId;
    messageId.flexrayId.slotId=slotId;
    messageId.flexrayId.offset=baseCycle;
    messageId.flexrayId.repetition=cycleRepetition;
    if(m_flexrayIdFrameMap.find(messageId.msgid)!=m_flexrayIdFrameMap.end())
        return m_flexrayIdFrameMap[messageId.msgid];
    return nullptr;
}

AutosarFramePtr AutosarArxmlHandle::getFbFrame(int slotId, quint8 cycle)
{
    for(const auto &frame:m_flexrayIdFrameMap)
    {
        if(frame.second->slotId!=slotId)
            continue;
        if((cycle-frame.second->offset)%frame.second->repetation==0)
        {
            return frame.second;
        }
    }
    return nullptr;
}

AutosarFramePtr AutosarArxmlHandle::getFbFrame(const std::string &name)
{
    auto iter=m_flexraynameFrameMap.find(name);
    if(iter==m_flexraynameFrameMap.end())
        return nullptr;
    return iter->second;
}

AutosarFramePtr AutosarArxmlHandle::getCanFrame(const std::string &name)
{
    auto iter=m_canFrameMapByName.find(name);
    if(iter==m_canFrameMapByName.end())
        return nullptr;
    return iter->second;
}

AutosarEcuPtr AutosarArxmlHandle::getFlexrayNodeByName(const std::string &node)
{
    if(m_ecuFlexrayMap.find(node)!=m_ecuFlexrayMap.end())
    {
        return m_ecuFlexrayMap[node];
    }
    return nullptr;
}

AutosarSignalPtr AutosarArxmlHandle::getCanSignalByName(const std::string &name)
{
    for(const auto &frame:m_canFrameMap)
    {
        if(!frame.second)
            continue;
        for(const auto &pdu:frame.second->containPdus)
        {
            for(const auto &signal:pdu->containSignals)
            {
                if(signal->name==name)
                    return signal;
            }
        }
    }
    return nullptr;
}

AutosarSignalPtr AutosarArxmlHandle::getLinSignalByName(const std::string &name)
{
    for(const auto &frame:m_linFrameMap)
    {
        if(!frame.second)
            continue;
        for(const auto &pdu:frame.second->containPdus)
        {
            for(const auto &signal:pdu->containSignals)
            {
                if(signal->name==name)
                    return signal;
            }
        }
    }
    return nullptr;
}

AutosarSignalPtr AutosarArxmlHandle::getFlexraySignalByName(const std::string &name)
{
    for(const auto &frame:m_flexraynameFrameMap)
    {
        if(!frame.second)
            continue;
        for(const auto &pdu:frame.second->containPdus)
        {
            for(const auto &signal:pdu->containSignals)
            {
                if(signal->name==name)
                    return signal;
            }
        }
    }
    return nullptr;
}

std::pair<AutosarSignalPtr, AutosarFramePtr> AutosarArxmlHandle::findFlexraySignalAndFrameByName(const std::string &name)
{
    std::pair<AutosarSignalPtr, AutosarFramePtr> result={nullptr,nullptr};
    for(const auto &frame:m_flexraynameFrameMap)
    {
        for(const auto &pdu:frame.second->containPdus)
        {
            for(const auto &signal:pdu->containSignals)
            {
                if(signal->name==name)
                    result=std::make_pair(signal,frame.second);
            }
        }
    }
    return result;
}

std::vector<Autosar::FlexrayClusterPtr> AutosarArxmlHandle::getAllFlexrayClusters()
{
    std::vector<Autosar::FlexrayClusterPtr> result;
    if(!p_autosarArxmlParser)
        return result;
    return p_autosarArxmlParser->getFlexrayCluster();
}

Autosar::FlexrayClusterPtr AutosarArxmlHandle::getFirstFlexrayCluster()
{
    if(!p_autosarArxmlParser||!p_autosarArxmlParser->getFlexrayCluster().size())
        return nullptr;
    return p_autosarArxmlParser->getFlexrayCluster()[0];
}

void AutosarArxmlHandle::dealSignalsContainUB()
{
    for(auto& flexrayFrame:m_flexraynameFrameMap)
    {
        for(auto& pdu:flexrayFrame.second->containPdus)
        {
            for(auto signal:pdu->containSignals)
            {
                if(signal->hasUB)
                    signal->setStartBitByPosition(signal->ubPosition);
            }
        }
    }
}

void AutosarArxmlHandle::analysisCanModule()
{
    auto canClusters=p_autosarArxmlParser->getCanCluster();
    for(auto& canCluster:canClusters)
    {
        auto physicalChannels=canCluster->physicalChannels;
        for(auto& physicalChannel:physicalChannels)
        {
            auto frameTriggerings=physicalChannel->frameTriggerings;
            for(auto& frameTriggering:frameTriggerings)
            {
                if(!frameTriggering)
                    continue;
                auto framePorts=frameTriggering->framePort;
                for(auto& framePort:framePorts)
                {
                    AutosarFramePtr frame=std::make_shared<AutosarFrame>();
                    frame->isTransmit=framePort->direction=="OUT"?true:false;
                    if(frameTriggering->frame)
                    {
                        frame->length=frameTriggering->frame->frameLength;
                        frame->name=frameTriggering->frame->shortName;
                        frame->offset=frameTriggering->frame->offset;
                        frame->period=frameTriggering->frame->period;
                        auto pdus=frameTriggering->frame->pduToFrameMappings;
                        for(const auto &pdu:pdus)
                        {
                            AutosarPduPtr pduPtr=std::make_shared<AutosarPdu>();
                            if (pdu->isignalIpduPtr)
                                pduPtr->e2ePtr = pdu->isignalIpduPtr->e2ePtr;
                            frame->containPdus.push_back(pduPtr);
                            pduPtr->startPosition=pdu->startPosition;
                            pduPtr->packingByteOrder=pdu->packingByteOrder;
                            pduPtr->updateBitPosition=pdu->updateBitPosition;
                            if(pdu->isignalIpduPtr)
                            {
                                pduPtr->length=pdu->isignalIpduPtr->length;
                                auto containedSignals=pdu->isignalIpduPtr->isignalIpduMappings;
                                for(const auto &signal:containedSignals)
                                {
                                    if(signal->isignal)
                                    {
                                        AutosarSignalPtr signalPtr=std::make_shared<AutosarSignal>();
                                        auto obtainedSignal=signal->isignal;
                                        signalPtr->bitSize=obtainedSignal->length;
                                        signalPtr->baseType=obtainedSignal->baseType;
                                        if(obtainedSignal->compuMethod)
                                        {
                                            signalPtr->compuMethod=obtainedSignal->compuMethod;
                                            signalPtr->initPhysicalValue();
                                        }
                                        else
                                        {
                                            if(obtainedSignal->systemSignal)
                                            {
                                                signalPtr->compuMethod=obtainedSignal->systemSignal->compuMethod;
                                            }
                                        }
                                        signalPtr->startPosition=signal->startPosition;
                                        signalPtr->packingByteOrder=signal->packingByteOrder;
                                        signalPtr->initRawValue.intRaw=obtainedSignal->initValue;
                                        signalPtr->name=obtainedSignal->shortName;
                                        signalPtr->belongPdu=pduPtr;
                                        pduPtr->containSignals.push_back(signalPtr);
                                    }
                                    if(signal->isignalGroup)
                                    {
                                        AutosarSignalGroupPtr signalGroupPtr=std::make_shared<AutosarSignalGroup>();
                                        auto obtainedSignalGroup=signal->isignalGroup;
                                        signalGroupPtr->name=obtainedSignalGroup->shortName;
                                        auto containSignals=obtainedSignalGroup->isignals;
                                        for(const auto &obtainSignal:containSignals)
                                        {
                                            AutosarSignalPtr signalPtr=std::make_shared<AutosarSignal>();
                                            signalGroupPtr->containSignals.push_back(signalPtr);
                                            if(obtainSignal->isignal)
                                            {
                                                signalPtr->bitSize=obtainSignal->isignal->length;
                                                signalPtr->name=obtainSignal->isignal->shortName;
                                                signalPtr->baseType=obtainSignal->isignal->baseType;
                                                signalPtr->initRawValue.intRaw=obtainSignal->isignal->initValue;
                                                signalPtr->compuMethod=obtainSignal->isignal->compuMethod;
                                                signalPtr->startPosition=obtainSignal->startPosition;
                                                signalPtr->packingByteOrder=obtainSignal->packingByteOrder;
                                                signalPtr->belongPdu=pduPtr;
                                                signalPtr->belongFrame = frame;
                                            }
                                        }
                                        pduPtr->containSignalGroups.push_back(signalGroupPtr);
                                    }
                                }
                            }
                            std::sort(pduPtr->containSignals.begin(), pduPtr->containSignals.end(),
                                      [](const AutosarSignalPtr& a, const AutosarSignalPtr& b) {
                                          return a->name < b->name;
                                      });
                        }
                        std::sort(frame->containPdus.begin(), frame->containPdus.end(),
                                  [](const AutosarPduPtr& a, const AutosarPduPtr& b) {
                                      return a->startPosition < b->startPosition;
                                  });
                    }
                    frame->identifier=frameTriggering->identifier;
                    m_canFrameMap.insert({frame->identifier,frame});
                    auto ecuName=framePort->belongEcu;
                    if(m_ecuCanMap.find(ecuName)!=m_ecuCanMap.end())
                    {
                        auto ecuInstance=m_ecuCanMap[ecuName];
                        if(frame->isTransmit)
                        {
                            ecuInstance->txFrames.push_back(frame);
                        }
                        else
                        {
                            ecuInstance->rxFrames.push_back(frame);
                        }
                    }
                    else
                    {
                        AutosarEcuPtr ecu=std::make_shared<AutosarEcu>();
                        ecu->ecuName=ecuName;
                        if(frame->isTransmit)
                        {
                            ecu->txFrames.push_back(frame);
                        }
                        else
                        {
                            ecu->rxFrames.push_back(frame);
                        }
                        m_ecuCanMap.insert({ecu->ecuName,ecu});
                    }
                }
            }
        }
    }
}

void AutosarArxmlHandle::analysisLinModule()
{
    auto linClusters=p_autosarArxmlParser->getLinCluster();
    for(const auto &linCluster:linClusters)
    {
        auto physicalChannels=linCluster->physicalChannels;
        for(const auto &physicalChannel:physicalChannels)
        {
            auto frameTriggerings=physicalChannel->frameTriggerings;
            for(const auto &frameTriggering:frameTriggerings)
            {
                // framePort定义了消息方向，一个FrameTriggering可能有多个FramePort
                auto framePorts=frameTriggering->framePort;
                for(const auto &framePort:framePorts)
                {
                    AutosarFramePtr framePtr=std::make_shared<AutosarFrame>();
                    if(!frameTriggering->frame)
                        continue;
                    framePtr->name=frameTriggering->frame->shortName;
                    framePtr->length=frameTriggering->frame->frameLength;
                    framePtr->offset=frameTriggering->frame->offset;
                    framePtr->identifier=frameTriggering->indentifier;
                    framePtr->isTransmit=framePort->direction=="OUT"?true:false;
                    auto pdus=frameTriggering->frame->pduToFrameMappings;
                    for(const auto &pdu:pdus)
                    {
                        AutosarPduPtr pduPtr=std::make_shared<AutosarPdu>();
                        pduPtr->packingByteOrder=pdu->packingByteOrder;
                        pduPtr->startPosition=pdu->startPosition;
                        pduPtr->updateBitPosition=pdu->updateBitPosition;
                        if(pdu->isignalIpduPtr)
                        {
                            pduPtr->length=pdu->isignalIpduPtr->length;
                            auto containedSignals=pdu->isignalIpduPtr->isignalIpduMappings;
                            for(const auto &signal:containedSignals)
                            {
                                AutosarSignalPtr signalPtr=std::make_shared<AutosarSignal>();
                                if(!signal->isignal)
                                    continue;
                                signalPtr->name=signal->isignal->shortName;
                                signalPtr->bitSize=signal->isignal->length;
                                signalPtr->baseType=signal->isignal->baseType;
                                signalPtr->initRawValue.intRaw=signal->isignal->initValue;
                                if(signal->isignal->systemSignal&&signal->isignal->systemSignal->compuMethod)
                                {
                                    signalPtr->compuMethod=signal->isignal->systemSignal->compuMethod;
                                }
                                if(signal->isignal->compuMethod)
                                {
                                    signalPtr->compuMethod=signal->isignal->compuMethod;
                                }
                                signalPtr->startPosition=signal->startPosition;
                                signalPtr->packingByteOrder=signal->packingByteOrder;
                                signalPtr->initPhysicalValue();
                                signalPtr->belongPdu=pduPtr;
                                pduPtr->containSignals.push_back(signalPtr);
                            }
                            std::sort(pduPtr->containSignals.begin(), pduPtr->containSignals.end(),
                                      [](const AutosarSignalPtr& a, const AutosarSignalPtr& b) {
                                          return a->name < b->name;
                                      });
                        }
                        else if(pdu->pdu)
                        {
                            pduPtr->length=pdu->pdu->bitlen;
                        }
                        else
                            continue;

                        framePtr->containPdus.push_back(pduPtr);
                    }
                    std::sort(framePtr->containPdus.begin(), framePtr->containPdus.end(),
                              [](const AutosarPduPtr& a, const AutosarPduPtr& b) {
                                  return a->startPosition < b->startPosition;
                              });
                    auto ecuName=framePort->belongEcu;
                    if(m_ecuLinMap.find(ecuName)!=m_ecuLinMap.end())
                    {
                        auto ecuInstance=m_ecuLinMap[ecuName];
                        if(framePtr->isTransmit)
                        {
                            ecuInstance->txFrames.push_back(framePtr);
                        }
                        else
                        {
                            ecuInstance->rxFrames.push_back(framePtr);
                        }
                    }
                    else
                    {
                        AutosarEcuPtr ecu=std::make_shared<AutosarEcu>();
                        ecu->ecuName=ecuName;
                        if(framePtr->isTransmit)
                        {
                            ecu->txFrames.push_back(framePtr);
                        }
                        else
                        {
                            ecu->rxFrames.push_back(framePtr);
                        }
                        m_ecuLinMap.insert({ecu->ecuName,ecu});
                    }
                    m_linFrameMap.insert({framePtr->identifier,framePtr});
                }
            }
        }
    }
}

void AutosarArxmlHandle::analysisFrModule()
{
    auto flexrayClusters=p_autosarArxmlParser->getFlexrayCluster();
    for(const auto &flexrayCluster:flexrayClusters)
    {
        auto physicalChannels=flexrayCluster->physicalChannels;
        for(const auto &physicalChannel:physicalChannels)
        {
            auto frameTriggerings=physicalChannel->frameTriggerings;
            for(const auto &frameTriggering:frameTriggerings)
            {
                auto framePorts=frameTriggering->framePort;
                for(const auto &framePort:framePorts)
                {
                    AutosarFramePtr framePtr=std::make_shared<AutosarFrame>();
                    if(!frameTriggering->frame)
                        continue;
                    framePtr->name=frameTriggering->frame->shortName;
                    framePtr->length=frameTriggering->frame->frameLength;
                    framePtr->slotId=frameTriggering->slotId;
                    framePtr->offset=frameTriggering->baseCycle;
                    try {
                        std::vector<std::string> tmpList=Autosar::Stringsplit(frameTriggering->cycleRepetition,"-");
                        framePtr->repetation=std::stoul(tmpList.back());
                    } catch (std::exception &e) {
                        framePtr->repetation=0;
                    }
                    framePtr->isTransmit=framePort->direction=="OUT"?true:false;
                    auto pdus=frameTriggering->frame->pduToFrameMappings;
                    for(const auto &pdu:pdus)
                    {
                        AutosarPduPtr pduPtr=std::make_shared<AutosarPdu>();
                        pduPtr->packingByteOrder=pdu->packingByteOrder;
                        pduPtr->startPosition=pdu->startPosition;
                        if(pdu->isignalIpduPtr)
                        {
                            pduPtr->length=pdu->isignalIpduPtr->length;
                            auto containedSignals=pdu->isignalIpduPtr->isignalIpduMappings;
                            for(const auto &signal:containedSignals)
                            {
                                if(signal->isignal)
                                {
                                    AutosarSignalPtr signalPtr=std::make_shared<AutosarSignal>();
                                    signalPtr->name=signal->isignal->shortName;
                                    signalPtr->bitSize=signal->isignal->length;
                                    signalPtr->baseType=signal->isignal->baseType;
                                    signalPtr->belongPdu=pduPtr;
                                    signalPtr->initRawValue.intRaw=signal->isignal->initValue;                                    if(signal->isignal->systemSignal)
                                    {
                                        if(signal->isignal->systemSignal->compuMethod)
                                        {
                                            signalPtr->compuMethod=signal->isignal->systemSignal->compuMethod;
                                        }
                                    }
                                    if(signal->isignal->compuMethod)
                                    {
                                        signalPtr->compuMethod=signal->isignal->compuMethod;
                                    }
                                    if(signal->isignal->systemSignal->dataConstr)
                                        signalPtr->dataConstr=signal->isignal->systemSignal->dataConstr;
                                    signalPtr->startPosition=signal->startPosition;
                                    signalPtr->packingByteOrder=signal->packingByteOrder;
                                    signalPtr->initPhysicalValue();
                                    signalPtr->hasUB=signal->hasUB;
                                    signalPtr->ubPosition=signal->ubPosition;
                                    pduPtr->containSignals.push_back(signalPtr);

                                }
                                else if(signal->isignalGroup)
                                {
                                    AutosarSignalGroupPtr signalGroupPtr=std::make_shared<AutosarSignalGroup>();
                                    signalGroupPtr->name=signal->isignalGroup->shortName;
                                    for(const auto &containSignal:signal->isignalGroup->isignals)
                                    {
                                        AutosarSignalPtr signalPtr=std::make_shared<AutosarSignal>();
                                        if(!containSignal->isignal)
                                            continue;
                                        signalPtr->name=containSignal->isignal->shortName;
                                        signalPtr->hasUB=containSignal->hasUB;
                                        signalPtr->startPosition=containSignal->startPosition;
                                        signalPtr->packingByteOrder=containSignal->packingByteOrder;
                                        signalPtr->bitSize=containSignal->isignal->length;
                                        signalPtr->baseType=containSignal->isignal->baseType;
                                        signalPtr->compuMethod=containSignal->isignal->compuMethod;
                                        signalPtr->initRawValue.intRaw=containSignal->isignal->initValue;
                                        signalPtr->ubPosition=containSignal->ubPosition;
                                        if(containSignal->isignal->systemSignal)
                                        {
                                            signalPtr->dataConstr=containSignal->isignal->systemSignal->dataConstr;
                                        }
                                        signalGroupPtr->containSignals.push_back(signalPtr);
                                    }
                                    pduPtr->containSignalGroups.push_back(signalGroupPtr);
                                }
                            }
                            std::sort(pduPtr->containSignals.begin(), pduPtr->containSignals.end(),
                                      [](const AutosarSignalPtr& a, const AutosarSignalPtr& b) {
                                          return a->name < b->name;
                                      });
                            std::vector<AutosarSignalPtr> tmpVec;
                            for(const auto &pduPtrSignal:pduPtr->containSignals)
                            {
                                tmpVec.push_back(pduPtrSignal);
                                if(pduPtrSignal->hasUB)
                                {
                                    AutosarSignalPtr signalPtr=std::make_shared<AutosarSignal>();
                                    signalPtr->isUB=true;
                                    signalPtr->name=pduPtrSignal->name+"_UB";
                                    signalPtr->bitSize=1;
                                    signalPtr->baseType=pduPtrSignal->baseType;
                                    signalPtr->compuMethod=pduPtrSignal->compuMethod;
                                    signalPtr->packingByteOrder=pduPtrSignal->packingByteOrder;
                                    signalPtr->dataConstr=pduPtrSignal->dataConstr;
                                    bool isHighLowByteOrder=signalPtr->packingByteOrder==Autosar::ByteOrder::MOST_SIGNIFICANT_BYTE_LAST?true:false;
                                    signalPtr->startPosition=signalPtr->getStartBitByPosition(pduPtrSignal->startPosition,isHighLowByteOrder,pduPtrSignal->bitSize);
                                    tmpVec.push_back(signalPtr);
                                }
                            }
                            pduPtr->containSignals.swap(tmpVec);
                        }
                        else if(pdu->pdu)
                        {
                            pduPtr->length=pdu->pdu->bitlen;
                        }
                        else
                            continue;
                        framePtr->containPdus.push_back(pduPtr);
                    }
                    std::sort(framePtr->containPdus.begin(), framePtr->containPdus.end(),
                              [](const AutosarPduPtr& a, const AutosarPduPtr& b) {
                                  return a->startPosition < b->startPosition;
                              });
                    auto ecuName=framePort->belongEcu;
                    if(m_ecuFlexrayMap.find(ecuName)!=m_ecuFlexrayMap.end())
                    {
                        auto ecuInstance=m_ecuFlexrayMap[ecuName];
                        if(framePtr->isTransmit)
                        {
                            ecuInstance->txFrames.push_back(framePtr);
                        }
                        else
                        {
                            ecuInstance->rxFrames.push_back(framePtr);
                        }
                    }
                    else
                    {
                        AutosarEcuPtr ecu=std::make_shared<AutosarEcu>();
                        if(framePort->belongConnectorPtr)
                        {
                            ecu->wakeUpChannel=framePort->belongConnectorPtr->wakeUpChannel;
                            ecu->flexrayControllerPtr=framePort->belongConnectorPtr->flexrayControllerPtr;
                        }
                        ecu->flexrayClusterParaInfoPtr=flexrayCluster->flexrayParaInfo;

                        ecu->ecuName=ecuName;
                        if(framePtr->isTransmit)
                        {
                            ecu->txFrames.push_back(framePtr);
                        }
                        else
                        {
                            ecu->rxFrames.push_back(framePtr);
                        }
                        m_ecuFlexrayMap.insert({ecu->ecuName,ecu});
                    }
                    MessageID messageId;
                    messageId.flexrayId.slotId=framePtr->slotId;
                    messageId.flexrayId.offset=framePtr->offset;
                    messageId.flexrayId.repetition=framePtr->repetation;
                    m_flexrayIdFrameMap.insert({messageId.msgid,framePtr});
                    m_flexraynameFrameMap.insert({framePtr->name,framePtr});
                }
            }
        }
    }

    for(const auto &flexrayCluster:m_ecuFlexrayMap)
    {
        if(flexrayCluster.first=="ACSM")
        {
            for(const auto &txFrame:flexrayCluster.second->txFrames)
            {
                std::cout<<txFrame->name+"_"+std::to_string(txFrame->slotId)+"_"+std::to_string(txFrame->offset)+"_"+std::to_string(txFrame->repetation)<<std::endl;
                if(txFrame->name+"_"+std::to_string(txFrame->slotId)+"_"+std::to_string(txFrame->offset)+"_"+std::to_string(txFrame->repetation)=="SecocCntResyncReq_173_1_2")
                    std::cout<<"ok"<<std::endl;
            }
            std::cout<<std::endl<<std::endl;
            for(const auto &rxFrame:flexrayCluster.second->rxFrames)
            {
                std::cout<<rxFrame->name+"_"+std::to_string(rxFrame->slotId)+"_"+std::to_string(rxFrame->offset)+"_"+std::to_string(rxFrame->repetation)<<std::endl;
            }
        }
    }
}

uint64_t AutosarSignal::decodeRawFromPduData(const uint8_t *pduData, uint16_t dataLen) const
{
    std::uint64_t retVal = 0;
    unsigned int size = bitSize;
    unsigned int size2 = bitSize;

    /* copy bits */
    if (packingByteOrder == Autosar::ByteOrder::MOST_SIGNIFICANT_BYTE_FIRST||packingByteOrder == Autosar::ByteOrder::OPAQUE) {
        /* start with MSB */
        unsigned int srcBit = startPosition;
        unsigned int dstBit = size - 1;
        while(size > 0) {
            if((srcBit/8)>=dataLen)
                return retVal;
            /* copy bit */
            if (pduData[srcBit/8] & (1<<(srcBit%8))) {
                retVal |= (1ULL<<dstBit);
            }

            /* calculate next position */
            if ((srcBit % 8) == 0) {
                srcBit += 15;
            } else {
                --srcBit;
            }
            --dstBit;
            --size;
        }
    } else {
        /* start with LSB */
        unsigned int srcBit = startPosition;
        unsigned int dstBit = 0;
        while(size > 0) {
            if((srcBit/8)>=dataLen)
                return retVal;
            /* copy bit */
            if (pduData[srcBit/8] & (1<<(srcBit%8))) {
                retVal |= (1ULL<<dstBit);
            }

            /* calculate next position */
            ++srcBit;
            ++dstBit;
            --size;
        }
    }

    /* if signed, then fill all bits above MSB with 1 */
    if(size2>0)
    {
        if (baseType&&(baseType->encodingType == Autosar::EnodingType::SINT||baseType->encodingType == Autosar::EnodingType::FLOAT)) {
            uint64_t msb = (retVal >> (size2 - 1)) & 1;
            if (msb) {
                for (unsigned int i = size; i < 8*sizeof(retVal); ++i) {
                    retVal |= (1ULL<<i);
                }
            }
        }
    }

    return retVal;
}

void AutosarSignal::encodeRawToPduData(uint8_t *pduData, uint16_t dataLen, unsigned long long rawValue) const
{
    unsigned int size=bitSize;
    /* copy bits */
    if (packingByteOrder == Autosar::ByteOrder::MOST_SIGNIFICANT_BYTE_FIRST||packingByteOrder == Autosar::ByteOrder::OPAQUE) {
        /* start with MSB */
        unsigned int srcBit = startPosition;
        unsigned int dstBit = size - 1;
        while(size > 0) {
            if(srcBit/8>=dataLen)
                break;
            /* copy bit */
            if (rawValue & (1ULL<<dstBit)) {
                pduData[srcBit/8] |= (1<<(srcBit%8));
            } else {
                pduData[srcBit/8] &= ~(1<<(srcBit%8));
            }

            /* calculate next position */
            if ((srcBit % 8) == 0) {
                srcBit += 15;
            } else {
                --srcBit;
            }
            --dstBit;
            --size;
        }
    } else if (packingByteOrder == Autosar::ByteOrder::MOST_SIGNIFICANT_BYTE_LAST){
        /* start with LSB */
        unsigned int srcBit = startPosition;
        unsigned int dstBit = 0;
        while(size > 0) {
            if(srcBit/8>=dataLen)
                break;
            /* copy bit */
            if (rawValue & (1ULL<<dstBit)) {
                pduData[srcBit/8] |= (1<<(srcBit%8));
            } else {
                pduData[srcBit/8] &= ~(1<<(srcBit%8));
            }
            /* calculate next position */
            ++srcBit;
            ++dstBit;
            --size;
        }
    }
}

bool AutosarSignal::processAsDouble(const uint8_t *msgData, double &outValue) const
{
    double endResult=0;

    if(this->baseType&&this->baseType->encodingType==Autosar::EnodingType::SINT)
    {
        int64_t result = Autosar::Utility::processSignedIntegerSignal(msgData, startPosition, bitSize, packingByteOrder);
        endResult=result;
        if(this->compuMethod&&this->compuMethod->compuscales.size())
        {
            endResult=convertRawToPhysical(result);
        }
    }
    else if(!this->baseType||(this->baseType->encodingType==Autosar::EnodingType::UINT||
            this->baseType->encodingType==Autosar::EnodingType::UINT8_N_UCS_2||
            this->baseType->encodingType==Autosar::EnodingType::UINT8_N_UTF_8||
            this->baseType->encodingType==Autosar::EnodingType::UINT8_N_WINDOWS_1252||
            this->baseType->encodingType==Autosar::EnodingType::UINT8_N_ISO_8859_2||
            this->baseType->encodingType==Autosar::EnodingType::UINT8_N_ISO_8859_1||
            this->baseType->encodingType==Autosar::EnodingType::BOOLEAN||
            this->baseType->encodingType==Autosar::EnodingType::NONE))
    {
        uint64_t result=Autosar::Utility::processUnsighedIntegerSignal(msgData, startPosition, bitSize, packingByteOrder);
        endResult=convertRawToPhysical(result);
    }
    else if(this->baseType&&this->baseType->encodingType==Autosar::EnodingType::FLOAT)
    {
        float result=Autosar::Utility::processDoubleSignal(msgData, startPosition, bitSize, packingByteOrder);
        endResult=convertRawToPhysical(result);
    }
    outValue = endResult;
    return true;
}

double AutosarSignal::convertRawToPhysical(double rawValue) const
{
    if(!compuMethod||!compuMethod->compuscales.size())
        return rawValue;
    if(compuMethod->category==Autosar::CompuMethodCategory::NONE||compuMethod->category==Autosar::CompuMethodCategory::TEXTTABLE
            ||compuMethod->category==Autosar::CompuMethodCategory::INDENTICAL
            ||compuMethod->category==Autosar::CompuMethodCategory::BITFIELD_TEXTTABLE)
    {
        return rawValue;
    }
    else if(compuMethod->category==Autosar::CompuMethodCategory::LINEAR)
    {
        auto compuScale=compuMethod->compuscales[0];
        if(compuScale->denominator==0)
            return rawValue;
        return (rawValue*compuScale->factor+compuScale->offset)/compuScale->denominator;
    }
    else
    {
        for(const auto &compuScale:compuMethod->compuscales)
        {
            if(rawValue>=compuScale->minimum&&rawValue<=compuScale->maximum)
            {
                if(compuScale->denominator==0)
                    return rawValue;
                return (rawValue*compuScale->factor+compuScale->offset)/compuScale->denominator;
            }
        }
    }
    return rawValue;
}

double AutosarSignal::convertPhysicalToRaw(double physicalValue) const
{
    if(!compuMethod||!compuMethod->compuscales.size())
        return physicalValue;
    if(compuMethod->category==Autosar::CompuMethodCategory::NONE||compuMethod->category==Autosar::CompuMethodCategory::TEXTTABLE
            ||compuMethod->category==Autosar::CompuMethodCategory::INDENTICAL
            ||compuMethod->category==Autosar::CompuMethodCategory::BITFIELD_TEXTTABLE)
    {
        return physicalValue;
    }
    else if(compuMethod->category==Autosar::CompuMethodCategory::LINEAR)
    {
        auto compuScale=compuMethod->compuscales[0];
        if (compuScale->factor==0)
            return 0;
        /* rawValue = (physicalValue - offset) / factor */
        return (physicalValue*compuScale->denominator-compuScale->offset)/compuScale->factor;
    }
    else
    {
        for(const auto &compuScale:compuMethod->compuscales)
        {
            if(physicalValue>=compuScale->minimumPhyValue&&physicalValue<=compuScale->maximumPhyvalue)
            {
                if(compuScale->factor!=0)
                    return (physicalValue*compuScale->denominator-compuScale->offset)/compuScale->factor;
                else return physicalValue;
            }
        }
    }
    return physicalValue;
}

int AutosarSignal::getDecimalPlaces()
{
    if(!compuMethod||!compuMethod->compuscales.size())
        return 0;
    int result=0;
    for(const auto&compuScale:compuMethod->compuscales)
    {
        int tmpResult=getDecimalPlace(compuScale->denominator);
        result=tmpResult>result?tmpResult:result;
        tmpResult=getDecimalPlace(compuScale->factor);
        result=tmpResult>result?tmpResult:result;
        tmpResult=getDecimalPlace(compuScale->offset);
        result=tmpResult>result?tmpResult:result;
    }
    return result;
}

double AutosarSignal::minimumRawValue() const
{
    bool flag=false;
    double min=std::numeric_limits<double>::max();
    if(!compuMethod||!compuMethod->compuscales.size())
        return 0.0;
    for(const auto &compuScale:compuMethod->compuscales)
    {
        if(min>compuScale->minimum)
        {
            min=compuScale->minimum;
            flag=true;
        }
    }
    if(flag)
        return min;
    return 0;
}

double AutosarSignal::maximumRawValue() const
{
    bool flag=false;
    double max=std::numeric_limits<double>::min();
    if(!compuMethod||!compuMethod->compuscales.size())
        return pow(2,bitSize)-1;
    for(const auto &compuScale:compuMethod->compuscales)
    {
        if(max<compuScale->maximum)
        {
            max=compuScale->maximum;
            flag=true;
        }
    }
    if(flag)
        return max;
    return pow(2,bitSize)-1;
}

double AutosarSignal::minimumPhyValue() const
{
    double result=0.0;
    if(dataConstr)
        result=dataConstr->lowwerLimit;
    double result2=convertRawToPhysical(minimumRawValue());
    return result<result2?result:result2;
}

double AutosarSignal::maximumPhyValue() const
{
    double result=0.0;
    if(dataConstr)
        result=dataConstr->upperLimit;
    double result2=convertRawToPhysical(maximumRawValue());
    return result>result2?result:result2;
}

std::string AutosarSignal::getUnit() const
{
    if(!compuMethod&&!dataConstr)
        return "";
    if(compuMethod&&compuMethod->unit!="")
        return compuMethod->unit;
    if(dataConstr&&dataConstr->unit&&dataConstr->unit->displayName!="")
        return dataConstr->unit->displayName;
    return "";
}

std::string AutosarSignal::getSignalDescriptionValue(unsigned int key) const
{
    if(!compuMethod)
        return "";
    if(compuMethod->category==Autosar::CompuMethodCategory::BITFIELD_TEXTTABLE)
    {
        for(const auto &compuScale:compuMethod->compuscales)
        {
            uint32_t keyValue=key&compuScale->mask;
            if(keyValue>=compuScale->minimum&&keyValue<=compuScale->maximum)
                return compuScale->compuConst;
        }
    }
    else
    {
        for(const auto &compuScale:compuMethod->compuscales)
        {
            if(key>=compuScale->minimum&&key<=compuScale->maximum)
                return compuScale->compuConst;
        }
    }

    return "";
}

std::vector<std::pair<uint32_t,std::string>> AutosarSignal::getSignalDescriptionValues()
{
    std::vector<std::pair<uint32_t,std::string>> result;
    if(!compuMethod)
        return result;
    if(compuMethod->category==Autosar::CompuMethodCategory::TEXTTABLE||compuMethod->category==Autosar::CompuMethodCategory::BITFIELD_TEXTTABLE
            ||compuMethod->category==Autosar::CompuMethodCategory::SCALE_LINEAR_AND_TEXTABLE)
    {
        for(const auto &compuScale:compuMethod->compuscales)
        {
            if(compuScale->compuConst!="")
                result.push_back({compuScale->minimum,compuScale->compuConst});
        }
    }
    return result;
}

bool AutosarSignal::getTextValues(const uint8_t *msgData, std::string &valueString, std::string &descriptionString) const
{
    valueString.clear();
    descriptionString.clear();

    if(this->baseType&&this->baseType->encodingType==Autosar::EnodingType::SINT)
    {
        int64_t result = Autosar::Utility::processSignedIntegerSignal(msgData, startPosition, bitSize, packingByteOrder);
        double endResult=convertRawToPhysical(result);
        valueString=std::to_string(endResult);
        descriptionString=this->getSignalDescriptionValue(endResult);
    }
    else if(!this->baseType||(this->baseType->encodingType==Autosar::EnodingType::UINT||
            this->baseType->encodingType==Autosar::EnodingType::UINT8_N_UCS_2||
            this->baseType->encodingType==Autosar::EnodingType::UINT8_N_UTF_8||
            this->baseType->encodingType==Autosar::EnodingType::UINT8_N_WINDOWS_1252||
            this->baseType->encodingType==Autosar::EnodingType::UINT8_N_ISO_8859_2||
            this->baseType->encodingType==Autosar::EnodingType::UINT8_N_ISO_8859_1||
            this->baseType->encodingType==Autosar::EnodingType::BOOLEAN||
            this->baseType->encodingType==Autosar::EnodingType::NONE))
    {
        qDebug()<<startPosition<<bitSize<<(int)packingByteOrder;
        uint64_t result=Autosar::Utility::processUnsighedIntegerSignal(msgData, startPosition, bitSize, packingByteOrder);
        double endResult=convertRawToPhysical(result);
        valueString=std::to_string(endResult);
        descriptionString=this->getSignalDescriptionValue(endResult);
    }
    else if(this->baseType&&this->baseType->encodingType==Autosar::EnodingType::FLOAT)
    {
        float result=Autosar::Utility::processDoubleSignal(msgData, startPosition, bitSize, packingByteOrder);
        double endResult=convertRawToPhysical(result);
        valueString=std::to_string(endResult);
        descriptionString=this->getSignalDescriptionValue(endResult);
    }
    return true;
}

void AutosarSignal::initPhysicalValue()
{
    if(!compuMethod||!compuMethod->compuscales.size())
        return;
    if(compuMethod->category==Autosar::CompuMethodCategory::NONE||compuMethod->category==Autosar::CompuMethodCategory::TEXTTABLE
            ||compuMethod->category==Autosar::CompuMethodCategory::INDENTICAL)
        return;
    else
    {
        for(auto &compuScale:compuMethod->compuscales)
        {
            compuScale->minimumPhyValue=convertRawToPhysical(compuScale->minimum);
            compuScale->maximumPhyvalue=convertRawToPhysical(compuScale->maximum);
        }
    }

}

bool AutosarSignal::isDiscrete()
{
    if(!compuMethod)
        return false;
    if(compuMethod->category==Autosar::CompuMethodCategory::LINEAR
            ||compuMethod->category==Autosar::CompuMethodCategory::SCALE_LINEAR
            ||compuMethod->category==Autosar::CompuMethodCategory::SCALE_LINEAR_AND_TEXTABLE
            ||compuMethod->category==Autosar::CompuMethodCategory::INDENTICAL)
    {
        return false;
    }
    return true;
}

uint16_t AutosarSignal::getStartBitByPosition(uint16_t bitPosition, bool isHighLowByteOrder, uint16_t bitSize)
{
    uint16_t startBit = 0;
    // startbit is lsb
    if (isHighLowByteOrder)
    {
        // bitPostion is the highest bit(at lower byte) of the signal
        uint16_t lowerByteBits=(bitPosition%8+1);
        bool isMultiBytes=(lowerByteBits<bitSize)?true:false;
        if (!isMultiBytes)
        {
            startBit=bitPosition-bitSize+1;
        }
        else
        {
            // get next byte highest bit position
            quint16 nextByteMsbPostion=((bitPosition)/8+2)*8-1;  //wj
            quint16 leftBits=static_cast<quint16>(bitSize)-lowerByteBits;
            while (leftBits>8)
            {
                nextByteMsbPostion+=8;
                leftBits-=8;
            }
            startBit=nextByteMsbPostion-leftBits+1;
        }
    }
    else
    {
        startBit=bitPosition;
    }
    return startBit;
}

bool AutosarSignal::setStartBitByPosition(uint16_t bitPosition)
{
    bool isHsb=packingByteOrder==Autosar::ByteOrder::MOST_SIGNIFICANT_BYTE_LAST?true:false;
    startPosition=getStartBitByPosition(bitPosition,isHsb,bitSize);
    return true;
}

double AutosarSignal::getInitValue()
{
    double minRaw=minimumRawValue();
    double maxRaw=maximumRawValue();
    if(initRawValue.intRaw>=minRaw&&initRawValue.intRaw<=maxRaw)
        return initRawValue.intRaw;
    return minRaw;
}

AutosarFramePtr AutosarArxmlHandle::getLinFrameById(uint32_t id)
{
    if(m_linFrameMap.find(id)!=m_linFrameMap.end())
        return m_linFrameMap[id];
    return nullptr;
}

bool AutosarFrame::hasSignalGroup()
{
    bool flag=false;
    for(const auto &containPdu:containPdus)
    {
        if(containPdu->containSignalGroups.size()!=0)
        {
            flag=true;
            break;
        }
    }
    return flag;
}

std::vector<uint8_t> AutosarPdu::decodeDataFromFrameData(const std::vector<uint8_t> &fmData)
{
    std::vector<uint8_t> retData;
    if(fmData.size()<((this->startPosition/8)+this->length+(this->startPosition%8)?1:0))
        return retData;
    int startByteInFrame=startPosition>>3;
    auto bitoffset=startPosition&0x7;
    if(bitoffset)//PDU不在整数字节上
    {
        std::vector<uint8_t> srcData(fmData.begin()+startByteInFrame,fmData.begin()+startByteInFrame+length+1);
        //重新组合PDU
        for(int i=1;i<srcData.size();i++){
            srcData[i-1]=(srcData[i-1]<<bitoffset)|(srcData[i]>>(8-bitoffset));
        }
        srcData.resize(length);
        if(packingByteOrder=="MOST-SIGNIFICANT-BYTE-LAST")//大端序
        {
            std::reverse(srcData.begin(),srcData.end());
        }
        return srcData;
    }
    std::vector<uint8_t> pduData(fmData.begin()+startByteInFrame,fmData.begin()+startByteInFrame+length);
    if(packingByteOrder=="MOST-SIGNIFICANT-BYTE-LAST")//大端序
    {
        std::reverse(pduData.begin(),pduData.end());
    }
    return pduData;
}

std::vector<uint8_t> AutosarPdu::makePduData()
{
    std::vector<uint8_t> pduData(length,0);
    for(auto& sig:containSignals)
    {
        sig->encodeRawToPduData(pduData.data(),pduData.size(),sig->initRawValue.intRaw);
    }

    return pduData;
}

void AutosarPdu::encodeToFrameData(uint8_t *fmData, int32_t fmDataLen)
{
    auto data=makePduData();
    encodeDataToFrameData(data,fmData,fmDataLen);
}

void AutosarPdu::encodeDataToFrameData(std::vector<uint8_t> &pduData, uint8_t *fmData, int32_t fmDataLen)
{
    if(packingByteOrder=="MOST-SIGNIFICANT-BYTE-LAST")
    {
        std::reverse(pduData.begin(),pduData.end());
    }
    int startByteInFrame=startPosition>>3;
    auto bitoffset=startPosition&0x7;
    if(bitoffset)
    {
        //对于不是整数个byte开始的pdu,要对pdu数据进行重新布局
        std::vector<uint8_t> pdudataoffset(length+1,0);
        //把Data中该PDU区域先清零
        pdudataoffset[0]=0xff>>bitoffset;
        pdudataoffset[length]=0xff<<(8-bitoffset);
        for(auto i=0;i<pdudataoffset.size();i++){
            if(i+startByteInFrame>=fmDataLen)
                break;
            fmData[i+startByteInFrame]&=pdudataoffset[i];
        }
        //----------------------------------
        memset(pdudataoffset.data(),0,pdudataoffset.size());
        //无符号整数右移高位必定补零
        pdudataoffset[0]=pduData[0]>>bitoffset;

        for(size_t i=1;i<length+1;i++){
            if(i==pduData.size()-1)//最后一个字节了
            {
                pdudataoffset[i]=pduData[i-1]<<(8-bitoffset);
                break;
            }
            pdudataoffset[i]=(pduData[i-1]<<(8-bitoffset))|pduData[i]>>bitoffset;
        }

        //填充pdu数据到帧数据中
        for(size_t i=0;i<pdudataoffset.size();i++){
            if(i+startByteInFrame>=fmDataLen)
                break;
            fmData[i+startByteInFrame]|=pdudataoffset[i];
        }
        return;
    }
    //填充pdu数据到帧数据中
    for(size_t i=0;i<pduData.size();i++){
        if(i+startByteInFrame>=fmDataLen)
            break;
        fmData[i+startByteInFrame]=pduData[i];
    }
}

// 封装成函数，方便复用
std::string toUpperCase(const std::string& str) {
    std::string result = str; // 拷贝原字符串，避免修改原数据
    // 遍历字符串每个字符，转换为大写
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::toupper(c); });
    return result;
}

void AutosarArxmlHandle::getCanFrameIsFD_BRS(uint32_t id, bool &isFd, bool &isBrs)
{
    AutosarFramePtr f=getCanFrameById(id);
    if(f)
    {
        if(f->length>8)
        {
            isFd=true;
            isBrs=true;
            return;
        }
        auto str=toUpperCase(f->txBehavior);
        if(str.find(std::string("FD"))!=std::string::npos){
            isFd=true;
            isBrs=true;
            return;
        }
        isFd=false;
        isBrs=false;
        return;
    }
}
