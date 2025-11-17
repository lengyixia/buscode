#include "diagnosewindow.h"
#include "ui_diagnosewindow.h"
#include "devicelinkmanager.h"
#include "servicemnu.h"
#include "servicegroupsetting.h"
#include "SDev_DeviceSetting.h"
#include <QDebug>
#include <QThread>
#include <QTime>
#include <QMessageBox>
#include <QMenu>
#include <QClipboard>
#include "SDev_CAN.h"
#include "SDev_LIN.h"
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
#include "globalconstants.h"
#include "lasaLog.h"
#include <QHostAddress>
#include <QAbstractSocket>
#include <cstdlib>
#include "utils.h"
#include <QEventLoop>
#include "periodicmsgreceiver.h"
#include "cdddata.h"
#include "QFileDialog"
#include "checkdiagnosisnamecollision.h"
#include "bscore.h"
#include "SDev_Types.h"
#include "conversion.h"
#include "appsingleton.h"

std::wstring CALKEY_SHARED_MEMERY_Key(L"Local\\CalKeySharedMemoryKey");
int DiagnoseWindow::windowNumbers=0;
template<typename T>
ServiceBase* makeServiceWidget(ModelItem* item,QWidget* parent)
{
    ServiceBase* wd=new T(item,parent) ;
    return wd;
}

DiagnoseWindow::DiagnoseWindow(const QString &titile, int canm, int linm, QWidget *parent)
    : QWidget(parent),windowName(titile)
    , ui(new Ui::DiagnoseWindow),
      canNum(canm),linNum(linm)
{

    qRegisterMetaType<tagVehicleInfo>("tagVehicleInfo");
    qRegisterMetaType<QVariant>();

    ui->setupUi(this);
    update();
    connect(this,&DiagnoseWindow::recvDoIpData,[=](PDgDoIpData data){
        emit pMsgReciever->recvDoipRawData(data);
    });

    if(windowNumbers==0)
    {
        auto cb=[this](const DoIpRawData* raw){
            PDgDoIpData data(new DgDoIpData(*raw));
            emit recvDoIpData(data);
        };
        setDoIpRawDataCallBackObj(cb);
    }

    createDoipInstance(&doipInstance);
    windowNumbers++;
    auto funciton=std::bind(&DiagnoseWindow::vehicleInfoCb,this,std::placeholders::_1);
    auto id=winId();
    setFoundVehicleCallbackObj(id,funciton);

    ui->rootSstackWidget->setCurrentIndex(0);
    ui->settingTabWidget->setCurrentIndex(0);
    setWindowTitle(titile);
    for(int i=0;i<canNum;i++){
        ui->busCanChannel->addItem(QString("CAN-%1").arg(i+1));
    }
    protocolLayerMap.insert(0,"ISO15765-2");
    protocolLayerMap.insert(1,"ISO17987-2");
    protocolLayerMap.insert(2,"ISO13400-2");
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


    //初始化页面
    ui->protocalBox->setCurrentIndex(basicSetting.protocol);
    ui->busCanChannel->setCurrentIndex(basicSetting.chanel);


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
    ui->blocSize->setValue(docanSetting.blockSize);
    ui->Stmminvalue->setValue(docanSetting.stMin);

    //LIN
    ui->master->setChecked(dolinSetting.ismaster);
    ui->slave->setChecked(!dolinSetting.ismaster);
    ui->linp2time->setValue(dolinSetting.P2Time);
    ui->padding2->setChecked(dolinSetting.enablePading);
    ui->padding->setText(dolinSetting.pading);
    ui->linstmin->setValue(dolinSetting.stMin);
    ui->nad->setText(dolinSetting.nad);


    //doip
    initCmbIpv6Multi();
    ui->le_ReqIp4_5->setEnabled(false);
    initCmbActiveType();
    ui->sourceAddess->setText(dydoipSetting.sourceAddress);
    ui->targetAddess->setText(dydoipSetting.targetAddress);
    //初始化单播ipv4地址
    const QString fileName = QDir::homePath() + Constants::APP_CONFIG_PATH+Constants::CONFIG_FILENAME;
    QSettings settings{fileName,QSettings::IniFormat};
    dydoipSetting.unicastIp=settings.value("doipEntityIpAddr","192.168.1.1").toString();
    udpWorkAddress=dydoipSetting.unicastIp.split('.');
    if(udpWorkAddress.size()==4)
    {

        ui->le_ReqIp1->setText(udpWorkAddress[0]);
        ui->le_ReqIp2->setText(udpWorkAddress[1]);
        ui->le_ReqIp3->setText(udpWorkAddress[2]);
        ui->le_ReqIp4->setText(udpWorkAddress[3]);
    }
    else
    {
        udpWorkAddress.clear();
        udpWorkAddress<<"0"<<"0"<<"0"<<"0";
        dydoipSetting.unicastIp="0.0.0.0";
        ui->le_ReqIp1->setText(tr("0"));
        ui->le_ReqIp2->setText(tr("0"));
        ui->le_ReqIp3->setText(tr("0"));
        ui->le_ReqIp4->setText(tr("0"));
    }

    //初始化组播ipv4地址
    udpWorkAddress_multi=dydoipSetting.multiIp.split('.');
    if(udpWorkAddress_multi.size()==4)
    {

        ui->cb_multicastip1->setCurrentIndex(udpWorkAddress_multi[0].toInt()-224);
        ui->le_ReqIp2_4->setText(udpWorkAddress_multi[1]);
        ui->le_ReqIp3_4->setText(udpWorkAddress_multi[2]);
        ui->le_ReqIp4_4->setText(udpWorkAddress_multi[3]);
    }
    else
    {
        udpWorkAddress_multi.clear();
        udpWorkAddress_multi<<"224"<<"0"<<"0"<<"0";
        dydoipSetting.multiIp="224.0.0.0";
        ui->cb_multicastip1->setCurrentIndex(0);
        ui->le_ReqIp2_4->setText(tr("0"));
        ui->le_ReqIp3_4->setText(tr("0"));
        ui->le_ReqIp4_4->setText(tr("0"));
    }

    //初始化广播ipv4地址
    udpWorkAddress_broadcast=dydoipSetting.broadcastIp.split('.');
    if(udpWorkAddress_broadcast.size()==4)
    {
        ui->le_ReqIp1_5->setText(udpWorkAddress_broadcast[0]);
        ui->le_ReqIp2_5->setText(udpWorkAddress_broadcast[1]);
        ui->le_ReqIp3_5->setText(udpWorkAddress_broadcast[2]);
    }
    else
    {
        udpWorkAddress_broadcast.clear();
        udpWorkAddress_broadcast<<"255"<<"255"<<"255"<<"255";
        dydoipSetting.broadcastIp="255.255.255.255";
        ui->le_ReqIp1_5->setText(tr("255"));
        ui->le_ReqIp2_5->setText(tr("255"));
        ui->le_ReqIp3_5->setText(tr("255"));
    }
    //初始化端口
    ui->le_Port->setText(QString::number(dydoipSetting.unicastPort));

    if(dydoipSetting.isfindVecIpv4)
    {
        ui->rb_FindVecIpv4->setChecked(true);
        on_rb_FindVecIpv4_toggled(true);
    }
    else
    {
        ui->rb_findVecIpv6->setChecked(true);
        on_rb_findVecIpv6_toggled(true);
    }

    if(dydoipSetting.isIpv4)
    {
        ui->radioButton_15->setChecked(true);
    }
    else
    {
        ui->radioButton_16->setChecked(true);
    }
    dydoipSetting.directIpv4=settings.value("doipEntityIpAddr","0.0.0.0").toString();
    tcpDirectAddressIpv4=dydoipSetting.directIpv4.split('.');
    if(tcpDirectAddressIpv4.size()==4)
    {
        ui->le_Ipv41->setText(tcpDirectAddressIpv4[0]);
        ui->le_Ipv42->setText(tcpDirectAddressIpv4[1]);
        ui->le_Ipv43->setText(tcpDirectAddressIpv4[2]);
        ui->le_Ipv44->setText(tcpDirectAddressIpv4[3]);
    }
    else
    {
        tcpDirectAddressIpv4<<"0"<<"0"<<"0"<<"0";
        dydoipSetting.directIpv4="0.0.0.0";
        ui->le_Ipv41->setText(tr("0"));
        ui->le_Ipv42->setText(tr("0"));
        ui->le_Ipv43->setText(tr("0"));
        ui->le_Ipv44->setText(tr("0"));
    }
    ui->le_Ipv6->setText(dydoipSetting.directIpv6);
    ui->lineEdit->setText(QString::number(dydoipSetting.directPort));
    //初始化udpIpv6
    ui->lineEditSingleCastIpv6->setText(dydoipSetting.unicastIpv6);
    if(dydoipSetting.muliIpv6.size() == 2)
    {
        ui->cb_Ipv6Multi->setCurrentText(dydoipSetting.muliIpv6[0]);
        ui->lineEditIpv6MultiCast2->setText(dydoipSetting.muliIpv6[1]);
    }
    else
    {
        dydoipSetting.muliIpv6.clear();
        dydoipSetting.muliIpv6<<"ff00"<<"";
        ui->cb_Ipv6Multi->setCurrentIndex(0);
        ui->lineEditIpv6MultiCast2->setText(tr("0"));
    }

    if(dydoipSetting.isDirectConnect)
    {
        ui->rb_DirectTcpConn->setChecked(true);
        on_rb_DirectTcpConn_toggled(true);
    }
    else
    {
        ui->rb_useVehicleInfo->setChecked(true);
        on_rb_useVehicleInfo_toggled(true);
    }
    updateVehicleInfo();

    //present
    ui->gbTestPresentCyclic->setChecked(presentSetting.testPresentEnable);
    ui->rbFunctionalRequest0x3E_Cyclic->setChecked(presentSetting.isFunctionAddr);
    ui->rbPhysicalRequest0x3E_Cyclic->setChecked(!presentSetting.isFunctionAddr);
    ui->spinBox_3->setValue(presentSetting.interval);
    ui->cmbSubFunction0x3E_Cyclic->setCurrentIndex(presentSetting.subFunction);
    ui->ckSuppressPosRes0x3E_Cyclic->setChecked(presentSetting.isPositive);

    connect(&timer,&QTimer::timeout,[this](){
        timer.stop();
        updateVehicleInfo();
    });
    connect(&AppSingleton<BsCore>::instance(),&BsCore::sigStartUdsService,this,&DiagnoseWindow::onStartUdsService,Qt::DirectConnection);
    connect(&AppSingleton<BsCore>::instance(),&BsCore::sigStartUdsServiceGroup,this,&DiagnoseWindow::onStartUdsServiceGroup,Qt::DirectConnection);
}

ModelItem* makeItemByCfg(const WizbusPorject::PAttriArray& cfg,DiagnoseWindow* window){
    auto item=new ModelItem(window);
    item->Name= cfg->getName();
    item->kind= (ModelItem::ItemKind)cfg->getAttriMap().value("kind").toInt();
    item->serviceId= cfg->getAttriMap().value("serviceId").toInt();
    item->isFunctionalRequest= cfg->getAttriMap().value("isFunctionalRequest").toBool();
    item->isEnable= cfg->getAttriMap().value("isEnable").toBool();
    item->noResponse= cfg->getAttriMap().value("noResponse").toBool();
    item->useServiceId= cfg->getAttriMap().value("useServiceId").toBool();
    item->otherBool1= cfg->getAttriMap().value("otherBool1").toBool();
    item->otherBool2= cfg->getAttriMap().value("otherBool2").toBool();
    item->comboxIndex= cfg->getAttriMap().value("comboxIndex").toInt();
    item->internalRequestId= cfg->getAttriMap().value("internalRequestId").toInt();
    item->intermalResponseId= cfg->getAttriMap().value("intermalResponseId").toInt();
    item->useDataKind= cfg->getAttriMap().value("useDataKind").toInt();
    item->DllPath= cfg->getAttriMap().value("DllPath").toString();
    item->serviceData= QByteArray::fromHex(cfg->getAttriMap().value("serviceData").toString().toLatin1());
    item->userDefineData= QByteArray::fromHex(cfg->getAttriMap().value("userDefineData").toString().toLatin1());
    item->userDefineData2= QByteArray::fromHex(cfg->getAttriMap().value("userDefineData2").toString().toLatin1());
    item->enableNad7f=cfg->getAttriMap().value("enableNad7f").toBool();
    if(item->serviceId==0xfd&&!item->DllPath.isEmpty())
    {
        Service_FD::parseFileToDownloadInfo(item->DllPath,item);
    }
    if(item->serviceId==0xfb)
    {
        Service_FB::preparedLoadService(item);
    }
    return item;

}
DiagnoseWindow::DiagnoseWindow(const WizbusPorject::PAttriArray &config, QWidget *parent): QWidget(parent)
  , ui(new Ui::DiagnoseWindow)
{
    qRegisterMetaType<tagVehicleInfo>("tagVehicleInfo");
    qRegisterMetaType<QVariant>();
    ui->setupUi(this);
    update();
    connect(this,&DiagnoseWindow::recvDoIpData,[=](PDgDoIpData data){
        emit pMsgReciever->recvDoipRawData(data);
    });
    if(windowNumbers==0)
    {
        auto cb=[this](const DoIpRawData* raw){
            PDgDoIpData data(new DgDoIpData(*raw));
            emit recvDoIpData(data);
        };
        setDoIpRawDataCallBackObj(cb);
    }

    createDoipInstance(&doipInstance);
    windowNumbers++;
    auto funciton=std::bind(&DiagnoseWindow::vehicleInfoCb,this,std::placeholders::_1);
    auto id=winId();
    setFoundVehicleCallbackObj(id,funciton);

    ui->settingTabWidget->setCurrentIndex(0);
    setWindowTitle(config->getName());
    windowName=config->getName();
    MainWindow::getLineNumbers(canNum,linNum);
    for(int i=0;i<canNum;i++){
        ui->busCanChannel->addItem(QString("CAN-%1").arg(i+1));
    }
    for(int i=0;i<linNum;i++)
        ui->busLinChannel->addItem(QString("LIN-%1").arg(i+1));

    auto item=  config->getChild("BaiscSetting");
    if(item)
    {
        basicSetting.chanel=item->getAttriMap().value("chanel").toInt();
        basicSetting.protocol=item->getAttriMap().value("protocol").toInt();
        basicSetting.udsprotocol=item->getAttriMap().value("udsprotocol").toInt();
    }
    item=  config->getChild("DocanSetting") ;
    if(item)
    {
        docanSetting.requestId=item->getAttriMap().value("requestId").toString();
        docanSetting.responseId=item->getAttriMap().value("responseId").toString();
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

        docanSetting.blockSize=item->getAttriMap().value("blockSize").toInt();
        docanSetting.stMin=item->getAttriMap().value("stMin").toInt();
    }

    item=  config->getChild("DolinSetting") ;
    if(item)
    {
        dolinSetting.ismaster=item->getAttriMap().value("ismaster").toInt();
        dolinSetting.P2Time=item->getAttriMap().value("P2Time").toInt();
        dolinSetting.enablePading=item->getAttriMap().value("enablePading").toBool();
        dolinSetting.pading=item->getAttriMap().value("pading").toString();
        dolinSetting.stMin=item->getAttriMap().value("stMin").toInt();
        dolinSetting.nad=item->getAttriMap().value("nad").toString();
    }

    item=  config->getChild("DoipSetting") ;
    if(item)
    {
        if(item->getAttriMap().value("isIpv4").isNull())
            dydoipSetting.isIpv4=true;
        else
            dydoipSetting.isIpv4=item->getAttriMap().value("isIpv4").toBool();
        dydoipSetting.unicastIp=item->getAttriMap().value("unicastIp").toString();
        dydoipSetting.directIpv4=item->getAttriMap().value("directIpv4").toString();
        dydoipSetting.directIpv6=item->getAttriMap().value("directIpv6").toString();
        dydoipSetting.directPort=item->getAttriMap().value("directPort").toUInt();
        dydoipSetting.ecuAddrType=item->getAttriMap().value("ecuAddrType").toUInt();
        dydoipSetting.unicastPort=item->getAttriMap().value("unicastPort").toUInt();
        dydoipSetting.sourceAddress=item->getAttriMap().value("sourceAddress").toString();
        dydoipSetting.targetAddress=item->getAttriMap().value("targetAddress").toString();
        dydoipSetting.isDirectConnect=item->getAttriMap().value("isDirectConnect").toBool();
        dydoipSetting.multiIp=item->getAttriMap().value("multiIp").toString();
        dydoipSetting.broadcastIp=item->getAttriMap().value("broadcastIp").toString();
        dydoipSetting.unicastIpv6=item->getAttriMap().value("unicastIpv6").toString();
        dydoipSetting.muliIpv6.clear();
        QString muliIpv6_1 = item->getAttriMap().value("muliIpv6_1").toString();
        QString muliIpv6_2 = item->getAttriMap().value("muliIpv6_2").toString();
        dydoipSetting.muliIpv6<<muliIpv6_1<<muliIpv6_2;
        if(item->getAttriMap().value("isfindVecIpv4").isNull())
            dydoipSetting.isfindVecIpv4=true;
        else
            dydoipSetting.isfindVecIpv4=item->getAttriMap().value("isfindVecIpv4").toBool();
        dydoipSetting.activeType=item->getAttriMap().value("activeType").toUInt();
        dydoipSetting.enaVecInfo=item->getAttriMap().value("enaVecInfo").toBool();
    }

    item = config->getChild("TesterPresentSetting");
    if(item)
    {
        presentSetting.testPresentEnable=item->getAttriMap().value("testPresentEnable").toBool();
        presentSetting.isFunctionAddr=item->getAttriMap().value("isFunctionAddr").toBool();
        presentSetting.interval=item->getAttriMap().value("interval").toInt();
        presentSetting.subFunction=item->getAttriMap().value("subFunction").toInt();
        presentSetting.isPositive=item->getAttriMap().value("isPositive").toBool();
    }

    //创建model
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
                auto modeitem=makeItemByCfg(group.second,this);
                model->appendNewGroup(modeitem);
                CheckDiagnosisNameCollision::addServiceGroup(modeitem->Name);
                for(auto& itm:group.second->getChildren())
                {
                    auto subitem=makeItemByCfg(itm.second,this);
                    model->appendNewService(modeitem,subitem);
                    CheckDiagnosisNameCollision::addService(modeitem->Name,subitem->Name);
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
    //初始化页面
    ui->protocalBox->setCurrentIndex(basicSetting.protocol);
    ui->busCanChannel->setCurrentIndex(basicSetting.chanel);
    ui->busLinChannel->setCurrentIndex(basicSetting.chanel);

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
    ui->blocSize->setValue(docanSetting.blockSize);
    ui->Stmminvalue->setValue(docanSetting.stMin);

    //LIN
    ui->master->setChecked(dolinSetting.ismaster);
    ui->slave->setChecked(!dolinSetting.ismaster);
    ui->linp2time->setValue(dolinSetting.P2Time);
    ui->padding2->setChecked(dolinSetting.enablePading);
    ui->padding->setText(dolinSetting.pading);
    ui->linstmin->setValue(dolinSetting.stMin);
    ui->nad->setText(dolinSetting.nad);

    //doip
    initCmbIpv6Multi();
    ui->le_ReqIp4_5->setEnabled(false);
    initCmbActiveType();
    ui->sourceAddess->setText(dydoipSetting.sourceAddress);
    ui->targetAddess->setText(dydoipSetting.targetAddress);
    //初始化单播ipv4地址
    udpWorkAddress=dydoipSetting.unicastIp.split('.');
    if(udpWorkAddress.size()==4)
    {

        ui->le_ReqIp1->setText(udpWorkAddress[0]);
        ui->le_ReqIp2->setText(udpWorkAddress[1]);
        ui->le_ReqIp3->setText(udpWorkAddress[2]);
        ui->le_ReqIp4->setText(udpWorkAddress[3]);
    }
    else
    {
        udpWorkAddress.clear();
        udpWorkAddress<<"0"<<"0"<<"0"<<"0";
        dydoipSetting.unicastIp="0.0.0.0";
        ui->le_ReqIp1->setText(tr("0"));
        ui->le_ReqIp2->setText(tr("0"));
        ui->le_ReqIp3->setText(tr("0"));
        ui->le_ReqIp4->setText(tr("0"));
    }

    //初始化组播ipv4地址
    udpWorkAddress_multi=dydoipSetting.multiIp.split('.');
    if(udpWorkAddress_multi.size()==4)
    {

        ui->cb_multicastip1->setCurrentIndex(udpWorkAddress_multi[0].toInt()-224);
        ui->le_ReqIp2_4->setText(udpWorkAddress_multi[1]);
        ui->le_ReqIp3_4->setText(udpWorkAddress_multi[2]);
        ui->le_ReqIp4_4->setText(udpWorkAddress_multi[3]);
    }
    else
    {
        udpWorkAddress_multi.clear();
        udpWorkAddress_multi<<"224"<<"0"<<"0"<<"0";
        dydoipSetting.multiIp="224.0.0.0";
        ui->cb_multicastip1->setCurrentIndex(0);
        ui->le_ReqIp2_4->setText(tr("0"));
        ui->le_ReqIp3_4->setText(tr("0"));
        ui->le_ReqIp4_4->setText(tr("0"));
    }

    //初始化广播ipv4地址
    udpWorkAddress_broadcast=dydoipSetting.broadcastIp.split('.');
    if(udpWorkAddress_broadcast.size()==4)
    {
        ui->le_ReqIp1_5->setText(udpWorkAddress_broadcast[0]);
        ui->le_ReqIp2_5->setText(udpWorkAddress_broadcast[1]);
        ui->le_ReqIp3_5->setText(udpWorkAddress_broadcast[2]);
    }
    else
    {
        udpWorkAddress_broadcast.clear();
        udpWorkAddress_broadcast<<"255"<<"255"<<"255"<<"255";
        dydoipSetting.broadcastIp="255.255.255.255";
        ui->le_ReqIp1_5->setText(tr("255"));
        ui->le_ReqIp2_5->setText(tr("255"));
        ui->le_ReqIp3_5->setText(tr("255"));
    }
    //初始化端口
    ui->le_Port->setText(QString::number(dydoipSetting.unicastPort));
    if(dydoipSetting.isDirectConnect)
    {
        ui->rb_DirectTcpConn->setChecked(true);
        on_rb_DirectTcpConn_toggled(true);
    }
    else
    {
        ui->rb_useVehicleInfo->setChecked(true);
        on_rb_useVehicleInfo_toggled(true);
    }

    if(dydoipSetting.isfindVecIpv4)
    {
        ui->rb_FindVecIpv4->setChecked(true);
        on_rb_FindVecIpv4_toggled(true);
    }
    else
    {
        ui->rb_findVecIpv6->setChecked(true);
        on_rb_findVecIpv6_toggled(true);
    }

    if(dydoipSetting.isIpv4)
    {
        ui->radioButton_15->setChecked(true);
        on_radioButton_15_toggled(true);
    }
    else
    {
        ui->radioButton_16->setChecked(true);
        on_radioButton_16_toggled(true);
    }

    tcpDirectAddressIpv4=dydoipSetting.directIpv4.split('.');
    if(tcpDirectAddressIpv4.size()==4)
    {
        ui->le_Ipv41->setText(tcpDirectAddressIpv4[0]);
        ui->le_Ipv42->setText(tcpDirectAddressIpv4[1]);
        ui->le_Ipv43->setText(tcpDirectAddressIpv4[2]);
        ui->le_Ipv44->setText(tcpDirectAddressIpv4[3]);
    }
    else
    {
        tcpDirectAddressIpv4.clear();
        tcpDirectAddressIpv4<<"0"<<"0"<<"0"<<"0";
        dydoipSetting.directIpv4="0.0.0.0";
        ui->le_Ipv41->setText(tr("0"));
        ui->le_Ipv42->setText(tr("0"));
        ui->le_Ipv43->setText(tr("0"));
        ui->le_Ipv44->setText(tr("0"));
    }
    ui->lineEdit->setText(QString::number(dydoipSetting.directPort));
    if(dydoipSetting.directIpv6.isEmpty())
    {
        dydoipSetting.directIpv6.clear();
        dydoipSetting.directIpv6.append("0");
    }
    ui->le_Ipv6->setText(dydoipSetting.directIpv6);
    ui->cb_activeType->setCurrentIndex(dydoipSetting.activeType);
    //初始化udpIpv6
    if(dydoipSetting.unicastIpv6.isEmpty())
    {
        dydoipSetting.unicastIpv6.clear();
        dydoipSetting.unicastIpv6.append("0");
    }
    ui->lineEditSingleCastIpv6->setText(dydoipSetting.unicastIpv6);
    if(dydoipSetting.muliIpv6.size()==2){
        ui->cb_Ipv6Multi->setCurrentText(dydoipSetting.muliIpv6[0]);
        ui->lineEditIpv6MultiCast2->setText(dydoipSetting.muliIpv6[1]);
    }
    else
    {
        ui->cb_Ipv6Multi->setCurrentText("ff00");
        ui->lineEditIpv6MultiCast2->setText("");
        dydoipSetting.muliIpv6.clear();
        dydoipSetting.muliIpv6<<"ff00"<<"";
    }

    if(dydoipSetting.enaVecInfo)
    {
        ui->groupBox_8->setChecked(true);
        on_groupBox_8_toggled(true);
    }
    else
    {
        ui->groupBox_8->setChecked(false);
        on_groupBox_8_toggled(false);
    }

    if(dydoipSetting.isDirectConnect)
    {
        ui->rb_DirectTcpConn->setChecked(true);
        on_rb_DirectTcpConn_toggled(true);
    }
    else
    {
        ui->rb_useVehicleInfo->setChecked(true);
        on_rb_useVehicleInfo_toggled(true);
    }
    updateVehicleInfo();

    //testpresent
    ui->gbTestPresentCyclic->setChecked(presentSetting.testPresentEnable);
    ui->rbFunctionalRequest0x3E_Cyclic->setChecked(presentSetting.isFunctionAddr);
    ui->rbPhysicalRequest0x3E_Cyclic->setChecked(!presentSetting.isFunctionAddr);
    ui->spinBox_3->setValue(presentSetting.interval);
    ui->cmbSubFunction0x3E_Cyclic->setCurrentIndex(presentSetting.subFunction);
    ui->ckSuppressPosRes0x3E_Cyclic->setChecked(presentSetting.isPositive);

    connect(&timer,&QTimer::timeout,[this](){
        timer.stop();
        updateVehicleInfo();
    });

    connect(&AppSingleton<BsCore>::instance(),&BsCore::sigStartUdsService,this,&DiagnoseWindow::onStartUdsService,Qt::DirectConnection);
    connect(&AppSingleton<BsCore>::instance(),&BsCore::sigStartUdsServiceGroup,this,&DiagnoseWindow::onStartUdsServiceGroup,Qt::DirectConnection);
}

DiagnoseWindow::~DiagnoseWindow()
{
    /// @date: 2024.07.12 change by mahg
    /// @brief:在m_doip 的析构函数中有发送信号让更新界面，所以这里不能用deleteLater
    /// 会导致更新界面在ui被删除后调用
    if(pSendSeedBuffer)
    {

        UnmapViewOfFile(pSendSeedBuffer);

        CloseHandle(seedMap);
    }

    auto id=winId();

    setFoundVehicleCallbackObj(id,nullptr);

    destroyDoipInstance(doipInstance);

    if(--windowNumbers ==0)
    {

        setDoIpRawDataCallBackObj(nullptr);
    }

    delete ui;

}

void DiagnoseWindow::setCanNum(int num)
{
    canNum=num;
    if(ui->protocalBox->currentIndex()==0)
    {
        QString cur=ui->busCanChannel->currentText();
        ui->busCanChannel->clear();
        for(int i=0;i<canNum;i++){
            ui->busCanChannel->addItem(QString("CAN-%1").arg(i+1));
        }
        ui->busCanChannel->setCurrentIndex(ui->busCanChannel->findText(cur));
    }

}

void DiagnoseWindow::setLinNum(int num)
{
    linNum=num;
    if(ui->protocalBox->currentIndex()==1)
    {
        QString cur=ui->busLinChannel->currentText();
        ui->busLinChannel->clear();
        for(int i=0;i<linNum;i++){
            ui->busLinChannel->addItem(QString("LIN-%1").arg(i+1));
        }
        ui->busLinChannel->setCurrentIndex(ui->busLinChannel->findText(cur));
    }
}

void DiagnoseWindow::sendCycServiceDiagnoseCmd()
{
    if(isDiagnosing) //在运行诊断任务组过程中不需要发送Tester Present，防止这个回复被任务组中收到
        return;
    DeviceLinkManager &obj =  AppSingleton<DeviceLinkManager>::instance();
    switch(ui->protocalBox->currentIndex())
    {
    case 0:
    {
        QByteArray name=obj.getRealName(ui->busCanChannel->currentText()).toLatin1();
        if(name.isEmpty())
        {
            emit showDiagnoseError(tr("Run diagnostic fail,please bind a port!"));
            return ;
        }
        SDev_SetDoCanIds(name.data(),ui->leTxReqId->text().toInt(nullptr,16),ui->leRxId->text().toInt(nullptr,16));
        QByteArray data;
        if(ui->ckSuppressPosRes0x3E_Cyclic->isChecked())
        {
            data.append((c_uint8_t)0x3e);
            data.append((c_uint8_t)0x80);

        }
        else
        {
            data.append((c_uint8_t)0x3e);
            data.append((c_uint8_t)0x00);
        }
        c_uint8_t nrc78times=0;
        c_uint8_t respData[128];
        c_uint16_t sz=sizeof(respData);
        QString time=QTime::currentTime().toString("hh:mm:ss.zzz");

        int ret=SDev_SendDoCanDataWaitResp(name.data(),
                        (c_uint8_t*)data.data(),
                        data.size(),
                        ui->enableCanfdBrs->isChecked(),
                        1000,!ui->ckSuppressPosRes0x3E_Cyclic->isChecked(),2000,2000*5,&nrc78times,
                                respData,&sz);
        char resultCode[128];
        parseReturnCodeToString(ret,resultCode);
        QString retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
        showDiagnoseData(time,"",data,false,ret,retString);
        time=QTime::currentTime().toString("hh:mm:ss.zzz");
        if(!ui->ckSuppressPosRes0x3E_Cyclic->isChecked())
        {
            QByteArray resparr((char*)respData,sz);
            showDiagnoseData(time,"",resparr,true,ret,retString);
        }
        return ;
    }
    case 1:
    {
        QByteArray name=obj.getRealName(ui->busLinChannel->currentText()).toLatin1();
        QByteArray data;
        if(ui->ckSuppressPosRes0x3E_Cyclic->isChecked())
        {
            data.append((c_uint8_t)0x3e);
            data.append((c_uint8_t)0x80);
        }
        else
        {
            data.append((c_uint8_t)0x3e);
            data.append((c_uint8_t)0x00);
        }
        if(name.isEmpty())
            return ;
        c_uint8_t nrc78times=0;
        c_uint8_t nad=0;
        c_uint8_t respData[128];
        c_uint16_t sz=sizeof(respData);
        QString time=QTime::currentTime().toString("hh:mm:ss.zzz");

        int ret=SDev_SendDoLinDataWaitResp(name.data(),
                                          (c_uint8_t*)data.data(),
                                          data.size(),
                                          false,
                                          1000,
                                          !ui->ckSuppressPosRes0x3E_Cyclic->isChecked(),
                                          100,
                                          2000,
                                          2000*5,&nrc78times,
                                          &nad,respData,&sz);
        char resultCode[128];
        parseReturnCodeToString(ret,resultCode);
        QString retString=QString("[%1]%2").arg(ret).arg(QString(resultCode));
        showDiagnoseData(time,"",data,false,ret,retString);
        time=QTime::currentTime().toString("hh:mm:ss.zzz");
        if(!ui->ckSuppressPosRes0x3E_Cyclic->isChecked())
        {
            QByteArray resparr((char*)respData,sz);
            showDiagnoseData(time,"",resparr,true,ret,retString);
        }         return ;
    }
    case 2: //DOIP
    {
        sendKeepAliveResponse(doipInstance);
        return ;
    }
    }
    return;
}


void DiagnoseWindow::showDiagnoseData(const QString &dateTime,const QString &serviceName, const QByteArray &data, bool isResponse, int ret,const QString &retString)
{
    auto &&channelName{ui->busCanChannel->currentText()};
    if("LIN"==ui->protocalBox->currentText())
    {
        channelName=ui->busLinChannel->currentText();
    }
    else if("Ethernet"==ui->protocalBox->currentText())
    {
        channelName="Eth";
    }
    pUTD dt;
    dt.reset(new UdsTraceData{dateTime,isResponse,ret,QByteArray(), data,serviceName,channelName,retString});
    traceModel->appendData(std::move(dt));
}

void DiagnoseWindow::callPythonScript(const QString &dateTime, const QByteArray &requestData, const QByteArray &data,bool isResponse,int ret,const QString &serviceName,QVariant *result)
{
    pUTD dt;
    dt.reset(new UdsTraceData{dateTime,isResponse,ret,requestData,data,serviceName,"",""});
    BsCore &bsCore = AppSingleton<BsCore>::instance();
    *result=bsCore.eventOperation(BsCore::eUds, QVariant::fromValue(dt.get()));
}

void DiagnoseWindow::showKeyValueCalculationFailurePromptBox(int retValue)
{
    QString errorStr = getCalculateSeedErrorString(retValue);
    QMessageBox::warning(this, tr("error"), errorStr);
}

void DiagnoseWindow::showKeyOrDllErrorDialog()
{
    QMessageBox::warning(this, tr("error"), tr("Please load the DLL file or customize the key value."));
}

void DiagnoseWindow::showKeyOrDllLoadErrorDialog()
{
    QMessageBox::warning(this, tr("error"), tr("Please select the generation method of the Key.(Manual\\Script)"));
}

QString DiagnoseWindow::getCalculateSeedErrorString(int ret)
{
    QString retStr;
    switch (ret)
    {
    case VKeyGenResultEx::KGRE_Ok:
        retStr.append("Successfully calculated the seed.");
        break;
    case VKeyGenResultEx::KGRE_BufferToSmall:
        retStr.append("A larger buffer is required.");
        break;
    case VKeyGenResultEx::KGRE_OPEN_32EXEFAIL:
        retStr.append("Failed to open the 32-bit seed calculation program.");
        break;
    case VKeyGenResultEx::KGRE_VariantInvalid:
        retStr.append("The parameter \"Variant\" is invalid.");
        break;
    case VKeyGenResultEx::KGRE_UnspecifiedError:
        retStr.append("An Unspecified Error has occurred.");
        break;
    case VKeyGenResultEx::KGRE_CalKeyByteExe32Fail:
        retStr.append("There is a calculation error in the 32-bit seed calculation program.");
        break;
    case VKeyGenResultEx::KGRE_SecurityLevelInvalid:
        retStr.append("The parameter \"SecurityLevel\" is invalid.");
        break;
    }
    return retStr;
}

// 获取诊断组顺序执行，在某个modelitem执行之后应该执行哪个modelitem
ModelItem *DiagnoseWindow::getNextExecDiagnose(ModelItem *pModelItem, const QList<ModelItem *> &modelList)
{
    int currentIndex=modelList.indexOf(pModelItem);
    if(currentIndex==-1||currentIndex==modelList.size()-1)
        return nullptr;
    return modelList[currentIndex+1];
}

ModelItem *DiagnoseWindow::getModelItemByName(const QString &modelName, const QList<ModelItem *> &modelList)
{
    for(auto model:modelList)
    {
        QString servicePath;
        if(!model->getDiagnosticServicePath(servicePath))
            return nullptr;
        if(servicePath==modelName)
            return model;
    }
    return nullptr;
}


void DiagnoseWindow::on_protocalBox_currentIndexChanged(int index)
{
    ui->stackedWidget->setCurrentIndex(index);

    basicSetting.protocol=index;

    switch(index)
    {
    case 0:
        ui->busCanChannel->clear();
        for(int i=0;i<canNum;i++)
        {
            ui->busCanChannel->addItem(QString("CAN-%1").arg(i+1));

        }
        ui->stackedWidget_2->setCurrentIndex(0);
        break;
    case 1:
        ui->busLinChannel->clear();
        for(int i=0;i<linNum;i++)
        {
            ui->busLinChannel->addItem(QString("LIN-%1").arg(i+1));

        }
        ui->stackedWidget_2->setCurrentIndex(1);
        break;
    case 2:
        ui->stackedWidget_2->setCurrentIndex(2);
        ui->groupBox_2->show();
        break;
    }
    basicSetting.udsprotocol=ui->protocalBox->currentIndex();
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
        QByteArray name=obj.getRealName(ui->busCanChannel->currentText()).toLatin1();
        if(name.isEmpty())
            return;
        auto ret{SDev_EnableDoCanByChn(name.data(),true)};
        if(ret==DEVICE_NOT_SUPORT)
        {
            //            QMessageBox::information(this,tr("Apply Information"),tr("Your WizBus not support Diagnostic."));
            return;
        }
        SDev_EnableDoCanCanfd(name.data(),ui->CanfdDiagSetting->isChecked(),ui->canfdDLC->currentText().toInt());
        SDev_SetDoCanIds(name.data(),ui->leTxReqId->text().toInt(nullptr,16),ui->leRxId->text().toInt(nullptr,16));
        bool ok=false;
        int value=ui->leTxExtId->text().toInt(&ok,16);
        if(ok)
            SDev_SetDoCanReqExtId(name.data(),value,ui->ckIsTxExtIdIncluded->isChecked());
        value=ui->leTxPaddingValue->text().toInt(&ok,16);
        if(ok)
            SDev_SetDoCanReqPadding(name.data(),value,ui->ckIsTxFramePadding->isChecked());
        value=ui->leRxExtId->text().toInt(&ok,16);
        if(ok)
            SDev_SetDoCanRespExtId(name.data(),value,ui->ckIsRxExtIdIncluded->isChecked());

        value=ui->leTxFcPaddingValue->text().toInt(&ok,16);
        if(ok)
            SDev_SetDoCanFlowControlPadding(name.data(),value,ui->ckIsTxFcPadding->isChecked());

        SDev_SetDoCanFlowControlSTmin(name.data(),ui->Stmminvalue->value());

        SDev_SetDoCanFlowControlBlockSize(name.data(),ui->blocSize->value());

        emit notifyCustomCheckBoxStateChanged(false);
        m_enableNad7f=false;
    }
        break;
    case 1:
    {
        QByteArray name=obj.getRealName(ui->busLinChannel->currentText()).toLatin1();
        if(name.isEmpty())
            return;
        SDev_EnableDoLin(name.data(),true);
        SDev_SetDoLinMode(name.data(),ui->slave->isChecked());
        bool ok=false;
        int value=ui->padding->text().toInt(&ok,16);
        if(ok)
            SDev_SetDoLinPadding(name.data(),ui->padding2->isChecked(),value);

        value=ui->linstmin->value();
        SDev_SetDoLinStMin(name.data(),value);
        if(ui->master->isChecked())
            SDev_SetDoLinMasterNad(name.data(),ui->nad->text().toInt(nullptr,16));
        else
            SDev_SetDoLinSlaveNad(name.data(),ui->nad->text().toInt(nullptr,16));
        emit notifyCustomCheckBoxStateChanged(true);
        m_enableNad7f=true;
    }
        break;
    case 2: //DOIP
    {
        if(dydoipSetting.isDirectConnect)
        {
            if(dydoipSetting.isIpv4)
            {
                setConnectTcpType(doipInstance,false);
                setConnectECUDirectly(doipInstance,true,dydoipSetting.directIpv4.toLatin1().data(),dydoipSetting.directPort);
            }
            else
            {
                setConnectTcpType(doipInstance,false);
                setConnectECUDirectly(doipInstance,true,dydoipSetting.directIpv6.toLatin1().data(),dydoipSetting.directPort);
            }
        }
        else
        {
            auto ret{setECUForDiagnostic(doipInstance,ui->cb_VehicleInfo->currentText().toLatin1())};
            setConnectTcpType(doipInstance,false);
        }
        setRoatingActiveType(doipInstance,dydoipSetting.activeType);
        setDoipAddress(doipInstance,dydoipSetting.sourceAddress.toUInt(nullptr,16),dydoipSetting.targetAddress.toUInt(nullptr,16));
        const QString fileName = QDir::homePath() + Constants::APP_CONFIG_PATH+Constants::CONFIG_FILENAME;
        QSettings settings{fileName,QSettings::IniFormat};
        settings.setValue("doipEntityIpAddr",ui->le_Ipv41->text()+"."+ui->le_Ipv42->text()+"."+ui->le_Ipv43->text()+"."+ui->le_Ipv44->text());
        emit notifyCustomCheckBoxStateChanged(false);
        m_enableNad7f=false;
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
        bool collisionStatus=false;
        QString groupName;
        do
        {
            groupName=QString("Diagnostic Task %1").arg(serviceGroupNumber++);
            collisionStatus=CheckDiagnosisNameCollision::isDiagnoseTaskNameConflict(groupName);
        }
        while(collisionStatus);
        if(groupName.isEmpty())
            return;
        // 最后对是否需要判断进行梳理
        CheckDiagnosisNameCollision::addServiceGroup(groupName);
        auto ServiceGroup=new ModelItem(groupName,ModelItem::ServiceGroup,nullptr,this);

        ServiceGroup->userDefineData="0";
        model->AddNewGroup(ServiceGroup);
        expandTreeView();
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
    showItemInfo(item);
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


void DiagnoseWindow::on_master_toggled(bool checked)
{
    dolinSetting.ismaster=checked;
}


void DiagnoseWindow::on_padding2_toggled(bool checked)
{
    dolinSetting.enablePading=checked;
}


void DiagnoseWindow::on_padding_editingFinished()
{
    dolinSetting.pading=ui->padding->text();
}


void DiagnoseWindow::on_nad_editingFinished()
{
    dolinSetting.nad=ui->nad->text();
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
        menu.addAction(tr("Delete Diagnostic Task"),this,[=]() {
            if(item->m_parent->child.size()==2)
            {
                QMessageBox::warning(this,tr("Warning"),"You can not delete the last Service Group!");
                return;
            }
            if(!item->state)
            {
                QMessageBox::warning(this,tr("Warning"),"You can not delete a running Service Group!");
                return;
            }
            auto bt=QMessageBox::question(this,tr("Ensure"),"you will delete this task,continue?");
            if(bt!=QMessageBox::Yes)
                return;
            if(currentShowitem==item){
                auto nextItem=model->getItemSiblin(item);
                showItemInfo(nextItem);
            }
            model->deleteItem(item);
            delete item;
            CheckDiagnosisNameCollision::removeServiceGroup(item->Name);
            expandTreeView();
        });
        menu.addAction(tr("Copy Path"),this,[=](){
            QString pathName;
            item->getDiagnosticServicePath(pathName);
            QClipboard* clipboard = QApplication::clipboard();
            clipboard->setText(pathName);
            expandTreeView();
        });
        menu.exec(QCursor::pos());  //显示菜单
    }
    else
    {
        QMenu menu;
        menu.addAction(tr("Delete"),this,[=]() {
            auto bt=QMessageBox::question(this,tr("Ensure"),"you will delete this service,continue?");
            if(bt!=QMessageBox::Yes)
                return;
            if(currentShowitem==item){
                auto nextItem=model->getItemSiblin(item);
                showItemInfo(nextItem);
            }
            QString groupName=item->m_parent==nullptr?"":item->m_parent->Name;
            CheckDiagnosisNameCollision::removeService(groupName,item->Name);
            model->deleteItem(item);
            expandTreeView();
            delete item;
        });
        menu.addAction(tr("Move up"),this,[=](){
            model->moveUpItem(item);
            expandTreeView();
        });
        menu.addAction(tr("Move down"),this,[=](){
            model->moveDownItem(item);
            expandTreeView();
        });
        menu.addAction(tr("Copy Path"),this,[=](){
            QString pathName;
            item->getDiagnosticServicePath(pathName);
            QClipboard* clipboard = QApplication::clipboard();
            clipboard->setText(pathName);
            expandTreeView();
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
    presentSetting.testPresentEnable=arg1;
    if(arg1)
    {
        connect(&m_cyclicServiceTimer,&QTimer::timeout,this,&DiagnoseWindow::sendCycServiceDiagnoseCmd,Qt::UniqueConnection);
    }
    else
    {
        m_cyclicServiceTimer.stop();
    }

}

void DiagnoseWindow::on_pushButton_startCyclicService_clicked(bool checked)
{
    if(checked)
    {
        ui->pushButton_startCyclicService->setText(tr("Stop"));
        m_cyclicServiceTimer.start(ui->spinBox_3->value());
    }
    else
    {
        ui->pushButton_startCyclicService->setText(tr("Start"));
        m_cyclicServiceTimer.stop();
    }
}

void DiagnoseWindow::on_udsServiceManageTreeView_collapsed(const QModelIndex &index)
{
    auto item=static_cast<ModelItem*>(index.internalPointer());
    item->isExpand=false;
}


void DiagnoseWindow::on_udsServiceManageTreeView_expanded(const QModelIndex &index)
{
    auto item=static_cast<ModelItem*>(index.internalPointer());
    item->isExpand=true;
}

void DiagnoseWindow::expandTreeView()
{
    auto row=model->rowCount();
    for(int i=0;i<row;i++)
    {
        auto index=model->index(i,0);
        auto item=static_cast<ModelItem*>(index.internalPointer());
        ui->udsServiceManageTreeView->setExpanded(index,item->isExpand);
    }
}

void DiagnoseWindow::requestDiagnose()
{
    DeviceLinkManager &obj =  AppSingleton<DeviceLinkManager>::instance();
    QString name=obj.getRealName(ui->protocalBox->currentIndex()==0?ui->busCanChannel->currentText():ui->busLinChannel->currentText());
    if(name.isEmpty()&&ui->protocalBox->currentIndex()!=2)
    {
        emit showDiagnoseError(tr("Run diagnostic fail,please bind a port!"));
        return ;
    }
    ServiceBase* base=qobject_cast<ServiceBase*>(sender());
    QString nm;
    int protocl,option;
    if(getneededInfo(nm,protocl,option))
    {
        base->startDiagnose(protocl,nm,option);
    }
}

bool DiagnoseWindow::getneededInfo(QString &name, int & proto, int & option)
{
    DeviceLinkManager &obj =  AppSingleton<DeviceLinkManager>::instance();
    name=obj.getRealName(ui->protocalBox->currentIndex()==0?ui->busCanChannel->currentText():ui->busLinChannel->currentText());
    if(name.isEmpty()&&ui->protocalBox->currentIndex()!=2)
    {
        emit showDiagnoseError(tr("Run diagnostic fail,please bind a port!"));
        return false;
    }
    proto=ui->protocalBox->currentIndex();
    option=ui->protocalBox->currentIndex()==0?ui->enableCanfdBrs->isChecked():ui->linp2time->value();
    return true;
}

Instance DiagnoseWindow::getInstance() const
{
    return doipInstance;
}

void DiagnoseWindow::on_linp2time_textChanged(const QString &arg1)
{
    int value=arg1.toInt();
    dolinSetting.P2Time=value;
    ui->linp2time->setValue(value);
}

void DiagnoseWindow::on_linstmin_textChanged(const QString &arg1)
{
    int value=arg1.toInt();
    dolinSetting.stMin=value;
    ui->linstmin->setValue(value);
}

void DiagnoseWindow::on_blocSize_textChanged(const QString &arg1)
{
    int value=arg1.toInt();
    docanSetting.blockSize=value;
    ui->blocSize->setValue(value);
}

void DiagnoseWindow::on_Stmminvalue_textChanged(const QString &arg1)
{
    int value=arg1.toInt();
    docanSetting.stMin=value;
    ui->Stmminvalue->setValue(value);
}

void DiagnoseWindow::showItemInfo(ModelItem *item)
{
    if(currentShowitem==item)
        return;
    currentShowitem=item;
    switch(item->kind)
    {
    case   ModelItem::RootItem:
        return;
    case   ModelItem::ServiceGroup:
    {
        auto serviceGroupSet=new ServiceGroupSetting(item,this,ui->infoDisWidget);
        connect(serviceGroupSet,SIGNAL(onRunInThread(ModelItem*)),this,SLOT(runInThread(ModelItem*)));
        connect(serviceGroupSet,&ServiceGroupSetting::onStopService,this,&DiagnoseWindow::stopGrpService,Qt::DirectConnection);
        connect(this,&DiagnoseWindow::flushGrpSerice,serviceGroupSet,&ServiceGroupSetting::flushBtnStatus);
        ui->infoDisWidget->setDisplayWidget(serviceGroupSet);
        serviceGroupSet->show();
        return;
    }
        break;

    case ModelItem::NewService:
    {
        if(!item->m_parent)
            return;
        auto serviceMenu=new ServiceMnu(item->m_parent->Name,ui->infoDisWidget);
        ui->infoDisWidget->setDisplayWidget(serviceMenu);
        serviceMenu->show();
        connect(serviceMenu,&ServiceMnu::newSevcieAdd,this,[=](int id,const QString& name){
            ModelItem* serviceItem=new  ModelItem(name,id,QByteArray(),QByteArray(),this);
            serviceItem->serviceId=id;
            serviceItem->internalRequestId=ui->leTxReqId->text().toInt(nullptr,16);
            serviceItem->intermalResponseId=ui->leRxId->text().toInt(nullptr,16);
            model->AddNewService(item->m_parent,serviceItem);
            expandTreeView();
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
            connect(widget,&ServiceBase::requestDiagnose,this,&DiagnoseWindow::requestDiagnose);
            widget->show();
        }
    }

        break;
    }
}

void DiagnoseWindow::on_rbFunctionalRequest0x3E_Cyclic_toggled(bool checked)
{
    presentSetting.isFunctionAddr=checked;
}

void DiagnoseWindow::on_spinBox_3_valueChanged(int arg1)
{
    presentSetting.interval=arg1;
}

void DiagnoseWindow::on_cmbSubFunction0x3E_Cyclic_currentIndexChanged(int index)
{
    presentSetting.subFunction=index;
}

void DiagnoseWindow::on_ckSuppressPosRes0x3E_Cyclic_toggled(bool checked)
{
    presentSetting.isPositive= checked;
}

void DiagnoseWindow::on_pushButton_clicked()
{
    traceModel->clearData();
}

void DiagnoseWindow::runInThread(ModelItem* modelItem)
{
    if(isDiagnosing)
        return;
    isDiagnosing=true;
    modelItem->state=RUNNING;
    flushGrpSerice();
    thread=QThread::create(&DiagnoseWindow::runServiceGroup,this,modelItem);
    connect(thread,&QThread::finished,this,[&,modelItem](){
        thread->deleteLater();
        thread=nullptr;
        modelItem->setServiceState(STOPPED);
        currentRunitem=nullptr;
        isDiagnosing=false;
        emit flushGrpSerice();
    });
    currentRunitem=modelItem;
    thread->start();
}

void DiagnoseWindow::runServiceGroup(ModelItem* modelItem)
{
    QString name;
    int pro,op;
    QString nextExecName;
    QStringList nextExecServiceData;
    if(this->getneededInfo(name,pro,op))
    {
        QList<ModelItem*> serviceItemList=modelItem->child;
        if(serviceItemList.size()==0)
            return;
        ModelItem *execItem=serviceItemList[0];
        DiagnoseScriptPara scriptPara;
        scriptPara.isTask=true;
        execItem->startDiagnose(pro,name,op,scriptPara);
        {
            QMutexLocker lock(&mutex);
            diagcondition.wait(&mutex,modelItem->userDefineData.toInt());
        }
        // 不用进行下一步只有一种情况就是返回了一个false字符串
        while(!(scriptPara.result.canConvert<QString>()&&scriptPara.result.toString()=="false"))
        {
            if(!isDiagnosing)
            {
                return;
            }
            QMutexLocker lock(&mutex);
            ModelItem *nextExecItem=nullptr;
            QString serviceName;
            if(scriptPara.result.canConvert<QVariantList>())
            {
                QSequentialIterable iterable = scriptPara.result.value<QSequentialIterable>();
                serviceName=iterable.at(0).toString();
                nextExecName=serviceName;
                nextExecServiceData=iterable.at(1).toStringList();
                qDebug()<<nextExecServiceData;
            }
            else if(scriptPara.result.canConvert<QString>())
            {
                serviceName=scriptPara.result.toString();
                if(!serviceName.isEmpty()&&!nextExecName.isEmpty()&&nextExecName!=serviceName)
                    nextExecServiceData.clear();
            }

            if(serviceName.isEmpty())
            {
                if(!nextExecServiceData.isEmpty())
                {
                    serviceName=nextExecName;
                    nextExecItem=getModelItemByName(serviceName,serviceItemList);
                }
                else
                {
                    nextExecItem=getNextExecDiagnose(execItem,serviceItemList);
                }
            }
            else
            {
                nextExecItem=getModelItemByName(serviceName,serviceItemList);
                if(nextExecItem==nullptr)
                {
                    auto &&bscore=AppSingleton<BsCore>::instance();
                    emit bscore.sigShowWarningOnConsole(QString("%1 does not exist.").arg(scriptPara.result.toString()));
                }
            }
            if(nextExecItem==nullptr)
            {
                return;
            }
            if(!nextExecServiceData.isEmpty())
            {
                nextExecItem->startDiagnose(pro,name,op,scriptPara,nextExecServiceData.front());
                nextExecServiceData.pop_front();
            }
            else
            {
                nextExecItem->startDiagnose(pro,name,op,scriptPara);
            }
            execItem=nextExecItem;
            diagcondition.wait(&mutex,modelItem->userDefineData.toInt());
        }
    }
}

void DiagnoseWindow::updateReqIpAddress()
{
    QString udpAddress=udpWorkAddress.join(".");
    dydoipSetting.unicastIp=udpAddress.toUInt(nullptr,16);
}


void DiagnoseWindow::updateVehicleInfo()
{

    activeVehicleInfoMap.clear();
    ui->cb_VehicleInfo->clear();
    int realNumber=-1;
    VehicleInfo vecInfo[1024];
    int ret=getDeviceInfo(vecInfo,sizeof(vecInfo)/sizeof(VehicleInfo),&realNumber);
    if(ret!=0)
    {
        return;
    }
    for(int i=0;i<realNumber;i++)
    {
        activeVehicleInfoMap.insert(vecInfo[i].VIN,vecInfo[i]);
        ui->cb_VehicleInfo->addItem(vecInfo[i].VIN);
    }
    on_cb_VehicleInfo_currentIndexChanged(vecInfo[0].VIN);
}

void DiagnoseWindow::initCmbActiveType()
{
    ui->cb_activeType->blockSignals(true);
    ui->cb_activeType->clear();
    ui->cb_activeType->addItem("0x00(Deafult)");
    ui->cb_activeType->addItem("0x01(WWH-OBD)");
    QString str("(reserved)");
    for(int i=0x02;i<=0xdf;i++)
    {
        if(i<0x10)
        {
            ui->cb_activeType->addItem("0x0"+QString::number(i,16)+str);
        }
        else
        {
            ui->cb_activeType->addItem("0x"+QString::number(i,16)+str);
        }
    }
    ui->cb_activeType->addItem("0xe0(Central security)");
    for(int i=0xe1;i<=0xff;i++)
    {
        ui->cb_activeType->addItem("0x"+QString::number(i,16));
    }
    ui->cb_activeType->blockSignals(false);
}

void DiagnoseWindow::initCmbIpv6Multi()
{
    ui->cb_Ipv6Multi->blockSignals(true);
    ui->cb_Ipv6Multi->clear();
    ui->cb_Ipv6Multi->setMaxVisibleItems(6);
    for(int i=0xff00;i<=0xffff;i++)
    {
        ui->cb_Ipv6Multi->addItem(QString::number(i,16));
    }
    ui->cb_Ipv6Multi->blockSignals(false);
}

bool DiagnoseWindow::checkV6(QString s){
    auto sz=s.size();
    if(sz<2)
        return false;
    if(s[sz-1]==':'&&s[sz-2]!=':') //以一个冒号结尾
        return false;
    int ch_cnt = 0;
    bool hasDouble=false;
    int numberof=0;
    int segmengOfNumber=0; //字符段出现的次数
    for(size_t i=0; i<sz; ++i){
        if(s.at(i)==':'){
            if(ch_cnt>4) return false; //连续出现5个非冒号字符
            else
                if(ch_cnt>0) //数字后面的第一个冒号
                {
                    numberof++;
                    ch_cnt=0;
                }else //冒号后面紧跟冒号
                {
                    if(i==0)//字符串以冒号开始
                    {
                        ch_cnt = 0;
                        continue;
                    }
                    if(!hasDouble)
                    {
                        hasDouble=true;
                        ch_cnt = 0;
                    }
                    else
                        return false;
                }
            //出现非法字符
        } else if(!(  (s.at(i)<='9' && s.at(i)>='0')
                      ||(s.at(i)<='F' && s.at(i)>='A')
                      ||(s.at(i)<='f' && s.at(i)>='a')
                      )){
            return false;
        }
        else
        {
            if(0==ch_cnt)
            {
                segmengOfNumber++;
                numberof++;
            }
            ch_cnt++;
        }
    }

    //字符段出现8次或者出现了双冒号
    if(segmengOfNumber==8||hasDouble)
        return true;
    return false;
}

bool DiagnoseWindow::checkV4(QString ip){
    //    int k=0;        //记录每个segment起始位置
    //    int pCnt=0;     //记录'.'的个数
    //    s.push_back('.');   //方便atoi使用
    //    for(int i=0; i<s.size(); ++i){
    //        if(s[i] == '.'){
    //            s[i] = '\0';    //方便atoi使用
    //            if( s[k]=='\0'                                //连续..或第一个为.的情况
    //                || (s[k]=='0' && ((s+k).length())>1)         //以0开头的情况
    //                || !(atoi((s+k).toLatin1().constData())<=255 && atoi((s+k).toLatin1().constData())>=0)) //不符合区间范围
    //            {
    //                return false;
    //            }
    //            k = i+1;
    //            ++pCnt;
    //        } else if(!(s[i]>='0' && s[i]<='9')) {            //包含非 0-9或'.' 的情况
    //            return false;
    //        }
    //    }

    //    if(pCnt != 3+1) return false;     //'.'不是3段,最后一个1是自己加的

    //    return true;
    // 使用正则表达式进行初步格式验证
    QRegularExpression ipRegex("^((25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\\.){3}(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$");
    QRegularExpressionMatch match = ipRegex.match(ip);

    if (!match.hasMatch()) {
        return false;
    }

    // 进一步拆分验证每个部分
    QStringList parts = ip.split('.');
    if (parts.size() != 4) {
        return false;
    }

    for (const QString &part : parts) {
        bool ok;
        int num = part.toInt(&ok);

        if (!ok || num < 0 || num > 255) {
            return false;
        }

        // 检查前导零（如"01"或"00"）
        if (part.size() > 1 && part.startsWith('0')) {
            return false;
        }
    }

    return true;

}
IpVersion  DiagnoseWindow::checkIpv4(const char *ipAddress)
{
    QHostAddress address(ipAddress);
    if (address.protocol() == QAbstractSocket::IPv4Protocol) {
        return IPv4;
    } else if (address.protocol() == QAbstractSocket::IPv6Protocol) {
        return IPv6;
    } else {
        return Invalid;
    }
}

void DiagnoseWindow::vehicleInfoCb(const tagVehicleInfo *info)
{
    QMetaObject::invokeMethod(this,"updateVehicleInfo",Q_ARG(tagVehicleInfo,*info));
}

void DiagnoseWindow::stopGrpService()
{
    isDiagnosing=false;
    diagcondition.wakeOne();
}

bool DiagnoseWindow::getIsDignosing() const
{
    return thread!=nullptr;
}

ModelItem* DiagnoseWindow::getCurrRunItem()const
{
    return currentRunitem;
}

bool DiagnoseWindow::sendSeedCakKey32(const tagCalSeedInfo &seed, tagCalKeyResult &key)
{
    QProcess process;
    QString exePath=qApp->applicationDirPath()+"/exe32/CalKeyFromSeed32.exe";
    QByteArray arr=QByteArray::fromRawData((char*)&seed,sizeof(tagCalSeedInfo));
    QString hexArr=arr.toHex();
    QEventLoop loop;
    QTimer checkTime;
    checkTime.setInterval(3000);
    bool ret=false;
    connect(&checkTime,&QTimer::timeout,&loop,&QEventLoop::quit);
    connect(&process,&QProcess::started,&checkTime,QOverload<>::of(&QTimer::start));
    connect(&process,&QProcess::readyReadStandardOutput,this,[&]{
        QByteArray keyarr= process.readAllStandardOutput();
        QByteArray keydata=QByteArray::fromHex(keyarr);
        memcpy(&key,keydata,sizeof(tagCalKeyResult));
        checkTime.stop();
        ret=true;
        loop.quit();
    });
    connect(&process,QOverload<int,QProcess::ExitStatus>::of(&QProcess::finished),&loop,&QEventLoop::quit);
    process.start(exePath, QStringList()<<hexArr);
    loop.exec();
    process.waitForFinished(500);
    return ret;
}

void DiagnoseWindow::diagnosticMessageBox(const QString &title, const QString &text)
{
    QMessageBox::information(this,title,text);
}

void DiagnoseWindow::onStartUdsService(const QString &serviceName, int &result)
{
    auto &&bscore=AppSingleton<BsCore>::instance();
    result=-555;
    int dotIndex=serviceName.indexOf('.');
    if(dotIndex==-1)
    {
        emit bscore.sigShowWarningOnConsole(QString("start_uds_service: %1 is an incorrect service name.").arg(serviceName));
        return;
    }
    QString wnName=serviceName.left(dotIndex);
    if(wnName!=this->windowName)
        return;
    ModelItem* rootItem=getRootItem();
    if(rootItem==nullptr)
        return;
    // 获取当前窗口配置的所有诊断组
    QList<ModelItem*> groupList=rootItem->getAllServiceGroup();
    if(groupList.size()==0)
        return;
    for(auto serviceGroup:groupList)
    {
        QList<ModelItem*> serviceList=serviceGroup->getServiceInGroup();
        for(auto service:serviceList)
        {
            QString servicePath;
            if(!service->getDiagnosticServicePath(servicePath))
            {
                continue;
            }
            // 获取调用函数所需信息：名称协议，option
            QString nm;
            int proto,option;
            if(!getneededInfo(nm,proto,option))
                return;
            if(servicePath==serviceName)
            {
                DiagnoseScriptPara scriptPara;
                scriptPara.isTask=false;
                service->startDiagnose(proto,nm,option,scriptPara);
                result=scriptPara.response;
                return;
            }
        }
    }
    emit bscore.sigShowWarningOnConsole(QString("start_uds_service: There is no diagnostic service named \"%1\".").arg(serviceName));
}

void DiagnoseWindow::onStartUdsServiceGroup(const QString &groupName, int &result)
{
    auto &&bscore=AppSingleton<BsCore>::instance();
    result=-555;
    int dotIndex=groupName.indexOf('.');
    if(dotIndex==-1)
    {
        emit bscore.sigShowWarningOnConsole(QString("start_uds_service_task: %1 is an incorrect group name.").arg(groupName));
        return;
    }
    QString wnName=groupName.left(dotIndex);
    if(wnName!=this->windowName)
        return;
    ModelItem* rootItem=getRootItem();
    if(rootItem==nullptr)
    {
        return;
    }
    // 获取当前窗口配置的所有诊断组
    QList<ModelItem*> groupList=rootItem->getAllServiceGroup();
    if(groupList.size()==0)
    {
        return;
    }
    for(auto group:groupList)
    {
        QString diagnosticPath;
        if(!group->getDiagnosticServicePath(diagnosticPath))
            continue;
        if(diagnosticPath==groupName)
        {
            runInThread(group);
            result=0;
            return;
        }
    }
    emit bscore.sigShowWarningOnConsole(QString("start_uds_service_task: There is no diagnostic service group named \"%1\".").arg(groupName));
}

void DiagnoseWindow::on_pb_requestVid_clicked()
{
    if(dydoipSetting.isfindVecIpv4)
    {
        switch(dydoipSetting.ecuAddrType)
        {
        case 0:
        {
//            bool ckIsIpv4 = checkV4(dydoipSetting.broadcastIp);
//            if(!ckIsIpv4)
//            {
//                QMessageBox::information(this,tr("Incorrect IP Address Format"),tr("Your IPv4 address is incorrect."));
//                return;
//            }
            requestVehicle(dydoipSetting.broadcastIp.toLatin1().data(),dydoipSetting.unicastPort);
            break;
        }
        case 1:
        {
//            bool ckIsIpv4 = checkV4(dydoipSetting.unicastIp);
//            if(!ckIsIpv4)
//            {
//                QMessageBox::information(this,tr("Incorrect IP Address Format"),tr("Your IPv4 address is incorrect."));
//                return;
//            }
            requestVehicle(dydoipSetting.unicastIp.toLatin1().data(),dydoipSetting.unicastPort);
            break;
        }
        case 2:
        {
//            bool ckIsIpv4 = checkV4(dydoipSetting.multiIp);
//            if(!ckIsIpv4)
//            {
//                QMessageBox::information(this,tr("Incorrect IP Address Format"),tr("Your IPv4 address is incorrect."));
//                return;
//            }
            requestVehicle(dydoipSetting.multiIp.toLatin1().data(),dydoipSetting.unicastPort);
            break;
        }
        }
    }
    else
    {

        switch(dydoipSetting.ecuAddrType)
        {
        case 0:
            break;
        case 1:
        {
            bool ckIsIpv6 = checkV6(dydoipSetting.unicastIpv6);
            if(!ckIsIpv6)
            {
                QMessageBox::information(this,tr("Incorrect IP Address Format"),tr("Your IPv6 address is incorrect."));
                return;
            }
            requestVehicle(dydoipSetting.unicastIpv6.toLatin1().data(),dydoipSetting.unicastPort);
            break;
        }
        case 2:
        {
            QString ipv6Multi = dydoipSetting.muliIpv6.join("");
            bool ckIsIpv6 = checkV6(ipv6Multi);
            if(!ckIsIpv6)
            {
                QMessageBox::information(this,tr("Incorrect IP Address Format"),tr("Your IPv6 address is incorrect."));
                return;
            }
            requestVehicle(ipv6Multi.toLatin1().data(),dydoipSetting.unicastPort);
            break;
        }
        }
    }
    timer.start(500);

}

void DiagnoseWindow::on_le_ReqIp1_editingFinished()
{
    udpWorkAddress[0].clear();
    if(ui->le_ReqIp1->text().isEmpty())
    {
        udpWorkAddress[0].append("0");
    }
    else
    {
        udpWorkAddress[0].append(ui->le_ReqIp1->text());
    }
    dydoipSetting.unicastIp.clear();
    dydoipSetting.unicastIp.append(udpWorkAddress.join("."));
}

void DiagnoseWindow::on_le_ReqIp2_editingFinished()
{
    udpWorkAddress[1].clear();
    if(ui->le_ReqIp2->text().isEmpty())
    {
        udpWorkAddress[1].append("0");
    }
    else
    {
        udpWorkAddress[1].append(ui->le_ReqIp2->text());
    }
    dydoipSetting.unicastIp.clear();
    dydoipSetting.unicastIp.append(udpWorkAddress.join("."));
}

void DiagnoseWindow::on_le_ReqIp3_editingFinished()
{
    udpWorkAddress[2].clear();
    if(ui->le_ReqIp3->text().isEmpty())
    {
        udpWorkAddress[2].append("0");
    }
    else
    {
        udpWorkAddress[2].append(ui->le_ReqIp3->text());
    }
    dydoipSetting.unicastIp.clear();
    dydoipSetting.unicastIp.append(udpWorkAddress.join("."));
}

void DiagnoseWindow::on_le_ReqIp4_editingFinished()
{
    udpWorkAddress[3].clear();
    if(ui->le_ReqIp4->text().isEmpty())
    {
        udpWorkAddress[3].append("0");
    }
    else
    {
        udpWorkAddress[3].append(ui->le_ReqIp4->text());
    }
    dydoipSetting.unicastIp.clear();
    dydoipSetting.unicastIp.append(udpWorkAddress.join("."));
}

void DiagnoseWindow::on_rb_BroadCast_toggled(bool checked)
{
    if(checked)
    {
        //广播
        dydoipSetting.ecuAddrType=0;
        ui->stackedWidget_6->setCurrentIndex(2);
    }

}

void DiagnoseWindow::on_rb_UniCast_toggled(bool checked)
{
    if(checked)
    {
        //单播
        dydoipSetting.ecuAddrType=1;
        if(dydoipSetting.isfindVecIpv4)
        {
            ui->stackedWidget_6->setCurrentIndex(0);
        }
        else
        {
            ui->stackedWidget_7->setCurrentIndex(0);
        }
    }

}

void DiagnoseWindow::on_rb_MultiCast_toggled(bool checked)
{
    if(checked)
    {
        dydoipSetting.ecuAddrType=2;
        if(dydoipSetting.isfindVecIpv4)
        {
            ui->stackedWidget_6->setCurrentIndex(1);
        }
        else
        {
            ui->stackedWidget_7->setCurrentIndex(1);
        }
    }
}

void DiagnoseWindow::on_rb_useVehicleInfo_toggled(bool checked)
{
    if(checked)
    {
        ui->stackedWidget_3->setCurrentIndex(0);
        dydoipSetting.isDirectConnect=false;
    }
}

void DiagnoseWindow::on_rb_DirectTcpConn_toggled(bool checked)
{
    if(checked)
    {
        ui->stackedWidget_3->setCurrentIndex(1);
        dydoipSetting.isDirectConnect=true;
    }
}

void DiagnoseWindow::on_radioButton_15_toggled(bool checked)
{
    if(checked)
    {
        ui->stackedWidget_4->setCurrentIndex(0);
        dydoipSetting.isIpv4=true;
    }
}

void DiagnoseWindow::on_radioButton_16_toggled(bool checked)
{
    if(checked)
    {
        ui->stackedWidget_4->setCurrentIndex(1);
        dydoipSetting.isIpv4=false;
    }
}

void DiagnoseWindow::on_lineEdit_editingFinished()
{
    dydoipSetting.directPort=ui->lineEdit->text().toUInt();
}

void DiagnoseWindow::on_le_Ipv41_editingFinished()
{
    tcpDirectAddressIpv4[0].clear();
    if(ui->le_Ipv41->text().isEmpty())
    {
        tcpDirectAddressIpv4[0].append("0");
    }
    else
    {
        tcpDirectAddressIpv4[0].append(ui->le_Ipv41->text());
    }
    dydoipSetting.directIpv4.clear();
    dydoipSetting.directIpv4.append(tcpDirectAddressIpv4.join("."));
}

void DiagnoseWindow::on_le_Ipv42_editingFinished()
{
    tcpDirectAddressIpv4[1].clear();
    if(ui->le_Ipv42->text().isEmpty())
    {
        tcpDirectAddressIpv4[1].append("0");
    }
    else
    {
        tcpDirectAddressIpv4[1].append(ui->le_Ipv42->text());
    }
    dydoipSetting.directIpv4.clear();
    dydoipSetting.directIpv4.append(tcpDirectAddressIpv4.join("."));
}

void DiagnoseWindow::on_le_Ipv43_editingFinished()
{
    tcpDirectAddressIpv4[2].clear();
    if(ui->le_Ipv43->text().isEmpty())
    {
        tcpDirectAddressIpv4[2].append("0");
    }
    else
    {
        tcpDirectAddressIpv4[2].append(ui->le_Ipv43->text());
    }
    dydoipSetting.directIpv4.clear();
    dydoipSetting.directIpv4.append(tcpDirectAddressIpv4.join("."));
}

void DiagnoseWindow::on_le_Ipv44_editingFinished()
{
    tcpDirectAddressIpv4[3].clear();
    if(ui->le_Ipv44->text().isEmpty())
    {
        tcpDirectAddressIpv4[3].append("0");
    }
    else
    {
        tcpDirectAddressIpv4[3].append(ui->le_Ipv44->text());
    }
    dydoipSetting.directIpv4.clear();
    dydoipSetting.directIpv4.append(tcpDirectAddressIpv4.join("."));
}


void DiagnoseWindow::on_rootSstackWidget_currentChanged(int index)
{
    if(index==0)
    {
        updateVehicleInfo();
    }
}

//更新车辆状态信息
void DiagnoseWindow::on_cb_VehicleInfo_currentIndexChanged(const QString &arg1)
{
    QByteArray vinNum=arg1.toLatin1();
    VehicleInfo vecInfo=activeVehicleInfoMap[vinNum];
    ui->label_Vin->setText(vecInfo.VIN);
    ui->label_Gid->setText(QByteArray(vecInfo.GID).toHex());
    ui->label_Eid->setText(QByteArray(vecInfo.EID).toHex());
    unsigned char* bytes = reinterpret_cast<unsigned char*>(&vecInfo.logicAddress);
    unsigned char temp = bytes[0];
    bytes[0] = bytes[1];
    bytes[1] = temp;
    ui->label_logicAddress->setText(tr("0x")+QString::number(vecInfo.logicAddress,16));
}

void DiagnoseWindow::on_le_Ipv6_editingFinished()
{
    dydoipSetting.directIpv6.clear();
    if(ui->le_Ipv6->text().isEmpty())
    {
        dydoipSetting.directIpv6.append("0");
    }
    else
    {
        dydoipSetting.directIpv6.append(ui->le_Ipv6->text());
    }
}

void DiagnoseWindow::on_le_Port_editingFinished()
{
    if(ui->le_Port->text().isEmpty())
    {
        dydoipSetting.unicastPort=0;
    }
    else
    {
        dydoipSetting.unicastPort=ui->le_Port->text().toUInt();
    }
}

void DiagnoseWindow::on_rb_FindVecIpv4_toggled(bool checked)
{
    if(checked)
    {
        ui->stackedWidget_5->setCurrentIndex(0);
        dydoipSetting.isfindVecIpv4=true;
        ui->rb_BroadCast->setHidden(false);
        if(dydoipSetting.ecuAddrType==0)
        {
            ui->rb_BroadCast->setChecked(true);
            on_rb_BroadCast_toggled(true);
        }
        else if(dydoipSetting.ecuAddrType==1)
        {
            ui->rb_UniCast->setChecked(true);
            on_rb_UniCast_toggled(true);
        }
        else if(dydoipSetting.ecuAddrType==2)
        {
            ui->rb_MultiCast->setChecked(true);
            on_rb_MultiCast_toggled(true);
        }
    }
}

void DiagnoseWindow::on_rb_findVecIpv6_toggled(bool checked)
{
    if(checked)
    {
        ui->stackedWidget_5->setCurrentIndex(1);
        dydoipSetting.isfindVecIpv4=false;
        ui->rb_BroadCast->setHidden(true);
        if(dydoipSetting.ecuAddrType==0)
        {
            ui->rb_UniCast->setChecked(true);
            on_rb_UniCast_toggled(true);
        }
        else if(dydoipSetting.ecuAddrType==1)
        {
            ui->rb_UniCast->setChecked(true);
            on_rb_UniCast_toggled(true);
        }
        else if(dydoipSetting.ecuAddrType==2)
        {
            ui->rb_MultiCast->setChecked(true);
            on_rb_MultiCast_toggled(true);
        }
    }
}

void DiagnoseWindow::on_lineEditSingleCastIpv6_editingFinished()
{
    dydoipSetting.unicastIpv6.clear();
    if(ui->lineEditSingleCastIpv6->text().isEmpty())
    {
        dydoipSetting.unicastIpv6.append("0");
    }
    else
    {
        dydoipSetting.unicastIpv6.append(ui->lineEditSingleCastIpv6->text());
    }
}

void DiagnoseWindow::on_lineEditIpv6MultiCast2_editingFinished()
{
    dydoipSetting.muliIpv6[1].clear();
    dydoipSetting.muliIpv6[1].append(ui->lineEditIpv6MultiCast2->text());
}

void DiagnoseWindow::on_le_ReqIp2_4_editingFinished()
{
    udpWorkAddress_multi[1].clear();
    if(ui->le_ReqIp2_4->text().isEmpty())
    {
        udpWorkAddress_multi[1].append("0");
    }
    else
    {
        udpWorkAddress_multi[1].append(ui->le_ReqIp2_4->text());
    }
    dydoipSetting.multiIp.clear();
    dydoipSetting.multiIp.append(udpWorkAddress_multi.join('.'));
}

void DiagnoseWindow::on_le_ReqIp3_4_editingFinished()
{
    udpWorkAddress_multi[2].clear();
    if(ui->le_ReqIp3_4->text().isEmpty())
    {
        udpWorkAddress_multi[2].append("0");
    }
    else
    {
        udpWorkAddress_multi[2].append(ui->le_ReqIp3_4->text());
    }
    dydoipSetting.multiIp.clear();
    dydoipSetting.multiIp.append(udpWorkAddress_multi.join('.'));
}

void DiagnoseWindow::on_le_ReqIp4_4_editingFinished()
{
    udpWorkAddress_multi[3].clear();
    if(ui->le_ReqIp4_4->text().isEmpty())
    {
        udpWorkAddress_multi[3].append("0");
    }
    else
    {
        udpWorkAddress_multi[3].append(ui->le_ReqIp4_4->text());
    }
    dydoipSetting.multiIp.clear();
    dydoipSetting.multiIp.append(udpWorkAddress_multi.join('.'));
}

void DiagnoseWindow::on_le_ReqIp1_5_editingFinished()
{
    udpWorkAddress_broadcast[0].clear();
    if(ui->le_ReqIp1_5->text().isEmpty())
    {
        udpWorkAddress_broadcast[0].append("0");
    }
    else
    {
        udpWorkAddress_broadcast[0].append(ui->le_ReqIp1_5->text());
    }
    dydoipSetting.broadcastIp.clear();
    dydoipSetting.broadcastIp.append(udpWorkAddress_broadcast.join('.'));
}

void DiagnoseWindow::on_le_ReqIp2_5_editingFinished()
{
    udpWorkAddress_broadcast[1].clear();
    if(ui->le_ReqIp2_5->text().isEmpty())
    {
        udpWorkAddress_broadcast[1].append("0");
    }
    else
    {
        udpWorkAddress_broadcast[1].append(ui->le_ReqIp2_5->text());
    }
    dydoipSetting.broadcastIp.clear();
    dydoipSetting.broadcastIp.append(udpWorkAddress_broadcast.join('.'));
}

void DiagnoseWindow::on_le_ReqIp3_5_editingFinished()
{
    udpWorkAddress_broadcast[2].clear();
    if(ui->le_ReqIp3_5->text().isEmpty())
    {
        udpWorkAddress_broadcast[2].append("0");
    }
    else
    {
        udpWorkAddress_broadcast[2].append(ui->le_ReqIp3_5->text());
    }
    dydoipSetting.broadcastIp.clear();
    dydoipSetting.broadcastIp.append(udpWorkAddress_broadcast.join('.'));
}

void DiagnoseWindow::on_cb_activeType_currentIndexChanged(int index)
{
    dydoipSetting.activeType=index;
}

void DiagnoseWindow::on_cb_multicastip1_currentIndexChanged(const QString &arg1)
{
    udpWorkAddress_multi[0].clear();
    udpWorkAddress_multi[0].append(arg1);
    dydoipSetting.multiIp.clear();
    dydoipSetting.multiIp.append(udpWorkAddress_multi.join('.'));
}

void DiagnoseWindow::on_groupBox_8_toggled(bool arg1)
{
    if(arg1)
    {
        ui->widget_6->setEnabled(true);
        dydoipSetting.enaVecInfo=true;
    }
    else
    {
        ui->widget_6->setEnabled(false);
        dydoipSetting.enaVecInfo=false;
    }
}

void DiagnoseWindow::on_cb_Ipv6Multi_currentIndexChanged(const QString &arg1)
{
    dydoipSetting.muliIpv6[0].clear();
    dydoipSetting.muliIpv6[0].append(arg1);
}

void DiagnoseWindow::on_sourceAddess_editingFinished()
{
    if(ui->sourceAddess->text().isEmpty())
    {
        dydoipSetting.sourceAddress="0";
    }
    else
    {
        dydoipSetting.sourceAddress=ui->sourceAddess->text();
    }
}

void DiagnoseWindow::on_targetAddess_editingFinished()
{
    if(ui->targetAddess->text().isEmpty())
    {
        dydoipSetting.targetAddress="0";
    }
    else
    {
        dydoipSetting.targetAddress=ui->targetAddess->text();
    }
}

void DiagnoseWindow::updateVehicleInfo(tagVehicleInfo info)
{
    if(activeVehicleInfoMap.contains(info.VIN))
        return;
    activeVehicleInfoMap.insert(info.VIN,info);
    ui->cb_VehicleInfo->addItem(info.VIN);
}

void DiagnoseWindow::on_pushButtonLoadCdd_clicked()
{
    const QString settingsfileName = QDir::homePath() + Constants::APP_CONFIG_PATH+Constants::CONFIG_FILENAME;
    QSettings settings{settingsfileName,QSettings::IniFormat};
    auto &&cddPath{settings.value("cddPath","C:/Users/lai/Desktop/UDS study/CDD/").toString()};
    QString fileName = QFileDialog::getOpenFileName(this, QString("Load CDD"), cddPath, "*.cdd");
    if (fileName.isEmpty())
        return;
    QFileInfo cddFileInfo(fileName);
    if(cddFileInfo.exists())
    {
        settings.setValue("cddPath",fileName);
    }
    ui->labelCddFilePath->setText(fileName);
    if(nullptr==m_cddData)
    {
        m_cddData=CddData::instance();
        //connect(m_cddData, &CddData::sigCddIsLoaded, this, &DiagnoseWindow::cddFileIsLoaded);
    }
    m_cddData->parseCddFile(fileName);
    if(m_cddData->getCddIsLoaded())
    {
        ECU_info info = m_cddData->instance()->getEcuInfo();
    }
    else
    {
        sabug<<"m_cddData->getCddIsLoaded():"<<m_cddData->getCddIsLoaded();
    }

}

void DiagnoseWindow::on_pushButtonSave_clicked()
{
    on_applySettings_clicked();
    if(ui->stackedWidget->currentIndex()==2)//Ethernet
    {
        return;
    }

    auto &&curDiagnosticVirtualChannel{ui->busCanChannel->currentText()};
    if(ui->stackedWidget->currentIndex()==1)
    {
        curDiagnosticVirtualChannel=ui->busLinChannel->currentText();
    }

    auto &&realChannel{AppSingleton<DeviceLinkManager>::instance().getRealName(curDiagnosticVirtualChannel).toUtf8()};
    if(realChannel.isEmpty())
    {
        QMessageBox::information(this,tr("Save Failed!"),tr("Get real channel name failed.\nPlease check the connection status of device."));
        return;
    }
    char deviceNameBuffer[100]{0};
    quint8 bufferLen{100};
    auto &&ret{SDev_GetDeviceNameByChn(realChannel.data(),deviceNameBuffer,bufferLen)};
    if(ret!=SUCCESS)
    {
        QMessageBox::information(this,tr("Save Failed!"),tr("Get device name failed.%1").arg(getReturnCodeStr(ret)));
        return;
    }
    ret = SDev_SaveUserConfig(deviceNameBuffer);
    QString text=ret==SUCCESS?"Save config to device success!":"Save config fail!";
    QMessageBox::information(this,"Info",text);
}

void DiagnoseWindow::on_pushButtonRefreshCan_clicked()
{
    auto &&curDiagnosticVirtualChannel{ui->busCanChannel->currentText()};
    if(curDiagnosticVirtualChannel.isEmpty())
    {
        return;
    }
    auto &&realChannel{AppSingleton<DeviceLinkManager>::instance().getRealName(curDiagnosticVirtualChannel).toUtf8()};
    if(realChannel.isEmpty())
    {
        QMessageBox::information(this,tr("Refresh Failed!"),tr("Get real channel name failed.\nPlease check the connection status of device."));
        return;
    }
    c_uint32_t reqId{0};
    c_uint32_t respId {0};
    auto &&ret{SDev_GetDoCanIds(realChannel.data(),&reqId,&respId)};
    if(ret==SUCCESS)
    {
        ui->leTxReqId->setText("0x"+QString::number(reqId,16));
        ui->leRxId->setText("0x"+QString::number(respId,16));
    }
    else
    {
        QMessageBox::information(this,tr("Refresh Failed!"),tr("Get IDs failed.\n%1.").arg(getReturnCodeStr(ret)));
        return;
    }
    c_uint8_t enable{0};
    c_uint8_t dlc {0};
    ret=SDev_GetDoCanCanfdState(realChannel.data(),&enable,&dlc);
    if(ret==SUCCESS)
    {
        ui->CanfdDiagSetting->setChecked(enable);
        if(dlc>0)
        {
            ui->canfdDLC->setCurrentText(QString::number(dlc,10));
        }
    }
    else
    {
        QMessageBox::information(this,tr("Refresh Failed!"),tr("Get CANFD state failed.\n%1.").arg(getReturnCodeStr(ret)));
        return;
    }

    c_uint8_t padding{0};
    ret=SDev_GetDoCanFlowControlPadding(realChannel.data(),&padding,&enable);
    if(ret==SUCCESS)
    {
        ui->ckIsTxFcPadding->setChecked(enable);
        ui->leTxFcPaddingValue->setText("0x"+QString{"%1"}.arg(padding,2,16,QChar{'0'}));
    }
    else
    {
        QMessageBox::information(this,tr("Refresh Failed!"),tr("Get flow control padding data failed.\n%1.").arg(getReturnCodeStr(ret)));
        return;
    }

    c_uint8_t reqExtId{0};
    ret=SDev_GetDoCanReqExtId(realChannel.data(),&reqExtId,&enable);
    if(ret==SUCCESS)
    {
        ui->ckIsTxExtIdIncluded->setChecked(enable);
        ui->leTxExtId->setText("0x"+QString{"%1"}.arg(reqExtId,2,16,QChar{'0'}));
    }
    else
    {
        QMessageBox::information(this,tr("Refresh Failed!"),tr("Get Request Extended ID failed.\n%1.").arg(getReturnCodeStr(ret)));
        return;
    }

    c_uint8_t reqPadding{0};
    ret=SDev_GetDoCanReqPadding(realChannel.data(),&reqPadding,&enable);
    if(ret==SUCCESS)
    {
        ui->ckIsTxFramePadding->setChecked(enable);
        ui->leTxPaddingValue->setText("0x"+QString{"%1"}.arg(reqPadding,2,16,QChar{'0'}));
    }
    else
    {
        QMessageBox::information(this,tr("Refresh Failed!"),tr("Get Transmit Frame padding data failed.\n%1.").arg(getReturnCodeStr(ret)));
        return;
    }

    c_uint8_t respExtId{0};
    ret=SDev_GetDoCanRespExtId(realChannel.data(),&respExtId,&enable);
    if(ret==SUCCESS)
    {
        ui->ckIsRxExtIdIncluded->setChecked(enable);
        ui->leRxExtId->setText("0x"+QString{"%1"}.arg(respExtId,2,16,QChar{'0'}));
    }
    else
    {
        QMessageBox::information(this,tr("Refresh Failed!"),tr("Get Response Extended ID failed.\n%1.").arg(getReturnCodeStr(ret)));
        return;
    }

    c_uint8_t blocksize{0};
    ret=SDev_GetDoCanFlowControlBlockSize(realChannel.data(),&blocksize);
    if(ret==SUCCESS)
    {
        ui->blocSize->setValue(blocksize);
    }
    else
    {
        QMessageBox::information(this,tr("Refresh Failed!"),tr("Get Block Size failed.\n%1.").arg(getReturnCodeStr(ret)));
        return;
    }

    c_uint8_t stmin{0};
    ret=SDev_GetDoCanFlowControlSTmin(realChannel.data(),&stmin);
    if(ret==SUCCESS)
    {
        ui->Stmminvalue->setValue(stmin);
    }
    else
    {
        QMessageBox::information(this,tr("Refresh Failed!"),tr("Get STmin failed.\n%1.").arg(getReturnCodeStr(ret)));
        return;
    }
}

void DiagnoseWindow::on_pushButtonRefreshLin_clicked()
{
    auto &&curDiagnosticVirtualChannel{ui->busLinChannel->currentText()};
    if(curDiagnosticVirtualChannel.isEmpty())
    {
        return;
    }
    auto &&realChannel{AppSingleton<DeviceLinkManager>::instance().getRealName(curDiagnosticVirtualChannel).toUtf8()};
    if(realChannel.isEmpty())
    {
        QMessageBox::information(this,tr("Refresh Failed!"),tr("Get real channel name failed.\nPlease check the connection status of device."));
        return;
    }

    c_uint8_t mode {0};
    auto &&ret{SDev_GetDoLinMode(realChannel.data(),&mode)};
    if(ret==SUCCESS)
    {
        if(1==mode)
        {
            ui->slave->setChecked(true);
        }
        else
        {
            ui->master->setChecked(true);
        }
    }
    else
    {
        QMessageBox::information(this,tr("Refresh Failed!"),tr("Get Mode failed.\n%1.").arg(getReturnCodeStr(ret)));
        return;
    }

    c_uint8_t nadValue{0};
    if(1==mode)
    {
        ret=SDev_GetDoLinSlaveNad(realChannel.data(),&nadValue);
    }
    else
    {
        ret=SDev_GetDoLinMasterNad(realChannel.data(),&nadValue);
    }

    if(ret==SUCCESS)
    {
        ui->nad->setText("0x"+QString{"%1"}.arg(nadValue,2,16,QChar{'0'}));
    }
    else
    {
        QMessageBox::information(this,tr("Refresh Failed!"),tr("Get NAD failed.\ngetReturnCodeStr(ret)%1.").arg(getReturnCodeStr(ret)));
        return;
    }

    c_uint8_t stValue{0};
    ret=SDev_GetDoLinStMin(realChannel.data(),&stValue);
    if(ret==SUCCESS)
    {
        ui->linstmin->setValue(stValue);
    }
    else
    {
        QMessageBox::information(this,tr("Refresh Failed!"),tr("Get STmin failed.\n%1.").arg(getReturnCodeStr(ret)));
        return;
    }

    c_uint8_t enable{0};
    c_uint8_t padding{0};
    ret=SDev_GetDoLinPadding(realChannel.data(),&enable,&padding);
    if(ret==SUCCESS)
    {
        ui->padding2->setChecked(enable);
        ui->padding->setText("0x"+QString{"%1"}.arg(padding,2,16,QChar{'0'}));
    }
    else
    {
        QMessageBox::information(this,tr("Refresh Failed!"),tr("Get Padding failed.\n%1.").arg(getReturnCodeStr(ret)));
        return;
    }
}
