#include "panelsiganaldisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "databasemanager.h"
#include "utils.h"

#include <QStandardItemModel>
#include <QSortFilterProxyModel>

PanelSiganalDisplayDialog::PanelSiganalDisplayDialog(QWidget *parent)
    : DbDisplayDialog(parent)
{
    ui->treeView->setSelectionMode(QAbstractItemView::ExtendedSelection);
}

bool PanelSiganalDisplayDialog::buildModels()
{
    bool flag = false;  //如果m_chnList中有一个加载数据库就为true

    auto &dbObj = AppSingleton<DataBaseManager>::instance();
    m_model->setHorizontalHeaderLabels(QStringList()<<tr("Name")<<tr("Tx Node")<<tr("Id")<<tr("Comment"));


}
