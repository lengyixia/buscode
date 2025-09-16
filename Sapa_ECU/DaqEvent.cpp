#include "DaqEvent.h"
#include "lasaLog.h"
#include "dyxcplib.h"
#include "EcuWidget.h"
#include <QObject>
#include <QDataStream>

ECU::OdtEntry::OdtEntry()
{
}

void ECU::OdtEntry::setOdtEntryValue()
{
    if(EcuWidget::m_measurementAddrInfoMapping.contains(m_address))
    {
        auto entryInfo{EcuWidget::m_measurementAddrInfoMapping.value(m_address)};
        m_odtEntryValueType=entryInfo.valueType;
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
        sawarn<<QString{"Unknow measurement,address=%1."}.arg(m_address,16);
        return;
    }
    switch (m_odtEntryValueType)
    {
    case ElementsType::E_UNKOWN_TYPE:
    {
        quint8 value{1};
        m_odtEntryValue=value;
        break;
    }
    case ElementsType::E_CHAR:
    {
        qint8 value{2};
        m_odtEntryValue=value;
        break;
    }
    case ElementsType::E_UCHAR:
    {
        quint8 value{3};
        m_odtEntryValue=value;
        break;
    }
    case ElementsType::E_WORD:
    {
        qint16 value{4};
        m_odtEntryValue=value;
        break;
    }
    case ElementsType::E_UWORD:
    {
        quint16 value{5};
        m_odtEntryValue=value;
        break;
    }
    case ElementsType::E_DWORD:
    {
        qint32 value{6};
        m_odtEntryValue=value;
        break;
    }
    case ElementsType::E_UDWORD:
    {
        quint32 value{7};
        m_odtEntryValue=value;
        break;
    }
    case ElementsType::E_FLOAT:
    {
        float value{8.8};
        m_odtEntryValue=value;
        break;
    }
    case ElementsType::E_LONGLONG:
    {
        qint64 value{9};
        m_odtEntryValue=value;
        break;
    }
    case ElementsType::E_DOUBLE:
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

void ECU::OdtEntry::getOdtEntryValue(QDataStream &out)
{
    switch (m_odtEntryValueType)
    {
    case ElementsType::E_UNKOWN_TYPE:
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
    case ElementsType::E_CHAR:
    {
        qint8 &&value{m_odtEntryValue.value<qint8>()};
        out<<value;
        break;
    }
    case ElementsType::E_UCHAR:
    {
        quint8 &&value{m_odtEntryValue.value<quint8>()};
        out<<value;
        break;
    }
    case ElementsType::E_WORD:
    {
        qint16 &&value{m_odtEntryValue.value<qint16>()};
        out<<value;
        break;
    }
    case ElementsType::E_UWORD:
    {
        quint16 &&value{m_odtEntryValue.value<quint16>()};
        out<<value;
        break;
    }
    case ElementsType::E_DWORD:
    {
        qint32 &&value{m_odtEntryValue.value<qint32>()};
        out<<value;
        break;
    }
    case ElementsType::E_UDWORD:
    {
        quint32 &&value{m_odtEntryValue.value<quint32>()};
        out<<value;
        break;
    }
    case ElementsType::E_FLOAT:
    {
        float &&value{m_odtEntryValue.value<float>()};
        out.setFloatingPointPrecision(QDataStream::SinglePrecision);
        out<<value;
        break;
    }
    case ElementsType::E_LONGLONG:
    {
        qint64 &&value{m_odtEntryValue.value<qint64>()};
        out<<value;
        break;
    }
    case ElementsType::E_DOUBLE:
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

ECU::DaqOdt::DaqOdt()
{

}

ECU::DaqList::DaqList()
{

}

ECU::DaqEvent::DaqEvent(QObject *parent):QObject(parent)
{
    m_cycleTimer.setInterval(10);
    initTimer();
}

ECU::DaqEvent::DaqEvent(const ECU::DaqEvent &rHand,QObject *parent):QObject(parent)
{
    if(this==&rHand)
        return;
    m_daqLists=rHand.m_daqLists;
    m_eventChannelNumber=rHand.m_eventChannelNumber;
    m_cycleTimer.setInterval(rHand.m_cycleTimer.interval());
    initTimer();
}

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
