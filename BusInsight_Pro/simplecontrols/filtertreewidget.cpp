#include "filtertreewidget.h"
#include <QDebug>
#include <QHeaderView>
#include <QThread>
#include "busdataframe.h"
#include "tracefilterdata.h"
#include <math.h>
#include "utils.h"

static void setItemData(QTreeWidgetItem *item, const QStringList &datas,bool checked = true)
{
    for(int i =0;i<datas.size();++i)
    {
        item->setText(i,datas.at(i));
    }
    item->setFlags(Qt::ItemIsUserCheckable|Qt::ItemIsEnabled|Qt::ItemIsSelectable);
    item->setCheckState(0,checked ? Qt::Checked : Qt::Unchecked);
}

void appendDataHelp(QMap<QString,QPair<quint64,QTreeWidgetItem*>> &m,const QString &key,bool isFiltered)
{
    if(!m.contains(key)) m.insert(key,qMakePair(0,nullptr));
    if(!isFiltered) ++m[key].first;
}

static void sortInsert(QTreeWidgetItem *pItem,QTreeWidgetItem *item)
{
    int i = 0;
    while(i<pItem->childCount())
    {
        if(item->text(0).size()>pItem->child(i)->text(0).size())
            ++i;
        else break;
    }
    while(i<pItem->childCount())
    {
        if(item->text(0).size()!=pItem->child(i)->text(0).size()) break;
        if(item->text(0)>pItem->child(i)->text(0))
            ++i;
        else break;
    }
    pItem->insertChild(i,item);
}

void setParentItemChecked(QTreeWidgetItem *pItem)
{
    int count = pItem->childCount();
    int cur = 0;
    for(int i =0;i<count;++i)
    {
        if(pItem->child(i)->checkState(0)==Qt::Checked)
        {
            ++cur;
        }
    }
    if(cur == 0)
        pItem->setCheckState(0,Qt::Unchecked);
    else if(count == cur)
        pItem->setCheckState(0,Qt::Checked);
    else
        pItem->setCheckState(0,Qt::PartiallyChecked);
}

static void updateUiHelp(QMap<QString,QPair<quint64,QTreeWidgetItem*>> &m,QTreeWidgetItem *pItem,int idx,TraceFilterData &data)
{
    for(auto it = m.begin();it!=m.end();++it)
    {
        if(it->second == nullptr)
        {
            QTreeWidgetItem *item = new QTreeWidgetItem();
            setItemData(item,QStringList()<<it.key(),!data.has(idx,it.key()));
            sortInsert(pItem,item);
            pItem->setHidden(false);
            it->second = item;
            setParentItemChecked(pItem);
        }
        it->second->setText(1,QString::number(it->first));
    }
}

FilterTreeWidget::FilterTreeWidget(TraceFilterData &filterData,QWidget *parent)
    : QTreeWidget(parent)
    , m_filterData(filterData)
{
    //初始化表头
    QTreeWidgetItem *headerItem = this->headerItem();
    headerItem->setText(0,tr("Type"));
    headerItem->setText(1,tr("Count"));
    this->setColumnWidth(0,160);
    this->setColumnWidth(1,40);

    //添加父节点
    QTreeWidgetItem *m_chnItem = new QTreeWidgetItem(this);
    setItemData(m_chnItem,QStringList()<<tr("Chn"));
    QTreeWidgetItem *m_typeItem = new QTreeWidgetItem(this);
    setItemData(m_typeItem,QStringList()<<tr("Frame Type"));
    QTreeWidgetItem *m_dirItem = new QTreeWidgetItem(this);
    setItemData(m_dirItem,QStringList()<<tr("Dir"));
    QTreeWidgetItem *m_idItem = new QTreeWidgetItem(this);
    setItemData(m_idItem,QStringList()<<tr("ID"));
    m_parentItemList << m_chnItem << m_typeItem << m_dirItem << m_idItem;
    initParentItem();

    //连接选中的信号
    connect(this,&QTreeWidget::itemClicked,this,&FilterTreeWidget::onItemClicked);
}

void FilterTreeWidget::appendData(const std::shared_ptr<BusDataFrame> &dataframe,bool isFiltered)
{
    appendDataHelp(m_chnMap,dataframe->vChnName,isFiltered);
    appendDataHelp(m_typeMap,dataframe->getFrameTypeStr(),isFiltered);
    appendDataHelp(m_dirMap,dataframe->rxMsg->isTx ? "Tx" : "Rx",isFiltered);
//    appendDataHelp(m_idMap,Utils::Base::formatHexNum(dataframe->getId()),isFiltered);

    appendDataHelp(m_idMap,dataframe->vChnName+" "+dataframe->getIdStr(),isFiltered);
}

void FilterTreeWidget::removeAllData()
{
    m_chnMap.clear();
    m_typeMap.clear();
    m_dirMap.clear();
    m_idMap.clear();
    initParentItem();
}

void FilterTreeWidget::updateUi()
{
    updateUiHelp(m_chnMap,m_parentItemList[CHN],0,m_filterData);
    updateUiHelp(m_typeMap,m_parentItemList[FRAMETYPE],1,m_filterData);
    updateUiHelp(m_dirMap,m_parentItemList[DIR],2,m_filterData);
    updateUiHelp(m_idMap,m_parentItemList[ID],3,m_filterData);
}

void FilterTreeWidget::pythonSetFilter(const QString &data)
{
    addDataToFilter(data,FilterColumns::ID);
}

void FilterTreeWidget::pythonRemoveFilter(const QString &data)
{
    delDataToFilter(data,FilterColumns::ID);
}

void FilterTreeWidget::initParentItem()
{
    for(int i =0;i<m_parentItemList.size();++i)
    {
        QTreeWidgetItem *pItem = m_parentItemList[i];
        qDeleteAll(pItem->takeChildren());
        pItem->setHidden(true);
    }
}

void FilterTreeWidget::addDataToFilter(const QString &data, FilterColumns col)
{
    switch (col)
    {
    case CHN:
        m_filterData.addChnName(data);
        break;
    case FRAMETYPE:
        m_filterData.addFrameType(data);
        break;
    case DIR:
        m_filterData.addIsTx(data);
        break;
    case ID:
        m_filterData.addId(data);
        qDebug() << "id :" << data;
        break;
    default:
        Q_ASSERT(false);
        break;
    }

    emit filterDataChange();
}

void FilterTreeWidget::delDataToFilter(const QString &data, FilterColumns col)
{
    switch (col)
    {
    case CHN:
        m_filterData.delChnName(data);
        break;
    case FRAMETYPE:
        m_filterData.delFrameType(data);
        break;
    case DIR:
        m_filterData.delIsTx(data);
        break;
    case ID:
        m_filterData.delId(data);
        break;
    default:
        Q_ASSERT(false);
        break;
    }

    emit filterDataChange();
}

void FilterTreeWidget::onItemClicked(QTreeWidgetItem *item, int column)
{
    //Unchecked,PartiallyChecked,Checked
    if(column != 0) return;
    if(item->parent())
    {
        int idx = indexOfTopLevelItem(item->parent());
        if(item->checkState(0)==Qt::Unchecked)
        {
            addDataToFilter(item->text(0),FilterColumns(idx));
        }
        else if(item->checkState(0)==Qt::Checked)
        {
            delDataToFilter(item->text(0),FilterColumns(idx));
        }
        setParentItemChecked(item->parent());
    }
    else
    {
        bool f = item->checkState(0)==Qt::Checked;
        int idx = indexOfTopLevelItem(item);
        for(int i =0;i<item->childCount();++i)
        {
            QTreeWidgetItem *child = item->child(i);
            if(f)
            {
                delDataToFilter(child->text(0),FilterColumns(idx));
                child->setCheckState(0,Qt::Checked);
            }
            else
            {
                addDataToFilter(child->text(0),FilterColumns(idx));
                child->setCheckState(0,Qt::Unchecked);
            }
        }
    }
}
