#include "DaqEvent.h"
#include "lasaLog.h"
#include "DebusXcplib.h"
#include "EcuWidget.h"
#include <QObject>
#include <QDataStream>

ECU::OdtEntry::OdtEntry():ModelPara{}
{
}

void ECU::OdtEntry::setOdtEntryValue()
{
    sabug<<"size:"<<EcuWidget::m_measurementAddrInfoMapping.size();
    if(EcuWidget::m_measurementAddrInfoMapping.contains(m_address))
    {
        auto entryInfo{EcuWidget::m_measurementAddrInfoMapping.value(m_address)};
        m_odtEntryValueType=entryInfo.valueType;
        m_measurementName=QString{entryInfo.name};
        if(EcuWidget::m_historyValue.contains(m_address))
        {
            m_odtEntryValue=EcuWidget::m_historyValue.value(m_address);
            return;
        }
    }
    else
    {
        switch (m_byteSize)
        {
        case 1:
        {
            quint8 value{11};
            m_odtEntryValue=value;
            break;
        }
        case 2:
        {
            quint16 value{12};
            m_odtEntryValue=value;
            break;
        }
        case 4:
        {
            float value{13.33};
            m_odtEntryValue=value;
            break;
        }
        default:
        {
            sabug<<"Wrong length:"<<m_byteSize;
        }
        }
        sawarn<<QString{"Unknow measurement,address=%1."}.arg(QString::number(m_address,16));
        return;
    }
    switch (m_odtEntryValueType)
    {
    case ElementValueType::E_UNKOWN_TYPE:
    {
        quint8 value{1};
        m_odtEntryValue=value;
        break;
    }
    case ElementValueType::E_CHAR:
    {
        qint8 value{2};
        m_odtEntryValue=value;
        break;
    }
    case ElementValueType::E_UCHAR:
    {
        quint8 value{3};
        m_odtEntryValue=value;
        break;
    }
    case ElementValueType::E_WORD:
    {
        qint16 value{4};
        m_odtEntryValue=value;
        break;
    }
    case ElementValueType::E_UWORD:
    {
        quint16 value{5};
        m_odtEntryValue=value;
        break;
    }
    case ElementValueType::E_DWORD:
    {
        qint32 value{6};
        m_odtEntryValue=value;
        break;
    }
    case ElementValueType::E_UDWORD:
    {
        quint32 value{7};
        m_odtEntryValue=value;
        break;
    }
    case ElementValueType::E_FLOAT:
    {
        float value{8.8};
        m_odtEntryValue=value;
        break;
    }
    case ElementValueType::E_LONGLONG:
    {
        qint64 value{9};
        m_odtEntryValue=value;
        break;
    }
    case ElementValueType::E_DOUBLE:
    {
        qreal value{10.99};
        m_odtEntryValue=value;
        break;
    }
    default:
    {
        sabug<<"Wrong type:"<<m_odtEntryValueType;
    }
    }
}

void ECU::OdtEntry::updateOdtEntryValue(const QVariant &value)
{
    switch (m_odtEntryValueType)
    {
    case ElementValueType::E_UNKOWN_TYPE:
    {
        auto &&tmp{value.toUInt()};
        quint8 value=tmp;
        m_odtEntryValue=value;
        break;
    }
    case ElementValueType::E_CHAR:
    {
        auto &&tmp{value.toInt()};
        qint8 value=tmp;
        m_odtEntryValue=value;
        break;
    }
    case ElementValueType::E_UCHAR:
    {
        auto &&tmp{value.toUInt()};
        quint8 value=tmp;
        m_odtEntryValue=value;
        break;
    }
    case ElementValueType::E_WORD:
    {
        auto &&tmp{value.toInt()};
        qint16 value=tmp;
        m_odtEntryValue=value;
        break;
    }
    case ElementValueType::E_UWORD:
    {
        auto &&tmp{value.toUInt()};
        quint16 value=tmp;
        m_odtEntryValue=value;
        break;
    }
    case ElementValueType::E_DWORD:
    {
        auto &&tmp{value.toInt()};
        qint32 value=tmp;
        m_odtEntryValue=value;
        break;
    }
    case ElementValueType::E_UDWORD:
    {
        auto &&tmp{value.toUInt()};
        quint32 value=tmp;
        m_odtEntryValue=value;
        break;
    }
    case ElementValueType::E_FLOAT:
    {
        auto &&tmp{value.toFloat()};
        float value=tmp;
        m_odtEntryValue=value;
        break;
    }
    case ElementValueType::E_LONGLONG:
    {
        auto &&tmp{value.toInt()};
        qint64 value=tmp;
        m_odtEntryValue=value;
        break;
    }
    case ElementValueType::E_DOUBLE:
    {
        auto &&tmp{value.toDouble()};
        qreal value=tmp;
        m_odtEntryValue=value;
        break;
    }
    default:
    {
        sabug<<"Wrong type:"<<m_odtEntryValueType;
    }
    }
}

void ECU::OdtEntry::getOdtEntryValue(QDataStream &out)
{
    switch (m_odtEntryValueType)
    {
    case ElementValueType::E_UNKOWN_TYPE:
    {
        switch (m_byteSize)
        {
        case 1:
        {
            quint8 &&value{m_odtEntryValue.value<quint8>()};
            out<<value;
            break;
        }
        case 2:
        {
            quint16 &&value{m_odtEntryValue.value<quint16>()};
            out<<value;
            break;
        }
        case 4:
        {
            float &&value{m_odtEntryValue.value<float>()};
            out.setFloatingPointPrecision(QDataStream::SinglePrecision);
            out<<value;
            break;
        }
        default:
        {
            sabug<<"Wrong length:"<<m_byteSize;
        }
        }
        break;
    }
    case ElementValueType::E_CHAR:
    {
        qint8 &&value{m_odtEntryValue.value<qint8>()};
        out<<value;
        break;
    }
    case ElementValueType::E_UCHAR:
    {
        quint8 &&value{m_odtEntryValue.value<quint8>()};
        out<<value;
        break;
    }
    case ElementValueType::E_WORD:
    {
        qint16 &&value{m_odtEntryValue.value<qint16>()};
        out<<value;
        break;
    }
    case ElementValueType::E_UWORD:
    {
        quint16 &&value{m_odtEntryValue.value<quint16>()};
        out<<value;
        break;
    }
    case ElementValueType::E_DWORD:
    {
        qint32 &&value{m_odtEntryValue.value<qint32>()};
        out<<value;
        break;
    }
    case ElementValueType::E_UDWORD:
    {
        quint32 &&value{m_odtEntryValue.value<quint32>()};
        out<<value;
        break;
    }
    case ElementValueType::E_FLOAT:
    {
        float &&value{m_odtEntryValue.value<float>()};
        out.setFloatingPointPrecision(QDataStream::SinglePrecision);
        out<<value;
        break;
    }
    case ElementValueType::E_LONGLONG:
    {
        qint64 &&value{m_odtEntryValue.value<qint64>()};
        out<<value;
        break;
    }
    case ElementValueType::E_DOUBLE:
    {
        qreal &&value{m_odtEntryValue.value<qreal>()};
        out.setFloatingPointPrecision(QDataStream::DoublePrecision);
        out<<value;
        break;
    }
    default:
    {
        sabug<<"Wrong length:"<<m_byteSize;
    }
    }
}

ECU::DaqOdt::DaqOdt():ModelPara{}
{

}

ECU::DaqList::DaqList():ModelPara{}
{

}

ECU::DaqEvent::DaqEvent(QObject *parent):QObject(parent),ModelPara{}
{
    m_cycleTimer.setInterval(10);
    initTimer();
}

// ECU::DaqEvent::DaqEvent(const ECU::DaqEvent &rHand,QObject *parent):QObject(parent),ModelPara{}
// {
//     if(this==&rHand)
//         return;
//     m_daqLists=rHand.m_daqLists;
//     m_eventChannelNumber=rHand.m_eventChannelNumber;
//     m_cycleTimer.setInterval(rHand.m_cycleTimer.interval());
//     initTimer();
// }

void ECU::DaqEvent::initTimer()
{
    m_cycleTimer.setTimerType(Qt::PreciseTimer);
    connect(&m_cycleTimer,&QTimer::timeout,this,[&]()
    {
        for(auto daqList:m_daqLists)
        {
            if(0x00==daqList->m_mode)//列表未启动
            {
                continue;
            }
            for(int i{0};i<daqList->m_odtList.length();++i)
            {
                auto &odt{daqList->m_odtList[i]};
                QByteArray data;
                QDataStream out{&data,QIODevice::WriteOnly};
                out.setByteOrder(QDataStream::LittleEndian);
                out<<odt.m_daqOdtNumber;
                if(0==i)
                {
                    quint16 timestamp=QTime::currentTime().msecsSinceStartOfDay()%65535;
                    out<<timestamp;
                }
                for(auto &odtEntry:odt.m_odtEntryList)
                {
                    odtEntry.getOdtEntryValue(out);
                }
                if(data.length()>8)
                {
                    sabug<<"data.length():"<<data.length()<<"data:"<<data.toHex();
                }
                emit sigCycleTimerOut(data);
            }
        }
    });
}

ECU::DaqTreeItem::DaqTreeItem(DataType type,ECU::DaqTreeItem *parent):m_parent{parent},m_dataType{type}
{

}

ECU::DaqTreeItem *ECU::DaqTreeItem::child(const int index)
{
    if(index<0||index>m_childList.length()-1)
    {
        return nullptr;
    }
    return m_childList[index];
}

int ECU::DaqTreeItem::childCount() const
{
    return m_childList.length();
}

int ECU::DaqTreeItem::columnCount() const
{
    return 3;
}

int ECU::DaqTreeItem::index() const
{
    if(nullptr==m_parent)
        return m_parent->m_childList.indexOf(const_cast<DaqTreeItem*>(this));
    return 0;
}

ECU::DaqTreeItem *ECU::DaqTreeItem::parent()
{
    return m_parent;
}

bool ECU::DaqTreeItem::operator==(const ECU::DaqTreeItem &rHand) const
{
    return this==&rHand;
}

void ECU::DaqTreeItem::appentChild(ECU::DaqTreeItem *child)
{
    m_childList.append(child);
}

void ECU::DaqTreeItem::removeChild(ECU::DaqTreeItem *child)
{
    m_childList.removeAll(child);
}

void ECU::DaqTreeItem::setData(void *dataPtr)
{
    m_data=dataPtr;
}

bool ECU::DaqTreeItem::setValue(const QVariant &value)
{
    if(DataType::OdtEntryType!=m_dataType&&DataType::DaqEventType!=m_dataType)
    {
        return false;
    }
    if(DataType::OdtEntryType==m_dataType)
    {
        auto odtEntry{static_cast<ECU::OdtEntry*>(m_data)};
        if(nullptr==odtEntry)
        {
           return false;
        }
        odtEntry->updateOdtEntryValue(value);
    }
    else
    {
        auto daqEvent{static_cast<ECU::DaqEvent*>(m_data)};
        if(nullptr==daqEvent)
        {
           return false;
        }
        daqEvent->m_cycleTimer.setInterval(value.toInt());
    }
    return true;
}

QVariant ECU::DaqTreeItem::data(const int &column) const
{
    if(column<0||column>2)
        sawarn<<"Wrong column :"<<column;

    switch (m_dataType)
    {
    case DataType::DaqTreeItemType:
    {
        switch (column)
        {
        case 0:
        {
            return "Root";
            break;
        }
        default:
        {
            return QVariant{};
        }
        }
        break;
    }
    case DataType::DaqEventType:
    {
        auto daqEvent{static_cast<ECU::DaqEvent*>(m_data)};
        if(nullptr==daqEvent)
        {
           return QVariant{};
        }
        switch (column)
        {
        case 0:
        {
            return daqEvent->m_name;
            break;
        }
        case 1:
        {
            return daqEvent->m_cycleTimer.interval();
            break;
        }
        default:
        {
            return QVariant{};
        }
        }
        break;
    }
    case DataType::DaqListType:
    {
        auto daqEvent{static_cast<ECU::DaqList*>(m_data)};
        if(nullptr==daqEvent)
        {
           return QVariant{};
        }
        switch (column)
        {
        case 0:
        {
            return daqEvent->m_name;
            break;
        }
        default:
        {
            return QVariant{};
        }
        }
        break;
    }
    case DataType::DaqOdtType:
    {
        auto daqEvent{static_cast<ECU::DaqOdt*>(m_data)};
        if(nullptr==daqEvent)
        {
           return QVariant{};
        }
        switch (column)
        {
        case 0:
        {
            return daqEvent->m_name;
            break;
        }
        default:
        {
            return QVariant{};
        }
        }
        break;
    }
    case DataType::OdtEntryType:
    {
        auto daqEvent{static_cast<ECU::OdtEntry*>(m_data)};
        if(nullptr==daqEvent)
        {
           return QVariant{};
        }
        switch (column)
        {
        case 0:
        {
            return daqEvent->m_name;
            break;
        }
        case 1:
        {
            return daqEvent->m_odtEntryValue;
            break;
        }
        case 2:
        {
            return daqEvent->m_measurementName;
            break;
        }
        default:
        {
            return QVariant{};
        }
        }
        break;
    }
    }
}
