#include"FilterWidget.h"
#include"ui_FilterWidget.h"
#include"wizbus_basic_c++.h"
#include"wizbus_basic.h"
#include"lasaLog.h"
#include"wizbus_can.h"
#include"wizbus_error.h"
#include"wizbus_lin.h"
#include"wizbus_flexray.h"
#include"wizbus_devsetting.h"
#include<QMenu>
#include<QAction>
#include<QMouseEvent>
#include<QMessageBox>
#include<QFileDialog>
#include<QTimer>
#include<QTableWidgetItem>

FilterWidget::FilterWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FilterWidget)
{
    ui->setupUi(this);
    setWindowTitle(tr("Filter Demo"));
    initUI();
}

FilterWidget::~FilterWidget()
{

    delete ui;
}


void FilterWidget::initUI()
{
    auto ret=wbSetChnsChangeCallBackOBj([&](const char* nameList){onPortNamesChanged(nameList);});
    sainfo<<"wbSetChnsChangeCallBackOBj:"<<ret;
    if(ret!=0)
        return;
    ret=wbGetAvaliableChns(nullptr,0);
    sainfo<<"wbGetAvaliableChns:"<<ret;
    ui->treeWidget_content->header()->setVisible(false);

    ui->tableWidget_canIdList->horizontalHeader()->setSectionResizeMode(0,QHeaderView::Stretch);
    ui->tableWidget_canIdList->horizontalHeader()->setSectionResizeMode(1,QHeaderView::Fixed);

    ui->tableWidget_linIdList->horizontalHeader()->setSectionResizeMode(0,QHeaderView::Stretch);
    ui->tableWidget_linIdList->horizontalHeader()->setSectionResizeMode(1,QHeaderView::Fixed);

    ui->tableWidget_frIdList->horizontalHeader()->setSectionResizeMode(0,QHeaderView::Stretch);
    ui->tableWidget_frIdList->horizontalHeader()->setSectionResizeMode(1,QHeaderView::Fixed);

    ui->tableWidget_canIdList->horizontalHeader()->hide();
    ui->tableWidget_linIdList->horizontalHeader()->hide();
    ui->tableWidget_frIdList->horizontalHeader()->hide();

    ui->tableWidget_canIdList->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->tableWidget_linIdList->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->tableWidget_frIdList->setContextMenuPolicy(Qt::CustomContextMenu);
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
    QByteArray name{nameList};
    if(name.isEmpty())
    {
        return;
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
    m_frList.clear();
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
            auto item{new QTreeWidgetItem{ItemType::FrChild}};
            item->setText(0,port);
            m_frList.append(item);
            continue;
        }
    }
    ui->treeWidget_content->topLevelItem(0)->insertChildren(0,m_canList);
    ui->treeWidget_content->topLevelItem(1)->insertChildren(0,m_linList);
    ui->treeWidget_content->topLevelItem(2)->insertChildren(0,m_frList);
    ui->treeWidget_content->topLevelItem(0)->setExpanded(true);
    ui->treeWidget_content->topLevelItem(1)->setExpanded(true);
    ui->treeWidget_content->topLevelItem(2)->setExpanded(true);

    if(!m_canList.isEmpty())
    {
        ui->treeWidget_content->setCurrentItem(m_canList[0]);
    }
    else if(!m_linList.isEmpty())
    {
        ui->treeWidget_content->setCurrentItem(m_linList[0]);
    }
    else if(!m_frList.isEmpty())
    {
        ui->treeWidget_content->setCurrentItem(m_frList[0]);
    }
}

void FilterWidget::on_treeWidget_content_currentItemChanged(QTreeWidgetItem *current, QTreeWidgetItem *previous)
{
    Q_UNUSED(previous);

//    if(current->type()==0)
//    {
//        sabug;
//        if(current->isExpanded())
//        {
//            ui->treeWidget_content->collapseItem(current);
//        }
//        else
//        {
//            ui->treeWidget_content->expandItem(current);
//        }

//        return;
//    }
    if(current->type()==ItemType::CanChild)
    {
        ui->groupBox_canMain->setTitle(current->text(0));
        ui->stackedWidget_settings->setCurrentIndex(1);
        canRefresh();

    }
    if(current->type()==ItemType::LinChild)
    {
        ui->groupBox_linMain->setTitle(current->text(0));
        ui->stackedWidget_settings->setCurrentIndex(2);
        linRefresh();
    }
    if(current->type()==ItemType::FrChild)
    {
        ui->groupBox_frMain->setTitle(current->text(0));
        ui->stackedWidget_settings->setCurrentIndex(3);
        frRefresh();
    }
}

void FilterWidget::on_pushButton_canApply_clicked()
{
    const auto&& curPortName{ui->groupBox_canMain->title().toLatin1()};
    wbMessageFilter filter;

    //direction filter
    filter.directionFilter=ui->comboBox_canDirection->currentIndex();
    //filter mode
    filter.filterMode=ui->comboBox_canMode->currentIndex();
    //protocol
    filter.protocol=ui->comboBox_canProtocol->currentIndex();
    //filter type
    filter.filterType=ui->comboBox_canType->currentIndex();
    if(filter.filterType==2)
    {

        const auto&& idLen{ui->tableWidget_canIdList->rowCount()};
        if(idLen==0)
        {
            filter.idLeng=0;
            //return;
        }
        auto filterIDList{new MessageID[idLen]};

        bool castOK{false};
        for(int i{0};i!=idLen;++i)
        {
            filterIDList[i].canId=ui->tableWidget_canIdList->item(i,0)->text().toUInt(&castOK,16);
            if(castOK==false)
            {
                QMessageBox::warning(this,tr("Install Warning"),tr("Invalid ID:")+ui->tableWidget_canIdList->item(i,0)->text());
                return;
            }
            castOK=false;
        }
        filter.idLeng=idLen;
        filter.idList=filterIDList;
    }
    else if(filter.filterType==1)
    {
        filter.filterType=1;

        auto filterIDList{new MessageID[2]};

        bool castOK{false};
        filterIDList[0].canId=ui->lineEdit_idTemplate->text().toUInt(&castOK,16);//***
        if(castOK==false)
        {
            QMessageBox::warning(this,tr("Install Warning"),tr("Invalid ID Template:")+ui->lineEdit_idTemplate->text());
            return;
        }
        castOK=false;
        filterIDList[1].canId=ui->lineEdit_idMask->text().toUInt(&castOK,16);//***
        if(castOK==false)
        {
            QMessageBox::warning(this,tr("Install Warning"),tr("Invalid Mask:")+ui->lineEdit_idTemplate->text());
            return;
        }
        filter.idLeng=2;
        filter.idList=filterIDList;
    }
    else if(filter.filterType==0)
    {
        filter.filterType=0;

        auto filterIDList{new MessageID[2]};

        bool castOK{false};
        filterIDList[0].canId=ui->lineEdit_beginID->text().toUInt(&castOK,16);//***
        if(castOK==false)
        {
            QMessageBox::warning(this,tr("Install Warning"),tr("Invalid start ID:")+ui->lineEdit_idTemplate->text());
            return;
        }
        castOK=false;
        filterIDList[1].canId=ui->lineEdit_endID->text().toUInt(&castOK,16);//***
        if(castOK==false)
        {
            QMessageBox::warning(this,tr("Install Warning"),tr("Invalid end ID:")+ui->lineEdit_idTemplate->text());
            return;
        }
        filter.idLeng=2;
        filter.idList=filterIDList;
    }

    auto ret{wbOpenChn(curPortName.data(),1000)};
    sainfo<<"wbOpenChn:"<<ret;
    sabug<<"curPortName:"<<curPortName;
    sabug<<"filter.filterType:"<<filter.filterType;
    ret=wbSetCanRecvFilter(curPortName.data(),&filter);
    sainfo<<"wbSetRecvFilter:"<<ret;
}

void FilterWidget::canRefresh()
{
    auto ret{wbOpenChn(ui->groupBox_canMain->title().toLatin1().data(),1000)};
    sainfo<<"wbOpenChn:"<<ret;
    wbMessageFilter filter;
    ret=wbGetRecvFilter(ui->groupBox_canMain->title().toLatin1().data(),&filter);
    sabug<<"wbGetCanRecvFilter:"<<ret;
    if(ret!=0)
        return;
    //direction
    ui->comboBox_canDirection->setCurrentIndex(filter.directionFilter);
    ui->comboBox_canMode->setCurrentIndex(filter.filterMode);
    ui->comboBox_canProtocol->setCurrentIndex(filter.protocol);
    ui->comboBox_canType->setCurrentIndex(filter.filterType);
    sabug<<"filter.filterType:"<<filter.filterType;

    if(filter.filterType==2)
    {
        clearIdListTable(ui->tableWidget_canIdList);
        for(wb_uint32_t i{0};i!=filter.idLeng;++i)
        {
            ui->tableWidget_canIdList->insertRow(ui->tableWidget_canIdList->rowCount());
            auto newItem{new QTableWidgetItem{QString::number(filter.idList[i].canId,16)}};
            ui->tableWidget_canIdList->setItem(ui->tableWidget_canIdList->rowCount()-1,0,newItem);
            auto deleteItem{new QPushButton{tr("Delete")}};
            connect(deleteItem,&QPushButton::clicked,[&](){
                ui->tableWidget_canIdList->removeRow(ui->tableWidget_canIdList->currentRow());
            });
            ui->tableWidget_canIdList->setCellWidget(ui->tableWidget_canIdList->rowCount()-1,1,deleteItem);
        }
    }
    else if(filter.filterType==1)
    {
        ui->lineEdit_idMask->setText(QString::number(filter.idList[1].canId,16));
        ui->lineEdit_idTemplate->setText(QString::number(filter.idList[0].canId,16));
    }
    else if(filter.filterType==0)
    {
        ui->lineEdit_beginID->setText(QString::number(filter.idList[0].canId,16));
        ui->lineEdit_endID->setText(QString::number(filter.idList[1].canId,16));
    }
}

void FilterWidget::linRefresh()
{

}

void FilterWidget::frRefresh()
{

}

void FilterWidget::clearIdListTable(QTableWidget* idListTable)
{
    const auto&& rowCount{idListTable->rowCount()};
    for(int i{rowCount};i>=0;--i)
    {
        idListTable->removeRow(i);
    }
}

void FilterWidget::on_pushButton_canRefresh_clicked()
{
    canRefresh();
}

void FilterWidget::on_pushButton_canUinstall_clicked()
{
    auto ret{wbOpenChn(ui->groupBox_canMain->title().toLatin1().data(),1000)};
    sainfo<<"wbOpenChn:"<<ret;
    ret=wbClearCanRecvFilter(ui->groupBox_canMain->title().toLatin1().data());
    sainfo<<"wbClearCanRecvFilter:"<<ret;
}

void FilterWidget::on_pushButton_newCanID_clicked()
{
    ui->tableWidget_canIdList->insertRow(ui->tableWidget_canIdList->rowCount());
    auto newItem{new QTableWidgetItem};
    ui->tableWidget_canIdList->setItem(ui->tableWidget_canIdList->rowCount()-1,0,newItem);
    auto deleteItem{new QPushButton{tr("Delete")}};
    connect(deleteItem,&QPushButton::clicked,[&](){
        ui->tableWidget_canIdList->removeRow(ui->tableWidget_canIdList->currentRow());
    });
    ui->tableWidget_canIdList->setCellWidget(ui->tableWidget_canIdList->rowCount()-1,1,deleteItem);
}

void FilterWidget::on_tableWidget_canIdList_customContextMenuRequested(const QPoint &pos)
{
    auto&& curItem{ui->tableWidget_canIdList->itemAt(pos)};
    if(curItem==nullptr)
    {
        return;
    }
    QMenu menu;
    menu.addAction(tr("Delete Current ID"),[&](){ui->tableWidget_canIdList->removeRow(curItem->row());});
    menu.addAction(tr("Clear List"),[&](){
        clearIdListTable(ui->tableWidget_canIdList);
    });
    menu.exec(QCursor::pos());

}

void FilterWidget::on_pushButton_linInstall_clicked()
{ 
    const auto&& curPortName{ui->groupBox_linMain->title().toLatin1()};
    wbMessageFilter filter;
    //direction filter
    filter.directionFilter=ui->comboBox_linDirection->currentIndex();
    //filter mode
    filter.filterMode=ui->comboBox_linMode->currentIndex();
    //filter type
    filter.filterType=ui->comboBox_linType->currentIndex();
    if(filter.filterType==2)
    {
        const auto&& idLen{ui->tableWidget_linIdList->rowCount()};
        if(idLen==0)
        {
            filter.idLeng=0;
            //return;
        }
        auto filterIDList{new MessageID[idLen]};

        bool castOK{false};
        for(int i{0};i!=idLen;++i)
        {
            filterIDList[i].linId.linId=ui->tableWidget_linIdList->item(i,0)->text().toUInt(&castOK,16);
            if(castOK==false)
            {
                QMessageBox::warning(this,tr("Install Warning"),tr("Invalid ID:")+ui->tableWidget_linIdList->item(i,0)->text());
                return;
            }
            castOK=false;
        }
        filter.idLeng=idLen;
        filter.idList=filterIDList;
    }
    else if(filter.filterType==1)
    {
        auto filterIDList{new MessageID[2]};
        bool castOK{false};
        filterIDList[0].linId.linId=ui->lineEdit_linIdTemplate->text().toUInt(&castOK,16);//***
        if(castOK==false)
        {
            QMessageBox::warning(this,tr("Install Warning"),tr("Invalid ID Template:")+ui->lineEdit_linIdTemplate->text());
            return;
        }
        castOK=false;
        filterIDList[1].linId.linId=ui->lineEdit_linIdMask->text().toUInt(&castOK,16);//***
        if(castOK==false)
        {
            QMessageBox::warning(this,tr("Install Warning"),tr("Invalid Mask:")+ui->lineEdit_linIdTemplate->text());
            return;
        }
        filter.idLeng=2;
        filter.idList=filterIDList;
    }
    else if(filter.filterType==0)
    {
        filter.filterType=0;
        auto filterIDList{new MessageID[2]};

        bool castOK{false};
        filterIDList[0].linId.linId=ui->lineEdit_linBeginID->text().toUInt(&castOK,16);//***
        if(castOK==false)
        {
            QMessageBox::warning(this,tr("Install Warning"),tr("Invalid start ID:")+ui->lineEdit_linIdTemplate->text());
            return;
        }
        castOK=false;
        filterIDList[1].linId.linId=ui->lineEdit_linEndID->text().toUInt(&castOK,16);//***
        if(castOK==false)
        {
            QMessageBox::warning(this,tr("Install Warning"),tr("Invalid end ID:")+ui->lineEdit_linIdTemplate->text());
            return;
        }
        filter.idLeng=2;
        filter.idList=filterIDList;
    }
    auto ret{wbOpenChn(curPortName.data(),1000)};
    sainfo<<"wbOpenChn:"<<ret;
    ret=wbSetLinRecvFilter(curPortName.data(),&filter);
    sainfo<<"wbSetRecvFilter:"<<ret;
}

void FilterWidget::on_pushButton_linRefresh_clicked()
{
    auto ret{wbOpenChn(ui->groupBox_linMain->title().toLatin1().data(),1000)};
    sainfo<<"wbOpenChn:"<<ret;
    wbMessageFilter filter;
    ret=wbGetRecvFilter(ui->groupBox_linMain->title().toLatin1().data(),&filter);//***
    sabug<<"wbGetCanRecvFilter:"<<ret;
    if(ret!=0)
        return;

    //direction
    ui->comboBox_linDirection->setCurrentIndex(filter.directionFilter);
    ui->comboBox_linMode->setCurrentIndex(filter.filterMode);
    ui->comboBox_linType->setCurrentIndex(filter.filterType);

    sabug<<"filter.filterType:"<<filter.filterType;
    if(filter.filterType==2)
    {
        clearIdListTable(ui->tableWidget_linIdList);
        for(wb_uint32_t i{0};i!=filter.idLeng;++i)
        {
            ui->tableWidget_linIdList->insertRow(ui->tableWidget_linIdList->rowCount());
            auto newItem{new QTableWidgetItem{QString::number(filter.idList[i].linId.linId,16)}};
            ui->tableWidget_linIdList->setItem(ui->tableWidget_linIdList->rowCount()-1,0,newItem);
            auto deleteItem{new QPushButton{tr("Delete")}};
            connect(deleteItem,&QPushButton::clicked,[&](){
                ui->tableWidget_linIdList->removeRow(ui->tableWidget_linIdList->currentRow());
            });
            ui->tableWidget_linIdList->setCellWidget(ui->tableWidget_linIdList->rowCount()-1,1,deleteItem);
        }
    }
    else if(filter.filterType==1)
    {
        ui->lineEdit_linIdMask->setText(QString::number(filter.idList[1].linId.linId,16));
        ui->lineEdit_linIdTemplate->setText(QString::number(filter.idList[0].linId.linId,16));
    }
    else if(filter.filterType==0)
    {
        ui->lineEdit_linBeginID->setText(QString::number(filter.idList[0].linId.linId,16));
        ui->lineEdit_linEndID->setText(QString::number(filter.idList[1].linId.linId,16));
    }
}

void FilterWidget::on_pushButton_linUinstall_clicked()
{
    auto ret{wbOpenChn(ui->groupBox_linMain->title().toLatin1().data(),1000)};
    sainfo<<"wbOpenChn:"<<ret;
    ret=wbClearLinRecvFilter(ui->groupBox_linMain->title().toLatin1().data());
    sainfo<<"wbClearLinRecvFilter:"<<ret;
}

void FilterWidget::on_pushButton_frRefresh_clicked()
{
    auto ret{wbOpenChn(ui->groupBox_frMain->title().toLatin1().data(),1000)};
    sainfo<<"wbOpenChn:"<<ret;
    wbMessageFilter filter;
    ret=wbGetRecvFilter(ui->groupBox_frMain->title().toLatin1().data(),&filter);//***
    sabug<<"wbGetCanRecvFilter:"<<ret;
    if(ret!=0)
        return;

    //direction
    ui->comboBox_frDirection->setCurrentIndex(filter.directionFilter);
    ui->comboBox_frMode->setCurrentIndex(filter.filterMode);
    ui->comboBox_frType->setCurrentIndex(filter.filterType);
    sabug<<"filter.filterType:"<<filter.filterType;
    if(filter.filterType==2)
    {
        clearIdListTable(ui->tableWidget_frIdList);
        for(wb_uint32_t i{0};i!=filter.idLeng;++i)
        {
            ui->tableWidget_frIdList->insertRow(ui->tableWidget_frIdList->rowCount());
            auto newItem{new QTableWidgetItem{QString::number(filter.idList[i].flexrayId.slotId,16)}};
            ui->tableWidget_frIdList->setItem(ui->tableWidget_frIdList->rowCount()-1,0,newItem);
            auto deleteItem{new QPushButton{tr("Delete")}};
            connect(deleteItem,&QPushButton::clicked,[&](){
                ui->tableWidget_frIdList->removeRow(ui->tableWidget_frIdList->currentRow());
            });
            ui->tableWidget_frIdList->setCellWidget(ui->tableWidget_frIdList->rowCount()-1,1,deleteItem);

        }
    }
    else if(filter.filterType==1)
    {
        ui->lineEdit_frIdMask->setText(QString::number(filter.idList[1].flexrayId.slotId,16));
        ui->lineEdit_frIdTemplate->setText(QString::number(filter.idList[0].flexrayId.slotId,16));
    }
    else if(filter.filterType==0)
    {
        ui->lineEdit_frBeginID->setText(QString::number(filter.idList[0].flexrayId.slotId,16));
        ui->lineEdit_frEndID->setText(QString::number(filter.idList[1].flexrayId.slotId,16));
    }
}

void FilterWidget::on_pushButton_frUinstall_clicked()
{
    auto ret{wbOpenChn(ui->groupBox_frMain->title().toLatin1().data(),1000)};
    sainfo<<"wbOpenChn:"<<ret;
    ret=wbClearFrRecvFilter(ui->groupBox_frMain->title().toLatin1().data());
    sainfo<<"wbClearFrRecvFilter:"<<ret;
}

void FilterWidget::on_pushButton_frInstall_clicked()
{
    const auto&& curPortName{ui->groupBox_frMain->title().toLatin1()};

    wbMessageFilter filter;
    //direction filter
    filter.directionFilter=ui->comboBox_frDirection->currentIndex();
    //filter mode
    filter.filterMode=ui->comboBox_frMode->currentIndex();
    //filter type
    filter.filterType=ui->comboBox_frType->currentIndex();
    //filter type
    if(filter.filterType==2)
    {
        const auto&& idLen{ui->tableWidget_frIdList->rowCount()};
        if(idLen==0)
        {
            filter.idLeng=0;
            //return;
        }
        auto filterIDList{new MessageID[idLen]};

        bool castOK{false};
        for(int i{0};i!=idLen;++i)
        {
            filterIDList[i].flexrayId.slotId=ui->tableWidget_frIdList->item(i,0)->text().toUInt(&castOK,16);
            if(castOK==false)
            {
                QMessageBox::warning(this,tr("Install Warning"),tr("Invalid ID:")+ui->tableWidget_frIdList->item(i,0)->text());
                return;
            }
            castOK=false;
        }
        filter.idLeng=idLen;
        filter.idList=filterIDList;
    }
    else if(filter.filterType==1)
    {

        auto filterIDList{new MessageID[2]};

        bool castOK{false};
        filterIDList[0].flexrayId.slotId=ui->lineEdit_frIdTemplate->text().toUInt(&castOK,16);//***
        if(castOK==false)
        {
            QMessageBox::warning(this,tr("Install Warning"),tr("Invalid ID Template:")+ui->lineEdit_frIdTemplate->text());
            return;
        }
        castOK=false;
        filterIDList[1].flexrayId.slotId=ui->lineEdit_frIdMask->text().toUInt(&castOK,16);//***
        if(castOK==false)
        {
            QMessageBox::warning(this,tr("Install Warning"),tr("Invalid Mask:")+ui->lineEdit_frIdTemplate->text());
            return;
        }
        filter.idLeng=2;
        filter.idList=filterIDList;
    }
    else if(filter.filterType==0)
    {
        auto filterIDList{new MessageID[2]};

        bool castOK{false};
        filterIDList[0].flexrayId.slotId=ui->lineEdit_frBeginID->text().toUInt(&castOK,16);//***
        if(castOK==false)
        {
            QMessageBox::warning(this,tr("Install Warning"),tr("Invalid start ID:")+ui->lineEdit_frIdTemplate->text());
            return;
        }
        castOK=false;
        filterIDList[1].flexrayId.slotId=ui->lineEdit_frEndID->text().toUInt(&castOK,16);//***
        if(castOK==false)
        {
            QMessageBox::warning(this,tr("Install Warning"),tr("Invalid end ID:")+ui->lineEdit_frIdTemplate->text());
            return;
        }
        filter.idLeng=2;
        filter.idList=filterIDList;
    }
    auto ret{wbOpenChn(curPortName.data(),1000)};
    sabug<<"filter.filterType:"<<filter.filterType;
    ret=wbSetFrRecvFilter(curPortName.data(),&filter);
    sainfo<<"wbSetRecvFilter:"<<ret;
}

void FilterWidget::on_pushButton_newfrID_clicked()
{
    ui->tableWidget_frIdList->insertRow(ui->tableWidget_frIdList->rowCount());
    auto newItem{new QTableWidgetItem};
    ui->tableWidget_frIdList->setItem(ui->tableWidget_frIdList->rowCount()-1,0,newItem);
    auto deleteItem{new QPushButton{tr("Delete")}};
    connect(deleteItem,&QPushButton::clicked,[&](){
        ui->tableWidget_frIdList->removeRow(ui->tableWidget_frIdList->currentRow());
    });
    ui->tableWidget_frIdList->setCellWidget(ui->tableWidget_frIdList->rowCount()-1,1,deleteItem);
}

void FilterWidget::on_pushButton_newLinID_clicked()
{
    ui->tableWidget_linIdList->insertRow(ui->tableWidget_linIdList->rowCount());
    auto newItem{new QTableWidgetItem};
    ui->tableWidget_linIdList->setItem(ui->tableWidget_linIdList->rowCount()-1,0,newItem);
    auto deleteItem{new QPushButton{tr("Delete")}};
    connect(deleteItem,&QPushButton::clicked,[&](){
        ui->tableWidget_linIdList->removeRow(ui->tableWidget_linIdList->currentRow());
    });
    ui->tableWidget_linIdList->setCellWidget(ui->tableWidget_linIdList->rowCount()-1,1,deleteItem);
}

void FilterWidget::on_tableWidget_linIdList_customContextMenuRequested(const QPoint &pos)
{
    auto&& curItem{ui->tableWidget_linIdList->itemAt(pos)};
    if(curItem==nullptr)
    {
        return;
    }
    QMenu menu;
    menu.addAction(tr("Delete Current ID"),[&](){ui->tableWidget_linIdList->removeRow(curItem->row());});
    menu.addAction(tr("Clear List"),[&](){
        clearIdListTable(ui->tableWidget_linIdList);
    });
    menu.exec(QCursor::pos());
}

void FilterWidget::on_tableWidget_frIdList_customContextMenuRequested(const QPoint &pos)
{
    auto&& curItem{ui->tableWidget_frIdList->itemAt(pos)};
    if(curItem==nullptr)
    {
        return;
    }
    QMenu menu;
    menu.addAction(tr("Delete Current ID"),[&](){ui->tableWidget_frIdList->removeRow(curItem->row());});
    menu.addAction(tr("Clear List"),[&](){
        clearIdListTable(ui->tableWidget_frIdList);
    });
    menu.exec(QCursor::pos());
}

void FilterWidget::on_comboBox_canType_currentIndexChanged(int index)
{
    ui->stackedWidget_filterType->setCurrentIndex(index);
}

void FilterWidget::on_pushButton_clearCanIdList_clicked()
{
    clearIdListTable(ui->tableWidget_canIdList);
}

void FilterWidget::on_pushButton_clearLinIdList_clicked()
{
    clearIdListTable(ui->tableWidget_linIdList);
}

void FilterWidget::on_comboBox_linType_currentIndexChanged(int index)
{
    ui->stackedWidget_linFilterType->setCurrentIndex(index);
}

void FilterWidget::on_pushButton_clearFrIdList_clicked()
{
    clearIdListTable(ui->tableWidget_frIdList);
}

void FilterWidget::on_comboBox_frType_currentIndexChanged(int index)
{
    ui->stackedWidget_frFilterType->setCurrentIndex(index);
}

void FilterWidget::on_treeWidget_content_itemClicked(QTreeWidgetItem *item, int column)
{
    if(column==0)
    {
        if(item->isExpanded())
        item->setExpanded(false);
        else
            item->setExpanded(true);
    }
}
