#include "ethernetmsgdisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "etharxmlparser.h"
#include "utils.h"
#include "DBCHelper.h"

#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include "appsingleton.h"
#include "etharxmlserviceinfo.h"

EthernetMsgDisplayDialog::EthernetMsgDisplayDialog(QWidget *parent)
    : DbDisplayDialog(parent)
{
    ui->treeView->setModel(m_sortModel);
    setWindowTitle(tr("Select Instance"));
    SameLevelSelectionModel* selectionModel = new SameLevelSelectionModel(m_sortModel, ui->treeView);
    ui->treeView->setSelectionModel(selectionModel);
    ui->treeView->setSelectionMode(QAbstractItemView::ContiguousSelection);
    ui->treeView->header()->setSectionResizeMode(QHeaderView::Interactive);
    connect(&AppSingleton<ArxmlServiceInfo>::instance(), &ArxmlServiceInfo::arxmlFileUpdate, this, [=](){
        m_model->clear();
        ui->treeView->header()->setSortIndicator(0, Qt::AscendingOrder);
        ui->treeView->header()->setSectionResizeMode(QHeaderView::ResizeToContents);
        ui->treeView->setSelectionBehavior(QAbstractItemView::SelectRows);
        ui->treeView->setUniformRowHeights(true);
        ui->lineEdit->clear();
        buildModels();
        ui->treeView->expandAll();
    });
    m_needUpdate = true;
}

StateMap EthernetMsgDisplayDialog::buildModels()
{
    QStandardItem *it=new QStandardItem("Eth");
    m_model->appendRow(it);
    m_model->setHorizontalHeaderLabels(QStringList()<<tr("Name")<<tr("Id"));
//    QList<QString> inifList = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceInformationsStr();
    auto fileList=AppSingleton<ArxmlServiceInfo>::instance().getFileListLoaded();
    for(auto &fm:fileList)
    {
        auto fileItem=new QStandardItem(fm);
        fileItem->setToolTip(fm);
        fileItem->setData("fileName", Qt::UserRole + 2);
        auto interfaceList=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceInformationStrsByFName(fm);
        for(auto &inf:interfaceList)
        {
            auto interfaceItem=new QStandardItem(inf);
            interfaceItem->setToolTip(inf);
            interfaceItem->setData("interface",Qt::UserRole+2);
            auto psvNmList=AppSingleton<ArxmlServiceInfo>::instance().getPsvcStrByIName(fm,inf);
            if(psvNmList.size()!=0)
            {
                auto ProvideTitle=new QStandardItem("Provided Instances");
                interfaceItem->appendRow(ProvideTitle);
                for(auto &psvNm:psvNmList)
                {
                    auto psvItem = new QStandardItem(psvNm);
                    psvItem->setToolTip(psvNm);
                    psvItem->setData("instance", Qt::UserRole + 2);
                    psvItem->setData(fm,Qt::UserRole+4);
                    ProvideTitle->appendRow(psvItem);
                }

            }

            auto rsvNmList = AppSingleton<ArxmlServiceInfo>::instance().getRsvcStrByIName(fm, inf);
            if(rsvNmList.size()!=0)
            {
                auto RequiredTitle=new QStandardItem("Required Instances");
                interfaceItem->appendRow(RequiredTitle);
                for(auto &rsvNm:rsvNmList)
                {
                    auto rsvItem = new QStandardItem(rsvNm);
                    rsvItem->setToolTip(rsvNm);
                    rsvItem->setData("instance", Qt::UserRole + 2);
                    rsvItem->setData(fm,Qt::UserRole+4);
                    RequiredTitle->appendRow(rsvItem);
                }
            }
            fileItem->appendRow(interfaceItem);
        }
        it->appendRow(fileItem);
    }
    ui->treeView->expandAll();
    return StateMap();
}

QList<QPair<QString, QString>> EthernetMsgDisplayDialog::getSelectResult()
{
    QList<QPair<QString, QString>> retList;
    if(exec()!=QDialog::Accepted) return retList;
    // 查看是否有选项被选中
    QModelIndexList indexes = ui->treeView->selectionModel()->selection().indexes();
    if(indexes.size()==0) return retList;
    // 将过滤的Model映射到源Model
    for(auto index : indexes)
    {
        QModelIndex sourceIndex = m_sortModel->mapToSource(index);
        if(!sourceIndex.isValid()) continue;
        QModelIndex sourceIndexC0 = sourceIndex.sibling(sourceIndex.row(), 0);
        if (!sourceIndexC0.isValid()) continue;
        QStandardItem *item = m_model->itemFromIndex(sourceIndexC0);
        if(item == nullptr) continue;
        QString itemConStr = item->data(Qt::UserRole + 2).toString();
        if(item->data(Qt::UserRole + 2)=="instance")
        {
            retList.append({item->text(),item->data(Qt::UserRole+4).toString()});
        }
    }
    ui->treeView->clearSelection();
    return retList;
}

int EthernetMsgDisplayDialog::getNodeDepth(const QModelIndex &index)
{
    int depth = 0;
    QModelIndex current = index;
    while (current.isValid())
    {
        current = current.parent();
        depth++;
    }
    return depth;
}

bool EthernetMsgDisplayDialog::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == ui->treeView)
    {
        if (event->type() == QEvent::MouseButtonPress)
        {
            QMouseEvent *mouseEvent = dynamic_cast<QMouseEvent*>(event);
            if(mouseEvent == nullptr) return true;
            if (mouseEvent->button() == Qt::LeftButton)
            {
                QModelIndex index = ui->treeView->indexAt(mouseEvent->pos());
                if (index.isValid())
                {
                    startDepth = getNodeDepth(index);
                    isDragging = true;
                }
            }
        }
        else if (event->type() == QEvent::MouseMove)
        {
            if (isDragging)
            {
                QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
                QModelIndex index = ui->treeView->indexAt(mouseEvent->pos());
                if (index.isValid())
                {
                    int currentDepth = getNodeDepth(index);
                    if (currentDepth != startDepth)
                    {
                        if(m_selectionModel != nullptr)
                        {
                            m_selectionModel->clearSelection();
                            startDepth = currentDepth;
                        }
                    }
                }
            }
        }
        else if (event->type() == QEvent::MouseButtonRelease)
        {
            if (static_cast<QMouseEvent*>(event)->button() == Qt::LeftButton)
            {
                isDragging = false;
            }
        }
    }
    return QDialog::eventFilter(obj, event);
}
