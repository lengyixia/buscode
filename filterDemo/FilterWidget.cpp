#include"FilterWidget.h"
#include"ui_FilterWidget.h"
#include"wizbus_basic_c++.h"
#include"wizbus_basic.h"
#include"lasaLog.h"
#include"wizbus_can.h"
#include"wizbus_error.h"
#include"wizbus_lin.h"
#include<QMenu>
#include<QAction>
#include<QMouseEvent>
#include<QMessageBox>
#include<QFileDialog>
#include<QTimer>


FilterWidget::FilterWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FilterWidget)
{
    ui->setupUi(this);
    setWindowTitle(tr("FilterWidget"));
    initUI();

}

FilterWidget::~FilterWidget()
{

    delete ui;
}

void FilterWidget::initUI()
{
    auto ret{wbSetChnsChangeCallBackOBj([&](const char* nameList){onPortNamesChanged(nameList);})};
    sainfo<<"wbSetChnsChangeCallBackOBj:"<<ret;
    ret=wbGetAvaliableChns(nullptr,0);
    sainfo<<"wbGetAvaliableChns:"<<ret;
    ui->treeWidget_content->header()->setVisible(false);

    m_directionGroup.addButton(ui->radioButton_onlyRx);
    m_directionGroup.addButton(ui->radioButton_onlyTx);
    m_directionGroup.addButton(ui->radioButton_bothDirect);

    m_typeGroup.addButton(ui->radioButton_id);
    m_typeGroup.addButton(ui->radioButton_mask);
    m_typeGroup.addButton(ui->radioButton_addrList);

    m_modeGroup.addButton(ui->radioButton_whitelist);
    m_modeGroup.addButton(ui->radioButton_blacklist);


}

void FilterWidget::onPortNamesChanged(const char *nameList)
{
    auto count{ui->treeWidget_content->topLevelItemCount()};
    for(int i{0};i!=count;++i)
    {
        auto itemList{ui->treeWidget_content->topLevelItem(i)->takeChildren()};
        foreach(auto item,itemList)
        {
            delete item;
        }
    }
    QString portNamesStr{nameList};
    if(portNamesStr.isEmpty())
    {
        sawarn<<"no avaliable port";
        return;
    }
    auto portNameList{portNamesStr.split(',')};
    m_canList.clear();
    m_linList.clear();
    m_fxrList.clear();
    foreach(const auto& port,portNameList)
    {
        if(port[0]=='c'||port[0]=='C')
        {
            auto item{new QTreeWidgetItem{ItemType::CanChild}};
            item->setText(0,port);
            m_canList.append(item);
            continue;
        }
        if(port[0]=='l'||port[0]=='L')
        {
            auto item{new QTreeWidgetItem{ItemType::LinChild}};
            item->setText(0,port);
            m_linList.append(item);
            continue;
        }
        if(port[0]=='f'||port[0]=='F')
        {
            auto item{new QTreeWidgetItem{ItemType::FxrChild}};
            item->setText(0,port);
            m_fxrList.append(item);
            continue;
        }
    }
    ui->treeWidget_content->topLevelItem(0)->insertChildren(0,m_canList);
    ui->treeWidget_content->topLevelItem(1)->insertChildren(0,m_linList);
    ui->treeWidget_content->topLevelItem(2)->insertChildren(0,m_fxrList);
}

void FilterWidget::on_treeWidget_content_currentItemChanged(QTreeWidgetItem *current, QTreeWidgetItem *previous)
{

    if(current->type()==ItemType::CanChild)
    {
        ui->stackedWidget_settings->setCurrentIndex(0);
    }
    if(current->type()==ItemType::LinChild)
    {
        ui->stackedWidget_settings->setCurrentIndex(1);
    }
    if(current->type()==ItemType::FxrChild)
    {
        ui->stackedWidget_settings->setCurrentIndex(2);
    }
}

void FilterWidget::on_pushButton_canApply_clicked()
{
    const auto& curItem{ui->treeWidget_content->currentItem()};
    if(curItem==nullptr)
        return;
    const auto&& curPortName {curItem->text(0).toLatin1()};
    if(curPortName.isEmpty())
        return;
    wbMessageFilter filter;
    wbSetRecvFilter(curPortName.data(),&filter);
}
