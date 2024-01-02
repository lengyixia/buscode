#ifndef FROPERATOR_H
#define FROPERATOR_H
#include "singleton.h"
#include "totalmessages.h"
#include "FBFrame.h"
#include "FBSignal.h"
#include "fbframes.h"
#include "wizbus_message.h"

#define FLEXRAY_CHANNEL_A    2
#define FLEXRAY_CHANNEL_B    1
#define FLEXRAY_CHANNEL_AB   3
#define FLEXRAY_TX           1
static char frmName[80];
using namespace wizbus;
static inline QByteArray generateData(ASAM::FIBEX::FBFrame *fbFrame)
{
    QByteArray data(fbFrame->byteLength(), 0);
    double value;
    for(auto pSignal : fbFrame->m_signals) {
        pSignal->getDefaultValue(value);
        pSignal->m_rawValue = value;
        pSignal->encode(reinterpret_cast<uint8_t *>(data.data()), static_cast<uint64_t>(value));
    }
    return data;
}

static inline void convertFBFrameToXlFrMsg(ASAM::FIBEX::FBFrame *fbFrame, TxDataMessage *msg)
{
    msg->m_Id.flexrayId.slotId = fbFrame->m_slotId;
    // msg->txMode = (xl_uint8_t)fbFrame->m_isTimeTriggered;
    msg->m_Id.flexrayId.offset = fbFrame->m_baseCycle;
    msg->m_Id.flexrayId.repetition = fbFrame->m_cycleRepetition;
    // msg->channel = FLEXRAY_CHANNEL_A;
    // msg->tx = FLEXRAY_TX;
    // msg->name = (xl_int8_t *)malloc(sizeof(xl_int8_t) * fbFrame->name().size() + 1);
    // memset(msg->name, 0, fbFrame->name().size() + 1);
    // memcpy(msg->name, fbFrame->name().toUtf8().data(), fbFrame->name().size());
    msg->dataLeng = fbFrame->byteLength();
    QByteArray dataTemp = generateData(fbFrame);
    msg->data = (wb_uint8_t *)malloc(sizeof(wb_uint8_t) * dataTemp.size() + 1);
    memset(msg->data, 0, dataTemp.size() + 1);
    memcpy(msg->data, (wb_uint8_t *)dataTemp.data(), dataTemp.size());
}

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

// static inline xl_msg_fr_t *getFrameByName(const xl_device_t *device, const QString frameName)
// {
//     xl_msg_fr_t *frMsg = nullptr;
//     if (totalMessages::isContain(device, frameName)) {
//         SPDLOG_DEBUG("totalMessage in");
//         frMsg = totalMessages::getFrame(device, frameName);
//     } else {
//         if (FBFrames::FBFramesInfoMap.contains(frameName)) {
//             SPDLOG_DEBUG("FBFramesInfo in");
//             SPDLOG_DEBUG("sizeof {}",sizeof (xl_msg_fr_t));
//             frMsg = (xl_msg_fr_t *)malloc(sizeof (xl_msg_fr_t));
//             frMsg->index = FRMSG_INVALID_INDEX;
// //            frMsg->channel = 2; // channel A:2  channel B:1  channel AB:3
//             convertFBFrameToXlFrMsg(FBFrames::FBFramesInfoMap[frameName], frMsg);
//             totalMessages::addFrameToTotalMessage(device, frameName, frMsg);
//         }
//     }
//     return frMsg;
// }

// static inline bool addFrRxFrameInfo(xl_msg_fr_t &frame)
// {
//     if (FBFrames::FBFramesInfoMap.isEmpty()) {
//         return false;
//     }
//     for (auto fbFrame : FBFrames::FBFramesInfoMap) {
//         if (frame.slotId == fbFrame->m_slotId &&
//             frame.cycleCount % fbFrame->m_cycleRepetition == fbFrame->m_baseCycle) {
//             frame.nameLength = fbFrame->name().size();
//             memset(frmName, 0, sizeof(char) * fbFrame->name().size() + 1);
//             memcpy(frmName, fbFrame->name().toLatin1().data(), fbFrame->name().size());
//             frame.name = frmName;
//             frame.repetition = fbFrame->m_cycleRepetition;
//             frame.offset = fbFrame->m_baseCycle;
//             frame.txMode = fbFrame->m_isTimeTriggered;
//             return true;
//         }
//     }
//     return false;
// }
#endif // FROPERATOR_H
