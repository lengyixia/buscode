#include "servicegroupsetting.h"
#include "ui_servicegroupsetting.h"
#include <QMessageBox>

#include "checkdiagnosisnamecollision.h"
#include "lasaLog.h"


ServiceGroupSetting::ServiceGroupSetting(ModelItem *GroupItem, DiagnoseWindow *window, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ServiceGroupSetting),mWndow(window),groupItem(GroupItem)
{
    ui->setupUi(this);

    ui->leGroupServiceName->setText(GroupItem->Name);
    ui->leGroupServicesDelay->setText(GroupItem->userDefineData);
    ui->spMaxSendRequestTimes->setValue(groupItem->m_maxSendRequestTime);
    flushBtnStatus();
}

ServiceGroupSetting::~ServiceGroupSetting()
{
    disconnect();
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
        emit onRunInThread(groupItem);
        ui->pbLaunchGroupServices->setText("Stop Task");
    }
    else
    {
        emit onStopService();
        ui->pbLaunchGroupServices->setText("Launch Task");
    }
}


void ServiceGroupSetting::on_leGroupServiceName_editingFinished()
{
    QString text=ui->leGroupServiceName->text().trimmed();
    if(text.isEmpty())
        return;
    if(lastEditName==text)
        return;
    lastEditName=text;
    if(groupItem->Name!=text&&CheckDiagnosisNameCollision::isDiagnoseTaskNameConflict(text))
    {
        QMessageBox::warning(this,tr("Task Group Naming Conflict"),
                             tr("There is a conflict with the diagnostic group name setting. Please reset it."));
        ui->leGroupServiceName->blockSignals(true);
        ui->leGroupServiceName->setText(groupItem->Name);
        ui->leGroupServiceName->blockSignals(false);
        return;
    }
    CheckDiagnosisNameCollision::changeServiceGroupName(groupItem->Name,text);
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


void ServiceGroupSetting::on_spMaxSendRequestTime_valueChanged(int arg1)
{
    groupItem->m_maxSendRequestTime=arg1;
    qDebug()<<"arg1"<<arg1;
}
