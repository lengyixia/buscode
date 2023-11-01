#include "monitoritem.h"

MonitorItem::MonitorItem(int level, void *data, MonitorItem *parent)
    : m_parentItem(parent)
    , m_level(level)
    , m_data(data)
{
}

MonitorItem::~MonitorItem()
{
    removeChilds();
    if(m_level==1)
    {
        MonitorRow *row = static_cast<MonitorRow*>(m_data);
        delete row;
    }
}

void MonitorItem::appendChild(MonitorItem *child)
{
    child->setRow(m_childItems.size());
    m_childItems.append(child);
}

void MonitorItem::removeChilds()
{
    qDeleteAll(m_childItems);
    m_childItems.clear();
}

void MonitorItem::removeChilds(int position, int count)
{
    if(position < 0 || position + count > m_childItems.size()) return;
    for(int i =0;i<count;++i)
        delete m_childItems.takeAt(position);
}

QVariant MonitorItem::data(int column)
{
    if(m_level==1)
    {
        MonitorRow *m = static_cast<MonitorRow*>(m_data);
        switch (MonitorRow::MonitorColums(column))
        {
        case MonitorRow::TIME:
            return m->time;
        case MonitorRow::CHNNAME:
            return m->chnName;
        case MonitorRow::ID:
            return "0x" + QString::number(m->id,16).toUpper();
        case MonitorRow::FRAMETYPE:
            return MonitorRow::getFrameTypeStr(m->frameType);
        case MonitorRow::ISTX:
            return m->isTx ? "Tx" : "Rx";
        case MonitorRow::DATALEN:
            return m->data.size();
        case MonitorRow::DATA:
            return m->data.toHex(' ');
        }
    }

    return  QVariant();
}
