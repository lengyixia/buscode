#ifndef TRACEFOLDMODEL_H
#define TRACEFOLDMODEL_H

#include "tracemodel.h"
#include <QPair>
#include <QMutex>

class TraceFoldModel : public TraceModel
{
    Q_OBJECT
public:
    TraceFoldModel(QTreeView *view,QObject *parent = nullptr,bool hasLimit = false);

    void appendData(const std::shared_ptr<BusDataFrame> &dataframe) override;
    void removeAllData() override;
    //void updateUi() override;

private:
    QMap<QString,TraceItem*> m_itemMap;//<newitem,row>
};

#endif // TRACEFOLDMODEL_H
