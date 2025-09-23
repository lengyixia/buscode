#pragma once

#include <QObject>
#include <QTimer>
#include <QVariant>
#include <QDataStream>
#include <QSharedPointer>
namespace ECU
{
class ModelPara
{
public:
    qint32 m_row{0};
    QString m_name;
    qint32 m_childCount{0};
    bool operator==(const ModelPara &rHand) const
    {
        return m_row==rHand.m_row;
    }
};
class DaqTreeItem
{
public:
    enum class DataType:qint32
    {
        DaqTreeItemType=0,
        DaqEventType,
        DaqListType,
        DaqOdtType,
        OdtEntryType
    };
    explicit DaqTreeItem(DataType type,DaqTreeItem *parent=nullptr);
    ~DaqTreeItem(){};
    DaqTreeItem *child(const int index);
    int childCount() const;
    int columnCount() const;
    int index() const;
    DaqTreeItem *parent();
    inline bool operator==(const DaqTreeItem &rHand) const;
    void appentChild(DaqTreeItem *child);
    void removeChild(DaqTreeItem *child);
    void setData(void *dataPtr);
    bool setValue(const QVariant &value);
    QVariant data(const int &column) const;



private:
    QList<DaqTreeItem*> m_childList;
    DaqTreeItem *m_parent{nullptr};
    DataType m_dataType{DataType::DaqTreeItemType};
    void *m_data{nullptr};
};

class OdtEntry:public ModelPara
{
public:
    explicit OdtEntry();
    void setOdtEntryValue();
    void updateOdtEntryValue(const QVariant &value);
    void getOdtEntryValue(QDataStream &out);
    quint8 m_odtEntryNumber{0};
    quint8 m_bitOffset{0};
    quint8 m_byteSize{0};
    quint8 m_extensionAddress{0};
    quint32 m_address{0};
    QVariant m_odtEntryValue{0};
    char m_odtEntryValueType{0};
    QString m_measurementName;
};

class DaqOdt:public ModelPara
{
public:
    explicit DaqOdt();
    QList<OdtEntry> m_odtEntryList;
    quint8 m_daqOdtNumber{0};
};

class DaqList:public ModelPara
{
public:
    explicit DaqList();
    quint16 m_daqListNumber{0};
    QList<DaqOdt> m_odtList;
    quint8 m_mode{0};
    quint8 m_daqListPriority{0};
    quint8 m_start{0};
};

class DaqEvent:public QObject,public ModelPara
{
    Q_OBJECT
public:
    explicit DaqEvent(QObject *parent = nullptr );
    // DaqEvent(const DaqEvent &rHand,QObject *parent = nullptr);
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
using PDaqEvent=QSharedPointer<ECU::DaqEvent>;
