#include "LdfFrame.h"
#include "LdfSignal.h"
#include "LdfScheduleTable.h"
#include <QDebug>

namespace ASAM {
namespace LDF {

LdfFrame::LdfFrame()
{

}

LdfFrame::LdfFrame(const QString &name,
                   const quint8 &id,
                   LdfNode *publisher,
                   const quint8 &size,
                   const QMap<QString, SignalOffset> &linSignals,
                   const QMap<QString, LdfNode*> &subscribers)
    : m_name(name),
      m_id(id),
      m_publisher(publisher),
      m_subscribers(subscribers),
      m_size(size),
      m_signals(linSignals)
{

}

LdfFrame::~LdfFrame()
{

}

void LdfFrame::encode(uint8_t *msgData, uint64_t rawValue, const QString &sigName) const
{
     if(!m_signals.contains(sigName)) {
         return;
     }
     LdfSignal *pSignal = m_signals.value(sigName).signal;
     unsigned int size = pSignal->size();
     unsigned int srcBit = m_signals.value(sigName).offset;
     unsigned int dstBit = 0;
     while(size > 0) {
         /* copy bit */
         if (rawValue & (1ULL << dstBit)) {
             msgData[srcBit / 8] |= (1<<(srcBit % 8));
         } else {
             msgData[srcBit / 8] &= ~(1<<(srcBit % 8));
         }
         /* calculate next position */
         ++srcBit;
         ++dstBit;
         --size;
     }
}

uint64_t LdfFrame::decode(const uint8_t *raw, const QString &sigName) const
{
    std::uint64_t retVal = 0;

    if (!m_signals.contains(sigName)) {
        return retVal;
    }

    LdfSignal *pSignal = m_signals.value(sigName).signal;
    unsigned int size = pSignal->size();

    unsigned int srcBit = m_signals.value(sigName).offset;
    unsigned int dstBit = 0;
    while(size > 0) {
        /* copy bit */
        if (raw[srcBit/8] & (1<<(srcBit%8))) {
            retVal |= (1ULL<<dstBit);
        }

        /* calculate next position */
        ++srcBit;
        ++dstBit;
        --size;
    }

    return retVal;
}

bool LdfFrame::getTextValues(uint8_t *raw, const QString &sigName, QString &valueString, QString &valueDescription)
{
    if (!m_signals.contains(sigName)) {
        return false;
    }

    LdfSignal *pSignal = m_signals.value(sigName).signal;
    uint64_t rawValue = decode(raw, sigName);

    if (pSignal->getValueDescription(rawValue, valueDescription)) {
        valueString = valueDescription;
        return true;
    }

    double phyValue = pSignal->rawToPhysicalValue(rawValue);

    valueString = QString::number(phyValue);

//    if (pSignal->getUnit() != "-") {
//        valueString += pSignal->getUnit();
//    }

    return true;
}

bool LdfFrame::isTxFrameForNode(const QString &nodeName)
{
    return m_publisher->name() == nodeName;
}

bool LdfFrame::isRxFrameForNode(const QString &nodeName)
{
    return m_subscribers.contains(nodeName);
}

EventTriggeredFrame::EventTriggeredFrame(const quint8 &id,
                                         const QString &name,
                                         const QString &collisionTableName,
                                         const QList<LdfFrame *> &referenceFrames)
    : m_id(id),
      m_name(name),
      m_collisionTableName(collisionTableName),
      m_referenceFrames(referenceFrames)
{

}

}
}

