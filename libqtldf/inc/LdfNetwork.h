#ifndef LDFNETWORK_H
#define LDFNETWORK_H

#include "vector_ldf_export.h"
#include "platform.h"
#include "LdfNode.h"
#include "LdfSignal.h"
#include "LdfFrame.h"
#include "LdfScheduleTable.h"

namespace ASAM {
namespace LDF {

//表示一个LDF文件中的网络，包含了LDF文件中定义的各种节点、信号、帧等信息。
class VECTOR_LDF_EXPORT LdfNetwork
{
public:
    LdfNetwork();
    ~LdfNetwork();

    QString name() const { return m_name; }
    QString protocolVersion() const { return m_protocolVersion; }
    QString languageVersion() const { return m_languageVersion; }
    double baudrate() const { return m_baudrate; }
    QMap<quint8, LdfFrame*> frames() const { return m_frames; }
    QMap<QString, LdfNode*> nodes() const { return m_nodes; }
    QMap<QString, LdfSignal*> ldfSignals() const { return m_signals; }
    QList<LdfScheduleTable*> scheduleTables() const { return m_scheduleTables; }

    void setName(const QString &name) { m_name = name; }
    void setProtocolVersion(const QString &protocolVersion) { m_protocolVersion = protocolVersion; }
    void setLanguageVersion(const QString &languageVersion) { m_languageVersion = languageVersion; }
    void setBaudrate(const double &baudrate) { m_baudrate = baudrate; }
//    void setMasterNode(LdfMasterNode *masterNode) { m_pMasterNode = masterNode; }

//    void addSlaveNode(const QString &nodeName, LdfSlaveNode *slaveNode) { m_slaveNodes.insert(nodeName, slaveNode); }
    void addNode(const QString &nodeName, LdfNode *node) { m_nodes.insert(nodeName, node); }
    void addSignal(const QString &signalName, LdfSignal *siganl) { m_signals.insert(signalName, siganl); }
    void addFrame(const quint8 &frameId, LdfFrame *frame) { m_frames.insert(frameId, frame); }
    void addSigEncodingRule(const QString &ruleName, LdfSigEncodingRule *rule) { m_sigEncodingRules.insert(ruleName, rule); }
    void addEventTriggeredFrame(const quint8 &frameId, EventTriggeredFrame *frame) { m_eventTriggeredFrames.insert(frameId, frame); }
    void addScheduleTable(const QString &/*tableName*/, LdfScheduleTable *table) { m_scheduleTables.append(table); }
    const QMap<QString, LdfNode*>& nodes() { return m_nodes; }
    LdfNode* getNodeByName(const QString &nodeName) { return ( m_nodes.contains(nodeName) ? m_nodes.value(nodeName) : nullptr); }
    LdfSignal* getSignalByName(const QString &signalName) { return (m_signals.contains(signalName) ? m_signals.value(signalName) : nullptr); }
    LdfFrame* getFrameById(const quint8 &frameId) {
        return (m_frames.contains(frameId) ? m_frames.value(frameId) : nullptr); }
    LdfFrame* getFrameByName(const QString &name) const;
    LdfSigEncodingRule* getSigEncodingRuleByName(const QString &ruleName) { return (m_sigEncodingRules.contains(ruleName) ? m_sigEncodingRules.value(ruleName) : nullptr); }
    EventTriggeredFrame* getEventTriggeredFrameByName(const QString &name);
    EventTriggeredFrame* getEventTriggeredFrameById(const quint8 &frameId) { return (m_eventTriggeredFrames.contains(frameId) ? m_eventTriggeredFrames.value(frameId) : nullptr); }

    QList<LdfFrame*> getTxFramesForNode(const QString &nodeName);
    QList<LdfFrame*> getRxFramesForNode(const QString &nodeName);

private:
    QString m_name;
    QString m_protocolVersion;
    QString m_languageVersion;
    double m_baudrate;

    QMap<QString, LdfNode*> m_nodes;
    QMap<QString, LdfSignal*> m_signals;
    QMap<quint8, LdfFrame*> m_frames;
    QMap<QString, LdfSigEncodingRule*> m_sigEncodingRules;
    QMap<quint8, EventTriggeredFrame*> m_eventTriggeredFrames;
    QList<LdfScheduleTable*> m_scheduleTables;
};

}
}

#endif // LDFNETWORK_H
