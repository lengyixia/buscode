#include "traceitem.h"

TraceItem::TraceItem(int level, const QList<QVariant> &data, TraceItem *pItem)
    : m_parentItem(pItem)
    , m_level(level)
    , m_data(data)
{
}

TraceItem::~TraceItem()
{
    removeChilds();
}

void TraceItem::appendChild(TraceItem *child)
{
    m_row  = m_childItems.size();
    m_childItems.append(child);
}

void TraceItem::removeChilds()
{
    qDeleteAll(m_childItems);
    m_childItems.clear();
}

void TraceItem::removeChilds(int position, int count)
{
    if(position < 0 || position + count > m_childItems.size()) return;
    for(int i =0;i<count;++i)
        delete m_childItems.takeAt(position);
}

QVariant TraceItem::data(int column)
{
    return column < m_data.size() ? m_data[column] : QVariant();
}
