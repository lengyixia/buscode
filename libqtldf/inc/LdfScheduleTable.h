#ifndef LDFSCHEDULETABLE_H
#define LDFSCHEDULETABLE_H

#include "vector_ldf_export.h"
#include "platform.h"
#include "LdfFrame.h"

namespace ASAM {
namespace LDF {

typedef QHash<QString, double> DelayList;

struct CommandInfo
{
//    LdfFrameType frameType;
    double slotTime;
    quint8 id;
    QString name;
    QString extraInfo;
};

class VECTOR_LDF_EXPORT LdfScheduleTable
{
public:
    LdfScheduleTable() = default;
    LdfScheduleTable(const QString &name, const DelayList delays);
    ~LdfScheduleTable() = default;

    void setDelays(const DelayList &list) { m_delays = list; }
    void setCommandInfos(const QList<CommandInfo> &commandInfos) { m_commandInfos = commandInfos; }

    DelayList delays() const { return m_delays; }
    QString name() const { return m_name; }
    QList<CommandInfo> commandInfos() const { return m_commandInfos; }

private:
    QString m_name;
    QList<QPair<QString, LdfFrameType>> m_commands;
    QHash<QString, QString> m_commandsInfo;
    DelayList m_delays; //QString:name, double:delay time
    QList<CommandInfo> m_commandInfos;
};

}
}

#endif // LDFSCHEDULETABLE_H
