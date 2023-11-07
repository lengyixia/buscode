#include "traceitem.h"
#include "busdataframe.h"
#include "utils.h"
#include "projectobject.h"

TraceItem::TraceItem(int level,const std::shared_ptr<BusDataFrame> &m_dataFrame,TraceItem *pItem)
    : m_parentItem(pItem)
    , m_level(level)
    , m_dataFrame(m_dataFrame)
{
    m_data << QString::number(m_dataFrame->showTime,'f',3)
           << m_dataFrame->msgname
           << m_dataFrame->vname
           << Utils::Base::formatHexNum(m_dataFrame->id)
           << m_dataFrame->getFrameTypeStr()
           << (m_dataFrame->isbrs ? "Yes" : "No")
           << (m_dataFrame->istx ? "Tx" : "Rx")
           << m_dataFrame->datalen
           << m_dataFrame->info
           << m_dataFrame->data.toHex(' ');
}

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
    child->m_row  = m_childItems.size();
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

void TraceItem::changeTime(int row, double time)
{
    m_childItems[row]->m_data[0] = QString::number(time,'f',3);
}
