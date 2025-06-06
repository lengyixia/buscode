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
    for (QMap<qintptr, QStringList>::const_iterator it = m_portInfoMap.constBegin(); it != m_portInfoMap.constEnd(); ++it)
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

ConnectInfoDialog::~ConnectInfoDialog()
{
    delete ui;
}
