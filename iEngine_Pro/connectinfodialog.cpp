#include "connectinfodialog.h"
#include "ui_connectinfodialog.h"

ConnectInfoDialog::ConnectInfoDialog(const QMap<qintptr, QStringList>& portInfoMap, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ConnectInfoDialog)
    , m_portInfoMap(portInfoMap)
{
    ui->setupUi(this);
    ui->treeWidget->setHeaderLabels(QStringList() << "Socket Id" << "Listening Port");
    p_topLevelItem = ui->treeWidget->invisibleRootItem();
    this->setWindowFlags(this->windowFlags() & ~Qt::WindowContextHelpButtonHint);
    this->setWindowTitle("Connect Info Dialog");
    updateConnectInfoDialog(portInfoMap);
}

ConnectInfoDialog::~ConnectInfoDialog()
{
    delete ui;
}

void removeChildrenRecursively(QTreeWidgetItem *parent)
{
    for (int i = 0; i < parent->childCount(); ++i) {
        removeChildrenRecursively(parent->child(i));
    }
    qDeleteAll(parent->takeChildren()); // takeChildren() 返回所有子节点并清空父节点
}

void ConnectInfoDialog::updateConnectInfoDialog(const QMap<qintptr, QStringList> &portInfoMap)
{
    if(p_topLevelItem == nullptr)
    {
         p_topLevelItem = ui->treeWidget->invisibleRootItem();
    }
    removeChildrenRecursively(p_topLevelItem);
    for (QMap<qintptr, QStringList>::const_iterator it = portInfoMap.constBegin(); it != portInfoMap.constEnd(); ++it)
    {
        qintptr socketId = it.key();
        QStringList portList = it.value();
        QTreeWidgetItem *socketItem = new QTreeWidgetItem(p_topLevelItem);
        socketItem->setText(0, QString::number(socketId));
        p_topLevelItem->addChild(socketItem);
        for(const QString &port : portList)
        {
            QTreeWidgetItem *portItem = new QTreeWidgetItem(socketItem);
            portItem->setText(0, port);
            socketItem->addChild(portItem);
        }
    }
}
