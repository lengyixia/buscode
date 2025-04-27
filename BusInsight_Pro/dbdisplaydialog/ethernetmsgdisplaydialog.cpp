#include "ethernetmsgdisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "libarxml.h"
#include "utils.h"
#include "DBCHelper.h"

#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include "appsingleton.h"
#include "arxmlserviceinfo.h"

EthernetMsgDisplayDialog::EthernetMsgDisplayDialog(QWidget *parent)
    : DbDisplayDialog(parent)
{
    ui->treeView->setModel(m_sortModel);
    SameLevelSelectionModel* selectionModel = new SameLevelSelectionModel(m_sortModel, ui->treeView);
    ui->treeView->setSelectionModel(selectionModel);
    ui->treeView->setSelectionMode(QAbstractItemView::ContiguousSelection);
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
    QStandardItem *it = new QStandardItem("Eth");
    m_model->appendRow(it);
    m_model->setHorizontalHeaderLabels(QStringList()<<tr("Name")<<tr("Id"));
//    QList<QString> inifList = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceInformationsStr();
    auto fileList = AppSingleton<ArxmlServiceInfo>::instance().getFileListLoaded();
    for(auto &fm : fileList)
    {
        auto fileItem = new QStandardItem(fm);
        fileItem->setData("fileName", Qt::UserRole + 2);
        auto interfaceList = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceInformationStrsByFName(fm);
        for(auto &inf : interfaceList)
        {
            auto interfaceItem = new QStandardItem(inf);
            interfaceItem->setData("interface", Qt::UserRole + 2);
            auto psvNmList = AppSingleton<ArxmlServiceInfo>::instance().getPsvcStrByIName(fm, inf);
            for(auto &psvNm : psvNmList)
            {
                auto psvItem = new QStandardItem(psvNm);
                psvItem->setData("instance", Qt::UserRole + 2);
                interfaceItem->appendRow(psvItem);
            }
            auto rsvNmList = AppSingleton<ArxmlServiceInfo>::instance().getRsvcStrByIName(fm, inf);
            for(auto &rsvNm : rsvNmList)
            {
                auto rsvItem = new QStandardItem(rsvNm);
                rsvItem->setData("instance", Qt::UserRole + 2);
                interfaceItem->appendRow(rsvItem);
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
        if(itemConStr == "fileName")
        {
            int interfaceNum = item->rowCount();
            for(int i = 0; i < interfaceNum; i++)
            {
                auto interfaceItem = item->child(i);
                if(interfaceItem == nullptr) continue;
                int instanceNum = interfaceItem->rowCount();
                for(int j = 0; j < instanceNum; j++)
                {
                    auto instanceItem = interfaceItem->child(j);
                    if(instanceItem->data(Qt::UserRole + 2) == "instance")
                    {
                        if(instanceItem->parent() != nullptr)
                        {
                            if(instanceItem->parent()->parent() != nullptr)
                            {
                                retList.append({instanceItem->text(), item->text()});
                            }
                        }
                    }
                }
            }
        }
        else if(itemConStr == "interface")
        {
            int instanceNum = item->rowCount();
            for(int i = 0; i < instanceNum; i++)
            {
                auto instanceItem = item->child(i);
                if(instanceItem->data(Qt::UserRole + 2) == "instance")
                {
                    if(instanceItem->parent() != nullptr)
                    {
                        if(instanceItem->parent()->parent() != nullptr)
                        {
                            retList.append({instanceItem->text(), item->parent()->text()});
                        }
                    }
                }
            }
        }
        if(item->data(Qt::UserRole + 2) == "instance")
        {
            if(item->parent() != nullptr)
            {
                if(item->parent()->parent() != nullptr)
                {
                    retList.append({item->text(), item->parent()->parent()->text()});
                }
            }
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
            qDebug() << "cccccccccccccccccccccccccccccccccccc";
            QMouseEvent *mouseEvent = dynamic_cast<QMouseEvent*>(event);
            if(mouseEvent == nullptr) return true;
            if (mouseEvent->button() == Qt::LeftButton)
            {
                qDebug() << "ddddddddddddddddddddddddddddddddddddddddddd";
                QModelIndex index = ui->treeView->indexAt(mouseEvent->pos());
                if (index.isValid())
                {
                    qDebug() << "eeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee";
                    startDepth = getNodeDepth(index);
                    isDragging = true;
                }
            }
        }
        else if (event->type() == QEvent::MouseMove)
        {
            qDebug() << "ffffffffffffffffffffffffffffffffffffffff";
            if (isDragging)
            {
                qDebug() << "ggggggggggggggggggggggggggggggggggggggg";
                QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
                QModelIndex index = ui->treeView->indexAt(mouseEvent->pos());
                if (index.isValid())
                {
                    qDebug() << "hhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhh";
                    int currentDepth = getNodeDepth(index);
                    if (currentDepth != startDepth)
                    {
                        qDebug() << "iiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiii";
                        if(m_selectionModel != nullptr)
                        {
                            qDebug() << "jjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjjj";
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
