#include "widget.h"
#include "ui_widget.h"

#include <QFileDialog>
#include <QDebug>

#include "public_functions.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
}

Widget::~Widget()
{
    delete ui;
}

// 方法2：移除所有行（更高效，会改变行数）
void removeAllTableRows(QTableWidget* tableWidget) {
    if (!tableWidget) return;

    // 从最后一行开始删除，避免索引偏移
    while (tableWidget->rowCount() > 0) {
        tableWidget->removeRow(0);
    }
    // 此时行数为0，表头保持不变
    // 如果需要保留原行数，可以重新设置行数
    // tableWidget->setRowCount(originalRowCount);
}

void clearTreeWidgetItems(QTreeWidget* treeWidget) {
    if (!treeWidget) return; // 空指针检查

    // 方法1：通过takeTopLevelItem移除所有顶层项（推荐）
    // 从最后一项开始移除，避免索引问题
    while (treeWidget->topLevelItemCount() > 0) {
        // takeTopLevelItem会移除项但不删除，需要手动释放内存
        QTreeWidgetItem* item = treeWidget->takeTopLevelItem(0);
        delete item; // 释放内存
    }

    // 方法2：使用clear()函数（内部会自动删除所有项）
    // 注意：clear()会移除所有项并释放内存，与方法1效果相同
    // treeWidget->clear();
}



void Widget::on_pushButton_clicked()
{
    if(p_arxmlLib)
    {
        delete p_arxmlLib;
    }
    QString filePath=QFileDialog::getOpenFileName(this,"Select Arxml File","","ARXML Files (*.arxml);;所有文件 (*)");
    if(!filePath.isEmpty())
    {
        p_arxmlLib=new ArxmlLib();
        int ret=p_arxmlLib->libInit(filePath.toUtf8().data());
        if(ret)
        {
            qDebug()<<QString("Error[%1]").arg(ret);
        }
        queryDataBaseInfo();
        ui->lineEdit->setText(filePath);
    }
}

void Widget::queryDataBaseInfo()
{
    switch (ui->stackedWidget->currentIndex())
    {
    case 0:
        querySwDataTypesInfo();
        break;
    default:
        break;
    }
}

void Widget::querySwDataTypesInfo()
{
    removeAllTableRows(ui->tabv_BaseType);
    auto map=p_arxmlLib->getSwDataBaseMap();
    for(auto it=map.begin();it!=map.end();it++)
    {
        int rowCount=ui->tabv_BaseType->rowCount();
        auto swDataType=it->second;
        ui->tabv_BaseType->insertRow(rowCount);
        QTableWidgetItem *shortNameItem=new QTableWidgetItem(swDataType->shortName.data());
        QTableWidgetItem *encodingItem=new QTableWidgetItem(Autosar::encodeingTypeFromEnumToString(swDataType->encodingType).data());
        QTableWidgetItem *absoluteSizeItem=new QTableWidgetItem(QString::number(swDataType->absoluteSize));
        ui->tabv_BaseType->setItem(rowCount,0,shortNameItem);
        ui->tabv_BaseType->setItem(rowCount,1,encodingItem);
        ui->tabv_BaseType->setItem(rowCount,2,absoluteSizeItem);
    }
}

//void Widget::queryCompuMethodsInfo()
//{
//    clearTreeWidgetItems(ui->treev_CompuMethod);
//    auto map=p_arxmlLib->getCompuMethodMap();
//    for(auto it=map.begin();it!=map.end();it++)
//    {
//        int rowCount=ui->tabv_BaseType->rowCount();
//        auto swDataType=it->second;
//        ui->tabv_BaseType->insertRow(rowCount);
//        QTableWidgetItem *shortNameItem=new QTableWidgetItem(swDataType->shortName.data());
//        QTableWidgetItem *encodingItem=new QTableWidgetItem(Autosar::encodeingTypeFromEnumToString(swDataType->encodingType).data());
//        QTableWidgetItem *absoluteSizeItem=new QTableWidgetItem(QString::number(swDataType->absoluteSize));
//        ui->tabv_BaseType->setItem(rowCount,0,shortNameItem);
//        ui->tabv_BaseType->setItem(rowCount,1,encodingItem);
//        ui->tabv_BaseType->setItem(rowCount,2,absoluteSizeItem);
//    }
//}
