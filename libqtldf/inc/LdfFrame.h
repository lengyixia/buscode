#ifndef LDFFRAME_H
#define LDFFRAME_H

#include "vector_ldf_export.h"
#include "platform.h"

namespace ASAM {
namespace LDF {

class LdfSignal;
class LdfNode;
class LdfScheduleTable;

struct SignalOffset {
    quint8 offset;
    LdfSignal *signal;
};



class VECTOR_LDF_EXPORT LdfFrame
{
public:
    LdfFrame();
    LdfFrame(const QString &name, const quint8 &id, LdfNode *publisher,
             const quint8 &size, const QMap<QString, SignalOffset> &linSignals,
             const QMap<QString, LdfNode*> &subscribers);
    ~LdfFrame();

    QString name() const { return m_name; }
    quint8 id() const { return m_id; }
    quint8 size() const { return m_size; }
    const QMap<QString, SignalOffset>& mySignals() { return m_signals; }
    void encode(uint8_t *msgData, uint64_t rawValue, const QString &sigName) const;
    uint64_t decode(const uint8_t *raw, const QString &sigName) const;
    bool getTextValues(uint8_t *raw, const QString &sigName, QString &valueString, QString &valueDescription);
    bool isTxFrameForNode(const QString &nodeName);
    bool isRxFrameForNode(const QString &nodeName);

private:
    QString m_name;
    quint8 m_id;
    LdfNode *m_publisher;
    QMap<QString, LdfNode*> m_subscribers;
    quint8 m_size;
    QMap<QString, SignalOffset> m_signals;
    QMap<QString, quint8> m_signalOffset;
};

class VECTOR_LDF_EXPORT EventTriggeredFrame
{
public:
    EventTriggeredFrame() = default;
    EventTriggeredFrame(const quint8 &id, const QString &name, const QString &collisionTableName, const QList<LdfFrame *> &referenceFrames);
    ~EventTriggeredFrame() = default;

    void addReferenceFrame(LdfFrame *frame) { m_referenceFrames.push_back(frame); }

    QString name() const { return m_name; }
    QString collisionTableName() const { return m_collisionTableName; }
    quint8 id() const {return m_id; }

private:
    quint8 m_id;
    QString m_name;
    QString m_collisionTableName;
    LdfScheduleTable *m_pCollisionTable;
    QList<LdfFrame *> m_referenceFrames;
};

}
}

#endif // LDFFRAME_H
