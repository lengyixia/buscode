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
    setWindowTitle(tr("FilterWidget"));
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


    m_directionGroup.addButton(ui->radioButton_onlyRx);
    m_directionGroup.addButton(ui->radioButton_onlyTx);
    ui->radioButton_bothDirect->setChecked(true);
    m_directionGroup.addButton(ui->radioButton_bothDirect);

    ui->radioButton_whitelist->setChecked(true);
    m_modeGroup.addButton(ui->radioButton_whitelist);
    m_modeGroup.addButton(ui->radioButton_blacklist);

    m_protocolGroup.addButton(ui->radioButton_onlyCan);
    m_protocolGroup.addButton(ui->radioButton_onlyCanFD);
    ui->radioButton_bothProtocol->setChecked(true);
    m_protocolGroup.addButton(ui->radioButton_bothProtocol);

    m_typeGroup.addButton(ui->radioButton_canIdSegment);
    m_typeGroup.addButton(ui->radioButton_canMask);
    ui->radioButton_canIdList->setChecked(true);
    m_typeGroup.addButton(ui->radioButton_canIdList);
    //lin
    m_linDirectionGroup.addButton(ui->radioButton_linOnlyRx);
    m_linDirectionGroup.addButton(ui->radioButton_linOnlyTx);
    ui->radioButton_linBothDirect->setChecked(true);
    m_linDirectionGroup.addButton(ui->radioButton_linBothDirect);

    ui->radioButton_linWhitelist->setChecked(true);
    m_linModeGroup.addButton(ui->radioButton_linWhitelist);
    m_linModeGroup.addButton(ui->radioButton_linBlacklist);

    m_linTypeGroup.addButton(ui->radioButton_linIdSegment);
    m_linTypeGroup.addButton(ui->radioButton_linMask);
    ui->radioButton_linIdList->setChecked(true);
    m_linTypeGroup.addButton(ui->radioButton_linIdList);

    //fr
    m_frDirectionGroup.addButton(ui->radioButton_frOnlyRx);
    m_frDirectionGroup.addButton(ui->radioButton_frOnlyTx);
    ui->radioButton_frBothDirect->setChecked(true);
    m_frDirectionGroup.addButton(ui->radioButton_frBothDirect);

    ui->radioButton_frWhitelist->setChecked(true);
    m_frModeGroup.addButton(ui->radioButton_frWhitelist);
    m_frModeGroup.addButton(ui->radioButton_frBlacklist);

    m_frTypeGroup.addButton(ui->radioButton_frIdSegment);
    m_frTypeGroup.addButton(ui->radioButton_frMask);
    ui->radioButton_frIdList->setChecked(true);
    m_frTypeGroup.addButton(ui->radioButton_frIdList);

    ui->tableWidget_canIdList->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget_linIdList->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget_frIdList->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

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
    //        ui->treeWidget_content->setCurrentItem(previous);
    //        return;
    //        //ui->stackedWidget_settings->setCurrentIndex(0);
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
    if(ui->radioButton_bothDirect->isChecked())
    {
        filter.directionFilter=2;
    }
    else if(ui->radioButton_onlyRx->isChecked())
    {
        filter.directionFilter=1;
    }
    else
    {
        filter.directionFilter=0;
    }
    //filter type
    if(ui->radioButton_canIdList->isChecked())
    {
        filter.filterType=2;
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
    else if(ui->radioButton_canMask->isChecked())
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
    else if(ui->radioButton_canIdSegment->isChecked())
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

    //filter mode
    if(ui->radioButton_blacklist->isChecked())
    {
        filter.filterMode=1;
    }
    else if(ui->radioButton_whitelist->isChecked())
    {
        filter.filterMode=0;
    }
    //protocol
    if(ui->radioButton_onlyCanFD->isChecked())
    {
        filter.protocol=2;
    }
    else if(ui->radioButton_onlyCan->isChecked())
    {
        filter.protocol=1;
    }
    else if(ui->radioButton_bothProtocol->isChecked())
    {
        filter.protocol=0;//both
    }

//    MessageID filterIDList[3];
//    filterIDList[0].canId=1;
//    filterIDList[1].canId=2;
//    filterIDList[2].canId=3;
//    filter.idList=filterIDList;
//    filter.idLeng=3;
    //sabug<<"filter.idList[3]:"<<Qt::hex<<filter.idList[3].canId;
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
    ret=wbGetCanRecvFilter(ui->groupBox_canMain->title().toLatin1().data(),&filter);
    sabug<<"wbGetCanRecvFilter:"<<ret;
    if(ret!=0)
        return;

    if(filter.directionFilter==2)
    {
        ui->radioButton_bothDirect->setChecked(true);
    }
    else if(filter.directionFilter==1)
    {
        ui->radioButton_onlyRx->setChecked(true);
    }
    else
    {
        ui->radioButton_onlyTx->setChecked(true);
    }

    sabug<<"filter.filterType:"<<filter.filterType;
    if(filter.filterType==2)
    {
        clearIdListTable(ui->tableWidget_canIdList);
        ui->radioButton_canIdList->setChecked(true);
        for(wb_uint32_t i{0};i!=filter.idLeng;++i)
        {
            ui->tableWidget_canIdList->insertRow(ui->tableWidget_canIdList->rowCount());
            auto newItem{new QTableWidgetItem{QString::number(filter.idList[i].canId,16)}};
            ui->tableWidget_canIdList->setItem(ui->tableWidget_canIdList->rowCount()-1,0,newItem);
        }
    }
    else if(filter.filterType==1)
    {
        ui->radioButton_canMask->setChecked(true);
        ui->lineEdit_idMask->setText(QString::number(filter.idList[1].canId,16));
        ui->lineEdit_idTemplate->setText(QString::number(filter.idList[0].canId,16));
    }
    else if(filter.filterType==0)
    {
        ui->radioButton_canIdSegment->setChecked(true);
        ui->lineEdit_beginID->setText(QString::number(filter.idList[0].canId,16));
        ui->lineEdit_endID->setText(QString::number(filter.idList[1].canId,16));
    }

    if(filter.filterMode==1)
    {
        ui->radioButton_blacklist->setChecked(true);
    }
    else
        ui->radioButton_whitelist->setChecked(true);

    if(filter.protocol==2)
    {
        ui->radioButton_onlyCanFD->setChecked(true);
    }
    else if(filter.protocol==1)
    {
        ui->radioButton_onlyCan->setChecked(true);
    }
    else if(filter.protocol)
    {
        ui->radioButton_bothProtocol->setChecked(true);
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

void FilterWidget::on_radioButton_canIdSegment_toggled(bool checked)
{
    if(checked)
    {
        ui->stackedWidget_filterType->setCurrentIndex(0);
    }
}

void FilterWidget::on_radioButton_canMask_toggled(bool checked)
{
    if(checked)
    {
        ui->stackedWidget_filterType->setCurrentIndex(1);
    }
}

void FilterWidget::on_radioButton_canIdList_toggled(bool checked)
{
    if(checked)
    {
        ui->stackedWidget_filterType->setCurrentIndex(2);
    }
}

void FilterWidget::on_radioButton_linIdSegment_toggled(bool checked)
{
    if(checked)
    {
        ui->stackedWidget_linFilterType->setCurrentIndex(0);
    }
}

void FilterWidget::on_radioButton_linMask_toggled(bool checked)
{
    if(checked)
    {
        ui->stackedWidget_linFilterType->setCurrentIndex(1);
    }
}

void FilterWidget::on_radioButton_linIdList_toggled(bool checked)
{
    if(checked)
    {
        ui->stackedWidget_linFilterType->setCurrentIndex(2);
    }
}

void FilterWidget::on_pushButton_linInstall_clicked()
{
    const auto&& curPortName{ui->groupBox_linMain->title().toLatin1()};

    wbMessageFilter filter;
    //direction filter
    if(ui->radioButton_linBothDirect->isChecked())
    {
        filter.directionFilter=2;
    }
    else if(ui->radioButton_linOnlyRx->isChecked())
    {
        filter.directionFilter=1;
    }
    else
    {
        filter.directionFilter=0;
    }
    //filter type
    if(ui->radioButton_linIdList->isChecked())
    {
        filter.filterType=2;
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
    else if(ui->radioButton_linMask->isChecked())
    {
        filter.filterType=1;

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
    else if(ui->radioButton_linIdSegment->isChecked())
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

    //filter mode
    if(ui->radioButton_linBlacklist->isChecked())
    {
        filter.filterMode=1;
    }
    else if(ui->radioButton_linWhitelist->isChecked())
    {
        filter.filterMode=0;
    }

    auto ret{wbOpenChn(curPortName.data(),1000)};
    sainfo<<"wbOpenChn:"<<ret;
    sabug<<"curPortName:"<<curPortName;
    sabug<<"filter.filterType:"<<filter.filterType;
    ret=wbSetLinRecvFilter(curPortName.data(),&filter);
    sainfo<<"wbSetRecvFilter:"<<ret;
}

void FilterWidget::on_pushButton_linRefresh_clicked()
{
    auto ret{wbOpenChn(ui->groupBox_linMain->title().toLatin1().data(),1000)};
    sainfo<<"wbOpenChn:"<<ret;
    wbMessageFilter filter;
    ret=wbGetCanRecvFilter(ui->groupBox_linMain->title().toLatin1().data(),&filter);//***
    sabug<<"wbGetCanRecvFilter:"<<ret;
    if(ret!=0)
        return;

    if(filter.directionFilter==2)
    {
        ui->radioButton_linBothDirect->setChecked(true);
    }
    else if(filter.directionFilter==1)
    {
        ui->radioButton_linOnlyRx->setChecked(true);
    }
    else
    {
        ui->radioButton_linOnlyTx->setChecked(true);
    }

    sabug<<"filter.filterType:"<<filter.filterType;
    if(filter.filterType==2)
    {
        clearIdListTable(ui->tableWidget_linIdList);
        ui->radioButton_linIdList->setChecked(true);
        for(wb_uint32_t i{0};i!=filter.idLeng;++i)
        {
            ui->tableWidget_linIdList->insertRow(ui->tableWidget_linIdList->rowCount());
            auto newItem{new QTableWidgetItem{QString::number(filter.idList[i].linId.linId,16)}};
            ui->tableWidget_linIdList->setItem(ui->tableWidget_linIdList->rowCount()-1,0,newItem);
        }
    }
    else if(filter.filterType==1)
    {
        ui->radioButton_linMask->setChecked(true);
        ui->lineEdit_linIdMask->setText(QString::number(filter.idList[1].linId.linId,16));
        ui->lineEdit_linIdTemplate->setText(QString::number(filter.idList[0].linId.linId,16));
    }
    else if(filter.filterType==0)
    {
        ui->radioButton_linIdSegment->setChecked(true);
        ui->lineEdit_linBeginID->setText(QString::number(filter.idList[0].linId.linId,16));
        ui->lineEdit_linEndID->setText(QString::number(filter.idList[1].linId.linId,16));
    }

    if(filter.filterMode==1)
    {
        ui->radioButton_linBlacklist->setChecked(true);
    }
    else
        ui->radioButton_linWhitelist->setChecked(true);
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
    ret=wbGetFrRecvFilter(ui->groupBox_frMain->title().toLatin1().data(),&filter);//***
    sabug<<"wbGetCanRecvFilter:"<<ret;
    if(ret!=0)
        return;

    if(filter.directionFilter==2)
    {
        ui->radioButton_frBothDirect->setChecked(true);
    }
    else if(filter.directionFilter==1)
    {
        ui->radioButton_frOnlyRx->setChecked(true);
    }
    else
    {
        ui->radioButton_frOnlyTx->setChecked(true);
    }

    sabug<<"filter.filterType:"<<filter.filterType;
    if(filter.filterType==2)
    {
        clearIdListTable(ui->tableWidget_frIdList);
        ui->radioButton_frIdList->setChecked(true);
        for(wb_uint32_t i{0};i!=filter.idLeng;++i)
        {
            ui->tableWidget_frIdList->insertRow(ui->tableWidget_frIdList->rowCount());
            auto newItem{new QTableWidgetItem{QString::number(filter.idList[i].flexrayId.slotId,16)}};
            ui->tableWidget_frIdList->setItem(ui->tableWidget_frIdList->rowCount()-1,0,newItem);
        }
    }
    else if(filter.filterType==1)
    {
        ui->radioButton_frMask->setChecked(true);
        ui->lineEdit_frIdMask->setText(QString::number(filter.idList[1].flexrayId.slotId,16));
        ui->lineEdit_frIdTemplate->setText(QString::number(filter.idList[0].flexrayId.slotId,16));
    }
    else if(filter.filterType==0)
    {
        ui->radioButton_frIdSegment->setChecked(true);
        ui->lineEdit_frBeginID->setText(QString::number(filter.idList[0].flexrayId.slotId,16));
        ui->lineEdit_frEndID->setText(QString::number(filter.idList[1].flexrayId.slotId,16));
    }

    if(filter.filterMode==1)
    {
        ui->radioButton_frBlacklist->setChecked(true);
    }
    else
        ui->radioButton_frWhitelist->setChecked(true);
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
    if(ui->radioButton_frBothDirect->isChecked())
    {
        filter.directionFilter=2;
    }
    else if(ui->radioButton_frOnlyRx->isChecked())
    {
        filter.directionFilter=1;
    }
    else
    {
        filter.directionFilter=0;
    }
    //filter type
    if(ui->radioButton_frIdList->isChecked())
    {
        filter.filterType=2;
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
    else if(ui->radioButton_frMask->isChecked())
    {
        filter.filterType=1;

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
    else if(ui->radioButton_frIdSegment->isChecked())
    {
        filter.filterType=0;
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

    //filter mode
    if(ui->radioButton_frBlacklist->isChecked())
    {
        filter.filterMode=1;
    }
    else if(ui->radioButton_frWhitelist->isChecked())
    {
        filter.filterMode=0;
    }

    auto ret{wbOpenChn(curPortName.data(),1000)};
    sainfo<<"wbOpenChn:"<<ret;
    sabug<<"curPortName:"<<curPortName;
    sabug<<"filter.filterType:"<<filter.filterType;
    ret=wbSetFrRecvFilter(curPortName.data(),&filter);
    sainfo<<"wbSetRecvFilter:"<<ret;
}

void FilterWidget::on_radioButton_frIdList_toggled(bool checked)
{
    if(checked)
    {
        ui->stackedWidget_frFilterType->setCurrentIndex(2);
    }
}

void FilterWidget::on_radioButton_frMask_toggled(bool checked)
{
    if(checked)
    {
        ui->stackedWidget_frFilterType->setCurrentIndex(1);
    }
}

void FilterWidget::on_radioButton_frIdSegment_toggled(bool checked)
{
    if(checked)
    {
        ui->stackedWidget_frFilterType->setCurrentIndex(0);
    }
}

void FilterWidget::on_pushButton_newfrID_clicked()
{
    ui->tableWidget_frIdList->insertRow(ui->tableWidget_frIdList->rowCount());
    auto newItem{new QTableWidgetItem};
    ui->tableWidget_frIdList->setItem(ui->tableWidget_frIdList->rowCount()-1,0,newItem);
}

void FilterWidget::on_pushButton_newLinID_clicked()
{
    ui->tableWidget_linIdList->insertRow(ui->tableWidget_linIdList->rowCount());
    auto newItem{new QTableWidgetItem};
    ui->tableWidget_linIdList->setItem(ui->tableWidget_linIdList->rowCount()-1,0,newItem);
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
