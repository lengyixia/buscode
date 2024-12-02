#include "servicegroupsetting.h"
#include "ui_servicegroupsetting.h"
#include <QMessageBox>


ServiceGroupSetting::ServiceGroupSetting(ModelItem *GroupItem, DiagnoseWindow *window, QWidget *parent)
    : QWidget(parent),groupItem(GroupItem)
    , ui(new Ui::ServiceGroupSetting),mWndow(window)
{
    ui->setupUi(this);

    ui->leGroupServiceName->setText(GroupItem->Name);
    ui->leGroupServicesDelay->setText(GroupItem->userDefineData);
    flushBtnStatus();
}

ServiceGroupSetting::~ServiceGroupSetting()
{
    this->disconnect(SIGNAL(DiagnoseWindow::flushGrpSerice()));
    this->disconnect(SIGNAL(ServiceGroupSetting::onRunInThread(ModelItem*)()));
    delete ui;
}

void ServiceGroupSetting::on_pbLaunchGroupServices_clicked()
{
    if(groupItem->child.isEmpty())
        return;
    if(mWndow->getIsDignosing()&&mWndow->getCurrRunItem()!=groupItem)
    {
        QMessageBox::warning(this,tr("Warning"),"It is already one service is running!");
        return;
    }
    if(groupItem->state)
    {
        groupItem->state=RUNNING;
        emit onRunInThread(groupItem);
        ui->pbLaunchGroupServices->setText("Stop Task");
    }
    else
    {
        groupItem->state=STOPPED;
        emit onStopService();
        ui->pbLaunchGroupServices->setText("Launch Task");
    }
}


void ServiceGroupSetting::on_leGroupServiceName_editingFinished()
{
    QString text=ui->leGroupServiceName->text().trimmed();
    if(text.isEmpty())
        return;
    groupItem->Name=text;
}


void ServiceGroupSetting::on_leGroupServicesDelay_editingFinished()
{
   QString text=ui->leGroupServicesDelay->text().trimmed();
   bool ok;
   text.toInt(&ok,10);
   if(!ok)
       return;
   groupItem->userDefineData=text.toLatin1();
}

void ServiceGroupSetting::flushBtnStatus()
{
    if(groupItem->state)
    {
        ui->pbLaunchGroupServices->setText("Launch Task");
    }
    else
    {
        ui->pbLaunchGroupServices->setText("Stop Task");
    }
}

