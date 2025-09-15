#include "DaqEvent.h"
#include "lasaLog.h"
#include <QObject>
#include <QDataStream>

OdtEntry::OdtEntry()
{
}

void OdtEntry::setOdtEntryValue()
{
    switch (m_byteSize)
    {
    case 1:
    {
        quint8 value{6};
        m_odtEntryValue=value;
        break;
    }
    case 2:
    {
        quint16 value{6};
        m_odtEntryValue=value;
        break;
    }
    case 4:
    {
        float value{6};
        m_odtEntryValue=value;
        break;
    }
    default:
    {
        sabug<<"Wrong length:"<<m_byteSize;
    }
    }
}

void OdtEntry::getOdtEntryValue(QDataStream &out)
{
    switch (m_byteSize)
    {
    case 1:
    {
        out<<m_odtEntryValue.value<quint8>();
        break;
    }
    case 2:
    {
        out<<m_odtEntryValue.value<quint16>();
        break;
    }
    case 4:
    {
        out<<(quint8)0x00;
        out<<(quint8)0x00;
        out<<(quint8)0xE0;
        out<<(quint8)0x40;
        break;
    }
    }
}

DaqOdt::DaqOdt()
{

}

DaqList::DaqList()
{

}

DaqEvent::DaqEvent(QObject *parent):QObject(parent)
{
    m_cycleTimer.setInterval(100);
    initTimer();
}

DaqEvent::DaqEvent(const DaqEvent &rHand,QObject *parent):QObject(parent)
{
    if(this==&rHand)
        return;
    m_daqLists=rHand.m_daqLists;
    m_eventChannelNumber=rHand.m_eventChannelNumber;
    m_cycleTimer.setInterval(rHand.m_cycleTimer.interval());
    initTimer();
}

void DaqEvent::initTimer()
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
