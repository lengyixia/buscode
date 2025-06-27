#include "traceitem.h"
#include "busdataframe.h"
#include "utils.h"
#include "projectobject.h"

TraceItem::TraceItem(int level,const std::shared_ptr<BusDataFrame> &m_dataFrame,TraceItem *pItem)
    : m_parentItem(pItem)
    , m_level(level)
    , m_dataFrame(m_dataFrame)
{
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

void TraceItem::insertChild(TraceItem *child, int row)
{
    child->m_row = row;
    m_childItems.insert(row,child);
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
    if(m_level == 1)
    {
        switch (column)
        {
            case 0: return "";
            case 1: return m_dataFrame->getNodeName();
            case 2: return m_dataFrame->vChnName;
            case 3: return m_dataFrame->getIdStr();
            case 4: return m_dataFrame->getCycleStr();
            case 5: return m_dataFrame->getFrameTypeStr();
            case 6: return m_dataFrame->getBrsStr();
            case 7: return m_dataFrame->rxMsg->isTx ? "Tx" : "Rx";
            case 8: return m_dataFrame->rxMsg->dataLeng;
            case 9: return m_dataFrame->getLinChecksum();
            case 10: return m_dataFrame->getInfo();
            case 11:return QByteArray((char*)m_dataFrame->rxMsg->data,m_dataFrame->rxMsg->dataLeng)
                                                                        .toHex(' ').toUpper();
        }
    }
    return column < m_data.size() ? m_data[column] : QVariant();
}

void TraceItem::setData(int column, const QVariant &value)
{
    if(column<m_data.size())
    {
        m_data[column] = value;
    }
}

void TraceItem::changeText(int row, const std::shared_ptr<BusDataFrame> &dataframe)
{
    TraceItem *cItem = m_childItems[row];
    cItem->m_dataFrame = dataframe;
}

bool TraceItem::isDiagnoseItem()
{
    return m_dataFrame->isDiagnoseData();
}
