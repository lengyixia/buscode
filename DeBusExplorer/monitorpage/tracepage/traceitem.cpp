#include "traceitem.h"
#include "busdataframe.h"
#include "utils.h"
#include "projectobject.h"
#include "diagnosewindow.h"
#include <QHostAddress>
#include <QtNetwork>
#include "someiphelp.h"


TraceItem::TraceItem(int level,const std::shared_ptr<BusDataFrame> &m_dataFrame,TraceItem *pItem)
    : m_parentItem(pItem)
    , m_level(level)
    , m_dataFrame(m_dataFrame)
{
}

TraceItem::TraceItem(int level, const std::shared_ptr<DgDoIpData> &dataFrame, TraceItem *pItem)
    : m_parentItem(pItem)
    , m_level(level)
    , m_doipDataFrame(dataFrame)
{
}

TraceItem::TraceItem(int level, const std::shared_ptr<SomeIpRawData> &dataFrame, TraceItem *pItem)
    : m_parentItem(pItem)
    , m_level(level)
    , m_someipDataFrame(dataFrame)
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
    if(m_level==1)
    {
        if(m_dataFrame)
        {
            switch (column)
            {
                case 0: return "";
                case 1: return m_dataFrame->getFrameName();
                case 2: return m_dataFrame->vChnName + m_dataFrame->getFlexrayChannel();
                case 3:
                {
                    if(isDiagnoseItem())
                    {
                        return m_dataFrame->getIdStr()+"(UDS)";
                    }
                    return m_dataFrame->getIdStr();
                }
                case 4: return m_dataFrame->getCycleStr();
                case 5: return m_dataFrame->getFrameTypeStr();
                case 6: return m_dataFrame->getBrsStr();
                case 7: return m_dataFrame->rxMsg->isTx ? "Tx" : "Rx";
                case 8: return m_dataFrame->rxMsg->dataLeng;
                case 9: return m_dataFrame->getLinChecksum();
                case 10: return m_dataFrame->getInfo();
                case 11:return QByteArray((char*)m_dataFrame->rxMsg->data.normalLenData,m_dataFrame->rxMsg->dataLeng)
                                                                            .toHex(' ').toUpper();
            }
        }
        else if(m_doipDataFrame)
        {
            switch (column)
            {
            case 0:return "";
            case 1:return "";
            case 2:return "Ethernet";
            case 3:return QString(m_doipDataFrame->srcIp.isEmpty()?m_doipDataFrame->destIp:m_doipDataFrame->srcIp)+"(UDS)";
            case 4:return "";
            case 5:return "Doip";
            case 6:return "";
            case 7:return m_doipDataFrame->isTx?"Tx":"Rx";
            case 8:return m_doipDataFrame->rawData.size();
            case 9:return "";
            case 10:return "";
            case 11:return m_doipDataFrame->rawData.toHex(' ').toUpper();
            }
        }
        else if(m_someipDataFrame)
        {
            switch (column)
            {
            case 0:return "";
            case 1:return "";
            case 2:return "Ethernet";
            case 3:return m_someipDataFrame->getRemoteIpStr()+":"+QString::number(m_someipDataFrame->getRemotePort());
            case 4:return "";
            case 5:
            {
                if(m_someipDataFrame->isSomeIpSd())
                {
                    return m_someipDataFrame->isTcp()?"SOME/IP SD(TCP)":"SOME/IP SD(UDP)";
                }
                return m_someipDataFrame->isTcp()?"SOME/IP(TCP)":"SOME/IP(UDP)";
            }
            case 6:return "";
            case 7:return m_someipDataFrame->isTx()?"Tx":"Rx";
            case 8:return m_someipDataFrame->getDataLen();
            case 9:return "";
            case 10:return "";
            case 11:return m_someipDataFrame->getHexDataStr();
            }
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

void TraceItem::changeText(int row, const std::shared_ptr<DgDoIpData> &dataframe)
{
    TraceItem *cItem=m_childItems[row];
    cItem->m_doipDataFrame=dataframe;
}

void TraceItem::changeText(int row, const std::shared_ptr<SomeIpRawData> &dataframe)
{
    TraceItem *cItem=m_childItems[row];
    cItem->m_someipDataFrame=dataframe;
}

bool TraceItem::isDiagnoseItem()
{
    if(m_doipDataFrame)
        return true;
    if(m_someipDataFrame)
        return false;
    return m_dataFrame->isDiagnoseData();
}

QString TraceItem::getFrameName() const
{
    if(m_dataFrame)
        return m_dataFrame->getFrameName();
    return "";
}
