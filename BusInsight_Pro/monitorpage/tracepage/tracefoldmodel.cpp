#include "tracefoldmodel.h"
#include "busdataframe.h"
#include "traceitem.h"
#include <QMutexLocker>

TraceFoldModel::TraceFoldModel(QTreeView *view, QObject *parent, bool hasLimit)
    : TraceModel(view,parent,hasLimit)
{

}

void TraceFoldModel::appendData(const std::shared_ptr<BusDataFrame> &dataframe)
{
    const QString key = QString("%1:%2").arg(dataframe->vname).arg(dataframe->id);

    if(m_itemMap.contains(key))
    {
        m_rootItem->changeText(m_itemMap[key]->row(),dataframe);
    }
    else
    {
        TraceItem *pItem = new TraceItem(1,dataframe,m_rootItem);
        m_rootItem->appendChild(pItem);
        m_itemMap.insert(key,pItem);
    }

    //test
//    if(m_itemMap.contains(key))
//    {
//        m_rootItem->changeText(m_itemMap[key]->row(),dataframe);

////        //test
////        emit dataChanged(index(m_itemMap[key]->row(),0),index(m_itemMap[key]->row(),3));
//    }
//    else
//    {
//        beginInsertRows(QModelIndex(),m_rootItem->row(),m_rootItem->row());
//        TraceItem *pItem = new TraceItem(1,dataframe,m_rootItem);
//        m_rootItem->appendChild(pItem);
//        m_itemMap.insert(key,pItem);
//        endInsertRows();
//    }
}

void TraceFoldModel::removeAllData()
{
    TraceModel::removeAllData();
    m_itemMap.clear();
}

void TraceFoldModel::updateUi()
{
    //test
    beginResetModel();
    endResetModel();
    m_view->scrollToBottom();
}
