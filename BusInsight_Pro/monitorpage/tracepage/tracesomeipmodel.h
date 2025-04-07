#ifndef TRACESOMEIPMODEL_H
#define TRACESOMEIPMODEL_H

#include <QAbstractItemModel>
#include "someiptraceitem.h"
#include <QTreeView>

enum class TraceTimeMode
{
    Absoule,
    Relative,
    Currently
};

class TraceSomeipModel : public QAbstractItemModel
{
    Q_OBJECT
public:
    explicit TraceSomeipModel(QObject *parent = nullptr);
    ~TraceSomeipModel();

    QVariant headerData(int section, Qt::Orientation orientation,int role = Qt::DisplayRole) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QModelIndex index(int row, int column,const QModelIndex &parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex &index) const override;
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    bool hasChildren(const QModelIndex &parent = QModelIndex()) const override;
    SomeipTraceItem *root() {return p_rootItem;}
    virtual QVariant getTimeStamp(const QModelIndex &index,SomeipTraceItem *item) const;

    void setViewColumnWidth();
    void setMaxRow(int row);
    virtual void appendData(const std::shared_ptr<EthernetDataFrame> &dataframe);
    void removeExcessData();
    virtual void removeAllData();
    virtual void updateUi();

    void collapsed(const QModelIndex &index);
    void expanded(const QModelIndex &index);
    void expandAllItems();

private:
    QStringList m_HeadList;
    SomeipTraceItem *p_rootItem = nullptr;
    QTreeView *m_view = nullptr;
    bool isSliderInBottom = true;
    TraceTimeMode m_timeMode;
    int m_maxRow = 5000;

};

#endif // TRACESOMEIPMODEL_H
