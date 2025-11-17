#include "instanceproperties.h"
#include "ui_instanceproperties.h"
#include "etharxmlserviceinfo.h"
#include "appsingleton.h"
#include <QTimer>

InstanceProperties::InstanceProperties(const QString &fileNm, const QString &instanceNm, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::InstanceProperties)
    , m_instanceNm(instanceNm)
    , m_fileNm(fileNm)
{
    ui->setupUi(this);
    QTimer::singleShot(100, [=]() {
        ui->tableWidget->setColumnWidth(0, ui->tableWidget->width() / 2);
        ui->tableWidget->setColumnWidth(1, ui->tableWidget->width() / 2);
    });
    Qt::WindowFlags flags = windowFlags();
    flags &= ~Qt::WindowContextHelpButtonHint;
    setWindowFlags(flags);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    configInstancePropertiesInfo();
}

void InstanceProperties::configInstancePropertiesInfo()
{
    if(m_instanceNm.isEmpty() || m_fileNm.isEmpty()) return;
    auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(m_fileNm, m_instanceNm);
    auto instanceType = AppSingleton<ArxmlServiceInfo>::instance().getInstanceType(m_fileNm, m_instanceNm);
    if(instanceType == UNKNOW_INSTANCE) return;
    std::uint16_t serviceId = 0;
    std::uint16_t instanceId = 0;
    std::uint16_t majorVersion = 0;
    std::uint32_t minorVersion = 0;
    std::uint16_t ttl = 0;
    std::string interfaceip;
    std::string multiplyIp;
    if(instanceType == PROVIDED_INSTANCE)
    {
        auto instance = AppSingleton<ArxmlServiceInfo>::instance().getProvidedInstanceByPIName(m_fileNm, m_instanceNm);
        serviceId = interface->serviceInterfaceId;
        instanceId = instance->serviceInstanceId;
        majorVersion = interface->interfaceMajorversion;
        minorVersion = interface->interfaceMinorVersion;
        ttl = instance->sd->endpoint->ttl;
        interfaceip = instance->unicastEndpoint->address;
        multiplyIp = instance->sd->endpoint->address;
    }
    else if(instanceType == REQUIRED_INSTANCE)
    {
        auto instance = AppSingleton<ArxmlServiceInfo>::instance().getRequiredInstanceByRIName(m_fileNm, m_instanceNm);
        serviceId = interface->serviceInterfaceId;
        instanceId = instance->requiredServiceInstanceId;
        majorVersion = interface->interfaceMajorversion;
        minorVersion = interface->interfaceMinorVersion;
        ttl = instance->sd->endpoint->ttl;
        interfaceip = instance->unicastEndpoint->address;
        multiplyIp = instance->sd->endpoint->address;
    }
    ui->tableWidget->setRowCount(8);
    QTableWidgetItem *nameItem1 = new QTableWidgetItem("Instance Name");
    QTableWidgetItem *nameItem2 = new QTableWidgetItem(m_instanceNm);
    ui->tableWidget->setItem(0, 0, nameItem1);
    ui->tableWidget->setItem(0, 1, nameItem2);
    QTableWidgetItem *serviceIdItem1 = new QTableWidgetItem("Service Id");
    QTableWidgetItem *serviceIdItem2 = new QTableWidgetItem(QString::number(serviceId, 16));
    ui->tableWidget->setItem(1, 0, serviceIdItem1);
    ui->tableWidget->setItem(1, 1, serviceIdItem2);
    QTableWidgetItem *instanceIditem1 = new QTableWidgetItem("Instance Id");
    QTableWidgetItem *instanceIditem2 = new QTableWidgetItem(QString::number(instanceId, 16));
    ui->tableWidget->setItem(2, 0, instanceIditem1);
    ui->tableWidget->setItem(2, 1, instanceIditem2);
    QTableWidgetItem *majorVersionitem1 = new QTableWidgetItem("Major Version");
    QTableWidgetItem *majorVersionitem2 = new QTableWidgetItem(QString::number(majorVersion));
    ui->tableWidget->setItem(3, 0, majorVersionitem1);
    ui->tableWidget->setItem(3, 1, majorVersionitem2);
    QTableWidgetItem *minorVersionitem1 = new QTableWidgetItem("Minor Version");
    QTableWidgetItem *minorVersionitem2 = new QTableWidgetItem(QString::number(minorVersion));
    ui->tableWidget->setItem(4, 0, minorVersionitem1);
    ui->tableWidget->setItem(4, 1, minorVersionitem2);
    QTableWidgetItem *ttlitem1 = new QTableWidgetItem("TTL");
    QTableWidgetItem *ttlitem2 = new QTableWidgetItem(QString::number(ttl));
    ui->tableWidget->setItem(5, 0, ttlitem1);
    ui->tableWidget->setItem(5, 1, ttlitem2);
    QTableWidgetItem *unicastIpitem1 = new QTableWidgetItem("Unicast Ip");
    QTableWidgetItem *unicastIpitem2 = new QTableWidgetItem(interfaceip.data());
    ui->tableWidget->setItem(6, 0, unicastIpitem1);
    ui->tableWidget->setItem(6, 1, unicastIpitem2);
    QTableWidgetItem *multiplyIpItem1 = new QTableWidgetItem("Multiply Ip");
    QTableWidgetItem *multiplyIpItem2 = new QTableWidgetItem(multiplyIp.data());
    ui->tableWidget->setItem(7, 0, multiplyIpItem1);
    ui->tableWidget->setItem(7, 1, multiplyIpItem2);
}

InstanceProperties::~InstanceProperties()
{
    delete ui;
}
