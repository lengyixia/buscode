#ifndef TRACEITEM_H
#define TRACEITEM_H

#include <QVariant>
#include <QString>
#include <memory>
#include "Debus_ETHERNET.h"
class BusDataFrame;
class DgDoIpData;
class SomeIpRawData;

enum TraceColumn
{
    TIME_COL=0,
    SIGNAME_COL,
    CHNNAME_COL,
    ID_COL,
    CYCLE_COL,
    FRAMETYPE_COL,
    ISBRS_COL,
    DIR_COL,
    DATALEN_COL,
    CHECKSUM_COL,
    INFO_COL,
    DATA_COL,
};

//自定义的item用于实现TraceModel
class TraceItem
{
public:
    enum class ItemType : quint8 {
        eNormal             = 0,
        eData,
        eSignal
    };

    //首行使用
    TraceItem(int level,const std::shared_ptr<BusDataFrame> &dataFrame,TraceItem *pItem = nullptr);
    TraceItem(int level,const std::shared_ptr<DgDoIpData> &dataFrame,TraceItem *pItem = nullptr);
    TraceItem(int level,const std::shared_ptr<SomeIpRawData> &dataFrame,TraceItem *pItem=nullptr);
    //展开使用
    TraceItem(int level,const QList<QVariant> &data,TraceItem *pItem = nullptr);
    ~TraceItem();

    //void setDataList(const std::shared_ptr<BusDataFrame> &dataFrame);
    void appendChild(TraceItem *child);
    void insertChild(TraceItem *child,int row);
    void removeChilds();
    void removeChilds(int position,int count);

    QVariant data(int column);
    void setData(int column,const QVariant &value);
    TraceItem *child(int row) { return m_childItems.value(row); }
    TraceItem *parentItem() { return m_parentItem; }
    int childCount() { return m_childItems.size(); }
    int row() { return m_row; }
    int getLevel() {return m_level;}
    ItemType type() {return m_type;}
    void setType(ItemType type) {m_type = type;}
    void changeText(int row,const std::shared_ptr<BusDataFrame> &dataframe);
    void changeText(int row,const std::shared_ptr<DgDoIpData> &dataframe);
    void changeText(int row,const std::shared_ptr<SomeIpRawData> &dataframe);
    std::shared_ptr<BusDataFrame> getDataFrame() { return m_dataFrame; }
    std::shared_ptr<DgDoIpData> getDoipDataFrame() { return m_doipDataFrame; }
    std::shared_ptr<SomeIpRawData> getSomeipDataFrame() { return m_someipDataFrame; }
    bool isDiagnoseItem();
    QString getFrameName()const;

private:
    TraceItem *m_parentItem = nullptr;
    QList<TraceItem*> m_childItems;
    int m_level = 0;        //该节点是第几级节点
    int m_row = 0;          //记录该item在其父节点的第几行
    std::shared_ptr<BusDataFrame> m_dataFrame; //帧数据(父节点展开，创建子节点时，才会用到。level != 1 时为nullptr)
    std::shared_ptr<DgDoIpData> m_doipDataFrame; // Doip帧数据
    std::shared_ptr<SomeIpRawData> m_someipDataFrame; // someip帧数据
    QList<QVariant> m_data; //显示的数据
    ItemType m_type = ItemType::eNormal;
};

#endif // TRACEITEM_H
