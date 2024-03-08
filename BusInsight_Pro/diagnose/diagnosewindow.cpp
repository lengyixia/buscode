#include "diagnosewindow.h"
#include "ui_diagnosewindow.h"
#include "connobject.h"
#include "wizbus_docan.h"
#include "wizbus_dolin.h"
#include "servicemnu.h"
#include "servicegroupsetting.h"
#include "QDebug"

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

template<typename T>
QWidget* makeServiceWidget(ModelItem* item,QWidget* parent){
    QWidget* wd=new T(item,parent) ;
    return wd;
}

DiagnoseWindow::DiagnoseWindow(const QString &titile, int canm, int linm, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DiagnoseWindow),canNum(canm),linNum(linm)
{
    ui->setupUi(this);
    setWindowTitle(titile);
    ui->stackedWidget_2->hide();
    for(int i=0;i<canNum;i++){
        ui->busChannel->addItem(QString("CAN-%1").arg(i+1));
    }
      ui->udsServiceManageTreeView->setColumnWidth(0,280);
      //init
      ui->udsServiceManageTreeView->header()->setDefaultAlignment(Qt::AlignCenter);
      ui->udsServiceManageTreeView->header()->setHidden(true);
      ui->udsServiceManageTreeView->expandAll();

      model = new ServiceGroupModel(this);

      ui->udsServiceManageTreeView->setModel(model);
      ui->udsServiceManageTreeView->setAnimated(true);
      ui->udsServiceManageTreeView->header()->setVisible(true);
      ui->udsServiceManageTreeView->expandAll();
      ui->udsServiceManageTreeView->setContextMenuPolicy(Qt::CustomContextMenu);
      ui->udsServiceManageTreeView->setColumnWidth(0, 200);
      ui->udsServiceManageTreeView->setColumnWidth(1, 50);
      ui->udsServiceManageTreeView->setSelectionMode(QAbstractItemView::ExtendedSelection);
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

int DiagnoseWindow::sendDiagnoseCmd(const QByteArray &cmd, bool needResponse)
{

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
}


void DiagnoseWindow::on_pushButton_3_clicked()
{
    ui->stackedWidget_2->setVisible(!ui->stackedWidget_2->isVisible());
}


void DiagnoseWindow::on_applySettings_clicked()
{
  ConnObject &connObj =  AppSingleton<ConnObject>::instance();
    switch(ui->protocalBox->currentIndex())
  {
  case 0:
    {
       QByteArray name=connObj.getRealName(ui->busChannel->currentText()).toLatin1();
       if(name.isEmpty())
            return;
       wbEnableDoCanByChn(name.data(),ui->DocanEnable->isChecked());
       if(!ui->DocanEnable->isChecked())
           return;
       wbEnableDoCanCanfd(name.data(),ui->CanfdDiagSetting->isChecked(),ui->canfdDLC->currentText().toInt());
       wbSetDoCanIds(name.data(),ui->leTxReqId->text().toInt(nullptr,16),ui->leRxId->text().toInt(nullptr,16));
       wbSetDoCanReqExtId(name.data(),ui->ckIsTxExtIdIncluded->isChecked(),ui->leTxExtId->text().toInt(nullptr,16));
       wbSetDoCanReqPaddingData(name.data(),ui->ckIsTxFramePadding->isChecked(),ui->leTxPaddingValue->text().toInt(nullptr,16));
       wbSetDoCanRespExtId(name.data(),ui->ckIsRxExtIdIncluded->isChecked(),ui->leRxExtId->text().toInt(nullptr,16));
       wbSetDoCanFlowControlPaddingData(name.data(),ui->ckIsTxFcPadding->isChecked(),ui->leTxFcPaddingValue->text().toInt(nullptr,16));
       wbSetDoCanFlowControlSTmin(name.data(),ui->leTxFcStMin->text().toInt());
       wbSetDoCanFlowControlBlockSize(name.data(),ui->leTxFcBlockSize->text().toInt());
    }
  break;
      case 1:
    {
        QByteArray name=connObj.getRealName(ui->busChannel->currentText()).toLatin1();
        if(name.isEmpty())
            return;
        wbEnableDoLin(name.data(),ui->DocanEnable->isChecked());
        if(!ui->DocanEnable->isChecked())
            return;
        wbSetDoLinMode(name.data(),ui->slave->isChecked());
        wbSetDoLinPadding(name.data(),ui->padding2->isChecked(),ui->padding->text().toInt(nullptr,16));
        wbSetDoLinStMin(name.data(),ui->stmin->text().toInt(nullptr,16));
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
        auto serviceGroupSet=new ServiceGroupSetting(ui->infoDisWidget);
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
        });
    }
    break;
    case ModelItem::NewGroup:
    break;
    case ModelItem::ServiceItem:
        {
        QWidget* widget=nullptr;
        switch(item->serviceId)
        {
        case 0x10:
            widget=makeServiceWidget<Service_DiagSessionCtrl>(item,ui->infoDisWidget);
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
        ui->infoDisWidget->setDisplayWidget(widget);
        widget->show();
        }

        break;
    }
}

