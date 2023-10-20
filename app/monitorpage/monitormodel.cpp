#include "monitormodel.h"
#include "monitoritem.h"
#include <QDebug>
#include <QTreeView>
#include <QTimer>

//test
#include <QFile>
#include <QDateTime>
QFile testFile;

MonitorModel::MonitorModel(QTreeView *view,QObject *parent)
    : QAbstractItemModel(parent)
    , m_view(view)
{
    m_headerList << "Time" << "Chn" << "ID" << "Frame Type"
                 << "Dir"  << "Data length" << "Data";
    m_rootItem = new MonitorItem(0,nullptr,nullptr);
}

MonitorModel::~MonitorModel()
{
    delete m_rootItem;
}

QVariant MonitorModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation == Qt::Horizontal)
    {
        if(role == Qt::DisplayRole)
        {
            return m_headerList.at(section);
        }
    }
    return QVariant();
}

QVariant MonitorModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    MonitorItem *item = static_cast<MonitorItem*>(index.internalPointer());
    if (role == Qt::DisplayRole)
    {
        return item->data(index.column());
    }
    return QVariant();
}

QModelIndex MonitorModel::index(int row, int column, const QModelIndex &parent) const
{
    if (!hasIndex(row, column, parent))
        return QModelIndex();

    MonitorItem *parentItem;

    if (!parent.isValid())
        parentItem = m_rootItem;
    else
        parentItem = static_cast<MonitorItem*>(parent.internalPointer());

    MonitorItem *childItem = parentItem->child(row);
    if (childItem)
        return createIndex(row, column, childItem);
    else
        return QModelIndex();
}

QModelIndex MonitorModel::parent(const QModelIndex &index) const
{
    if (!index.isValid())
        return QModelIndex();

    MonitorItem *childItem = static_cast<MonitorItem*>(index.internalPointer());
    MonitorItem *parentItem = childItem->parentItem();

    if (parentItem == m_rootItem)
        return QModelIndex();

    return createIndex(parentItem->row(), 0, parentItem);
}

int MonitorModel::rowCount(const QModelIndex &parent) const
{
    MonitorItem *parentItem;
    if (parent.column() > 0)
        return 0;

    if (!parent.isValid())
        parentItem = m_rootItem;
    else
        parentItem = static_cast<MonitorItem*>(parent.internalPointer());

    return parentItem->childCount();
}

int MonitorModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_headerList.size();
}

MonitorItem *MonitorModel::itemFromIndex(const QModelIndex &index)
{
    if (!index.isValid())
        return NULL;
    MonitorItem *item = static_cast<MonitorItem*>(index.internalPointer());
    return item;
}

MonitorItem *MonitorModel::root()
{
    return m_rootItem;
}

void MonitorModel::appendData(MonitorRow *data)
{
    if(!testFile.isOpen())
    {
        testFile.setFileName("C:/Users/dingyu/Desktop/log.txt");
        testFile.open(QIODevice::WriteOnly);
    }
    if(data->time%100000==0)
    {
        testFile.write(QString("%1\t%2\n").arg(QDateTime::currentDateTime().toString()).arg(data->time).toUtf8());
        testFile.flush();
    }

    MonitorItem *item = new MonitorItem(1,data,m_rootItem);
    m_rootItem->appendChild(item);
    item->appendChild(new MonitorItem(2,nullptr,item));
}

void MonitorModel::updateUi()
{
    const int maxRow = 3000;
    if(m_rootItem->childCount() > maxRow)
    {
        m_rootItem->removeChilds(0,m_rootItem->childCount()-maxRow);
    }
    beginResetModel();
    endResetModel();
    m_view->scrollToBottom();
}
