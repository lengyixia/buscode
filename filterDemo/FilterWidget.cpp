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
//    constexpr int ARRAY_LEN{1*1024};
//    wb_int8_t portNameCache[ARRAY_LEN]{0};
//    wb_uint16_t cacheLen{ARRAY_LEN};
//    auto ret{wbGetAvaliableChns(portNameCache,cacheLen)};
//    sabug<<"wbGetAvaliableChns:"<<ret;
//    if(ret!=1)
//        return;
//    QByteArray namesArr{portNameCache,cacheLen};
//    if(namesArr.isEmpty())
//        return;
//    auto nameList{namesArr.split(',')};
//    foreach(const auto& item,nameList)
//    {
//        if(item[0]=='c'||item[0]=='C')
//        {
//            ui->treeWidget_content->topLevelItem(0)->addChild(new QTreeWidgetItem{ui->treeWidget_content->topLevelItem(0)});
//        }
    //    }
}

void FilterWidget::onPortNamesChanged(const char *nameList)
{
    auto count{ui->treeWidget_content->topLevelItemCount()};
    for(int i{0};i!=count;++i)
    {
        ui->treeWidget_content->topLevelItem(i)->takeChildren();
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
            auto item{new QTreeWidgetItem{0}};
            item->setText(0,port);
            m_canList.append(item);
            continue;
        }
        if(port[0]=='l'||port[0]=='L')
        {
            auto item{new QTreeWidgetItem{1}};
            item->setText(0,port);
            m_linList.append(item);
            continue;
        }
        if(port[0]=='f'||port[0]=='F')
        {
            auto item{new QTreeWidgetItem{2}};
            item->setText(0,port);
            m_fxrList.append(item);
            continue;
        }
    }
    ui->treeWidget_content->topLevelItem(0)->insertChildren(0,m_canList);
    ui->treeWidget_content->topLevelItem(1)->insertChildren(0,m_linList);
    ui->treeWidget_content->topLevelItem(2)->insertChildren(0,m_fxrList);
}
