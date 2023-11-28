#ifndef TRACEMODEL_H
#define TRACEMODEL_H

#include <QAbstractItemModel>
#include <memory>
#include <QTreeView>
class BusDataFrame;
class TraceItem;
class QTreeView;

//用来右键触发事件
class TraceView : public QTreeView
{
    Q_OBJECT

public:
    explicit TraceView(QWidget *parent = nullptr) : QTreeView(parent) {}

public slots:
//    void slotCustomContextMenu(const QPoint &point);
};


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

    void setViewColumnWidth();
    void setMaxRow(int row);
    virtual void appendData(const std::shared_ptr<BusDataFrame> &dataframe);
    virtual void removeAllData();
    virtual void updateUi();

    void collapsed(const QModelIndex &index);
    void expanded(const QModelIndex &index);

protected:
    bool m_hasLimit = false;
    QTreeView *m_view = nullptr;
//    TraceView *m_view = nullptr;
    QStringList m_headerList;
    TraceItem *m_rootItem = nullptr;
    int m_maxRow = 1000;
};

#endif // TRACEMODEL_H
