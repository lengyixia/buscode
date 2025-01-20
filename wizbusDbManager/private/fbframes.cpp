#include "fbframes.h"
#include "wizbus_error.h"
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

ChnFibex::ChnFibex(const std::string &chname):fibexFile(nullptr),m_ChnName(chname)
{

}

ChnFibex::~ChnFibex()
{
    if(!isUserFibex&&fibexFile)
        delete fibexFile;
}

bool ChnFibex::loadFibex(const char *fibexPath)
{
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

std::function<void (int,wizbus::MessageID &, std::string &)> ChnFibex::getCalcIdFunc()
{
    return std::bind(&ChnFibex::CalcFrMesageId,this,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3);
}

int ChnFibex::calSignalRawValue(const QString frameName, const QString sigName, const uint8_t *data,uint16_t dataLen,uint64_t& ret)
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

int ChnFibex::calSignalPhyValue(const QString frameName, const QString sigName, const uint8_t *data, uint16_t dataLen, double &ret)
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

ASAM::FIBEX::File* ChnFibex::getFibex() const
{
    return fibexFile;
}

void coutVectorData(const std::vector<uint8_t> &data, const std::string &head)
{
    qDebug()<<QString::fromStdString(head)<<QByteArray((char*)data.data(),data.size()).toHex(' ');
}

void ChnFibex::setFibex(File *file)
{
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

int ChnFibex::mkSendFrameCmd(const QString &frameName, int index,wb_uint8_t option ,std::vector<wbByteArray>& cmdList)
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
        cmdList.push_back(mkNoCounterMsgCmd(fbFrame,index,option));
    } else {
        auto data = generateData(fbFrame);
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
            cmdList.emplace_back(mkCounterMsgCmd(fbFrame,index,counter,option,data));
        }
    }
    return SUCCESS;
}

int ChnFibex::mkSendFrameCmd(const FibexFrameKey &key,
                             int index,
                             wb_uint8_t option,
                             const wbByteArray &txdata,
                             std::vector<wbByteArray> &cmdList)
{
    auto chanel=fibexFile->fibex()->getChannelByName();
    auto fbFrame=chanel->m_frames.value(key,nullptr);
    if(!fbFrame){ //数据库中没这帧数据
        cmdList.push_back(mkNoCounterMsgCmd(key,index,option,txdata));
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
            cmdList.push_back(mkNoCounterMsgCmd(key,index,option,txdata));
        } else {
            if(txdata.size()<fbFrame->byteLength())
            {
             cmdList.push_back(mkNoCounterMsgCmd(key,index,option,txdata));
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
                    cmdList.emplace_back(mkCounterMsgCmd(fbFrame,index,counter,option,data));
                }
            }
        }
        return SUCCESS;
    }

}


void ChnFibex::CalcFrMesageId(int cyclecount, wizbus::MessageID &id, std::string &framename)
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

                for (auto f : matchedFrames) {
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


std::vector<uint8_t> ChnFibex::mkNoCounterMsgCmd(ASAM::FIBEX::FBFrame *fbFrame, int index, wb_uint8_t option)
{
    wbByteArray cmd{0x10};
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
    cmd.emplace_back(0x00);//操作编码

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
    SET_BIT(fg,1);
    cmd.emplace_back(fg);
    // BYTE[7]: Base Cycle
    cmd.emplace_back(fbFrame->m_baseCycle);
    // BYTE[8]: Repetition
    cmd.emplace_back(fbFrame->m_cycleRepetition);

    //BYTE[9-N]:数据
    auto data=generateData(fbFrame);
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

std::vector<uint8_t> ChnFibex::mkNoCounterMsgCmd(const FibexFrameKey &key, int index, wb_uint8_t option, const wbByteArray &data)
{
    wbByteArray cmd{0x10};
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
    cmd.emplace_back(0x00);//操作编码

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

std::vector<uint8_t> ChnFibex::mkCounterMsgCmd(ASAM::FIBEX::FBFrame *fbFrame, int index, int counter,wb_uint8_t option ,const std::vector<uint8_t> &data)
{
    wbByteArray cmd{0x10};
    //flexray设定的index字段
    cmd.emplace_back(0x01);
    cmd.emplace_back(index);

    //counter 字段
    cmd.emplace_back(counter);

    // [3]: 操作编码:
    //  - 0x00: Turn message XX XX ON
    //  - 0x01: Turn message XX XX OFF
    //  - 0x10: Delete message XX XX OFF
    //  - 0x30: Delete all messsages
    //  - 0xA0: Save all Time-Triggered messages
    cmd.emplace_back(0x00);//操作编码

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
    SET_BIT(fg,1);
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

std::vector<uint8_t> ChnFibex::generateData(ASAM::FIBEX::FBFrame *fbFrame)
{
    std::vector<uint8_t> data(fbFrame->byteLength(), 0);
    double value;
    for(auto& pSignal : fbFrame->m_signals) {
        pSignal->getSigCurRawValue(value);
        pSignal->encode(reinterpret_cast<uint8_t *>(data.data()), static_cast<uint64_t>(value));
    }
    return data;
}

int ChnFibex::setSigPhyValueToFrameRaw(const QString frameName, const QString sigName, double value, uint8_t *data, const uint16_t len)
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

int ChnFibex::setSigRawValueToFrameRaw(const QString frameName, const QString sigName, uint64_t value, uint8_t *data, const uint16_t len)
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
