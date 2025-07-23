#ifndef TRACEFOLDMODEL_H
#define TRACEFOLDMODEL_H

#include "tracemodel.h"
#include <QPair>
#include <QMutex>
class TraceProxyModel;

//折叠模式的trace模型
class TraceFoldModel : public TraceModel
{
    Q_OBJECT
public:
    TraceFoldModel(QTreeView *view,TraceProxyModel *prxModel,QObject *parent = nullptr,bool hasLimit = false);

    void appendData(const std::shared_ptr<BusDataFrame> &dataframe) override;
    void appendData(const std::shared_ptr<DgDoIpData> &dataframe) override;
    void appendData(const std::shared_ptr<SomeIpRawData> ethRawData) override;
    QVariant getTimeStamp(const QModelIndex &index,TraceItem *item) const override;
    void removeAllData() override;
    void updateUi() override;

    void updata();

private:
    void updateChildItem(const QModelIndex &index);

private:
    TraceProxyModel *m_prxModel;    //为了判断model再view中是否展开
    QMap<QString,TraceItem*> m_itemMap;//<newitem,row>
    QMap<QString,std::shared_ptr<BusDataFrame>> m_cacheMap;
    QMap<QString,std::shared_ptr<DgDoIpData>> m_cacheDoipMap;
    QMap<QString,std::shared_ptr<SomeIpRawData>> m_cacheSomeIpMap;
};

#endif // TRACEFOLDMODEL_H
