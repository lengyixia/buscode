#ifndef SOMEIPTRACEITEM_H
#define SOMEIPTRACEITEM_H

#include <QList>
#include <memory>
#include <QVariant>

class EthernetDataFrame;

enum SomeipTraceColumn
{
    TIME_COL=0,
    CHN_COL,
    PORTS_COL,
    VLAN_COL,
    DIR_COL,
    PROTOCOL_COL,
    SENDERNODE_COL,
    RECVNODE_COL,
    SRCADDR_COL,
    DESTADDR_COL,
    SOURCEPT_COL,
    DESTPT_COL,
    DATA_COL
};



class SomeipTraceItem
{
public:
    explicit SomeipTraceItem(int level,const std::shared_ptr<EthernetDataFrame> &dataFrame,SomeipTraceItem *pItem = nullptr);
    SomeipTraceItem(int level,const QList<QVariant> &data,SomeipTraceItem *pItem = nullptr);

    void appendChild(SomeipTraceItem *child);
    void insertChild(SomeipTraceItem *child,int row);
    void removeChilds();
    void removeChilds(int position,int count);
    QVariant data(int column);
    void setData(int column,const QVariant &value);
    SomeipTraceItem *child(int row) { return m_childItems.value(row); }
    SomeipTraceItem *parentItem() { return m_parentItem; }
    int childCount() { return m_childItems.size(); }
    int row() { return m_row; }
    void changeText(int row,const std::shared_ptr<EthernetDataFrame> &dataframe);
    int getLevel() {return m_level;}
    std::shared_ptr<EthernetDataFrame> getDataFrame() { return m_dataFrame; }

private:
    SomeipTraceItem *m_parentItem = nullptr;
    QList<SomeipTraceItem*> m_childItems;
    std::shared_ptr<EthernetDataFrame> m_dataFrame;
    int m_level = 0;        //该节点是第几级节点
    int m_row = 0;          //记录该item在其父节点的第几行
    QList<QVariant> m_data; //显示的数据


};

#endif // SOMEIPTRACEITEM_H
