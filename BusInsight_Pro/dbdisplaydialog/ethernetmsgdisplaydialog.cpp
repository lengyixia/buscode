#include "ethernetmsgdisplaydialog.h"
#include "ui_dbdisplaydialog.h"

#include "utils.h"
#include "DBCHelper.h"

#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include "appsingleton.h"
#include "arxmlserviceinfo.h"

EthernetMsgDisplayDialog::EthernetMsgDisplayDialog(QWidget *parent)
    : DbDisplayDialog(parent)
{
    ui->treeView->setSelectionMode(QAbstractItemView::MultiSelection);
    m_needUpdate = true;
}

StateMap EthernetMsgDisplayDialog::buildModels()
{
    QStandardItem *it = new QStandardItem("Eth");
    m_model->appendRow(it);
    m_model->setHorizontalHeaderLabels(QStringList()<<tr("Name")<<tr("Id"));
    QList<QString> inifList = AppSingleton<ArxmlServiceInfo>::instance().getAllInterfaceInformation();
    QStandardItem *item = nullptr;
    for(auto inifStr : inifList)
    {
        InterfaceInformation *inif = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceInformation(inifStr);
        if(inif->serviceInstaceType == ServiceInstaceType::RequiredServiceInstace_Type)
        {
            item = new QStandardItem(inif->requiredServiceInstace->shortName.data());
            m_instanceMaptoInterface.insert(inif->requiredServiceInstace->shortName.data(), inif->shortName.data());
        }
        else
        {
            item = new QStandardItem(inif->providedServiceInstace->shortName.data());
            m_instanceMaptoInterface.insert(inif->providedServiceInstace->shortName.data(), inif->shortName.data());
        }
        it->appendRow(item);
    }
    return StateMap();
}

QList<QPair<QString, QString>> EthernetMsgDisplayDialog::getSelectResult()
{
    QList<QPair<QString, QString>> retPairList;
    if(exec()!=QDialog::Accepted) return retPairList;
    // 查看是否有选项被选中
    QModelIndexList indexes = ui->treeView->selectionModel()->selection().indexes();
    if(indexes.size()==0) return retPairList;
    // 将过滤的Model映射到源Model
    for(auto index : indexes)
    {
        QModelIndex sourceIndex = m_sortModel->mapToSource(index);
        if(!sourceIndex.isValid()) continue;
        QModelIndex sourceIndexC0 = sourceIndex.sibling(sourceIndex.row(), 0);
        if (!sourceIndexC0.isValid()) continue;
        QStandardItem *item = m_model->itemFromIndex(sourceIndexC0);
        retPairList.append({item->text(), m_instanceMaptoInterface[item->text()]});
    }
    return retPairList;
}
