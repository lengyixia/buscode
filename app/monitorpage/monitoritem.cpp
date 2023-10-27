#include "monitoritem.h"

MonitorItem::MonitorItem(int level, const QList<QVariant> &data, MonitorItem *pItem)
    : m_parentItem(pItem)
    , m_level(level)
    , m_data(data)
{
}

MonitorItem::~MonitorItem()
{
    removeChilds();
}

void MonitorItem::appendChild(MonitorItem *child)
{
    m_row  = m_childItems.size();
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
    return column < m_data.size() ? m_data[column] : QVariant();
}
