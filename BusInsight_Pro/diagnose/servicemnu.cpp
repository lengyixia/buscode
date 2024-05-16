#include "servicemnu.h"
#include "ui_servicemnu.h"
#include <QDebug>
#include <QEvent>
#include <QMouseEvent>

ServiceMnu::ServiceMnu(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ServiceMnu)
{
    ui->setupUi(this);
}

ServiceMnu::~ServiceMnu()
{
    delete ui;
}

void ServiceMnu::on_udsStdMenuListWidget_itemDoubleClicked(QListWidgetItem *item)
{
    QString text=item->text();
    text.remove(0,1);
    QStringList list=text.split("-",QString::SkipEmptyParts);

    if(list.size()<2)
        return;

    emit newSevcieAdd(list.at(0).trimmed().toInt(nullptr,16),list.at(1).trimmed());
}

