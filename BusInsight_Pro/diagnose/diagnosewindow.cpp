#include "diagnosewindow.h"
#include "ui_diagnosewindow.h"
#include "devicelinkmanager.h"
#include "wizbus_docan.h"
#include "wizbus_dolin.h"
#include "servicemnu.h"
#include "servicegroupsetting.h"
#include <QDebug>
#include <QThread>
#include <QTime>
#include <QMessageBox>
#include <QMenu>
#include<QClipboard>

#include "service_84.h"
#include "service_85.h"
#include "service_28.h"
#include "service_3e.h"
#include "service_83.h"
#include "service_86.h"
#include "service_87.h"
#include "service_22.h"
#include "service_23.h"
#include "service_24.h"
#include "service_2A.h"
#include "service_2C.h"
#include "service_2e.h"
#include "service_3D.h"
#include "service_14.h"
#include "service_19.h"
#include "service_2f.h"
#include "Service_FC.h"
#include "service_34.h"
#include "service_35.h"
#include "service_36.h"
#include "service_37.h"
#include "service_FB.h"
#include "service_FD.h"
#include "service_31.h"
#include "service_delay.h"
#include "service_diagsessionctrl.h"
#include "service_ecureset.h"
#include "service_scrtyaccess.h"
#include "customsevice.h"
#include "mainwindow.h"

template<typename T>
ServiceBase* makeServiceWidget(ModelItem* item,QWidget* parent)
{
    ServiceBase* wd=new T(item,parent) ;
    return wd;
}

DiagnoseWindow::DiagnoseWindow(const QString &titile, int canm, int linm, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DiagnoseWindow),
    canNum(canm),linNum(linm),windowName(titile)
{
    ui->setupUi(this);
    setWindowTitle(titile);
    ui->stackedWidget_2->hide();
    for(int i=0;i<canNum;i++){
        ui->busChannel->addItem(QString("CAN-%1").arg(i+1));
    }
      model = new ServiceGroupModel(this);

      ui->udsServiceManageTreeView->setModel(model);
      ui->udsServiceManageTreeView->setColumnWidth(0,280);
      //init
      ui->udsServiceManageTreeView->header()->setDefaultAlignment(Qt::AlignCenter);
      ui->udsServiceManageTreeView->setAnimated(true);
      ui->udsServiceManageTreeView->header()->setVisible(true);
      ui->udsServiceManageTreeView->expandAll();
      ui->udsServiceManageTreeView->setContextMenuPolicy(Qt::CustomContextMenu);
      ui->udsServiceManageTreeView->setColumnWidth(0, 200);
      ui->udsServiceManageTreeView->setColumnWidth(1, 50);
      ui->udsServiceManageTreeView->setSelectionMode(QAbstractItemView::ExtendedSelection);


      qDebug()<<"set table";
      traceModel=new UdsTraceModel(this);
      ui->udsTraceTblView->setModel(traceModel);
      ui->udsTraceTblView->setContextMenuPolicy(Qt::CustomContextMenu);
      ui->udsTraceTblView->setSelectionMode(QAbstractItemView::ExtendedSelection);
      ui->udsTraceTblView->horizontalHeader()->setStretchLastSection(true);
      ui->udsTraceTblView->setColumnWidth(UdsTraceModel::Time, 100);
      ui->udsTraceTblView->setColumnWidth(UdsTraceModel::Type, 60);
      ui->udsTraceTblView->setColumnWidth(UdsTraceModel::Result, 60);
      ui->udsTraceTblView->setColumnWidth(UdsTraceModel::Data, 500);

      connect(this,&DiagnoseWindow::showDiagnoseError,this,[&](const QString& err){
          QMessageBox::warning(this,"Warning",err);
      });
      connect(this,&DiagnoseWindow::showDiagnoseData,this,[&](const QString &dateTime,const QByteArray& data,bool isResponse,int ret){
          pUTD dt;
          dt.reset(new UdsTraceData{dateTime,isResponse,ret,data});
          traceModel->appendData(std::move(dt));
      });

      //初始化页面
      ui->protocalBox->setCurrentIndex(basicSetting.protocol);
      ui->busChannel->setCurrentIndex(basicSetting.chanel);
      ui->cmbTransportLayer->setCurrentIndex(basicSetting.udsprotocol);
      ui->DocanEnable->setChecked(basicSetting.enable);

      ui->stackedWidget->setCurrentIndex(basicSetting.protocol);
      ui->stackedWidget_2->setCurrentIndex(basicSetting.protocol);

      //CAN
      ui->leTxReqId->setText(docanSetting.requestId);
      ui->leRxId->setText(docanSetting.responseId);
      ui->CanfdDiagSetting->setChecked(docanSetting.canFdEnable);
      ui->enableCanfdBrs->setChecked(docanSetting.brsEnable);
      ui->ckIsTxExtIdIncluded->setChecked(docanSetting.enableReqExtId);
      ui->leTxExtId->setText(docanSetting.reqExtId);
      ui->ckIsTxFramePadding->setChecked(docanSetting.enableFramePading);
      ui->leTxPaddingValue->setText(docanSetting.framePading);
      ui->ckIsRxExtIdIncluded->setChecked(docanSetting.enableRespExtId);
      ui->leRxExtId->setText(docanSetting.reqExtId);
      ui->ckIsTxFcPadding->setChecked(docanSetting.enableFCPading);
      ui->leTxFcPaddingValue->setText(docanSetting.FCPading);
      ui->leTxFcBlockSize->setText(docanSetting.blockSize);
      ui->leTxFcStMin->setText(docanSetting.stMin);

      //LIN
      ui->master->setChecked(dolinSetting.ismaster);
      ui->slave->setChecked(!dolinSetting.ismaster);
      ui->servicetype->setCurrentIndex(dolinSetting.serviceType);
      ui->p2time->setText(dolinSetting.P2Time);
      ui->padding2->setChecked(dolinSetting.enablePading);
      ui->padding->setText(dolinSetting.pading);
      ui->stmin->setText(dolinSetting.stMin);
      ui->nad->setText(dolinSetting.nad);

      //DOIP
      ui->autoDetect->setChecked(doipSetting.ecuAddrType==0);
      ui->manuset->setChecked(doipSetting.ecuAddrType==1);
      ui->multicast->setChecked(doipSetting.ecuAddrType==2);
      ui->port->setText(QString::number(doipSetting.unicastPort));
      ui->ip1->setText(QString::number(doipSetting.unicastIp>>24&0xff));
      ui->ip2->setText(QString::number(doipSetting.unicastIp>>16&0xff));
      ui->ip3->setText(QString::number(doipSetting.unicastIp>>8&0xff));
      ui->ip4->setText(QString::number(doipSetting.unicastIp&0xff));

      ui->muip1->setText(QString::number(doipSetting.multicastIp>>24&0xff));
      ui->muip2->setText(QString::number(doipSetting.multicastIp>>16&0xff));
      ui->muip3->setText(QString::number(doipSetting.multicastIp>>8&0xff));
      ui->muip4->setText(QString::number(doipSetting.multicastIp&0xff));

      ui->tcpip1->setText(QString::number(doipSetting.directConnectIp>>24&0xff));
      ui->tcpip2->setText(QString::number(doipSetting.directConnectIp>>16&0xff));
      ui->tcpip3->setText(QString::number(doipSetting.directConnectIp>>8&0xff));
      ui->tcpip4->setText(QString::number(doipSetting.directConnectIp&0xff));
}

ModelItem* makeItemByCfg(const WizbusPorject::PAttriArray& cfg){
    auto item=new ModelItem();
    item->Name= cfg->getName();
    item->kind= (ModelItem::ItemKind)cfg->getAttriMap().value("kind").toInt();
    item->serviceId= cfg->getAttriMap().value("serviceId").toInt();
    item->isFunctionalRequest= cfg->getAttriMap().value("isFunctionalRequest").toBool();
    item->isEnable= cfg->getAttriMap().value("isEnable").toBool();
    item->noResponse= cfg->getAttriMap().value("noResponse").toBool();
    item->useServiceId= cfg->getAttriMap().value("useServiceId").toBool();
    item->otherBool1= cfg->getAttriMap().value("otherBool1").toBool();
    item->otherBool2= cfg->getAttriMap().value("otherBool2").toBool();
    item->internalRequestId= cfg->getAttriMap().value("internalRequestId").toInt();
    item->intermalResponseId= cfg->getAttriMap().value("intermalResponseId").toInt();
    item->useDataKind= cfg->getAttriMap().value("useDataKind").toInt();
    item->DllPath= cfg->getAttriMap().value("DllPath").toString();
    item->serviceData= QByteArray::fromHex(cfg->getAttriMap().value("serviceData").toString().toLatin1());
    item->userDefineData= QByteArray::fromHex(cfg->getAttriMap().value("userDefineData").toString().toLatin1());

    return item;

}
DiagnoseWindow::DiagnoseWindow(const WizbusPorject::PAttriArray &config, QWidget *parent): QWidget(parent)
    , ui(new Ui::DiagnoseWindow)
{
    ui->setupUi(this);
    setWindowTitle(config->getName());
    windowName=config->getName();
    ui->stackedWidget_2->hide();
    MainWindow::getLineNumbers(canNum,linNum);
    for(int i=0;i<canNum;i++){
        ui->busChannel->addItem(QString("CAN-%1").arg(i+1));
    }

    auto item=  config->getChild("BaiscSetting");
    if(item)
    {
        basicSetting.chanel=item->getAttriMap().value("chanel").toInt();
        basicSetting.protocol=item->getAttriMap().value("protocol").toInt();
        basicSetting.udsprotocol=item->getAttriMap().value("udsprotocol").toInt();
        basicSetting.enable=item->getAttriMap().value("enable").toInt();
    }
    item=  config->getChild("DocanSetting") ;
    if(item)
    {
        docanSetting.requestId=item->getAttriMap().value("requestId").toInt();
        docanSetting.responseId=item->getAttriMap().value("responseId").toInt();
        docanSetting.canFdEnable=item->getAttriMap().value("canFdEnable").toBool();
        docanSetting.canfdDlc=item->getAttriMap().value("canfdDlc").toInt();
        docanSetting.brsEnable=item->getAttriMap().value("brsEnable").toBool();
        docanSetting.enableReqExtId=item->getAttriMap().value("enableReqExtId").toBool();
        docanSetting.reqExtId=item->getAttriMap().value("reqExtId").toString();

        docanSetting.enableFramePading=item->getAttriMap().value("enableFramePading").toBool();
        docanSetting.framePading=item->getAttriMap().value("framePading").toString();

        docanSetting.enableRespExtId=item->getAttriMap().value("enableRespExtId").toBool();
        docanSetting.respExtId=item->getAttriMap().value("respExtId").toString();

        docanSetting.enableFCPading=item->getAttriMap().value("enableFCPading").toBool();
        docanSetting.FCPading=item->getAttriMap().value("FCPading").toString();

        docanSetting.blockSize=item->getAttriMap().value("blockSize").toString();
        docanSetting.stMin=item->getAttriMap().value("stMin").toString();
    }

    item=  config->getChild("DolinSetting") ;
    if(item)
    {
        dolinSetting.ismaster=item->getAttriMap().value("ismaster").toInt();
        dolinSetting.serviceType=item->getAttriMap().value("serviceType").toInt();
        dolinSetting.P2Time=item->getAttriMap().value("P2Time").toString();
        dolinSetting.enablePading=item->getAttriMap().value("enablePading").toBool();
        dolinSetting.pading=item->getAttriMap().value("pading").toString();
        dolinSetting.stMin=item->getAttriMap().value("stMin").toString();
        dolinSetting.nad=item->getAttriMap().value("nad").toString();
    }

    item=  config->getChild("DoipSetting") ;
    if(item)
    {
        doipSetting.ecuAddrType=item->getAttriMap().value("ecuAddrType").toInt();
        doipSetting.unicastPort=item->getAttriMap().value("unicastPort").toInt();
        doipSetting.unicastIp=item->getAttriMap().value("unicastIp").toInt();
        doipSetting.multicastIp=item->getAttriMap().value("multicastIp").toInt();
        doipSetting.multicastPort=item->getAttriMap().value("multicastPort").toInt();
        doipSetting.directConnectIp=item->getAttriMap().value("directConnectIp").toInt();

    }

    //创建model
    qDebug()<<"heeeeeeeeeeeeeeee";
    item=  config->getChild("ServiceTree") ;
    model = new ServiceGroupModel(this,true);
    if(item)
    {
        auto rootitem=item->getChild("Root");
        if(rootitem)
        {
            auto serviceg=rootitem->getChildren();
            for(auto& group:serviceg)
            {
                qDebug()<<"groupname:"<<group.second->getName();
                auto modeitem=makeItemByCfg(group.second);
                model->appendNewGroup(modeitem);
                for(auto& itm:group.second->getChildren())
                {
                    auto subitem=makeItemByCfg(itm.second);
                    model->appendNewService(modeitem,subitem);
                }
            }
        }
    }

    ui->udsServiceManageTreeView->setModel(model);
    ui->udsServiceManageTreeView->setColumnWidth(0,280);
    //init
    ui->udsServiceManageTreeView->header()->setDefaultAlignment(Qt::AlignCenter);
    ui->udsServiceManageTreeView->setAnimated(true);
    ui->udsServiceManageTreeView->header()->setVisible(true);
    ui->udsServiceManageTreeView->expandAll();
    ui->udsServiceManageTreeView->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->udsServiceManageTreeView->setColumnWidth(0, 200);
    ui->udsServiceManageTreeView->setColumnWidth(1, 50);
    ui->udsServiceManageTreeView->setSelectionMode(QAbstractItemView::ExtendedSelection);


    qDebug()<<"set table";
    traceModel=new UdsTraceModel(this);
    ui->udsTraceTblView->setModel(traceModel);
    ui->udsTraceTblView->setContextMenuPolicy(Qt::CustomContextMenu);
    ui->udsTraceTblView->setSelectionMode(QAbstractItemView::ExtendedSelection);
    ui->udsTraceTblView->horizontalHeader()->setStretchLastSection(true);
    ui->udsTraceTblView->setColumnWidth(UdsTraceModel::Time, 100);
    ui->udsTraceTblView->setColumnWidth(UdsTraceModel::Type, 60);
    ui->udsTraceTblView->setColumnWidth(UdsTraceModel::Result, 60);
    ui->udsTraceTblView->setColumnWidth(UdsTraceModel::Data, 500);

    connect(this,&DiagnoseWindow::showDiagnoseError,this,[&](const QString& err){
        QMessageBox::warning(this,"Warning",err);
    });
    connect(this,&DiagnoseWindow::showDiagnoseData,this,[&](const QString &dateTime,const QByteArray& data,bool isResponse,int ret){
        pUTD dt;
        dt.reset(new UdsTraceData{dateTime,isResponse,ret,data});
        traceModel->appendData(std::move(dt));
    });

    //初始化页面
    ui->protocalBox->setCurrentIndex(basicSetting.protocol);
    ui->busChannel->setCurrentIndex(basicSetting.chanel);
    ui->cmbTransportLayer->setCurrentIndex(basicSetting.udsprotocol);
    ui->DocanEnable->setChecked(basicSetting.enable);

    ui->stackedWidget->setCurrentIndex(basicSetting.protocol);

    //CAN
    ui->leTxReqId->setText(docanSetting.requestId);
    ui->leRxId->setText(docanSetting.responseId);
    ui->CanfdDiagSetting->setChecked(docanSetting.canFdEnable);
    ui->enableCanfdBrs->setChecked(docanSetting.brsEnable);
    ui->ckIsTxExtIdIncluded->setChecked(docanSetting.enableReqExtId);
    ui->leTxExtId->setText(docanSetting.reqExtId);
    ui->ckIsTxFramePadding->setChecked(docanSetting.enableFramePading);
    ui->leTxPaddingValue->setText(docanSetting.framePading);
    ui->ckIsRxExtIdIncluded->setChecked(docanSetting.enableRespExtId);
    ui->leRxExtId->setText(docanSetting.reqExtId);
    ui->ckIsTxFcPadding->setChecked(docanSetting.enableFCPading);
    ui->leTxFcPaddingValue->setText(docanSetting.FCPading);
    ui->leTxFcBlockSize->setText(docanSetting.blockSize);
    ui->leTxFcStMin->setText(docanSetting.stMin);

    //LIN
    ui->master->setChecked(dolinSetting.ismaster);
    ui->slave->setChecked(!dolinSetting.ismaster);
    ui->servicetype->setCurrentIndex(dolinSetting.serviceType);
    ui->p2time->setText(dolinSetting.P2Time);
    ui->padding2->setChecked(dolinSetting.enablePading);
    ui->padding->setText(dolinSetting.pading);
    ui->stmin->setText(dolinSetting.stMin);
    ui->nad->setText(dolinSetting.nad);

    //DOIP
    ui->autoDetect->setChecked(doipSetting.ecuAddrType==0);
    ui->manuset->setChecked(doipSetting.ecuAddrType==1);
    ui->multicast->setChecked(doipSetting.ecuAddrType==2);
    ui->port->setText(QString::number(doipSetting.unicastPort));
    ui->ip1->setText(QString::number(doipSetting.unicastIp>>24&0xff));
    ui->ip2->setText(QString::number(doipSetting.unicastIp>>16&0xff));
    ui->ip3->setText(QString::number(doipSetting.unicastIp>>8&0xff));
    ui->ip4->setText(QString::number(doipSetting.unicastIp&0xff));

    ui->muip1->setText(QString::number(doipSetting.multicastIp>>24&0xff));
    ui->muip2->setText(QString::number(doipSetting.multicastIp>>16&0xff));
    ui->muip3->setText(QString::number(doipSetting.multicastIp>>8&0xff));
    ui->muip4->setText(QString::number(doipSetting.multicastIp&0xff));

    ui->tcpip1->setText(QString::number(doipSetting.directConnectIp>>24&0xff));
    ui->tcpip2->setText(QString::number(doipSetting.directConnectIp>>16&0xff));
    ui->tcpip3->setText(QString::number(doipSetting.directConnectIp>>8&0xff));
    ui->tcpip4->setText(QString::number(doipSetting.directConnectIp&0xff));

}

DiagnoseWindow::~DiagnoseWindow()
{
    delete ui;
}

void DiagnoseWindow::setCanNum(int num)
{
    canNum=num;
    if(ui->protocalBox->currentIndex()==0)
    {
    QString cur=ui->busChannel->currentText();
        ui->busChannel->clear();
    for(int i=0;i<canNum;i++){
            ui->busChannel->addItem(QString("CAN-%1").arg(i+1));
        }
    ui->busChannel->setCurrentIndex(ui->busChannel->findText(cur));
    }

}

void DiagnoseWindow::setLinNum(int num)
{
    linNum=num;
    if(ui->protocalBox->currentIndex()==1)
    {
        QString cur=ui->busChannel->currentText();
        ui->busChannel->clear();
        for(int i=0;i<linNum;i++){
            ui->busChannel->addItem(QString("LIN-%1").arg(i+1));
        }
        ui->busChannel->setCurrentIndex(ui->busChannel->findText(cur));
    }
}

bool DiagnoseWindow::sendDiagnoseCmd(ModelItem *item)
{
    if(item->kind!=ModelItem::ServiceItem)
        return true;
    DeviceLinkManager &connObj =  AppSingleton<DeviceLinkManager>::instance();
    switch(ui->protocalBox->currentIndex())
    {
    case 0:
    {
        QByteArray name=connObj.getRealName(ui->busChannel->currentText()).toLatin1();
        if(name.isEmpty())
        {
            emit showDiagnoseError("运行诊断错误,请绑定端口");
            return false;
        }
        wbSetDoCanIds(name.data(),item->internalRequestId,item->intermalResponseId);
        QByteArray data=item->getTxData();

        int ret=wbSendDoCanData(name.data(),(wb_uint8_t*)data.data(),data.size(),0);
        QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
        emit showDiagnoseData(time,data,false,ret);
        if(item->noResponse)
            return true;
        QThread::msleep(100);
        wb_uint8_t response[4096];
        wb_uint16_t sz=sizeof(response);
        ret=wbRecvDoCanData(name.data(),response,&sz,1000);
        time=QTime::currentTime().toString("hh:mm:ss.zzz");
        emit showDiagnoseData(time,QByteArray((char*)response,sz),true,ret);

        return true;

    }
    break;
    case 1:
    {
        QByteArray name=connObj.getRealName(ui->busChannel->currentText()).toLatin1();
        QByteArray data=item->getTxData();
        if(name.isEmpty())
            return false;

        int ret=wbSendDoLinData(name.data(),(wb_uint8_t*)data.data(),data.size());
        QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
        emit showDiagnoseData(time,QByteArray(data),true,ret);
        if(item->noResponse)
            return true;
        QThread::msleep(100);
        wbSendDoLinData(name.data(),nullptr,0);
        wb_uint8_t id ,nad;
        wb_uint8_t response[4096];
        wb_uint16_t respSz=sizeof(response);
        ret=wbRecvDoLinData(name.data(),&id,&nad,response,&respSz,1000);
        time=QTime::currentTime().toString("hh:mm:ss.zzz");
        emit showDiagnoseData(time,QByteArray((char*)response,respSz),true,ret);
        return true;
    }
    break;
    case 2: //DOIP
    {

        return true;
    }
    }
    return false;
}

void DiagnoseWindow::sendServiceDiagnoseCmd(ModelItem *item)
{
    if(item->kind!=ModelItem::ServiceItem)
        return;
    if(item->serviceId==0xfe)
    {
        QThread::msleep(item->userDefineData.toInt());
        return;
    }
    DeviceLinkManager &obj =  AppSingleton<DeviceLinkManager>::instance();
    switch(ui->protocalBox->currentIndex())
    {
    case 0:
    {
        QByteArray name=obj.getRealName(ui->busChannel->currentText()).toLatin1();
        if(name.isEmpty())
        {
            emit showDiagnoseError("运行诊断错误,请绑定端口");
            return ;
        }
        wbSetDoCanIds(name.data(),item->internalRequestId,item->intermalResponseId);
        QByteArray data=item->getTxData();

        int ret=wbSendDoCanData(name.data(),(wb_uint8_t*)data.data(),data.size(),ui->enableCanfdBrs->isChecked());
        QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
        emit showDiagnoseData(time,data,false,ret);
        if(item->noResponse)
            return ;
        QThread::msleep(100);
        wb_uint8_t response[4096];
        wb_uint16_t sz=sizeof(response);
        ret=wbRecvDoCanData(name.data(),response,&sz,1000);
        time=QTime::currentTime().toString("hh:mm:ss.zzz");
        emit showDiagnoseData(time,QByteArray((char*)response,sz),true,ret);

        return ;

    }
    break;
    case 1:
    {
        QByteArray name=obj.getRealName(ui->busChannel->currentText()).toLatin1();
        QByteArray data=item->getTxData();
        if(name.isEmpty())
            return ;

        int ret=wbSendDoLinData(name.data(),(wb_uint8_t*)data.data(),data.size());
        QString time=QTime::currentTime().toString("hh:mm:ss.zzz");
        emit showDiagnoseData(time,QByteArray(data),true,ret);
        if(item->noResponse)
            return;
        QThread::msleep(100);
        wbSendDoLinData(name.data(),nullptr,0);
        wb_uint8_t id ,nad;
        wb_uint8_t response[4096];
        wb_uint16_t respSz=sizeof(response);
        ret=wbRecvDoLinData(name.data(),&id,&nad,response,&respSz,3000);
        time=QTime::currentTime().toString("hh:mm:ss.zzz");
        emit showDiagnoseData(time,QByteArray((char*)response,respSz),true,ret);
        return ;
    }
    break;
    case 2: //DOIP
    {

        return ;
    }
    }
    return;
}

void DiagnoseWindow::sendCycServiceDiagnoseCmd()
{
    DeviceLinkManager &obj =  AppSingleton<DeviceLinkManager>::instance();
    switch(ui->protocalBox->currentIndex())
    {
    case 0:
    {
        QByteArray name=obj.getRealName(ui->busChannel->currentText()).toLatin1();
        if(name.isEmpty())
        {
            emit showDiagnoseError("运行诊断错误,请绑定端口");
            return ;
        }
        wbSetDoCanIds(name.data(),ui->leTxReqId->text().toInt(nullptr,16),ui->leRxId->text().toInt(nullptr,16));
        QByteArray data;
        if(ui->ckSuppressPosRes0x3E_Cyclic->isChecked())
        {
            data.append((wb_uint8_t)0x3e);
            data.append((wb_uint8_t)0x80);

        }
        else
        {
            data.append((wb_uint8_t)0x3e);
            data.append((wb_uint8_t)0x00);
        }
        qDebug()<<"data:"<<data.toHex();
        wbSendDoCanData(name.data(),
                        (wb_uint8_t*)data.data(),
                        data.size(),
                        ui->enableCanfdBrs->isChecked());
        return ;
    }
    break;
    case 1:
    {
        QByteArray name=obj.getRealName(ui->busChannel->currentText()).toLatin1();
        QByteArray data;
        if(ui->ckSuppressPosRes0x3E_Cyclic->isChecked())
        {
            data.append((wb_uint8_t)0x80);
        }
        else
        {
            data.append((wb_uint8_t)0x00);
        }
        if(name.isEmpty())
            return ;
        wbSendDoLinData(name.data(),(wb_uint8_t*)data.data(),data.size());
        return ;
    }
    break;
    case 2: //DOIP
    {

        return ;
    }
    }
    return;
}


void DiagnoseWindow::on_DiagSetting_clicked()
{
    ui->rootSstackWidget->setCurrentIndex(0);
}


void DiagnoseWindow::on_DiagnoseTask_clicked()
{
    ui->rootSstackWidget->setCurrentIndex(1);
}


void DiagnoseWindow::on_protocalBox_currentIndexChanged(int index)
{
    ui->busChannel->clear();
    ui->busChannel->setEnabled(index!=2);
    ui->pushButton_3->setVisible(index!=2);
    ui->DocanEnable->setVisible(index!=2);
    ui->stackedWidget->setCurrentIndex(index);

    basicSetting.protocol=index;

    switch(index)
    {
    case 0:
        for(int i=0;i<canNum;i++)
        {
            ui->busChannel->addItem(QString("CAN-%1").arg(i+1));

        }
        ui->cmbTransportLayer->setCurrentIndex(0);
        ui->stackedWidget_2->setCurrentIndex(0);
        ui->DocanEnable->setText("Enable Docan");
        break;
    case 1:
        for(int i=0;i<linNum;i++)
        {
            ui->busChannel->addItem(QString("LIN-%1").arg(i+1));

        }
        ui->cmbTransportLayer->setCurrentIndex(1);
        ui->stackedWidget_2->setCurrentIndex(1);
        ui->DocanEnable->setText("Enable DoLin");
        break;
    case 2:
        ui->cmbTransportLayer->setCurrentIndex(2);
        ui->stackedWidget_2->setCurrentIndex(2);
        ui->pushButton_3->hide();
        ui->groupBox_2->show();
        break;
    }
    basicSetting.udsprotocol=ui->cmbTransportLayer->currentIndex();
}


void DiagnoseWindow::on_pushButton_3_clicked()
{
    ui->stackedWidget_2->setVisible(!ui->stackedWidget_2->isVisible());
}


void DiagnoseWindow::on_applySettings_clicked()
{
    docanSetting.requestId=ui->leTxReqId->text();
    docanSetting.responseId=ui->leRxId->text();

    DeviceLinkManager &obj =  AppSingleton<DeviceLinkManager>::instance();
    switch(ui->protocalBox->currentIndex())
    {
        case 0:
        {
            QByteArray name=obj.getRealName(ui->busChannel->currentText()).toLatin1();
            if(name.isEmpty())
                return;
            wbEnableDoCanByChn(name.data(),ui->DocanEnable->isChecked());
            if(!ui->DocanEnable->isChecked())
                return;
            wbEnableDoCanCanfd(name.data(),ui->CanfdDiagSetting->isChecked(),ui->canfdDLC->currentText().toInt());
            wbSetDoCanIds(name.data(),ui->leTxReqId->text().toInt(nullptr,16),ui->leRxId->text().toInt(nullptr,16));
            bool ok=false;
            int value=ui->leTxExtId->text().toInt(&ok,16);
            if(ok)
                wbSetDoCanReqExtId(name.data(),value,ui->ckIsTxExtIdIncluded->isChecked());
            value=ui->leTxPaddingValue->text().toInt(&ok,16);
            if(ok)
                wbSetDoCanReqPaddingData(name.data(),value,ui->ckIsTxFramePadding->isChecked());
            value=ui->leRxExtId->text().toInt(&ok,16);
            if(ok)
                wbSetDoCanRespExtId(name.data(),value,ui->ckIsRxExtIdIncluded->isChecked());

            value=ui->leTxFcPaddingValue->text().toInt(&ok,16);
            if(ok)
                wbSetDoCanFlowControlPaddingData(name.data(),value,ui->ckIsTxFcPadding->isChecked());

            value=ui->leTxFcStMin->text().toInt(&ok);
            wbSetDoCanFlowControlSTmin(name.data(),value);

            value=ui->leTxFcBlockSize->text().toInt(&ok);
            wbSetDoCanFlowControlBlockSize(name.data(),value);
        }
            break;
        case 1:
        {
            QByteArray name=obj.getRealName(ui->busChannel->currentText()).toLatin1();
            if(name.isEmpty())
                return;
            wbEnableDoLin(name.data(),ui->DocanEnable->isChecked());
            if(!ui->DocanEnable->isChecked())
                return;
            wbSetDoLinMode(name.data(),ui->slave->isChecked());
            bool ok=false;
            int value=ui->padding->text().toInt(&ok,16);
            if(ok)
                wbSetDoLinPadding(name.data(),ui->padding2->isChecked(),value);

            value=ui->stmin->text().toInt(&ok,16);
            if(ok)
                wbSetDoLinStMin(name.data(),value);
            if(ui->master->isChecked())
                wbSetDoLinMasterNad(name.data(),ui->nad->text().toInt(nullptr,16));
            else
                wbSetDoLinSlaveNad(name.data(),ui->nad->text().toInt(nullptr,16));

        }
            break;
        case 2: //DOIP
        {

        }
    }
}

void DiagnoseWindow::on_udsServiceManageTreeView_doubleClicked(const QModelIndex &index)
{
    if(!index.isValid())
        return;
    ModelItem* item=static_cast<ModelItem*>(index.internalPointer());
    switch(item->kind)
    {
    case   ModelItem::RootItem:
        return;
    case   ModelItem::ServiceGroup:
    {
    }
    break;

    case ModelItem::NewService:
    {
    }
    break;
    case ModelItem::NewGroup:
    {
        auto ServiceGroup=new ModelItem("ServiceGroup",ModelItem::ServiceGroup,nullptr);
        ServiceGroup->userDefineData="0";
        model->AddNewGroup(ServiceGroup);
    }
    break;
    case ModelItem::ServiceItem:

        break;
    }
}

void DiagnoseWindow::on_udsServiceManageTreeView_clicked(const QModelIndex &index)
{
    if(!index.isValid())
        return;
    ModelItem* item=static_cast<ModelItem*>(index.internalPointer());
    switch(item->kind)
    {
    case   ModelItem::RootItem:
        return;
    case   ModelItem::ServiceGroup:
    {
        auto serviceGroupSet=new ServiceGroupSetting(item,this,ui->infoDisWidget);
        ui->infoDisWidget->setDisplayWidget(serviceGroupSet);
        serviceGroupSet->show();
        return;
    }
    break;

    case ModelItem::NewService:
    {
        auto serviceMenu=new ServiceMnu(ui->infoDisWidget);
        ui->infoDisWidget->setDisplayWidget(serviceMenu);
        serviceMenu->show();
        connect(serviceMenu,&ServiceMnu::newSevcieAdd,this,[=](int id,const QString& name){
            ModelItem* serviceItem=new  ModelItem(name,id,QByteArray(),QByteArray());
            serviceItem->serviceId=id;
            serviceItem->internalRequestId=ui->leTxReqId->text().toInt(nullptr,16);
            serviceItem->intermalResponseId=ui->leRxId->text().toInt(nullptr,16);
            model->AddNewService(item->m_parent,serviceItem);
            ui->udsServiceManageTreeView->expandAll();
        });
    }
    break;
    case ModelItem::NewGroup:
    break;
    case ModelItem::ServiceItem:
        {
        ServiceBase* widget=nullptr;
        switch(item->serviceId)
        {
        case 0x10:
            {
            widget=makeServiceWidget<Service_DiagSessionCtrl>(item,ui->infoDisWidget);
            }
            break;
        case 0x11:
            widget=makeServiceWidget<Service_ECUReset>(item,ui->infoDisWidget);
            break;
        case 0x27:
            widget=makeServiceWidget<Service_ScrtyAccess>(item,ui->infoDisWidget);
            break;
        case 0x2A:
            widget=makeServiceWidget<Service_2A>(item,ui->infoDisWidget);
            break;
        case 0x2C:
            widget=makeServiceWidget<Service_2C>(item,ui->infoDisWidget);
            break;
        case 0x2E:
            widget=makeServiceWidget<Service_2e>(item,ui->infoDisWidget);
            break;
        case 0x2f:
            widget=makeServiceWidget<Service_2f>(item,ui->infoDisWidget);
            break;
        case 0x3D:
            widget=makeServiceWidget<Service_3D>(item,ui->infoDisWidget);
            break;
        case 0x3e:
            widget=makeServiceWidget<Service_3e>(item,ui->infoDisWidget);
            break;
        case 0x14:
            widget=makeServiceWidget<Service_14>(item,ui->infoDisWidget);
            break;
        case 0x19:
            widget=makeServiceWidget<Service_19>(item,ui->infoDisWidget);
            break;
        case 0x22:
            widget=makeServiceWidget<Service_22>(item,ui->infoDisWidget);
            break;
        case 0x23:
            widget=makeServiceWidget<Service_23>(item,ui->infoDisWidget);
            break;
        case 0x24:
            widget=makeServiceWidget<Service_24>(item,ui->infoDisWidget);
            break;
        case 0x28:
            widget=makeServiceWidget<Service_28>(item,ui->infoDisWidget);
            break;
        case 0x31:
            widget=makeServiceWidget<Service_31>(item,ui->infoDisWidget);
            break;
        case 0x34:
            widget=makeServiceWidget<Service_34>(item,ui->infoDisWidget);
            break;
        case 0x35:
            widget=makeServiceWidget<Service_35>(item,ui->infoDisWidget);
            break;
        case 0x36:
            widget=makeServiceWidget<Service_36>(item,ui->infoDisWidget);
            break;
        case 0x37:
            widget=makeServiceWidget<Service_37>(item,ui->infoDisWidget);
            break;
        case 0x83:
            widget=makeServiceWidget<Service_83>(item,ui->infoDisWidget);
            break;
        case 0x84:
            widget=makeServiceWidget<Service_84>(item,ui->infoDisWidget);
            break;
        case 0x85:
            widget=makeServiceWidget<Service_85>(item,ui->infoDisWidget);
            break;
        case 0x86:
            widget=makeServiceWidget<Service_86>(item,ui->infoDisWidget);
            break;
        case 0x87:
            widget=makeServiceWidget<Service_87>(item,ui->infoDisWidget);
            break;
        case 0xFB:
            widget=makeServiceWidget<Service_FB>(item,ui->infoDisWidget);
            break;
        case 0xFC:
            widget=makeServiceWidget<Service_FC>(item,ui->infoDisWidget);
            break;
        case 0xFD:
            widget=makeServiceWidget<Service_FD>(item,ui->infoDisWidget);
            break;
        case 0xfe:
            widget=makeServiceWidget<Service_Delay>(item,ui->infoDisWidget);
            break;
        case 0xFF:
            widget=makeServiceWidget<CustomSevice>(item,ui->infoDisWidget);
            break;

        }
        if(widget)
        {
            ui->infoDisWidget->setDisplayWidget(widget);
            widget->initPage();
            connect(widget,&ServiceBase::startDiag,this,&DiagnoseWindow::sendServiceDiagnoseCmd);
            widget->show();
        }
        }

        break;
    }
}


void DiagnoseWindow::on_busChannel_currentIndexChanged(int index)
{
    basicSetting.chanel=index;
}


void DiagnoseWindow::on_DocanEnable_toggled(bool checked)
{
    basicSetting.enable= checked;
}


void DiagnoseWindow::on_leTxReqId_editingFinished()
{
    docanSetting.requestId=ui->leTxReqId->text();
}


void DiagnoseWindow::on_leRxId_editingFinished()
{
    docanSetting.responseId=ui->leRxId->text();
}


void DiagnoseWindow::on_CanfdDiagSetting_toggled(bool arg1)
{
    docanSetting.canFdEnable=arg1;
}


void DiagnoseWindow::on_canfdDLC_currentIndexChanged(int index)
{
    docanSetting.canfdDlc=index;
}


void DiagnoseWindow::on_enableCanfdBrs_toggled(bool checked)
{
    docanSetting.brsEnable=checked;
}


void DiagnoseWindow::on_ckIsTxExtIdIncluded_toggled(bool checked)
{
    docanSetting.enableReqExtId=checked;
}


void DiagnoseWindow::on_leTxExtId_editingFinished()
{
    docanSetting.reqExtId=ui->leTxExtId->text();
}


void DiagnoseWindow::on_ckIsTxFramePadding_toggled(bool checked)
{
    docanSetting.enableFramePading=checked;
}


void DiagnoseWindow::on_leTxPaddingValue_editingFinished()
{
    docanSetting.framePading=ui->leTxPaddingValue->text();
}


void DiagnoseWindow::on_ckIsRxExtIdIncluded_toggled(bool checked)
{
    docanSetting.enableRespExtId=checked;
}


void DiagnoseWindow::on_leRxExtId_editingFinished()
{
    docanSetting.respExtId=ui->leRxExtId->text();
}


void DiagnoseWindow::on_ckIsTxFcPadding_toggled(bool checked)
{
    docanSetting.enableFCPading=checked;
}


void DiagnoseWindow::on_leTxFcPaddingValue_editingFinished()
{
    docanSetting.FCPading=ui->leTxFcPaddingValue->text();
}


void DiagnoseWindow::on_leTxFcBlockSize_editingFinished()
{
    docanSetting.blockSize=ui->leTxFcBlockSize->text();
}


void DiagnoseWindow::on_leTxFcStMin_editingFinished()
{
    docanSetting.stMin=ui->leTxFcStMin->text();
}


void DiagnoseWindow::on_master_toggled(bool checked)
{
    dolinSetting.ismaster=checked;
}



void DiagnoseWindow::on_servicetype_currentIndexChanged(int index)
{
    dolinSetting.serviceType=index;
}


void DiagnoseWindow::on_p2time_editingFinished()
{
    dolinSetting.P2Time=ui->p2time->text();
}


void DiagnoseWindow::on_padding2_toggled(bool checked)
{
    dolinSetting.enablePading=checked;
}


void DiagnoseWindow::on_padding_editingFinished()
{
    dolinSetting.pading=ui->padding->text();
}


void DiagnoseWindow::on_stmin_editingFinished()
{
    dolinSetting.stMin=ui->stmin->text();
}


void DiagnoseWindow::on_nad_editingFinished()
{
    dolinSetting.nad=ui->nad->text();
}


void DiagnoseWindow::on_autoDetect_clicked()
{
    doipSetting.ecuAddrType=0;
}


void DiagnoseWindow::on_manuset_clicked()
{
   doipSetting.ecuAddrType=1;
}


void DiagnoseWindow::on_multicast_clicked()
{
   doipSetting.ecuAddrType=2;
}


void DiagnoseWindow::on_port_editingFinished()
{
    doipSetting.unicastPort=ui->port->text().toInt();
}


void DiagnoseWindow::on_ip1_editingFinished()
{
    char c=ui->ip1->text().toInt();
    doipSetting.unicastIp&=0x00ffffff;
    doipSetting.unicastIp|=(c<<24);
}


void DiagnoseWindow::on_ip2_editingFinished()
{
    char c=ui->ip2->text().toInt();
    doipSetting.unicastIp&=0xff00ffff;
    doipSetting.unicastIp|=(c<<16);
}


void DiagnoseWindow::on_ip3_editingFinished()
{
    char c=ui->ip3->text().toInt();
    doipSetting.unicastIp&=0xffff00ff;
    doipSetting.unicastIp|=(c<<8);
}


void DiagnoseWindow::on_ip4_editingFinished()
{
    char c=ui->ip4->text().toInt();
    doipSetting.unicastIp&=0xffffff00;
    doipSetting.unicastIp|=c;
}


void DiagnoseWindow::on_muip1_editingFinished()
{
    char c=ui->muip1->text().toInt();
    doipSetting.multicastIp&=0x00ffffff;
    doipSetting.multicastIp|=(c<<24);
}


void DiagnoseWindow::on_muip2_editingFinished()
{
    char c=ui->muip2->text().toInt();
    doipSetting.multicastIp&=0xff00ffff;
    doipSetting.multicastIp|=(c<<16);
}


void DiagnoseWindow::on_muip3_editingFinished()
{
    char c=ui->muip3->text().toInt();
    doipSetting.multicastIp&=0xffff00ff;
    doipSetting.multicastIp|=(c<<8);
}


void DiagnoseWindow::on_muip4_editingFinished()
{
    char c=ui->muip4->text().toInt();
    doipSetting.multicastIp&=0xffffff00;
    doipSetting.multicastIp|=(c);
}


void DiagnoseWindow::on_lineEdit_3_editingFinished()
{
    doipSetting.multicastPort=ui->lineEdit_3->text().toInt();
}


void DiagnoseWindow::on_tcpip1_editingFinished()
{
    char c=ui->tcpip1->text().toInt();
    doipSetting.directConnectIp&=0x00ffffff;
    doipSetting.directConnectIp|=(c<<24);
}


void DiagnoseWindow::on_tcpip2_editingFinished()
{
    char c=ui->tcpip2->text().toInt();
    doipSetting.directConnectIp&=0xff00ffff;
    doipSetting.directConnectIp|=(c<<16);
}


void DiagnoseWindow::on_tcpip3_editingFinished()
{
    char c=ui->tcpip3->text().toInt();
    doipSetting.directConnectIp&=0xffff00ff;
    doipSetting.directConnectIp|=(c<<8);
}


void DiagnoseWindow::on_tcpip4_editingFinished()
{
    char c=ui->tcpip4->text().toInt();
    doipSetting.directConnectIp&=0xffffff00;
    doipSetting.directConnectIp|=(c);
}


void DiagnoseWindow::on_udsServiceManageTreeView_customContextMenuRequested(const QPoint &pos)
{
    QModelIndex curIndex = ui->udsServiceManageTreeView->indexAt(pos);      //当前点击的元素的index
    if(!curIndex.isValid())
        return;
    ModelItem* item=static_cast<ModelItem*>(curIndex.internalPointer());
    if(item->kind==ModelItem::RootItem||item->kind==ModelItem::NewGroup||item->kind==ModelItem::NewService)
        return;
    if(item->kind==ModelItem::ServiceGroup)
    {
        QMenu menu;
        menu.addAction(tr("Delete Services Group"),this,[=]() {
            auto bt=QMessageBox::question(this,tr("Ensure"),"you will delete this group,continue?");
            if(bt!=QMessageBox::Yes)
                return;
            model->deleteItem(item);
            ui->udsServiceManageTreeView->expandAll();
            delete item;
        });
         menu.exec(QCursor::pos());  //显示菜单
    }
    else
    {
        QMenu menu;
        menu.addAction(tr("delete"),this,[=]() {
            auto bt=QMessageBox::question(this,tr("Ensure"),"you will delete this service,continue?");
            if(bt!=QMessageBox::Yes)
                return;
            model->deleteItem(item);
            ui->udsServiceManageTreeView->expandAll();
            delete item;
        });
        menu.addAction(tr("move up"),this,[=](){
            model->moveUpItem(item);
            ui->udsServiceManageTreeView->expandAll();
        });
        menu.addAction(tr("move down"),this,[=](){
            model->moveDownItem(item);
            ui->udsServiceManageTreeView->expandAll();
        });
        menu.exec(QCursor::pos());  //显示菜单
    }
}


void DiagnoseWindow::on_udsTraceTblView_customContextMenuRequested(const QPoint &pos)
{
    QModelIndex curIndex = ui->udsTraceTblView->indexAt(pos);      //当前点击的元素的index
    QMenu menu;
    if(!curIndex.isValid())
    {

        menu.exec(QCursor::pos());
        return;
    }
    else
    {
        menu.addAction(tr("Clear"),this,[&]() {
            traceModel->clearData();});
        menu.addAction(tr("Copy"),this,[&]() {
            QApplication::clipboard()->setText(curIndex.data().toString());});
        menu.exec(QCursor::pos());
    }
}



void DiagnoseWindow::on_gbTestPresentCyclic_toggled(bool arg1)
{
    if(arg1)
    {
        connect(&m_cyclicServiceTimer,&QTimer::timeout,this,&DiagnoseWindow::sendCycServiceDiagnoseCmd);
    }
    else
    {
        m_cyclicServiceTimer.stop();
    }
//    docanSetting.requestId=ui->leTxReqId->text();
//    docanSetting.responseId=ui->leRxId->text();

//    DeviceLinkManager &obj =  AppSingleton<DeviceLinkManager>::instance();
//    switch(ui->protocalBox->currentIndex())
//    {
//        case 0:
//        {
//            QByteArray name=obj.getRealName(ui->busChannel->currentText()).toLatin1();
//            if(name.isEmpty())
//                return;
//            wbEnableDoCanByChn(name.data(),ui->DocanEnable->isChecked());
//            if(!ui->DocanEnable->isChecked())
//                return;
//            wbEnableDoCanCanfd(name.data(),ui->CanfdDiagSetting->isChecked(),ui->canfdDLC->currentText().toInt());
//            wbSetDoCanIds(name.data(),ui->leTxReqId->text().toInt(nullptr,16),ui->leRxId->text().toInt(nullptr,16));
//            bool ok=false;
//            int value=ui->leTxExtId->text().toInt(&ok,16);
//            if(ok)
//                wbSetDoCanReqExtId(name.data(),value,ui->ckIsTxExtIdIncluded->isChecked());
//            value=ui->leTxPaddingValue->text().toInt(&ok,16);
//            if(ok)
//                wbSetDoCanReqPaddingData(name.data(),value,ui->ckIsTxFramePadding->isChecked());
//            value=ui->leRxExtId->text().toInt(&ok,16);
//            if(ok)
//                wbSetDoCanRespExtId(name.data(),value,ui->ckIsRxExtIdIncluded->isChecked());

//            value=ui->leTxFcPaddingValue->text().toInt(&ok,16);
//            if(ok)
//                wbSetDoCanFlowControlPaddingData(name.data(),value,ui->ckIsTxFcPadding->isChecked());

//            value=ui->leTxFcStMin->text().toInt(&ok);
//            wbSetDoCanFlowControlSTmin(name.data(),value);

//            value=ui->leTxFcBlockSize->text().toInt(&ok);
//            wbSetDoCanFlowControlBlockSize(name.data(),value);
//        }
//            break;
//        case 1:
//        {
//            QByteArray name=obj.getRealName(ui->busChannel->currentText()).toLatin1();
//            if(name.isEmpty())
//                return;
//            wbEnableDoLin(name.data(),ui->DocanEnable->isChecked());
//            if(!ui->DocanEnable->isChecked())
//                return;
//            wbSetDoLinMode(name.data(),ui->slave->isChecked());
//            bool ok=false;
//            int value=ui->padding->text().toInt(&ok,16);
//            if(ok)
//                wbSetDoLinPadding(name.data(),ui->padding2->isChecked(),value);

//            value=ui->stmin->text().toInt(&ok,16);
//            if(ok)
//                wbSetDoLinStMin(name.data(),value);
//            if(ui->master->isChecked())
//                wbSetDoLinMasterNad(name.data(),ui->nad->text().toInt(nullptr,16));
//            else
//                wbSetDoLinSlaveNad(name.data(),ui->nad->text().toInt(nullptr,16));

//        }
//            break;
//        case 2: //DOIP
//        {

//        }
//    }
}

void DiagnoseWindow::on_pushButton_startCyclicService_clicked(bool checked)
{
    if(checked)
    {
        ui->pushButton_startCyclicService->setText(tr("Stop"));
        m_cyclicServiceTimer.start(ui->leTPRIntervalaca->text().toInt());
    }
    else
    {
        ui->pushButton_startCyclicService->setText(tr("Start"));
        m_cyclicServiceTimer.stop();
    }
}
