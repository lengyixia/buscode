#include "traceitem.h"
#include "busdataframe.h"
#include "utils.h"
#include "projectobject.h"

TraceItem::TraceItem(int level,const std::shared_ptr<BusDataFrame> &m_dataFrame,TraceItem *pItem)
    : m_parentItem(pItem)
    , m_level(level)
    , m_dataFrame(m_dataFrame)
{
    setDataList(m_dataFrame);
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

void TraceItem::setDataList(const std::shared_ptr<BusDataFrame> &dataFrame)
{
    m_dataFrame = dataFrame;
    QString brsText = dataFrame->frametype == BusDataFrame::FrameType::Can ?
                     (dataFrame->isbrs ? "Yes" : "No") : "";

    m_data.clear();
    m_data << ""                //第一个是时间,外部会根据模式取时间，这里仅占位
           << dataFrame->msgname
           << dataFrame->vname
           << Utils::Base::formatHexNum(dataFrame->id)
           << dataFrame->getFrameTypeStr()
           << brsText
           << (dataFrame->istx ? "Tx" : "Rx")
           << dataFrame->datalen
           << dataFrame->info
           << QString(dataFrame->data.toHex(' ')).toUpper();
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
    cItem->setDataList(dataframe);
    auto frame = cItem->m_dataFrame;
    frame->absolutTime = dataframe->absolutTime;
    frame->relativeTime = dataframe->relativeTime;
    frame->currentTime = dataframe->currentTime;
}
