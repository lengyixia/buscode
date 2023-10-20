#include "filtertreewidget.h"
#include <QDebug>
#include <QHeaderView>
#include "monitoritem.h"
#include "monitorfilterdata.h"
#include <math.h>

static void setItemData(QTreeWidgetItem *item, const QStringList &datas,bool checked = true)
{
    for(int i =0;i<datas.size();++i)
    {
        item->setText(i,datas.at(i));
    }
    item->setFlags(Qt::ItemIsUserCheckable|Qt::ItemIsEnabled|Qt::ItemIsSelectable);
    item->setCheckState(0,checked ? Qt::Checked : Qt::Unchecked);
}

template<typename T>
void appendDataHelp(QMap<T,QPair<int,QTreeWidgetItem*>> &m,const T &key)
{
    if(m.contains(key))
    {
        ++m[key].first;
    }
    else
    {
        m.insert(key,qMakePair(1,nullptr));
    }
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

static QString getTypeStr(const QString &t) {return t;}
static QString getTypeStr(int t) {return MonitorRow::getFrameTypeStr(MonitorRow::FrameType(t));}
static QString getTypeStr(bool t) {return t ? "Tx" : "Rx";}
static QString getTypeStr(quint32 t) {return QString("0x%1").arg(t,0,16);}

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

template<typename T>
static void updateUiHelp(QMap<T,QPair<int,QTreeWidgetItem*>> &m,QTreeWidgetItem *pItem,MonitorFilterData &data)
{
    for(auto it = m.begin();it!=m.end();++it)
    {
        if(it->second == nullptr)
        {
            QTreeWidgetItem *item = new QTreeWidgetItem();
            setItemData(item,QStringList()<<getTypeStr(it.key()),!data.contains(it.key()));
            sortInsert(pItem,item);
            pItem->setHidden(false);
            it->second = item;
            setParentItemChecked(pItem);
        }
        it->second->setText(1,QString::number(it->first));
    }
}

FilterTreeWidget::FilterTreeWidget(MonitorFilterData &filterData,QWidget *parent)
    : QTreeWidget(parent)
    , m_filterData(filterData)
{
    //初始化表头
    QTreeWidgetItem *headerItem = this->headerItem();
    headerItem->setText(0,"Type");
    headerItem->setText(1,"Count");
    this->setColumnWidth(0,160);
    this->setColumnWidth(1,40);

    //添加父节点
    QTreeWidgetItem *m_chnItem = new QTreeWidgetItem(this);
    setItemData(m_chnItem,QStringList()<<"Chn");
    QTreeWidgetItem *m_typeItem = new QTreeWidgetItem(this);
    setItemData(m_typeItem,QStringList()<<"Frame Type");
    QTreeWidgetItem *m_dirItem = new QTreeWidgetItem(this);
    setItemData(m_dirItem,QStringList()<<"Dir");
    QTreeWidgetItem *m_idItem = new QTreeWidgetItem(this);
    setItemData(m_idItem,QStringList()<<"ID");
    m_parentItemList << m_chnItem << m_typeItem << m_dirItem << m_idItem;
    initParentItem();

    //连接选中的信号
    connect(this,&QTreeWidget::itemClicked,this,&FilterTreeWidget::onItemClicked);
}

void FilterTreeWidget::appendData(MonitorRow *row)
{
    appendDataHelp(m_chnMap,row->chnName);
    appendDataHelp(m_typeMap,static_cast<int>(row->frameType));
    appendDataHelp(m_dirMap,row->isTx);
    appendDataHelp(m_idMap,row->id);
}

void FilterTreeWidget::updateUi()
{
    updateUiHelp(m_chnMap,m_parentItemList[CHN],m_filterData);
    updateUiHelp(m_typeMap,m_parentItemList[FRAMETYPE],m_filterData);
    updateUiHelp(m_dirMap,m_parentItemList[DIR],m_filterData);
    updateUiHelp(m_idMap,m_parentItemList[ID],m_filterData);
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
        m_filterData.addFrameType(MonitorRow::getFrameFromStr(data));
        break;
    case DIR:
        m_filterData.addIsTx(data=="Tx");
        break;
    case ID:
        m_filterData.addId(data.toUInt(nullptr,16));
        break;
    default:
        break;
    }
}

void FilterTreeWidget::delDataToFilter(const QString &data, FilterColumns col)
{
    switch (col)
    {
    case CHN:
        m_filterData.delChnName(data);
        break;
    case FRAMETYPE:
        m_filterData.delFrameType(MonitorRow::getFrameFromStr(data));
        break;
    case DIR:
        m_filterData.delIsTx(data=="Tx");
        break;
    case ID:
        m_filterData.delId(data.toUInt(nullptr,16));
        break;
    default:
        break;
    }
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
