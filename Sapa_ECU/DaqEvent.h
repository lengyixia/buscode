#pragma once

#include <QObject>
#include <QTimer>
#include <QVariant>
#include <QDataStream>

namespace ECU
{
class OdtEntry
{
public:
    explicit OdtEntry();
    void setOdtEntryValue();
    void getOdtEntryValue(QDataStream &out);
    quint8 m_odtEntryNumber{0};
    quint8 m_bitOffset{0};
    quint8 m_byteSize{0};
    quint8 m_extensionAddress{0};
    quint32 m_address{0};
    QVariant m_odtEntryValue{0};
    char m_odtEntryValueType{0};
};

class DaqOdt
{
public:
    explicit DaqOdt();
    QList<OdtEntry> m_odtEntryList;
    quint8 m_daqOdtNumber{0};
};

class DaqList
{
public:
    explicit DaqList();
    quint16 m_daqListNumber{0};
    QList<DaqOdt> m_odtList;
    quint8 m_mode{0};
    quint8 m_daqListPriority{0};
    quint8 m_start{0};
};

class DaqEvent:public QObject
{
    Q_OBJECT
public:
    explicit DaqEvent(QObject *parent = nullptr );
    DaqEvent(const DaqEvent &rHand,QObject *parent = nullptr);
    void initTimer();
    QList<DaqList*> m_daqLists;
    quint16 m_eventChannelNumber{0};
    QTimer m_cycleTimer;
signals:
    void sigCycleTimerOut(const QByteArray &data);
};

struct DaqPtr
{
    quint16 m_daqListNumber{0};
    quint8 m_odtNumber{0};
    quint8 m_odtEntryNumber{0};
};
}
