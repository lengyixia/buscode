#include "ethernetmsgdisplaydialog.h"
#include "ui_dbdisplaydialog.h"

#include "utils.h"
#include "DBCHelper.h"

#include <QStandardItemModel>
#include <QSortFilterProxyModel>

EthernetMsgDisplayDialog::EthernetMsgDisplayDialog(QWidget *parent)
    : DbDisplayDialog(parent)
{
    ui->treeView->setSelectionMode(QAbstractItemView::SingleSelection);
}

std::tuple<bool, QString, QString, quint32> EthernetMsgDisplayDialog::getMessage()
{
    resetChnList(getProtocolChannels(ChannelFlag::kEthFlag));
    return getSelectResult();
}

std::tuple<bool, QString, QString, quint32> EthernetMsgDisplayDialog::getMessage(const Channel &chn)
{
    resetChnList(QList<Channel>()<<chn);
    return getSelectResult();
}

StateMap EthernetMsgDisplayDialog::buildModels()
{
    StateMap mp;
    m_model->setHorizontalHeaderLabels(QStringList()<<tr("Name")<<tr("Tx Node")<<tr("Id")<<tr("Comment"));
    for(const auto &chn : m_chnList)
    {
//        DataBaseLoadState state=dbObj.getDataBaseLoadState(chn); // 获取通道数据库文件的加载状态
//        DataBaseLoadState state = DataBaseLoadState::Loaded;
//        mp[chn]=state;
//        if(state!=Loaded)
//            continue;

        QStandardItem *chnNameItem = new QStandardItem(chn.name);
        m_model->appendRow(chnNameItem);
        if(chn.type==Channel::EthChannel)
        {
            for(auto file : m_ArxmlFiles)
            {
                QStandardItem *fileNameItem = new QStandardItem(chn.name);
                createInterfacesItem(fileNameItem);
                createPdusItem(fileNameItem);
                chnNameItem->appendRow(fileNameItem);
            }
        }
        else Q_ASSERT(false);
    }
    return mp;
}

void EthernetMsgDisplayDialog::createInterfacesItem(QStandardItem *chnNameItem)
{
    // 根据SDK传入channel参数，获取Interfaces
    QStandardItem *interfaceItem = new QStandardItem("Interfaces");
    for(auto interface : m_Interfaces)
    {
        QStandardItem *ifItem = new QStandardItem(interface);
        auto services = m_ServiceMap[interface];
        for(auto service : services)
        {
            int id = 0;
            QStandardItem *serviceItem = new QStandardItem(service);
            serviceItem->setData(id,Qt::UserRole);
            serviceItem->setChild(serviceItem->row(), 2, new QStandardItem(Utils::Base::formatHexNum(id)));
        }
        interfaceItem->appendRow(ifItem);
    }
    chnNameItem->appendRow(interfaceItem);
}

void EthernetMsgDisplayDialog::createPdusItem(QStandardItem *chnNameItem)
{
    // 根据SDK传入channel参数，获取Pdus
    QStandardItem *pduItems = new QStandardItem("Pdus");
    for(auto pdu : m_Pdus)
    {
        QStandardItem *pduItem = new QStandardItem(pdu);
        pduItems->appendRow(pduItem);
    }
    chnNameItem->appendRow(pduItems);
}

std::tuple<bool, QString, QString, quint32> EthernetMsgDisplayDialog::getSelectResult()
{
    std::tuple<bool,QString,QString,quint32> ret(false,QString(),QString(),-1);
    if(exec()!=QDialog::Accepted) return ret;
    // 查看是否有选项被选中
    QModelIndexList indexes = ui->treeView->selectionModel()->selection().indexes();
    if(indexes.size()==0) return ret;
    // 将过滤的Model映射到源Model
    QModelIndex sourceIndex = m_sortModel->mapToSource(indexes[0]);
    if(!sourceIndex.isValid()) return ret;
    QModelIndex sourceIndexC0 = sourceIndex.sibling(sourceIndex.row(), 0);
    if (!sourceIndexC0.isValid()) return ret;
    QStandardItem *item = m_model->itemFromIndex(sourceIndexC0);
    QVariant var = item->data(Qt::UserRole);
    if (!var.isValid()) return ret;
    QString chnName;
    QStandardItem *p = item->parent();
    while(p!=nullptr)
    {
        chnName = p->text();
        p = p->parent();
    }
    QString serviceName = sourceIndexC0.data().toString();
    quint32 id = var.value<quint32>();
    return std::make_tuple(true,chnName,serviceName,id);
}
