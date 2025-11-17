#include "fieldproperties.h"
#include "ui_fieldproperties.h"

#include <QTimer>
#include "appsingleton.h"
#include "etharxmlserviceinfo.h"

FieldProperties::FieldProperties(const QString &fileNm, const QString &fieldName, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::FieldProperties)
    , m_fileName(fileNm)
    , m_fieldName(fieldName)
{
    ui->setupUi(this);
    setWindowTitle(tr("Field Properties Dialog"));
    QTimer::singleShot(100, [=]() {
        ui->tableWidget->setColumnWidth(0, ui->tableWidget->width() / 2);
        ui->tableWidget->setColumnWidth(1, ui->tableWidget->width() / 2);
    });
    ui->tableWidget->setRowCount(4);
    Qt::WindowFlags flags = windowFlags();
    flags &= ~Qt::WindowContextHelpButtonHint;
    setWindowFlags(flags);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    configFieldPropertiesInfo();
}

FieldProperties::~FieldProperties()
{
    delete ui;
}

void FieldProperties::configFieldPropertiesInfo()
{
    auto fieldInfo = AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoByName(m_fileName, m_fieldName);
    if(fieldInfo == nullptr) return;
    auto status = fieldInfo->hasGetSetNotifier;
    quint16 gettingId = -1;
    quint16 settingId = -1;
    quint16 notifierId = -1;
    if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasGetting(status))
    {
        gettingId = fieldInfo->getting->methodId;
    }
    if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasSetting(status))
    {
        settingId = fieldInfo->setting->methodId;
    }
    if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasNotifier(status))
    {
        notifierId = fieldInfo->notifier->eventId;
    }
    auto fieldName1 = new QTableWidgetItem("Name");
    auto fieldName2 = new QTableWidgetItem(m_fieldName);
    ui->tableWidget->setItem(0, 0, fieldName1);
    ui->tableWidget->setItem(0, 1, fieldName2);
    auto gettingId1 = new QTableWidgetItem("Getting Id");
    ui->tableWidget->setItem(1, 0, gettingId1);
    if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasGetting(status))
    {
        auto gettingId2 = new QTableWidgetItem(QString::number(gettingId, 16));
        ui->tableWidget->setItem(1, 1, gettingId2);
    }
    else
    {
        auto gettingId2 = new QTableWidgetItem("NULL");
        ui->tableWidget->setItem(1, 1, gettingId2);
    }
    auto settingId1 = new QTableWidgetItem("Setting Id");
    ui->tableWidget->setItem(2, 0, settingId1);
    if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasSetting(status))
    {
        auto settingId2 = new QTableWidgetItem(QString::number(settingId, 16));
        ui->tableWidget->setItem(2, 1, settingId2);
    }
    else
    {
        auto settingId2 = new QTableWidgetItem("NULL");
        ui->tableWidget->setItem(2, 1, settingId2);
    }
    auto notifierId1 = new QTableWidgetItem("Notifier Id");
    ui->tableWidget->setItem(3, 0, notifierId1);
    if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasNotifier(status))
    {
        auto notifierId2 = new QTableWidgetItem(QString::number(notifierId, 16));
        ui->tableWidget->setItem(3, 1, notifierId2);
    }
    else
    {
        auto notifierId2 = new QTableWidgetItem("NULL");
        ui->tableWidget->setItem(3, 1, notifierId2);
    }
}
