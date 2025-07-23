#ifndef TRACEMODEL_H
#define TRACEMODEL_H

#include <QAbstractItemModel>
#include <memory>
#include <QTreeView>
#include "wizbus_eth_data.h"
class SigValueInfo;
class BusDataFrame;
class TraceItem;
class QTreeView;
class DgDoIpData;
class SomeIpRawData;

enum class TraceTimeMode
{
    Absoule,
    Relative,
    Currently
};

//展开模式的trace模型
class TraceModel : public QAbstractItemModel
{
    Q_OBJECT
public:
    TraceModel(QTreeView *view,QObject *parent = nullptr,bool hasLimit = false);
    ~TraceModel();

    QVariant headerData(int section, Qt::Orientation orientation,int role = Qt::DisplayRole) const override;
    QVariant data(const QModelIndex &index, int role) const override; 
    QModelIndex index(int row, int column,const QModelIndex &parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex &index) const override;
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    bool hasChildren(const QModelIndex &parent = QModelIndex()) const override;
    TraceItem *root() {return m_rootItem;}

    QString buildValueStringStr(const SigValueInfo& info);
    void setViewColumnWidth();
    void setMaxRow(int row);
    virtual void appendData(const std::shared_ptr<BusDataFrame> &dataframe);
    virtual void appendData(const std::shared_ptr<DgDoIpData> &dataframe);
    virtual void appendData(const std::shared_ptr<SomeIpRawData> ethRawData);
    void removeExcessData();
    virtual void removeAllData();
    virtual void updateUi();

    void collapsed(const QModelIndex &index);
    void expanded(const QModelIndex &index);
    void expandAllItems();

    void setTimeMode(TraceTimeMode mode) { m_timeMode = mode; }
    TraceTimeMode timeMode(){return m_timeMode;}
    virtual QVariant getTimeStamp(const QModelIndex &index,TraceItem *item) const;
    QModelIndex searchText(const QString &text,bool findNext);
    void setSliderPosition(bool b);
    bool isOverMax()const;
    // 新增：通过 TraceItem* 获取 QModelIndex
    QModelIndex indexFromItem(const TraceItem* item) const;

public slots:
    void continueAppendData(bool);

private:
    //搜索所有含有该字符串的index，存在reslut中
    void recursivelySearching(QAbstractItemModel* model, const QModelIndex& parent,const QString& text,QModelIndexList &result);
    bool findMatcherItem(const QModelIndex &start,const QVariant &value);
    // 新增：递归查找 item 在模型中的位置
    QModelIndex findItemInTree(const TraceItem* item, const QModelIndex& parent) const;
    QString m_lastSearchText;   //展开，收缩，添加，删除，时应该更新为空
    QModelIndexList m_modelIndexList;
    int m_curShowIndex = -1;

    int m_lastUpdatedRow;
    QString m_searchTextCached;
    bool m_presentContentUpdated;
    QModelIndex m_indexesCached;
    bool isSliderInBottom=true;

protected:
    bool m_hasLimit = false;
    QTreeView *m_view = nullptr;

    TraceTimeMode m_timeMode;
    QStringList m_headerList;
    TraceItem *m_rootItem = nullptr;
    int m_maxRow = 5000;
};

#endif // TRACEMODEL_H
