#include "EditHashDialog.h"
#include "ui_EditHashDialog.h"
#include<QMenu>

EditHashDialog::EditHashDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::EditHashDialog)
{
    ui->setupUi(this);
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget->setContextMenuPolicy(Qt::CustomContextMenu);

}

EditHashDialog::~EditHashDialog()
{
    delete ui;
}

void EditHashDialog::setData(const QHash<QString, QVariant> &data)
{
    foreach(auto const& item,data.keys())
    {
        ui->tableWidget->insertRow(ui->tableWidget->rowCount());
        auto item0{new QTableWidgetItem{item}};
        auto item1{new QTableWidgetItem{data.value(item).toString()}};
        ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,item0);
        ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,1,item1);
    }
}

QHash<QString, QVariant> EditHashDialog::getData()
{
    QHash<QString,QVariant> result;
    for(int i{0};i!=ui->tableWidget->rowCount();++i)
    {
        result[ui->tableWidget->item(i,0)->text()]=ui->tableWidget->item(i,1)->text();
    }
    return result;
}

void EditHashDialog::clearData()
{
    auto rowCount{ui->tableWidget->rowCount()};
    for(int i{rowCount};i>=0;--i)
    {
        ui->tableWidget->removeRow(i);
    }
}

void EditHashDialog::on_tableWidget_customContextMenuRequested(const QPoint &pos)
{
    auto item{ui->tableWidget->itemAt(pos)};
    if(item==nullptr)
        return;
    QMenu menu;
    menu.addAction(tr("Delete row"),[&](){ui->tableWidget->removeRow(item->row());});
    menu.exec(QCursor::pos());
}

void EditHashDialog::on_pushButton_add_clicked()
{
    ui->tableWidget->insertRow(ui->tableWidget->rowCount());
    auto item0{new QTableWidgetItem};
    auto item1{new QTableWidgetItem};
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,0,item0);
    ui->tableWidget->setItem(ui->tableWidget->rowCount()-1,1,item1);
}
