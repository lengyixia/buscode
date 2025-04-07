#include "someiptraceitem.h"

SomeipTraceItem::SomeipTraceItem(int level,const std::shared_ptr<EthernetDataFrame> &dataFrame,SomeipTraceItem *pItem)
    : m_parentItem(pItem)
    , m_dataFrame(dataFrame)
    , m_level(level)
{

}

SomeipTraceItem::SomeipTraceItem(int level, const QList<QVariant> &data, SomeipTraceItem *pItem)
    : m_parentItem(pItem)
    , m_level(level)
    , m_data(data)
{

}

void SomeipTraceItem::appendChild(SomeipTraceItem *child)
{
    child->m_row = m_childItems.size();
    m_childItems.append(child);
}

void SomeipTraceItem::insertChild(SomeipTraceItem *child, int row)
{
    child->m_row = row;
    m_childItems.insert(row,child);
}

void SomeipTraceItem::removeChilds()
{
    qDeleteAll(m_childItems);
    m_childItems.clear();
}

void SomeipTraceItem::removeChilds(int position, int count)
{
    if(position < 0 || position + count > m_childItems.size()) return;
    for(int i =0;i<count;++i)
        delete m_childItems.takeAt(position);
}

QVariant SomeipTraceItem::data(int column)
{
    if(m_level == 1)
    {
        switch (column)
        {
            case 0: return "";
            case 1: return "";
            case 2: return "";
            case 3: return "";
            case 4: return "";
            case 5: return "";
            case 6: return "";
            case 7: return "";
            case 8: return "";
            case 9: return "";
            case 10: return "";
            case 11:return "";
        }
    }
    return column < m_data.size() ? m_data[column] : QVariant();
}

void SomeipTraceItem::setData(int column, const QVariant &value)
{
    if(column<m_data.size())
    {
        m_data[column] = value;
    }
}

void SomeipTraceItem::changeText(int row, const std::shared_ptr<EthernetDataFrame> &dataframe)
{
    SomeipTraceItem *cItem = m_childItems[row];
    cItem->m_dataFrame = dataframe;
}






