#ifndef MONITORITEM_H
#define MONITORITEM_H

#include <QVariant>
#include <QString>

struct MonitorRow
{
    enum MonitorColums { TIME,CHNNAME,ID,FRAMETYPE,ISTX,DATALEN,DATA };
    enum FrameType { CANSTD,CANFD,LINSTD };
    quint32 time;
    QString chnName;
    quint32 id;
    FrameType frameType;
    bool isTx;
    QByteArray data;

    static QString getFrameTypeStr(FrameType ft)
    {
        return ft == CANSTD ? "CAN STD" :
               ft == CANFD  ? "CAN FD" : "LIN STD";
    }

    static FrameType getFrameFromStr(const QString &str)
    {
        return str == "CAN STD" ? CANSTD :
               str == "CAN FD"  ? CANFD : LINSTD;
    }
};

class MonitorItem
{
public:
    MonitorItem(int level,void *data,MonitorItem *parent = nullptr);
    ~MonitorItem();

    void appendChild(MonitorItem *child);
    void removeChilds();
    void removeChilds(int position,int count);

    QVariant data(int column);

    MonitorItem *child(int row) { return m_childItems.value(row); }
    MonitorItem *parentItem() { return m_parentItem; }
    int childCount() { return m_childItems.size(); }
    int row() { return m_row; }

    int  getlevel() { return m_level; }
    void setLevel(int level) { m_level = level; }
    void setRow(int row) { m_row = row; }
    int  getRow() { return m_row; }
    void setData(void *data) { m_data = data; }
    void *getData() { return m_data; }

private:
    MonitorItem *m_parentItem = nullptr;
    QList<MonitorItem*> m_childItems;
    int m_level = 0;        //该节点是第几级节点
    int m_row = 0;          //记录该item是第几个
    void *m_data = nullptr; //存储数据的指针
};

#endif // MONITORITEM_H
