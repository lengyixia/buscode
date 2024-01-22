#include "tracefoldmodel.h"
#include "busdataframe.h"
#include "traceitem.h"
#include "traceproxymodel.h"
#include <QMutexLocker>

TraceFoldModel::TraceFoldModel(QTreeView *view,TraceProxyModel *prxModel,QObject *parent,bool hasLimit)
    : TraceModel(view,parent,hasLimit)
    , m_prxModel(prxModel)
{
}

void TraceFoldModel::appendData(const std::shared_ptr<BusDataFrame> &dataframe)
{
    const QString key = QString("%1:%2").arg(dataframe->vname).arg(dataframe->id);
    m_cacheMap[key] = dataframe;
}

void TraceFoldModel::removeAllData()
{
    TraceModel::removeAllData();
    m_itemMap.clear();
}

void TraceFoldModel::updateUi()
{
    for(auto it = m_cacheMap.begin();it!=m_cacheMap.end();++it)
    {
        const QString rName = it.key();
        const auto dataframe = it.value();

        if(m_itemMap.contains(rName))
        {
            const int row = m_itemMap[rName]->row();
            m_rootItem->changeText(row,dataframe);
            emit dataChanged(index(row,0),index(row,9));
            updateChildItem(index(row,0));
        }
        else
        {
            const int row = m_rootItem->row();
            beginInsertRows(QModelIndex(),row,row);
            TraceItem *pItem = new TraceItem(1,dataframe,m_rootItem);
            m_rootItem->appendChild(pItem);
            m_itemMap.insert(rName,pItem);
            endInsertRows();
        }
    }
    m_cacheMap.clear();
}

void TraceFoldModel::updateChildItem(const QModelIndex &idx)
{
    //首行
    auto displayIdx = m_prxModel->mapFromSource(idx);
    if(!m_view->isExpanded(displayIdx)) return;

    //数据行
    auto dataIdx = m_prxModel->mapFromSource(index(0,0,idx));
    bool needExpand = m_view->isExpanded(dataIdx);

    m_view->collapse(displayIdx);
    m_view->expand(displayIdx);

    if(needExpand)
    {
        m_view->expand(dataIdx);
    }
}
