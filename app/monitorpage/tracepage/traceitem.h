#ifndef TRACEITEM_H
#define TRACEITEM_H

#include <QVariant>
#include <QString>

enum TraceCol{
    TIME_COL,
    SIGNAME_COL,
    CHNNAME_COL,
    ID_COL,
    FRAMETYPE_COL,
    ISBRS_COL,
    DIR_COL,
    DATALEN_COL,
    INFO_COL,
    DATA_COL,
};

class TraceItem
{
public:
    TraceItem(int level,const QList<QVariant> &data,TraceItem *pItem = nullptr);
    ~TraceItem();

    void appendChild(TraceItem *child);
    void removeChilds();
    void removeChilds(int position,int count);

    QVariant data(int column);
    TraceItem *child(int row) { return m_childItems.value(row); }
    TraceItem *parentItem() { return m_parentItem; }
    int childCount() { return m_childItems.size(); }
    int row() { return m_row; }

    int getLevel() {return m_level;}

private:
    TraceItem *m_parentItem = nullptr;
    QList<TraceItem*> m_childItems;
    int m_level = 0;        //该节点是第几级节点
    int m_row = 0;          //记录该item是第几个
    QList<QVariant> m_data; //数据
};

//对应了上方的m_data
//struct level1
//{
//    quint64 time;
//    QString signame;
//    QString chnname;
//    QString id;
//    QString frmaetype;
//    QString isBrs;
//    QString dir;
//    int datalen;
//    QString info;
//    QByteArray data;
//};

#endif // TRACEITEM_H
