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
static void setRootItemData(QTreeWidgetItem *item, const QStringList &datas)
{
    for(int i =0;i<datas.size();++i)
    {
        item->setText(i,datas.at(i));
    }
}

void appendDataHelp(QMap<QString,QPair<quint64,QTreeWidgetItem*>> &m,const QString &key,bool isFiltered)
{
    if(!m.contains(key)) m.insert(key,qMakePair(0,nullptr));
     ++m[key].first;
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
    if(!(pItem->flags()&Qt::ItemIsUserCheckable))
        return;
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
        }
        it->second->setText(1,QString::number(it->first));
    }
}
static void updateChnUI(QMap<QString,ChnItermFilterItem>& m,QTreeWidgetItem *pItem,int idx,TraceFilterData &data)
{
    for(auto it = m.begin();it!=m.end();++it)
    {
        if(it->chnItem == nullptr)
        {
            QTreeWidgetItem *item = new QTreeWidgetItem();
            setItemData(item,QStringList()<<it.key(),!data.has(idx,it.key()));
            sortInsert(pItem,item);
            pItem->setHidden(false);
            it->chnItem = item;
        }
        it->chnItem->setText(1,QString::number(it->number));

        //添加 ID并设定个数
        auto &idMp=it->m_idMap;
        for(auto iter=idMp.begin();iter!=idMp.end();iter++){
            if(iter->second==nullptr)
            {
             QTreeWidgetItem *idItem = new QTreeWidgetItem();
             setItemData(idItem,QStringList()<<iter.key(),!data.has((int)FilterTreeWidget::ID,it.key()+iter.key()));
             sortInsert(it->chnItem,idItem);
             iter->second = idItem;
             setParentItemChecked(it->chnItem);
            }
            iter->second->setText(1,QString::number(iter->first));
        }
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
    setRootItemData(m_chnItem,QStringList()<<tr("Chn"));
    QTreeWidgetItem *m_typeItem = new QTreeWidgetItem(this);
    setRootItemData(m_typeItem,QStringList()<<tr("Frame Type"));
    QTreeWidgetItem *m_dirItem = new QTreeWidgetItem(this);

    setRootItemData(m_dirItem,QStringList()<<tr("Dir"));
    // QTreeWidgetItem *m_idItem = new QTreeWidgetItem(this);
    // setItemData(m_idItem,QStringList()<<tr("ID"));
    m_parentItemList << m_chnItem << m_typeItem << m_dirItem;
                     // << m_idItem;
    initParentItem();

    //连接选中的信号
    connect(this,&QTreeWidget::itemClicked,this,&FilterTreeWidget::onItemClicked);
}

void FilterTreeWidget::appendData(const std::shared_ptr<BusDataFrame> &dataframe,bool isFiltered)
{
    if(!m_chnMap.contains(dataframe->vChnName))
        m_chnMap.insert(dataframe->vChnName,ChnItermFilterItem{});
    m_chnMap[dataframe->vChnName].number++;
    auto& idmp=m_chnMap[dataframe->vChnName].m_idMap;
    if(!idmp.contains(dataframe->getIdStr()))
        idmp.insert(dataframe->getIdStr(),qMakePair(0,nullptr));
    idmp[dataframe->getIdStr()].first++;
    //     if(!isFiltered) ++m[key].first;

    // appendDataHelp(m_chnMap,dataframe->vChnName,isFiltered);
    appendDataHelp(m_typeMap,dataframe->getFrameTypeStr(),isFiltered);
    appendDataHelp(m_dirMap,dataframe->rxMsg->isTx ? "Tx" : "Rx",isFiltered);

    // appendDataHelp(m_idMap,dataframe->vChnName+" "+dataframe->getIdStr(),isFiltered);
}

void FilterTreeWidget::appendData(const std::shared_ptr<DgDoIpData> &dataFrame, bool isFiltered)
{
    if(!m_chnMap.contains("Ethernet"))
        m_chnMap.insert("Ethernet",ChnItermFilterItem{});
    m_chnMap["Ethernet"].number++;
    auto& idmp=m_chnMap["Ethernet"].m_idMap;
    if(!idmp.contains("Doip"))
        idmp.insert("Doip",qMakePair(0,nullptr));
    idmp["Doip"].first++;
}

void FilterTreeWidget::appendData(const std::shared_ptr<SomeIpRawData> &dataFrame, bool isFiltered)
{
    if(!m_chnMap.contains("Ethernet"))
        m_chnMap.insert("Ethernet",ChnItermFilterItem{});
    m_chnMap["Ethernet"].number++;
    QString frameType=dataFrame->isSomeIpSd()?"SOME/IP SD":"SOME/IP";
    auto& idmp=m_chnMap["Ethernet"].m_idMap;
    if(!idmp.contains(frameType))
        idmp.insert(frameType,qMakePair(0,nullptr));
    idmp[frameType].first++;
}

void FilterTreeWidget::removeAllData()
{
    m_chnMap.clear();
    m_typeMap.clear();
    m_dirMap.clear();
    // m_idMap.clear();
    initParentItem();
}

void FilterTreeWidget::updateUi()
{
    updateChnUI(m_chnMap,m_parentItemList[CHN],0,m_filterData);
    updateUiHelp(m_typeMap,m_parentItemList[FRAMETYPE],1,m_filterData);
    updateUiHelp(m_dirMap,m_parentItemList[DIR],2,m_filterData);
   // updateUiHelp(m_idMap,m_parentItemList[ID],3,m_filterData);
}

void FilterTreeWidget::pythonSetFilter(const QString &data)
{
    addDataToFilter(data,FilterColumns::ID);
}

void FilterTreeWidget::pythonRemoveFilter(const QString &data)
{
    delDataToFilter(data,FilterColumns::ID);
}

void FilterTreeWidget::resetCount()
{
    for(auto it=m_chnMap.begin();it!=m_chnMap.end();it++)
    {
        auto &filterItem=it.value();
        filterItem.number=0;
        auto &idMap=filterItem.m_idMap;
        for(auto iter=idMap.begin();iter!=idMap.end();iter++)
        {
            auto &pair=iter.value();
            pair.first=0;
        }
    }
    for(auto it=m_dirMap.begin();it!=m_dirMap.end();it++)
    {
        it.value().first=0;
    }
    for(auto it=m_typeMap.begin();it!=m_typeMap.end();it++)
    {
        it.value().first=0;
    }
    emit filterDataChange();
}

void FilterTreeWidget::initParentItem()
{
    for(int i =0;i<m_parentItemList.size();++i)
    {
        QTreeWidgetItem *pItem = m_parentItemList[i];
        qDeleteAll(pItem->takeChildren());
        pItem->setHidden(true);
        pItem->setFlags(pItem->flags() & ~Qt::ItemIsUserCheckable);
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
    auto parent=item->parent();
    if(parent)
    {
        int idx;
        QString text;
        bool isIdClicked=false;
        if(parent->parent()) //ID层
        {
            idx=3;
            text=parent->text(0)+" "+item->text(0);
            isIdClicked=true;

        }
        else
        {
          idx= indexOfTopLevelItem(item->parent());
          text=item->text(0);
        }
        if(item->checkState(0)==Qt::Unchecked)
        {
            addDataToFilter(text,FilterColumns(idx));
            if(idx==0)
            {
                auto idCount=item->childCount();
                for(int i=0;i<idCount;i++)
                {
                    auto idItem=item->child(i);
                    addDataToFilter(item->text(0)+" "+idItem->text(0),FilterColumns::ID);
                    idItem->setCheckState(0,Qt::Unchecked);
                }
            }
        }
        else if(item->checkState(0)==Qt::Checked)
        {
            if(idx==0)
            {
                auto idCount=item->childCount();
                for(int i=0;i<idCount;i++)
                {
                    auto idItem=item->child(i);
                    delDataToFilter(item->text(0)+" "+idItem->text(0),FilterColumns::ID);
                    idItem->setCheckState(0,Qt::Checked);
                }
            }
            delDataToFilter(text,FilterColumns(idx));
            if(isIdClicked)
                //当CHN为不选中状态时，点击ID，使能该通道显示
                delDataToFilter(parent->text(0),CHN);
        }
        setParentItemChecked(item->parent());
    }
//    else
//    {
//        bool f = item->checkState(0)==Qt::Checked;
//        int idx = indexOfTopLevelItem(item);
//        for(int i =0;i<item->childCount();++i)
//        {
//            QTreeWidgetItem *child = item->child(i);
//            if(f)
//            {
//                delDataToFilter(child->text(0),FilterColumns(idx));
//                child->setCheckState(0,Qt::Checked);
//            }
//            else
//            {
//                addDataToFilter(child->text(0),FilterColumns(idx));
//                child->setCheckState(0,Qt::Unchecked);
//            }
//        }
//    }
}
