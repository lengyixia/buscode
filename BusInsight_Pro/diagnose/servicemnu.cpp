#include "servicemnu.h"
#include "ui_servicemnu.h"
#include "checkdiagnosisnamecollision.h"
#include "lasaLog.h"
#include <QDebug>
#include <QMouseEvent>

ServiceMnu::ServiceMnu(const QString &groupName, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ServiceMnu)
    , m_groupName(groupName)
{
    ui->setupUi(this);
}

ServiceMnu::~ServiceMnu()
{
    delete ui;
}

void ServiceMnu::on_udsStdMenuListWidget_itemDoubleClicked(QListWidgetItem *item)
{
    QString text=item->text();
    text.remove(0,1);
    QStringList list=text.split("-",QString::SkipEmptyParts);

    if(list.size()<2)
        return;
    QString serviceName=list[1].trimmed();
    // 获取诊断组的名称
    if(m_groupName.isEmpty())
    {
        sabug<<"on_udsStdMenuListWidget_itemDoubleClicked [m_groupName.isEmpty()]";
        return;
    }
    // 通过静态类获取当前诊断组对于该服务的index递增到多少了
    QString nextServiceName;
    bool snConflict=false;
    do
    {
        CheckDiagnosisNameCollision::getServiceNextDefaultName(m_groupName,serviceName,nextServiceName);
        snConflict=CheckDiagnosisNameCollision::isServiceNameConflict(m_groupName,nextServiceName);
    }
    while(snConflict);
    CheckDiagnosisNameCollision::addService(m_groupName,nextServiceName);
    emit newSevcieAdd(list.at(0).trimmed().toInt(nullptr,16),nextServiceName);
}



