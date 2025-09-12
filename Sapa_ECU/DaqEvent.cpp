#include "DaqEvent.h"
#include <QObject>
#include <QDataStream>

OdtEntry::OdtEntry()
{

}

DaqOdt::DaqOdt()
{

}

DaqList::DaqList()
{

}

DaqEvent::DaqEvent(QObject *parent):QObject(parent)
{
    m_cycleTimer.setTimerType(Qt::PreciseTimer);
    m_cycleTimer.setInterval(100);
    QObject::connect(&m_cycleTimer,&QTimer::timeout,this,[&]()
    {
        for(const auto &daqList:m_daqLists)
        {
            for(const auto &odt:daqList.m_odtList)
            {
                QByteArray data;
                QDataStream out{data};
                out.setByteOrder(QDataStream::LittleEndian);
                out<<odt.m_daqOdtNumber;
                for(const auto &odtEntry:odt.m_odtEntryList)
                {

                }
            }
        }
    });

}

DaqEvent::DaqEvent(const DaqEvent &rHand,QObject *parent):QObject(parent)
{
    if(this==&rHand)
        return;
    m_daqLists=rHand.m_daqLists;
    m_eventChannelNumber=rHand.m_eventChannelNumber;
    m_cycleTimer.setInterval(rHand.m_cycleTimer.interval());
}
