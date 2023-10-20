#ifndef MONITORFILTERDATA_H
#define MONITORFILTERDATA_H

#include <QSet>
#include "monitoritem.h"

//保存需要过滤的数据
class MonitorFilterData
{
public:
    void addChnName(const QString &chnName) {m_chnNameSet.insert(chnName);}
    void addId(quint32 id) {m_idSet.insert(id);}
    void addFrameType(MonitorRow::FrameType type) {m_frameTypeSet.insert(type);}
    void addIsTx(bool isTx) {m_isTxSet.insert(isTx);}

    void delChnName(const QString &chnName) {m_chnNameSet.remove(chnName);}
    void delId(quint32 id) {m_idSet.remove(id);}
    void delFrameType(MonitorRow::FrameType type) {m_frameTypeSet.remove(type);}
    void delIsTx(bool isTx) {m_isTxSet.remove(isTx);}

    bool contains(const QString &chnName) {return m_chnNameSet.contains(chnName);}
    bool contains(quint32 id) {return m_idSet.contains(id);}
    bool contains(int type) {return m_frameTypeSet.contains(MonitorRow::FrameType(type));}
    bool contains(bool isTx) {return m_isTxSet.contains(isTx);}

    bool isNeddShow(MonitorItem *item)
    {
        Q_ASSERT(item->getlevel()==1);
        MonitorRow *row = static_cast<MonitorRow*>(item->getData());
        return !(m_chnNameSet.contains(row->chnName) ||
                 m_idSet.contains(row->id) ||
                 m_frameTypeSet.contains(row->frameType) ||
                 m_isTxSet.contains(row->isTx));
    }

private:
    QSet<QString> m_chnNameSet;
    QSet<quint32> m_idSet;
    QSet<MonitorRow::FrameType> m_frameTypeSet;
    QSet<bool>    m_isTxSet;
};

#endif // MONITORFILTERDATA_H
