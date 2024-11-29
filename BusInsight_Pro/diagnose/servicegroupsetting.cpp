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
    delete ui;
}

void ServiceGroupSetting::on_pbLaunchGroupServices_clicked()
{
//    if(thread)
//        return;
    if(groupItem->child.isEmpty())
        return;
    if(mWndow->getIsDignosing())
    {
        QMessageBox::warning(this,tr("Warning"),"It is already one service is running!");
        return;
    }
    if(groupItem->state)
    {
        qDebug() << "RUNNING";
        groupItem->state=RUNNING;
        emit onRunInThread(groupItem);
        ui->pbLaunchGroupServices->setText("Stop Task");
    }
    else
    {
        qDebug() << "STOPPED";
        groupItem->state=STOPPED;
        ui->pbLaunchGroupServices->setText("Launch Task");
    }

//    thread=QThread::create(&ServiceGroupSetting::runServiceGroup,this);
//    connect(thread,&QThread::finished,this,[&](){
//       thread->deleteLater();
//        thread=nullptr;
//    });
//    thread->start();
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
    qDebug()<<"flushBtnStatus";
    qDebug()<<groupItem->state;
    if(groupItem->state)
    {
        ui->pbLaunchGroupServices->setText("Launch Task");
    }
    else
    {
        ui->pbLaunchGroupServices->setText("Stop Task");
    }
}

