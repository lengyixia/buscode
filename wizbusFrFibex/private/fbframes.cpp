#include "fbframes.h"
#include "./froperator.h"
#include "usermanager.h"

using namespace ASAM::FIBEX;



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
    return siga->m_bitPosition<sigb->m_bitPosition;
}

ChnFibex::ChnFibex(const std::string &chname):m_ChnName(chname)
{

}

ChnFibex::~ChnFibex()
{
    Usermanager->delFrIdCalcFunc(m_ChnName);
}

bool ChnFibex::loadFibex(const char *fibexPath)
{
    fibexFile.reset(new ASAM::FIBEX::File);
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
    }

    auto func=std::bind(&ChnFibex::CalcFrMesageId,this,std::placeholders::_1,std::placeholders::_2);
    Usermanager->registerFrIdCalcFunc(m_ChnName,func);
    return res;
}

uint64_t ChnFibex::getSignalRawValue(const QString frameName, const QString sigName, const uint8_t *data)
{
    if (!FBFramesInfoMap.contains(frameName)) return -1;
    ASAM::FIBEX::FBSignal *pSig = getSignalFromFrame(FBFramesInfoMap[frameName], sigName.toStdString());
    if (pSig == nullptr) return LLONG_MAX;
    return pSig->decode(data);
}

double ChnFibex::getSignalPhyValue(const QString frameName, const QString sigName,const uint8_t *data)
{
    if (!FBFramesInfoMap.contains(frameName)) return -1;
    ASAM::FIBEX::FBSignal *pSig = getSignalFromFrame(FBFramesInfoMap[frameName], sigName.toStdString());
    if (pSig == nullptr) return LLONG_MAX;
    return pSig->decodePhy(data);
}

QSharedPointer<ASAM::FIBEX::File> ChnFibex::getFibex() const
{
    return fibexFile;
}

int ChnFibex::startSendFrame(const QString &frameName)
{
    auto cmdvec=makeSendFrMsgCmd(frameName);

    for(auto& cmd:cmdvec)
        Usermanager->sendChnSetCommand(m_ChnName,cmd,false);
    return 0;
}

int ChnFibex::stopSendFrame(const QString &frameName)
{
    ASAM::FIBEX::FBFrame *fbFrame =FBFramesInfoMap[QString(frameName)];
    if(!fbFrame)
        return -1;
    int index=requesetMsgIndex(fbFrame);
    if(index==-1)
        return -2;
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
    cmd.emplace_back(0x01);//操作编码
    return Usermanager->sendChnSetCommand(m_ChnName,cmd,false);
}

int ChnFibex::delFrame(const QString &frameName)
{
    ASAM::FIBEX::FBFrame *fbFrame =FBFramesInfoMap[QString(frameName)];
    if(!fbFrame)
        return -1;
    int index=requesetMsgIndex(fbFrame,true);
    if(index==-1)
        return -2;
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
    cmd.emplace_back(0x10);//操作编码
    return Usermanager->sendChnSetCommand(m_ChnName,cmd,false);
}

int ChnFibex::saveFrame(const QString &frameName)
{
    ASAM::FIBEX::FBFrame *fbFrame =FBFramesInfoMap[QString(frameName)];
    if(!fbFrame)
        return -1;
    int index=requesetMsgIndex(fbFrame,false);
    if(index==-1)
        return -2;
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
    cmd.emplace_back(0xA0);//操作编码
    return Usermanager->sendChnSetCommand(m_ChnName,cmd,false);
}

void ChnFibex::CalcFrMesageId(wizbus::MessageID &id, std::string &framename)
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
            QList<ASAM::FIBEX::FBFrame*> matchedFrames = chn->m_slotFrames.values(id.flexrayId.slotId);
            ASAM::FIBEX::FBFrame *fbFrame = NULL;
            for (auto f : matchedFrames) {
                if (!((id.flexrayId.cycleCount - f->m_baseCycle) % (f->m_cycleRepetition))
                    ) {
                    fbFrame = f;
                    break;
                }
            }
            if(!fbFrame)
            {
                framename="";
                id.flexrayId.offset=0;
                id.flexrayId.repetition=0;
            }
            else
            {
                id.flexrayId.offset= fbFrame->m_baseCycle;
                id.flexrayId.repetition=fbFrame->m_cycleRepetition;
                framename=fbFrame->name().toStdString();
            }
        }
    }
}

std::vector<std::vector<uint8_t> > ChnFibex::makeSendFrMsgCmd(const QString &frameName)
{
    std::vector<std::vector<uint8_t>> cmdVector;
    ASAM::FIBEX::FBFrame *fbFrame =FBFramesInfoMap[QString(frameName)];
    if(!fbFrame)
        return cmdVector;
    int index=requesetMsgIndex(fbFrame);
    if(index==-1)
        return cmdVector;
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
        cmdVector.push_back(mkNoCounterMsgCmd(fbFrame,index));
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
            cmdVector.emplace_back(mkCounterMsgCmd(fbFrame,index,counter,data));
        }
    }
    return cmdVector;
}

int ChnFibex::requesetMsgIndex(FBFrame *fbFrame, bool willdel)
{
    MessageID id;
    id.flexrayId.slotId=fbFrame->m_slotId;
    id.flexrayId.offset=fbFrame->m_baseCycle;
    id.flexrayId.repetition=fbFrame->m_cycleRepetition;

    int index=-1;
    Usermanager->requestFrMsgIndex(m_ChnName,id,index,willdel);
    return index;
}

int ChnFibex::requesetMsgIndex(const wizbus::MessageID &id, bool willdel)
{
    int index=-1;
    Usermanager->requestFrMsgIndex(m_ChnName,id,index,willdel);
    return index;
}

std::vector<uint8_t> ChnFibex::mkNoCounterMsgCmd(ASAM::FIBEX::FBFrame *fbFrame, int index)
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

    char op=0;
    SET_BIT(op,5);
    op|=((fbFrame->m_slotId>>8)&0x03);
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
    return cmd;
}

std::vector<uint8_t> ChnFibex::mkCounterMsgCmd(ASAM::FIBEX::FBFrame *fbFrame, int index, int counter, const std::vector<uint8_t> &data)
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

    char op=0;
    SET_BIT(op,5);
    op|=((fbFrame->m_slotId>>8)&0x03);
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
    return cmd;
}

std::vector<uint8_t> ChnFibex::generateData(ASAM::FIBEX::FBFrame *fbFrame)
{
    std::vector<uint8_t> data(fbFrame->byteLength(), 0);
    double value;
    for(auto pSignal : fbFrame->m_signals) {
        pSignal->getSigCurRawValue(value);
        pSignal->encode(reinterpret_cast<uint8_t *>(data.data()), static_cast<uint64_t>(value));
    }
    return data;
}
