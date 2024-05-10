#include"widget.h"
#include"ui_widget.h"
#include"wizbus_error.h"
#include"wizbus_basic.h"
#include"wizbus_can.h"
#include"wizbus_lin.h"
#include"wizbus_flexray.h"
#include"TableHorizontalHeader.h"
#include"FrTableHorizontalHeader.h"
#include"FrMsgEditor.h"
#include"wizbus_flexray.h"
#include<QDebug>
#include<QMessageBox>
#include<QTimer>
#include<QHeaderView>
#include<QFileDialog>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
    ,m_settingDialog{new SettingDialog{this}}
{
    ui->setupUi(this);
    setWindowTitle(tr("lasaDemo"));

    initConnect();

    wbLibInit();
    //通道名回调
    wbSetChnsChangeCallBackOBj([&](const char* nameList){onAddChName2Box(nameList);});
    //iEngine关闭打开通知回调
    wbSetCommStateChangeCallBackObj([&](bool enable){oniEgineStateChanged(enable);});
    wbGetAvaliableChns(nullptr,0);
     initHandle();

     initMsgEditor();

    // initConnect();
}

Widget::~Widget()
{
    wbDestroyRecvHandle(m_handle);
    wbLibExit();
    delete m_frTableHeader;
    delete m_canTableHeader;
    delete ui;
}

void Widget::onAddChName2Box(const char* nameList)
{
    QString tmp{nameList};
    if(tmp.isEmpty())
    {
        ui->comboBox_names->clear();
        ui->comboBox_names->addItem(tr("无可用通道"));
        qWarning()<<"nameList.isEmpty()";
        return;
    }
    m_boxNameList=tmp.split(',');
    m_boxNameList.sort();
    emit sigChNamesChanged(m_boxNameList);
    ui->comboBox_names->clear();
    ui->comboBox_names->addItem(tr("全部通道"));
    ui->comboBox_names->addItems(m_boxNameList);
    ui->comboBox_names->addItem(tr("关闭通道"));
    ui->comboBox_names->setCurrentIndex(0);

}

void Widget::bindCh2Handle(const QString &chName)
{
    for(const auto& item:m_boxNameList)
    {
        qDebug()<<"bind channel:"<<wbUnbindChnFromHandle(m_handle,item.toStdString().c_str());
        qDebug()<<"open channel:"<<wbCloseChn(item.toStdString().c_str());
    }
    if(chName==tr("关闭通道"))
    {
        return;
    }
    if(chName==tr("全部通道"))
    {
        for(const auto& item:m_boxNameList)
        {
            qDebug()<<"bind channel:"<<wbBindChnToHandle(m_handle,item.toStdString().c_str());
            qDebug()<<"open channel:"<<wbOpenChn(item.toStdString().c_str(),1000);
        }
        return;
    }
    qDebug()<<"bind channel:"<<wbBindChnToHandle(m_handle,chName.toStdString().c_str());
    qDebug()<<"open channel:"<<wbOpenChn(chName.toStdString().c_str(),1000);
    //setFilter(chName);
    //qDebug()<<"set call back:"<<wbSetHandleRecvCallBackObj(m_handle,[&](PRxMsg msgs){onRecvNewMsg(msgs);});

}

void Widget::oniEgineStateChanged(bool enableed)
{
    qDebug()<<"enabled:"<<enableed;
}

void Widget::initMsgEditor()
{
    auto m_canTableHeader{new TableHorizontalHeader};
    ui->widget_contaier->layout()->addWidget(m_canTableHeader);
    dynamic_cast<QVBoxLayout*>(ui->widget_contaier->layout())->addSpacerItem(&m_contaierV);

    auto m_frTableHeader{new FrTableHorizontalHeader};
    ui->widget_frMsgsContaier->layout()->addWidget(m_frTableHeader);
    dynamic_cast<QVBoxLayout*>(ui->widget_frMsgsContaier->layout())->addSpacerItem(&m_frContaierV);
}

void Widget::initHandle()
{
    qDebug()<<"wbCreateRecvHandle:"<<wbCreateRecvHandle(&m_handle,1000);
    qDebug()<<"wbSetHandleRecvCallBackObj:"<<wbSetHandleRecvCallBackObj(m_handle,[&](PRxMsg msgs){onRecvNewMsg(msgs);});
}

void Widget::onBusParaChanged(QString busName, int para)
{
    qDebug()<<"busName:"<<busName<<"para:"<<para;
    if(busName==tr("CAN"))
    {
        for(const auto &item:m_boxNameList)
        {
            if(item[0]=='c'||item[0]=='C')
            {
                wbSetCanBaudrate(item.toStdString().c_str(),para);
            }
        }
        return;
    }
    if(busName==tr("LIN"))
    {
        for(const auto &item:m_boxNameList)
        {
            if(item[0]=='L'||item[0]=='l')
            {
                wbSetLinBaudrate(item.toStdString().c_str(),para);
            }
        }
        return;
    }
}

void Widget::initConnect()
{
    //connect(m_settingDialog,&SettingDialog::sigBusParaChanged,this,&Widget::onBusParaChanged);
    connect(this,&Widget::sigChNamesChanged,m_settingDialog,&SettingDialog::onBusNameChanged);
}

void Widget::setFilter(const QString &chName)
{
    wbMessageFilter filter;
    filter.directionFilter=0;//只接收rx
    filter.filterType=2;//id过滤
    filter.filterMode=0;
    filter.protocol=0;
    MessageID filterIDList[3];
    filterIDList[0].canId=1;
    filterIDList[1].canId=2;
    filterIDList[2].canId=3;
    filter.idList=filterIDList;
    filter.idLeng=3;
    //qDebug()<<"chName:"<<chName;
    qDebug()<<"set filter:"<<wbBindFilterToHandle(m_handle,BusCAN,&filter);
    //qDebug()<<"set filter:"<<wbSetRecvFilter(chName.toStdString().c_str(),&filter);
}


void Widget::on_pushButton_connect_clicked(bool checked)
{
    // mp_currentChName=ui->comboBox_names->currentText().toStdString().c_str();
    // if(checked)
    // {
    //     ui->comboBox_names->setEnabled(false);
    //     wbCreateRecvHandle(&m_handle,1000);
    //     wbBindChnToHandle(m_handle,mp_currentChName);
    //     // qDebug()<<"try connect:"<<wbSetRecvCallBackToHandle(m_handle,&Widget::onRecvNewMsg);
    //     //qDebug()<<"set call back:"<<wbSetHandleRecvCallBackObj(m_handle,[&](PRxMsg msgs){onRecvNewMsg(msgs);});
    //     //connect(this,&Widget::close,this,&Widget::onAddChName2Box);
    // }
    // else
    // {
    //     ui->comboBox_names->setEnabled(true);
    //     wbClearMsgRecvCallBack(mp_currentChName);
    //     qDebug()<<"try disconnect:"<<wbCloseChn(mp_currentChName);
    // }
}

void Widget::on_pushButton_send_clicked()
{
    if(!m_msgEditorsList.isEmpty())
    {
        for(const auto & item:m_msgEditorsList)
        {
            if(!item->getEnableMsg())
            {
                continue;
            }
            mp_currentChName=item->getChName().toStdString().c_str();
            TxDataMessage txMessage;
            txMessage.m_Id.canId = item->getMsgID();
            QByteArray data{item->getData()};
            txMessage.dataLen = data.length();
            txMessage.data = (wb_uint8_t*)data.data();
            txMessage.option.CanOption.option = 0;
            if(mp_currentChName[0]=='l'||mp_currentChName[0]=='L')
            {
                txMessage.option.LinOption.needAddChecksum=1;
            }
            else if(mp_currentChName[0]=='c'||mp_currentChName[0]=='C')
            {
                if(item->getEnableBrs())
                {
                    txMessage.option.CanOption.option |= 1<<6;//可变速率
                }
                if(item->getCanType()=="CAN FD")
                {
                    txMessage.option.CanOption.option |= 1<<7;//标记CANFD
                }
            }
            qDebug()<<"open channel:"<<wbOpenChn(mp_currentChName,1000);
            qDebug()<<"wbSendMsg:"<<wbSendMsg(mp_currentChName,&txMessage);
        }
    }
}

void Widget::onRecvNewMsg(PRxMsg msgs)
{
    qDebug()<<"receive data.";
    qDebug()<<"msgs->dataLeng:"<<msgs->dataLeng;
    ui->textBrowser_rcevShow->append(QByteArray::fromRawData((const char *)&msgs->data,msgs->dataLeng).toHex(' '));
}

void Widget::on_pushButton_addNewItem_clicked()
{
    dynamic_cast<QVBoxLayout*>(ui->widget_contaier->layout())->removeItem(&m_contaierV);
    auto item{new MsgEditorItem{m_boxNameList}};
    connect(this,&Widget::sigChNamesChanged,item,&MsgEditorItem::onChNameChanged);
    emit sigChNamesChanged(m_boxNameList);
    ui->widget_contaier->layout()->addWidget(item);
    m_msgEditorsList.append(item);
    dynamic_cast<QVBoxLayout*>(ui->widget_contaier->layout())->addSpacerItem(&m_contaierV);
}


void Widget::on_comboBox_names_currentTextChanged(const QString &arg1)
{
    bindCh2Handle(arg1);
}


void Widget::on_pushButton_clearRecv_clicked()
{
    ui->textBrowser_rcevShow->clear();
}


void Widget::on_pushButton_setting_clicked()
{
    if(!m_settingDialog)
    {
        m_settingDialog=new SettingDialog(this);
    }
    m_settingDialog->onBusNameChanged(m_boxNameList);
    m_settingDialog->show();
}


void Widget::on_pushButton_rcevMsg_clicked()
{
    if(m_boxNameList.isEmpty())
        return;
    RxDataMessage msg;
    wb_uint16_t msgNum{1};
    wbRecvMsgByHandle(m_handle,&msg,&msgNum,0);
    qDebug()<<"msgNum:"<<msgNum;
    qDebug()<<"msg.dataLeng:"<<msg.dataLeng;
    if(msg.dataLeng==0)
        return;
    ui->textBrowser_rcevShow->append(QByteArray::fromRawData((const char *)msg.data,msg.dataLeng).toHex(' '));

}


// void Widget::on_pushButton_addFr_clicked()
// {
//     dynamic_cast<QVBoxLayout*>(ui->widget_contaier->layout())->removeItem(&m_contaierV);
//     auto item{new FrMsgEditor{m_boxNameList}};
//     //connect(this,&Widget::sigChNamesChanged,item,&MsgEditorItem::onChNameChanged);
//     ui->widget_contaier->layout()->addWidget(item);
//     //m_msgEditorsList.append(item);
//     dynamic_cast<QVBoxLayout*>(ui->widget_contaier->layout())->addSpacerItem(&m_contaierV);
// }





void Widget::on_pushButton_addFrMsg_clicked()
{
    dynamic_cast<QVBoxLayout*>(ui->widget_frMsgsContaier->layout())->removeItem(&m_frContaierV);
    auto item{new FrMsgEditor{m_boxNameList}};
    connect(this,&Widget::sigChNamesChanged,item,&FrMsgEditor::onFrChNameChanged);
    ui->widget_frMsgsContaier->layout()->addWidget(item);
    m_frMsgEditorList.append(item);
    dynamic_cast<QVBoxLayout*>(ui->widget_frMsgsContaier->layout())->addSpacerItem(&m_frContaierV);
    //QTimer::singleShot(1,[&](){emit sigChNamesChanged(m_boxNameList);});
}


void Widget::on_pushButton_sendFrMsgs_clicked()
{

    if(!m_frMsgEditorList.isEmpty())
    {
        for(const auto & item:m_frMsgEditorList)
        {
            if(!item->getEnableMsg())
            {
                continue;
            }
            auto chnName{item->getChName().toStdString().c_str()};
            wb_uint8_t option = 1;
            wb_uint16_t slotid = item->getMsgID();
            wb_uint8_t offset = item->getOffset();
            wb_uint8_t repetition = item->getRepetition();
            QByteArray data{item->getData()};
            auto data0{(wb_uint8_t*)data.data()};
            wb_uint8_t datalen = data.length();
            qDebug()<<"wbSendFrMsg:"<<wbSetFrTimeTriggerMsg(chnName,option,slotid,offset,repetition,data0,datalen);
        }
    }
    // if(!m_frMsgEditorList.isEmpty())
    // {
    //     for(const auto & item:m_frMsgEditorList)
    //     {
    //         if(!item->getEnableMsg())
    //         {
    //             continue;
    //         }
    //         mp_currentChName=item->getChName().toStdString().c_str();

    //         TxDataMessage txMessage;
    //         QByteArray data{item->getData()};
    //         txMessage.dataLen = data.length();
    //         txMessage.data = (wb_uint8_t*)data.data();
    //         txMessage.m_Id.flexrayId.slotId=item->getMsgID();
    //         txMessage.m_Id.flexrayId.offset=item->getOffset();
    //         txMessage.m_Id.flexrayId.repetition=item->getRepetition();

    //         qDebug()<<"open channel:"<<wbOpenChn(mp_currentChName,1000);
    //         //qDebug()<<"wbChangeFrSignalRawValue:"<<wbChangeFrSignalRawValue("fr1","CemBackBoneNmFr01","NM_NodeID_BackboneFR_CEM",0x01);
    //         qDebug()<<"wbChangeFrSignalPhyValue:"<<wbChangeFrSignalPhyValue("fr1","CemBackBoneNmFr01","NM_NodeID_BackboneFR_CEM",0x01);
    //         qDebug()<<"wbStartSendFrFrame:"<<wbStartSendFrFrame("fr1","CemBackBoneNmFr01",0);
    //         //qDebug()<<"open channel:"<<wbOpenChn(mp_currentChName,1000);
    //         //qDebug()<<"wbSendMsg:"<<wbSendMsg(mp_currentChName,&txMessage);
    //         //qDebug()<<"wbSendFrMsg:"<<wbSendFrMsg("fr1",1,0x13,4,16,(wb_uint8_t*)data.data(),data.length());
    //     }
    // }
}


void Widget::on_comboBox_recvMode_currentTextChanged(const QString &arg1)
{
    if(arg1==tr("接收模式"))
    {
        qDebug()<<"wbSetHandleRecvCallBackObj:"<<wbSetHandleRecvCallBackObj(m_handle,[&](PRxMsg msgs){onRecvNewMsg(msgs);});
        return;
    }
    if(arg1==tr("读取模式"))
    {
        qDebug()<<"wbClearRecvCallBackFromHandle:"<<wbClearRecvCallBackFromHandle(m_handle);
    }
}


void Widget::on_comboBox_filterMode_currentTextChanged(const QString &arg1)
{
    wbMessageFilter filter;
    filter.filterType=2;//id过滤
    filter.filterMode=0;
    filter.protocol=0;
    MessageID filterIDList[3];
    filterIDList[0].canId=1;
    filterIDList[1].canId=2;
    filterIDList[2].canId=3;
    filter.idList=filterIDList;
    filter.idLeng=3;

    if(arg1==tr("全部接收"))
    {
        filter.directionFilter=2;//只接收rx
    }
    else if(arg1==tr("仅TX"))
    {
        filter.directionFilter=1;//只接收tx
    }
    else if(arg1==tr("仅RX"))
    {
        filter.directionFilter=0;//都接收
    }

    qDebug()<<"set filter:"<<wbBindFilterToHandle(m_handle,BusCAN,&filter);
    //qDebug()<<"set filter:"<<wbBindFilterToHandle(m_handle,BusLIN,&filter);
}



void Widget::on_pushButton_loadFrDb_clicked()
{
    QString caption{"Open FIBEX File"};
    QString filter{"Database files(*.xml)"};

    QString filepath = QFileDialog::getOpenFileName(this,caption,m_lastPath,filter);
    qDebug()<<"filepath:"<<filepath;
    if(!filepath.isEmpty())
    {
        m_lastPath = QFileInfo(filepath).path();
    }
    qDebug()<<"wbOpenFrChn:"<<wbOpenFrChn("fr1",1000);
    qDebug()<<"wbEnableRecvByFrChn:"<<wbEnableRecvByFrChn("fr1",true);
    qDebug()<<"wbUnloadFibexFile:"<<wbUnloadFibexFile("fr1");
    //qDebug()<<"wbLoadFibexFile:"<<wbLoadFibexFile("fr1","C:/Users/lai/Desktop/data/techDoc/BackboneFR_AnBoF.xml");
    qDebug()<<"wbLoadFibexFile:"<<wbLoadFibexFile("fr1",filepath.toStdString().c_str());
    char ecuName[40];
    qDebug()<<"wbGetFibexEcuList:"<<wbGetFibexEcuList("fr1",ecuName,40);
    ui->textBrowser_rcevShow->append(QString(ecuName));
    qDebug()<<"ecuName:"<<QString(ecuName);
    qDebug()<<"wbSetFrProtocolPara:"<<wbSetFrProtocolPara("fr1","CEM",0);
}


void Widget::on_pushButton_stopSendFrMsg_clicked()
{
    //wbStopSendFrFrame("fr1","CemBackBoneNmFr01");
    if(!m_frMsgEditorList.isEmpty())
    {
        for(const auto & item:m_frMsgEditorList)
        {
            if(!item->getEnableMsg())
            {
                continue;
            }
            auto chnName{item->getChName().toStdString().c_str()};
            wb_uint8_t option = 1;
            wb_uint16_t slotid = item->getMsgID();
            wb_uint8_t offset = item->getOffset();
            wb_uint8_t repetition = item->getRepetition();
            QByteArray data{item->getData()};
            auto data0{(wb_uint8_t*)data.data()};
            wb_uint8_t datalen = data.length();
            qDebug()<<"wbEnableFrTimeTriggerMsg:"<<wbEnableFrTimeTriggerMsg(chnName,slotid,offset,repetition,false);
        }
    }
}


void Widget::on_pushButton_sendLibMsg_clicked()
{
    qDebug()<<"open channel:"<<wbOpenChn("fr1",1000);
    //qDebug()<<"wbChangeFrSignalRawValue:"<<wbChangeFrSignalRawValue("fr1","CemBackBoneNmFr01","NM_NodeID_BackboneFR_CEM",0x01);
    qDebug()<<"wbChangeFrSignalPhyValue:"<<wbChangeFrSignalPhyValue("fr1","CemBackBoneNmFr01","NM_NodeID_BackboneFR_CEM",0x01);
    qDebug()<<"wbStartSendFrFrame:"<<wbStartSendFrFrame("fr1","CemBackBoneNmFr01",0);
}


void Widget::on_pushButton_stopSendLigMsg_clicked()
{
    qDebug()<<"wbStopSendFrFrame:"<<wbStopSendFrFrame("fr1","CemBackBoneNmFr01");
}

