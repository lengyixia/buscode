#include "eventgroupitem.h"

#include "ethernetarxmlfile.h"

EventGroupItem::EventGroupItem(int level, const std::shared_ptr<EventGroup> &egPtr, EventGroupItem *pItem)
    : m_Level(level)
    , m_EgPtr(egPtr)
    , p_ParentItem(pItem)
{

}

EventGroupItem::EventGroupItem(int level, const std::shared_ptr<Notifier> &notiPtr, EventGroupItem *pItem)
    : m_Level(level)
    , m_NotiPtr(notiPtr)
    , p_ParentItem(pItem)
{

}

EventGroupItem::~EventGroupItem()
{
    qDeleteAll(m_childItems);
}

void EventGroupItem::appendChild(EventGroupItem *child)
{
    child->m_row  = m_childItems.size();
    m_childItems.append(child);
}

void EventGroupItem::insertChild(EventGroupItem *child, int row)
{
    child->m_row  = row;
    m_childItems.insert(row,child);
}

void EventGroupItem::removeChilds()
{
    qDeleteAll(m_childItems);
    m_childItems.clear();
}

void EventGroupItem::removeChilds(int position, int count)
{
    if(position < 0 || position + count > m_childItems.size()) return;
    for(int i =0;i<count;++i)
        delete m_childItems.takeAt(position);
}

QVariant EventGroupItem::data(int column)
{
    if(m_Level != 1 && m_Level != 2) return QVariant();
    if(m_Level == 1)
    {
        if(m_EgPtr == nullptr) return QVariant();
        switch (column)
        {
        case 0:
        {
            return m_EgPtr->shortName.data();
            break;
        }
        case 1:
        {
            return m_EgPtr->eventGroupId;
            break;
        }
        default:
        {
            break;
        }
        }
    }
    else if(m_Level == 2)
    {
        if(m_NotiPtr == nullptr) return QVariant();
        switch (column)
        {
        case 0:
        {
            return m_NotiPtr->shortName.data();
        }
        case 1:
        {
            return m_NotiPtr->eventId;
        }
        case 2:
        {
            return  m_NotiPtr->transportProtocol.data();
        }
        default:
        {
            break;
        }
        }
    }
    return QVariant();
}

void EventGroupItem::setData(int column, const QVariant &value)
{

}












