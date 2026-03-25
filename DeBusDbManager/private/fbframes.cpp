#include "fbframes.h"
#include "Debus_Types.h"
#include <QDebug>
using namespace ASAM::FIBEX;

static inline ASAM::FIBEX::FBSignal *getSignalFromFrame(const ASAM::FIBEX::FBFrame *pFrame, const std::string &sigName)
{
    if (pFrame == nullptr || sigName.empty()) return nullptr;

    for (auto iter = pFrame->m_signals.begin(); iter != pFrame->m_signals.end(); iter++) {
        if (iter.value()->name().toStdString() == sigName) {
            return iter.value();
        }
    }
    return nullptr;
}

uint8_t CalculateCRC8(const uint8_t* buf, uint8_t len,uint8_t start,uint8_t poly)
{
    uint8_t i, j;

    for (i = 0; i < len; i++)
    {
        start ^= buf[i];
        for (j = 0; j < 8; j++)
        {
            if ((start & 0x80) != 0)
            {
                start <<= 1;
                start ^= poly;
            }
            else
            {
                start <<= 1;
            }
        }
    }
    // start ^= (uint8_t)0xFF;
    return start;
}

bool isSignalEalear(FBSignal* siga,FBSignal* sigb)
{
    // return siga->m_bitPosition<sigb->m_bitPosition;
    return siga->name()<sigb->name();
}

ChnFibex::ChnFibex(const std::string &chname):fibexFile(nullptr),
    autosarArxmlFile(nullptr),m_ChnName(chname)
{

}

ChnFibex::~ChnFibex()
{
    FBFramesInfoMap.clear();
    FBFrmsInNodeMap.clear();
    if(!isUserFibex)
    {
        if(fibexFile)
            delete fibexFile;
        if(autosarArxmlFile)
            delete autosarArxmlFile;
    }
}

bool ChnFibex::loadFibex(const char *fibexPath)
{
    QString path(fibexPath);
    if(path.endsWith(".xml"))
    {
        if(autosarArxmlFile&&!isUserFibex)
        {
            delete autosarArxmlFile;
            autosarArxmlFile=nullptr;
        }

        FBFramesInfoMap.clear();
        FBFrmsInNodeMap.clear();
        if(!fibexFile)
            fibexFile=new ASAM::FIBEX::File();
        fibexFile->lockFibex();
        bool res = fibexFile->load(fibexPath,"");
        fibexFile->unlockFibex();
        if(res)
        {
            for (auto& node : fibexFile->fibex()->m_ecus) {
                for (auto& pFrame : node->m_inputFrames) {
                    FBFrmsInNodeMap[node->name()].inputFrames.insert(pFrame->name(), pFrame);
                }
                for (auto& pFrame : node->m_outputFrames) {
                    FBFrmsInNodeMap[node->name()].outputFrames.insert(pFrame->name(), pFrame);
                }
            }
            for (auto& pFrame : fibexFile->fibex()->m_frames) {
                FBFramesInfoMap.insert(pFrame->name(), pFrame);
            }
            return true;
        }
        return false;
    }
    else if(path.endsWith(".arxml"))
    {
        if(!isUserFibex&&fibexFile)
        {
            delete fibexFile;
            fibexFile=nullptr;
        }
        if(!autosarArxmlFile)
            autosarArxmlFile=new AutosarArxmlHandle;
        return autosarArxmlFile->parse(fibexPath)?false:true;
    }
    return false;
}

std::function<void (int,MessageID &, std::string &)> ChnFibex::getCalcIdFunc()
{
    return std::bind(&ChnFibex::CalcFrMesageId,this,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3);
}

int ChnFibex::calSignalRawValue(const QString &frameName, const QString &sigName, const uint8_t *data, uint16_t dataLen, c_uint64_t &ret)
{
    if(fibexFile)
    {
        auto ptr=FBFramesInfoMap[frameName];
        if (!ptr)
            return NAME_NOT_FOUND_IN_DATABASE;
        if(dataLen<ptr->byteLength())
            return ERR_FUNCTION_WRONG_PARAMIT;
        ASAM::FIBEX::FBSignal *pSig = getSignalFromFrame(FBFramesInfoMap[frameName], sigName.toStdString());
        if (pSig == nullptr)
            return SIGNAL_NAME_NOT_FOUND;
        ret=pSig->decode(data);
        return SUCCESS;
    }
    else if(autosarArxmlFile)
    {
        auto sigptr=autosarArxmlFile->getFlexraySignalByName(sigName.toStdString());
        if(!sigptr)
            return SIGNAL_NAME_NOT_FOUND;
        if(auto pduptr=sigptr->belongPdu.lock())
        {
            auto pdudata=pduptr->decodeDataFromFrameData(std::vector<uint8_t>(data,data+dataLen));
            ret=sigptr->decodeRawFromPduData(pdudata.data(),pdudata.size());
            return SUCCESS;
        }
        return PDU_OF_SIGNAL_PARSE_FAIL;
    }
    return OTHER_UNKNOWN_ERROR;
}

int ChnFibex::calSignalPhyValue(const QString &frameName, const QString &sigName, const uint8_t *data, uint16_t dataLen, double &ret)
{
    if(fibexFile)
    {
        auto ptr=FBFramesInfoMap[frameName];
        if (!ptr)
            return NAME_NOT_FOUND_IN_DATABASE;
        if(dataLen<ptr->byteLength())
            return ERR_FUNCTION_WRONG_PARAMIT;
        ASAM::FIBEX::FBSignal *pSig = getSignalFromFrame(FBFramesInfoMap[frameName], sigName.toStdString());
        if (pSig == nullptr)
            return SIGNAL_NAME_NOT_FOUND;
        ret=pSig->decodePhy(data);
        return SUCCESS;
    }
    else if(autosarArxmlFile)
    {
        auto sigptr=autosarArxmlFile->getFlexraySignalByName(sigName.toStdString());
        if(!sigptr)
            return SIGNAL_NAME_NOT_FOUND;
        if(auto pduptr=sigptr->belongPdu.lock())
        {
            auto pdudata=pduptr->decodeDataFromFrameData(std::vector<uint8_t>(data,data+dataLen));
            auto raw=sigptr->decodeRawFromPduData(pdudata.data(),pdudata.size());
            ret=sigptr->convertRawToPhysical(raw);
            return SUCCESS;
        }
        return PDU_OF_SIGNAL_PARSE_FAIL;
    }
    return OTHER_UNKNOWN_ERROR;
}


void coutVectorData(const std::vector<uint8_t> &data, const std::string &head)
{
    qDebug()<<QString::fromStdString(head)<<QByteArray((char*)data.data(),data.size()).toHex(' ');
}

void ChnFibex::setFibex(File *file)
{
    FBFramesInfoMap.clear();
    FBFrmsInNodeMap.clear();

    if(!isUserFibex&&fibexFile)
        delete fibexFile;
    if(!isUserFibex&&autosarArxmlFile)
    {
        delete autosarArxmlFile;
        autosarArxmlFile=nullptr;
    }

    fibexFile=file;
    for (auto& node : fibexFile->fibex()->m_ecus) {
        for (auto& pFrame : node->m_inputFrames) {
            FBFrmsInNodeMap[node->name()].inputFrames.insert(pFrame->name(), pFrame);
        }
        for (auto& pFrame : node->m_outputFrames) {
            FBFrmsInNodeMap[node->name()].outputFrames.insert(pFrame->name(), pFrame);
        }
    }
    for (auto& pFrame : fibexFile->fibex()->m_frames) {
        FBFramesInfoMap.insert(pFrame->name(), pFrame);
    }
    isUserFibex=true;
}

void ChnFibex::setAutosarArxmlHandle(AutosarArxmlHandle *file)
{
    FBFramesInfoMap.clear();
    FBFrmsInNodeMap.clear();

    if(!isUserFibex&&fibexFile)
    {
        delete fibexFile;
        fibexFile=nullptr;
    }
    if(!isUserFibex&&autosarArxmlFile)
    {
        delete autosarArxmlFile;
    }

    autosarArxmlFile=file;
    isUserFibex=true;
}

File *ChnFibex::fibexHandle()
{
    return fibexFile;
}

void ChnFibex::getFrEcuList(QStringList& list)
{
    if(fibexFile)
    {
        if(fibexFile->filename().isEmpty())
            return;
        auto channel=fibexFile->fibex()->getChannelByName();
        if(!channel)
            return;
        QStringList list;
        for(auto ecu:channel->m_ecus)
        {
            list<<ecu->name();
        }
    }
    else if(autosarArxmlFile)
    {
        auto && mp=autosarArxmlFile->getEcuFlexrayMap();
        for(auto& p:mp){
            list<<QString::fromStdString(p.first);
        }
    }
}

int ChnFibex::mkSendFrameCmd(const QString &frameName,
                             int index,
                             c_uint8_t option ,
                             c_uint8_t operateCode,
                             c_uint8_t canBeSaved,
                             std::vector<uByteArray>& cmdList)
{
    if(fibexFile)
    {
        ASAM::FIBEX::FBFrame *fbFrame =FBFramesInfoMap[QString(frameName)];
        if(!fbFrame)
            return NAME_NOT_FOUND_IN_DATABASE;
        std::list<ASAM::FIBEX::FBSignal *> aliveCounterSignals;
        std::list<ASAM::FIBEX::FBSignal *> checksumSignals;
        for (auto& pSignal : fbFrame->m_signals) {
            if (pSignal->isSignalType(ASAM::FIBEX::FibexTypes::FXTypeTypeSt::ALIVE_COUNTER)) {
                aliveCounterSignals.push_back(pSignal);
            } else if (pSignal->isSignalType(ASAM::FIBEX::FibexTypes::FXTypeTypeSt::CHECKSUM)) {
                checksumSignals.push_back(pSignal);
            }
        }
        if (aliveCounterSignals.empty()) {
            cmdList.push_back(mkNoCounterMsgCmd(fbFrame,index,option,operateCode,canBeSaved));
        } else {
            uByteArray data;
            generateData(frameName,data);
            for (int counter = 0; counter <= 0x0E; counter++) {
                // counter and signal should be a pair, counter changes, signal change
                // x1: signal value, singals list
                // x2: counter
                // fun: crc8
                // y: checksum
                for (auto pSignal : aliveCounterSignals) {
                    pSignal->encode(reinterpret_cast<uint8_t *>(data.data()), counter);
                }
                for (auto pSignal : checksumSignals) {
                    // new land
                    // 1. get signal attribute
                    // 2. calculate checksum
                    if (pSignal == nullptr) continue;
                    if (pSignal->m_fxSignal == nullptr) continue;
                    if (pSignal->m_fxSignal->m_sigType == nullptr) continue;
                    if (pSignal->m_fxSignal->m_sigType->m_attributes.size() == 0) continue;

                    QString attribute = pSignal->m_fxSignal->m_sigType->m_attributes.at(0);
                    bool ok = false;
                    quint16 dataId = attribute.toUInt(&ok, 16);
                    if (!ok) {
                        continue;
                    }

                    // 1. get signals to calculate
                    FBSignalGroup *fbSignalGroup = pSignal->m_fbSignalGroup;
                    if (fbSignalGroup == nullptr) continue;


                    QList<FBSignal*> signalList;
                    for (auto iter = fbSignalGroup->m_signals.begin(); iter != fbSignalGroup->m_signals.end(); iter++) {
                        QString sigName = iter.value()->name();
                        QString checksumEnds = "Chks";
                        QString cntrEnds = "Cntr";
                        if (!sigName.endsWith(checksumEnds) && !sigName.endsWith(cntrEnds)) {
                            signalList.append(iter.value());
                        }
                    }

                    /// @date: 2023.12.21 change by mahg
                    /// @brief:信号按照在帧中先后顺序排列
                    std::sort(signalList.begin(),signalList.end(),isSignalEalear);

                    QByteArray Data;
                    Data.append(counter);
                    for(auto& sig:signalList)
                    {
                        int s=(sig->m_bitSize) % 8==0?0:1;
                        int byteSize = sig->m_bitSize / 8 + s;
                        QByteArray mid(byteSize,0);
                        double rawValue;
                        sig->getSigCurRawValue(rawValue);
                        long long value = round(rawValue);
                        for(int i=0;i<byteSize;i++)
                        {
                            mid[i]= value%256;
                            value=value/256;
                        }
                        Data.append(mid);
                    }
                    Data.prepend(dataId>>8&0xff);
                    Data.prepend(dataId&0xff);

                    uchar crc=CalculateCRC8((uchar*)Data.data(),Data.length(),0,0x1d);
                    pSignal->encode(reinterpret_cast<uint8_t *>(data.data()), crc);
                }
                cmdList.emplace_back(mkCounterMsgCmd(fbFrame,index,counter,option,operateCode,canBeSaved,data));
            }
        }
        return SUCCESS;
    }
    else if(autosarArxmlFile)
    {
        auto fbframes=autosarArxmlFile->getFbFrame(frameName.toStdString());
        if(!fbframes)
            return NAME_NOT_FOUND_IN_DATABASE;
        uByteArray data(fbframes->length,0);
        for(auto & pdu:fbframes->containPdus)
        {
            pdu->encodeToFrameData(data.data(),data.size());
        }
        FibexFrameKey key{fbframes->slotId,fbframes->offset,fbframes->repetation};
        cmdList.push_back(mkNoCounterMsgCmd(key,index,option,operateCode,canBeSaved,data));
        return SUCCESS;
    }
    return OTHER_UNKNOWN_ERROR;
}

int ChnFibex::mkSendFrameCmd(const FibexFrameKey &key,
                             int index,
                             c_uint8_t option,
                             c_uint8_t operateCode,
                             c_uint8_t canBeSaved, //操作编码
                             const uByteArray &txdata,
                             std::vector<uByteArray> &cmdList)
{
    if(fibexFile)
    {
        auto chanel=fibexFile->fibex()->getChannelByName();
        auto fbFrame=chanel->m_frames.value(key,nullptr);
        if(!fbFrame){ //数据库中没这帧数据
            cmdList.push_back(mkNoCounterMsgCmd(key,index,option,operateCode,canBeSaved,txdata));
            return SUCCESS;
        }
        else
        {
            std::list<ASAM::FIBEX::FBSignal *> aliveCounterSignals;
            std::list<ASAM::FIBEX::FBSignal *> checksumSignals;
            for (auto& pSignal : fbFrame->m_signals) {
                if (pSignal->isSignalType(ASAM::FIBEX::FibexTypes::FXTypeTypeSt::ALIVE_COUNTER)) {
                    aliveCounterSignals.push_back(pSignal);
                } else if (pSignal->isSignalType(ASAM::FIBEX::FibexTypes::FXTypeTypeSt::CHECKSUM)) {
                    checksumSignals.push_back(pSignal);
                }
            }
            if (aliveCounterSignals.empty()) {
                cmdList.push_back(mkNoCounterMsgCmd(key,index,option,operateCode,canBeSaved,txdata));
            } else {
                if(txdata.size()<fbFrame->byteLength())
                {
                    cmdList.push_back(mkNoCounterMsgCmd(key,index,option,operateCode,canBeSaved,txdata));
                }
                else
                {
                    auto data=txdata;
                    for (int counter = 0; counter <= 0x0E; counter++) {
                        // counter and signal should be a pair, counter changes, signal change
                        // x1: signal value, singals list
                        // x2: counter
                        // fun: crc8
                        // y: checksum
                        for (auto pSignal : aliveCounterSignals) {
                            pSignal->encode(reinterpret_cast<uint8_t *>(data.data()), counter);
                        }
                        for (auto pSignal : checksumSignals) {
                            // new land
                            // 1. get signal attribute
                            // 2. calculate checksum
                            if (pSignal == nullptr) continue;
                            if (pSignal->m_fxSignal == nullptr) continue;
                            if (pSignal->m_fxSignal->m_sigType == nullptr) continue;
                            if (pSignal->m_fxSignal->m_sigType->m_attributes.size() == 0) continue;

                            QString attribute = pSignal->m_fxSignal->m_sigType->m_attributes.at(0);
                            bool ok = false;
                            quint16 dataId = attribute.toUInt(&ok, 16);
                            if (!ok) {
                                continue;
                            }

                            // 1. get signals to calculate
                            FBSignalGroup *fbSignalGroup = pSignal->m_fbSignalGroup;
                            if (fbSignalGroup == nullptr) continue;


                            QList<FBSignal*> signalList;
                            for (auto iter = fbSignalGroup->m_signals.begin(); iter != fbSignalGroup->m_signals.end(); iter++) {
                                QString sigName = iter.value()->name();
                                QString checksumEnds = "Chks";
                                QString cntrEnds = "Cntr";
                                if (!sigName.endsWith(checksumEnds) && !sigName.endsWith(cntrEnds)) {
                                    signalList.append(iter.value());
                                }
                            }

                            std::sort(signalList.begin(),signalList.end(),isSignalEalear);

                            QByteArray Data;
                            Data.append(counter);
                            for(auto& sig:signalList)
                            {
                                int s=(sig->m_bitSize) % 8==0?0:1;
                                int byteSize = sig->m_bitSize / 8 + s;
                                QByteArray mid(byteSize,0);
                                long long value =sig->decode(data.data());
                                for(int i=0;i<byteSize;i++)
                                {
                                    mid[i]= value%256;
                                    value=value/256;
                                }
                                Data.append(mid);
                            }
                            Data.prepend(dataId>>8&0xff);
                            Data.prepend(dataId&0xff);

                            uchar crc=CalculateCRC8((uchar*)Data.data(),Data.length(),0,0x1d);
                            pSignal->encode(reinterpret_cast<uint8_t *>(data.data()), crc);
                        }
                        cmdList.emplace_back(mkCounterMsgCmd(fbFrame,index,counter,option,operateCode,canBeSaved,data));
                    }
                }
            }
            return SUCCESS;
        }
    }
    else
    {
        cmdList.push_back(mkNoCounterMsgCmd(key,index,option,operateCode,canBeSaved,txdata));
        return SUCCESS;
    }

}


void ChnFibex::CalcFrMesageId(int cyclecount, MessageID &id, std::string &framename)
{
    if(fibexFile)
    {
        if(fibexFile->filename().isEmpty()) //没加载数据库
        {
            return;
        }
        else
        {
            auto fibex=fibexFile->fibex();
            if(fibex->m_channels.isEmpty())
            {
                return;
            }
            else
            {

                auto chn=fibex->m_channels.begin().value();
                ASAM::FIBEX::FBFrame *fbFrame = NULL;
                if(id.flexrayId.repetition) //repetition有值，为接收的帧
                {
                    FibexFrameKey key(id.flexrayId.slotId,id.flexrayId.offset,id.flexrayId.repetition);
                    fbFrame=chn->m_frames.value(key);
                    if(fbFrame)
                        framename=fbFrame->name().toStdString();
                }
                else
                {
                    QList<ASAM::FIBEX::FBFrame*> matchedFrames = chn->m_slotFrames.values(id.flexrayId.slotId);

                    for (auto& f : matchedFrames) {
                        if (!((cyclecount - f->m_baseCycle) % (f->m_cycleRepetition))
                            ) {
                            fbFrame = f;
                            break;
                        }
                    }
                    if(fbFrame)
                    {
                        id.flexrayId.offset= fbFrame->m_baseCycle;
                        id.flexrayId.repetition=fbFrame->m_cycleRepetition;
                        framename=fbFrame->name().toStdString();
                    }
                }
            }
        }
    }
    else if(autosarArxmlFile)
    {
        if(id.flexrayId.repetition) //repetition有值，为接收的帧
        {
            auto fbFrame=autosarArxmlFile->getFbFrame(id.flexrayId.slotId,id.flexrayId.offset,id.flexrayId.repetition);
            if(fbFrame)
                framename=fbFrame->name;
        }
        else
        {
            auto fbFrame=autosarArxmlFile->getFbFrame(id.flexrayId.slotId,cyclecount);
            if(fbFrame)
                framename=fbFrame->name;
        }
    }
}


std::vector<uint8_t> ChnFibex::mkNoCounterMsgCmd(ASAM::FIBEX::FBFrame *fbFrame, int index, c_uint8_t option, c_uint8_t operateCode, c_uint8_t canBeSaved)
{
    uByteArray cmd;
    if(canBeSaved)
    {
        cmd.push_back(0x11);
    }
    else
        cmd.push_back(0x10);
    //flexray设定的index字段
    cmd.emplace_back(0x01);
    cmd.emplace_back(index);

    //counter 字段
    cmd.emplace_back(0);

    // [3]: 操作编码:
    //  - 0x00: Turn message XX XX ON
    //  - 0x01: Turn message XX XX OFF
    //  - 0x10: Delete message XX XX OFF
    //  - 0x30: Delete all messsages
    //  - 0xA0: Save all Time-Triggered messages
    cmd.emplace_back(operateCode);//操作编码

    // [4]:
    //- bit7: Reserved
    //- bit6: Payload Preamble Indicator
    //- bit5: Null Frame Indicator: 0: Null Frame; 1: Data Frame; ref: FR spec V2.1 4.2.3
    //- bit4: Sync Frame Indicator
    //- bit3: Startup Frame Indicator
    //- [2..0]: Frame_ID[10:8]

    char op=option<<3;
    op|=((fbFrame->m_slotId>>8)&0x07);
    cmd.emplace_back(op);
    // BYTE5[5]: Frame_ID[ 7:0]
    cmd.emplace_back(fbFrame->m_slotId);
    // BYTE[6]:
    // - [7..3]: Reserved
    //- bit2: Tx Flag: 0: Event Triggered, 1: Time Triggered
    //- bit1: Channel A
    //- bit0: Channel B
    char fg=0;
    SET_BIT(fg,2);
    /// @date: 2026.01.22 change by mahg
    /// @brief:option中bit6，7字段控制哪个通道发送
    if(option&0x80)
        SET_BIT(fg,1);
    if(option&0x40)
        SET_BIT(fg,0);
    //为了兼容以前的程序:在老程序中bit6，7没用，都为0，默认使用A通道发送
    if((option&0xc0)==0)
        SET_BIT(fg,1);
    cmd.emplace_back(fg);
    // BYTE[7]: Base Cycle
    cmd.emplace_back(fbFrame->m_baseCycle);
    // BYTE[8]: Repetition
    cmd.emplace_back(fbFrame->m_cycleRepetition);

    //BYTE[9-N]:数据
    uByteArray data;
    generateData(fbFrame->name(),data);
    cmd.insert(cmd.end(),data.begin(),data.end());
    if(data.size()>64)
    {
        cmd.push_back(0xf8);
        cmd.push_back(0xcc);
        cmd.push_back(0x80);
        cmd.push_back(0x10);
    }
    return cmd;
}

std::vector<uint8_t> ChnFibex::mkNoCounterMsgCmd(const FibexFrameKey &key, int index, c_uint8_t option, c_uint8_t operateCode, c_uint8_t canBeSaved, const uByteArray &data)
{
    uByteArray cmd;
    if(canBeSaved)
        cmd.push_back(0x11);
    else
        cmd.push_back(0x10);
    //flexray设定的index字段
    cmd.emplace_back(index>>8);
    cmd.emplace_back(index);

    //counter 字段
    cmd.emplace_back(0);

    // [3]: 操作编码:
    //  - 0x00: Turn message XX XX ON
    //  - 0x01: Turn message XX XX OFF
    //  - 0x10: Delete message XX XX OFF
    //  - 0x30: Delete all messsages
    //  - 0xA0: Save all Time-Triggered messages
    cmd.emplace_back(operateCode);//操作编码

    // [4]:
    //- bit7: Reserved
    //- bit6: Payload Preamble Indicator
    //- bit5: Null Frame Indicator: 0: Null Frame; 1: Data Frame; ref: FR spec V2.1 4.2.3
    //- bit4: Sync Frame Indicator
    //- bit3: Startup Frame Indicator
    //- [2..0]: Frame_ID[10:8]

    char op=option<<3;
    op|=((key.m_slotId>>8)&0x07);
    cmd.emplace_back(op);
    // BYTE5[5]: Frame_ID[ 7:0]
    cmd.emplace_back(key.m_slotId);
    // BYTE[6]:
    // - [7..3]: Reserved
    //- bit2: Tx Flag: 0: Event Triggered, 1: Time Triggered
    //- bit1: Channel A
    //- bit0: Channel B
    char fg=0;
    SET_BIT(fg,2);
    /// @date: 2026.01.22 change by mahg
    /// @brief:option中bit6，7字段控制哪个通道发送
    if(option&0x80)
        SET_BIT(fg,1);
    if(option&0x40)
        SET_BIT(fg,0);
    //为了兼容以前的程序:在老程序中bit6，7没用，都为0，默认使用A通道发送
    if((option&0xc0)==0)
        SET_BIT(fg,1);
    cmd.emplace_back(fg);
    // BYTE[7]: Base Cycle
    cmd.emplace_back(key.m_baseCycle);
    // BYTE[8]: Repetition
    cmd.emplace_back(key.m_cycleRepetition);

    //BYTE[9-N]:数据
    cmd.insert(cmd.end(),data.begin(),data.end());
    /// @date: 2024.03.27 change by mahg
    /// @brief:flexray长帧
    if(data.size()>64)
    {
        cmd.push_back(0xf8);
        cmd.push_back(0xcc);
        cmd.push_back(0x80);
        cmd.push_back(0x10);
    }
    return cmd;
}

std::vector<uint8_t> ChnFibex::mkCounterMsgCmd(ASAM::FIBEX::FBFrame *fbFrame, int index, int counter, c_uint8_t option , c_uint8_t operateCode, c_uint8_t canBeSaved, const std::vector<uint8_t> &data)
{
    uByteArray cmd;
    if(canBeSaved)
        cmd.push_back(0x11);
    else
        cmd.push_back(0x10);
    //flexray设定的index字段
    cmd.emplace_back(index>>8);
    cmd.emplace_back(index);

    //counter 字段
    cmd.emplace_back(counter);

    // [3]: 操作编码:
    //  - 0x00: Turn message XX XX ON
    //  - 0x01: Turn message XX XX OFF
    //  - 0x10: Delete message XX XX OFF
    //  - 0x30: Delete all messsages
    //  - 0xA0: Save all Time-Triggered messages
    cmd.emplace_back(operateCode);//操作编码

    // [4]:
    //- bit7: Reserved
    //- bit6: Payload Preamble Indicator
    //- bit5: Null Frame Indicator: 0: Null Frame; 1: Data Frame; ref: FR spec V2.1 4.2.3
    //- bit4: Sync Frame Indicator
    //- bit3: Startup Frame Indicator
    //- [2..0]: Frame_ID[10:8]

    char op=option<<3;
    op|=((fbFrame->m_slotId>>8)&0x7);
    cmd.emplace_back(op);
    // BYTE5[5]: Frame_ID[ 7:0]
    cmd.emplace_back(fbFrame->m_slotId);
    // BYTE[6]:
    // - [7..3]: Reserved
    //- bit2: Tx Flag: 0: Event Triggered, 1: Time Triggered
    //- bit1: Channel A
    //- bit0: Channel B
    char fg=0;
    SET_BIT(fg,2);
    /// @date: 2026.01.22 change by mahg
    /// @brief:option中bit6，7字段控制哪个通道发送
    if(option&0x80)
        SET_BIT(fg,1);
    if(option&0x40)
        SET_BIT(fg,0);
    //为了兼容以前的程序:在老程序中bit6，7没用，都为0，默认使用A通道发送
    if((option&0xc0)==0)
       SET_BIT(fg,1);
    //------------
    cmd.emplace_back(fg);
    // BYTE[7]: Base Cycle
    cmd.emplace_back(fbFrame->m_baseCycle);
    // BYTE[8]: Repetition
    cmd.emplace_back(fbFrame->m_cycleRepetition);

    //BYTE[9-N]:数据
    cmd.insert(cmd.end(),data.begin(),data.end());
    /// @date: 2024.03.27 change by mahg
    /// @brief:flexray长帧问题
    if(data.size()>64)
    {
        cmd.push_back(0xf8);
        cmd.push_back(0xcc);
        cmd.push_back(0x80);
        cmd.push_back(0x10);
    }
    return cmd;
}

int ChnFibex::generateData(const QString &frameName, uByteArray &arr)
{
    if(fibexFile)
    {
        ASAM::FIBEX::FBFrame *fbFrame = FBFramesInfoMap[frameName];
        if(!fbFrame)
            return NAME_NOT_FOUND_IN_DATABASE;
        arr.resize(fbFrame->byteLength());
        double value;
        for(auto& pSignal : fbFrame->m_signals) {
            pSignal->getSigCurRawValue(value);
            pSignal->encode(reinterpret_cast<uint8_t *>(arr.data()), static_cast<uint64_t>(value));
        }
        return SUCCESS;
    }
    else if(autosarArxmlFile){
        auto fb=autosarArxmlFile->getFbFrame(frameName.toStdString());
        if(!fb)
            return NAME_NOT_FOUND_IN_DATABASE;
        uByteArray data(fb->length,0);
        for(auto & pdu:fb->containPdus)
        {
            pdu->encodeToFrameData(data.data(),data.size());
        }
        arr.swap(data);
        return SUCCESS;
    }
    return OTHER_UNKNOWN_ERROR;
}

int ChnFibex::setSigPhyValueToFrameRaw(const QString &frameName, const QString &sigName, double value, uint8_t *data, const uint16_t len)
{
    if(fibexFile)
    {
        auto ptr=FBFramesInfoMap[frameName];
        if (!ptr)
            return NAME_NOT_FOUND_IN_DATABASE;
        if(len<ptr->byteLength())
            return ERR_FUNCTION_WRONG_PARAMIT;
        ASAM::FIBEX::FBSignal *pSig = getSignalFromFrame(FBFramesInfoMap[frameName], sigName.toStdString());
        if (pSig == nullptr)
            return SIGNAL_NAME_NOT_FOUND;
        pSig->encodePhy(data,value);
        return SUCCESS;
    }
    else if(autosarArxmlFile)
    {
        auto ptr= autosarArxmlFile->getFlexraySignalByName(sigName.toStdString());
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

int ChnFibex::setSigRawValueToFrameRaw(const QString &frameName, const QString &sigName, uint64_t value, uint8_t *data, const uint16_t len)
{
    if(fibexFile)
    {
        auto ptr=FBFramesInfoMap[frameName];
        if (!ptr)
            return NAME_NOT_FOUND_IN_DATABASE;
        if(len<ptr->byteLength())
            return ERR_FUNCTION_WRONG_PARAMIT;
        ASAM::FIBEX::FBSignal *pSig = getSignalFromFrame(FBFramesInfoMap[frameName], sigName.toStdString());
        if (pSig == nullptr)
            return SIGNAL_NAME_NOT_FOUND;
        pSig->encode(data,value);
        return SUCCESS;
    }
    else if(autosarArxmlFile)
    {
        auto ptr= autosarArxmlFile->getFlexraySignalByName(sigName.toStdString());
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

int ChnFibex::setSigPhyValue(const QString &frameName, const QString &sigName, double phyvalue)
{
    if(fibexFile)
    {
        ASAM::FIBEX::FBFrame *fbFrame = FBFramesInfoMap[QString(frameName)];
        ASAM::FIBEX::FBSignal *pSignal;
        pSignal = getSignalFromFrame(fbFrame, sigName.toStdString());
        if (pSignal == nullptr) {
            return SIGNAL_NAME_NOT_FOUND;
        }
        pSignal->setSigRawValue(pSignal->physicalToRawValue(phyvalue));
        pSignal->setSigPhyValue(phyvalue);
        return SUCCESS;
    }
    else if(autosarArxmlFile){
        auto sig=autosarArxmlFile->getFlexraySignalByName(sigName.toStdString());
        if(!sig)
            return SIGNAL_NAME_NOT_FOUND;
        sig->initRawValue.uintRaw=sig->convertPhysicalToRaw(phyvalue);
        return SUCCESS;
    }
    return OTHER_UNKNOWN_ERROR;
}

int ChnFibex::setSigRawValue(const QString &frameName, const QString &sigName, c_uint64_t rawValue)
{
    if(fibexFile)
    {
        ASAM::FIBEX::FBFrame *fbFrame = FBFramesInfoMap[QString(frameName)];
        ASAM::FIBEX::FBSignal *pSignal;
        pSignal = getSignalFromFrame(fbFrame, sigName.toStdString());
        if (pSignal == nullptr) {
            return SIGNAL_NAME_NOT_FOUND;
        }
        if (rawValue < pSignal->minimumRawValue() || rawValue > pSignal->maximumRawValue())
            return VALUE_OVER_RANGE;
        pSignal->setSigRawValue(rawValue);
        pSignal->setSigPhyValue(pSignal->rawToPhysicalValue(rawValue));
        return SUCCESS;
    }
    else if(autosarArxmlFile){
        auto sig=autosarArxmlFile->getFlexraySignalByName(sigName.toStdString());
        if(!sig)
            return SIGNAL_NAME_NOT_FOUND;
        sig->initRawValue.uintRaw=rawValue;
        return SUCCESS;
    }
    return OTHER_UNKNOWN_ERROR;
}

int ChnFibex::getSigPhyValue(const QString &frameName, const QString &sigName, double *value)
{
    if(fibexFile)
    {
        ASAM::FIBEX::FBFrame *fbFrame = FBFramesInfoMap[QString(frameName)];
        ASAM::FIBEX::FBSignal *pSignal;
        pSignal = getSignalFromFrame(fbFrame, sigName.toStdString());
        if (pSignal == nullptr) {
            return SIGNAL_NAME_NOT_FOUND;
        }
        *value= pSignal->getSigCurPhyValue();
        return SUCCESS;
    }
    else if(autosarArxmlFile){
        auto sig=autosarArxmlFile->getFlexraySignalByName(sigName.toStdString());
        if(!sig)
            return SIGNAL_NAME_NOT_FOUND;
        *value=sig->convertRawToPhysical(sig->initRawValue.uintRaw);
        return SUCCESS;
    }
    return OTHER_UNKNOWN_ERROR;
}

int ChnFibex::getSigRawValue(const QString &frameName, const QString &sigName, c_uint64_t *value)
{
    if(fibexFile)
    {
    ASAM::FIBEX::FBFrame *fbFrame = FBFramesInfoMap[QString(frameName)];
    ASAM::FIBEX::FBSignal *pSignal;
    pSignal = getSignalFromFrame(fbFrame, sigName.toStdString());
    if (pSignal == nullptr) {
        return SIGNAL_NAME_NOT_FOUND;
    }
    double raw;
    pSignal->getSigCurRawValue(raw);
    *value=raw;
    return SUCCESS;
    }
    else if(autosarArxmlFile){
        auto sig=autosarArxmlFile->getFlexraySignalByName(sigName.toStdString());
        if(!sig)
            return SIGNAL_NAME_NOT_FOUND;
        *value=sig->initRawValue.uintRaw;
        return SUCCESS;
    }
    return OTHER_UNKNOWN_ERROR;
}

void ChnFibex::getAllFrameNames(QStringList &list)
{
    if(fibexFile){
        for(auto&fr: FBFramesInfoMap)
        {
            list<<fr->name();
        }
    }
    else if(autosarArxmlFile){
        auto& frs=autosarArxmlFile->getAllFlexrayFrames();
        for(auto&fr: frs)
        {
            list<<QString::fromStdString(fr.second->name);
        }
    }
}

void ChnFibex::getAllFrameNamesInEcu(const QString &ecuname, QStringList &list, bool isOut)
{
    if(fibexFile){
        auto frmes=FBFrmsInNodeMap.value(ecuname);
        if(isOut)
        {
            for (auto& FBFrame : frmes.outputFrames) {
                list<<FBFrame->name();
            }
        }
        else
        {
            for (auto& FBFrame : frmes.inputFrames) {
                list<<FBFrame->name();
            }
        }
    }
    else if(autosarArxmlFile){
        auto ecu=autosarArxmlFile->getFlexrayNodeByName(ecuname.toStdString());
        if(!ecu)
            return;
        if(isOut){
            for(auto& fm:ecu->txFrames)
            {
                list<<QString::fromStdString(fm->name);
            }
        }
        else
        {
            for(auto& fm:ecu->rxFrames)
            {
                list<<QString::fromStdString(fm->name);
            }
        }

    }
}

void ChnFibex::getAllSignalNames(QStringList &list)
{
    if(fibexFile){
        for (auto& FBFrame : FBFramesInfoMap) {
            for (auto& FBSig : FBFrame->m_signals) {
                list<<FBSig->name();
            }
        }
    }
    else if(autosarArxmlFile)
    {
        auto& fms=autosarArxmlFile->getAllFlexrayFrames();
        for(auto& fb:fms){
            for(auto& pdu:fb.second->containPdus)
            {
                for(auto& sig:pdu->containSignals)
                    list<<QString::fromStdString(sig->name);
            }
        }
    }
}

int ChnFibex::getSigsInFrame(const QString &frameName, QStringList &list)
{
    if(fibexFile){
        auto f=FBFramesInfoMap.value(frameName);
        if(!f)
            return NAME_NOT_FOUND_IN_DATABASE;
        for (auto& FBSig : f->m_signals) {
            list<<FBSig->name();
        }
        return SUCCESS;
    }
    else if(autosarArxmlFile){
        auto fm=autosarArxmlFile->getFbFrame(frameName.toStdString());
        if(!fm)
            return  NAME_NOT_FOUND_IN_DATABASE;
        for(auto& pdu:fm->containPdus)
        {
            for(auto& sig:pdu->containSignals)
                list<<QString::fromStdString(sig->name);
        }
        return SUCCESS;
    }
    return OTHER_UNKNOWN_ERROR;
}

int ChnFibex::getFrFrameInfo(const QString &frameName, FibexFrameInfo *msgInfo)
{
    if(fibexFile){
        bool isInOneNode = false;
        quint8 i = 0;
        for (auto iter = FBFrmsInNodeMap.cbegin(); iter != FBFrmsInNodeMap.cend(); iter++) {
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
            if (FBFramesInfoMap.contains(frameName)) {
                ASAM::FIBEX::FBFrame* FbFrame = FBFramesInfoMap[frameName];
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
    else if(autosarArxmlFile){
        return UNKNOWN_DATABASE_TYPE;
    }
    return OTHER_UNKNOWN_ERROR;
}

int ChnFibex::getFrSignalInfo(const QString &sigName, FibexSignalInfo *sigInfo)
{
    if(fibexFile){
         quint8 k = 0;
        for (auto iter = FBFrmsInNodeMap.cbegin(); iter != FBFrmsInNodeMap.cend(); iter++) {
            for (auto pFrame : iter.value().outputFrames) {
                for (auto& pSignal : pFrame->m_signals) {
                    if (pSignal->name()== sigName) {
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
                    if (pSignal->name() == sigName) {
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
    else if(autosarArxmlFile){
        return UNKNOWN_DATABASE_TYPE;
    }
    return OTHER_UNKNOWN_ERROR;
}

int ChnFibex::getFrMsgIdByName(const QString &frameName, MessageID &id)
{
    if(fibexFile)
    {
        ASAM::FIBEX::FBFrame *fbFrame = FBFramesInfoMap[QString(frameName)];
        if (fbFrame == nullptr) {
            return NAME_NOT_FOUND_IN_DATABASE;
        }

        id.flexrayId.slotId=fbFrame->m_slotId;
        id.flexrayId.offset=fbFrame->m_baseCycle;
        id.flexrayId.repetition=fbFrame->m_cycleRepetition;

        return SUCCESS;
    }
    else if(autosarArxmlFile){
        auto fm=autosarArxmlFile->getFbFrame(frameName.toStdString());
        if(!fm)
            return NAME_NOT_FOUND_IN_DATABASE;
        id.flexrayId.slotId=fm->slotId;
        id.flexrayId.offset=fm->offset;
        id.flexrayId.repetition=fm->repetation;
        return SUCCESS;
    }
    return OTHER_UNKNOWN_ERROR;
}
