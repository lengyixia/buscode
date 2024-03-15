#include "servicegroupsetting.h"
#include "ui_servicegroupsetting.h"


ServiceGroupSetting::ServiceGroupSetting(ModelItem *GroupItem, DiagnoseWindow *window, QWidget *parent)
    : QWidget(parent),groupItem(GroupItem),mWndow(window)
    , ui(new Ui::ServiceGroupSetting)
{
    ui->setupUi(this);

    ui->leGroupServiceName->setText(GroupItem->Name);
    ui->leGroupServicesDelay->setText(GroupItem->userDefineData);
}

ServiceGroupSetting::~ServiceGroupSetting()
{
    delete ui;
}

void ServiceGroupSetting::on_pbLaunchGroupServices_clicked()
{
    if(thread)
        return;
    if(groupItem->child.isEmpty())
        return;
    thread=QThread::create(&ServiceGroupSetting::runServiceGroup,this);
    connect(thread,&QThread::finished,this,[&](){
       thread->deleteLater();
        thread=nullptr;
    });
    thread->start();
}

void ServiceGroupSetting::runServiceGroup()
{
    foreach(auto item,groupItem->child)
    {

        if(!mWndow->sendDiagnoseCmd(item))
            break;
        QThread::msleep(groupItem->userDefineData.toInt());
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

