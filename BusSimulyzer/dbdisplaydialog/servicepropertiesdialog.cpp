#include "servicepropertiesdialog.h"
#include "ui_servicepropertiesdialog.h"
#include <QStandardItemModel>
#include <QHeaderView>
#include <QTimer>
#include "etharxmlserviceinfo.h"
#include "appsingleton.h"
#include "etharxmlparser.h"

ServicePropertiesDialog::ServicePropertiesDialog(const QString &fileNm, const QString &serviceName, QWidget *parent)
    : QDialog(parent),
      ui(new Ui::ServicePropertiesDialog),
      m_ServiceName(serviceName),
      m_fileName(fileNm)

{
    ui->setupUi(this);
    p_Model = new QStandardItemModel(this);
//    QHeaderView *header = new QHeaderView(Qt::Horizontal, this);
//    header->setDefaultAlignment(Qt::AlignLeft);
    p_Model->setHorizontalHeaderLabels(QStringList() << "Name" << "Value");
    ui->treeView->setModel(p_Model);
    QTimer::singleShot(100, [=]() {
        ui->treeView->setColumnWidth(0, ui->treeView->width() / 2);
    });
    Qt::WindowFlags flags = this->windowFlags();
    flags &= ~Qt::WindowContextHelpButtonHint;
    this->setWindowFlags(flags);
    ui->treeView->header()->setStretchLastSection(true);
    updateServicePropertiesDialogUI();
    setWindowTitle(m_ServiceName + " Properties");
}

ServicePropertiesDialog::~ServicePropertiesDialog()
{
    delete ui;
}

void ServicePropertiesDialog::updateServicePropertiesDialogUI()
{
    if(!m_ServiceName.isEmpty())
    {
        auto interfaceInfo = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceInformationByIName(m_fileName, m_ServiceName);
        if(interfaceInfo != nullptr)
        {
            QStandardItem *item1 = new QStandardItem("Id");
            QStandardItem *item2 = new QStandardItem(QString::number(interfaceInfo->serviceInterfaceId));
            p_Model->appendRow({item1, item2});
            item1 = new QStandardItem("Name");
            item2 = new QStandardItem(interfaceInfo->shortName.data());
            p_Model->appendRow({item1, item2});
            QStandardItem *fieldItem = new QStandardItem("Field");
            p_Model->appendRow(fieldItem);
            std::vector<std::shared_ptr<FieldInfo>> fields = *(interfaceInfo->field.get());
            for(auto field : fields)
            {
                QStandardItem *fieldNameItem = new QStandardItem(field->shortName.data());
                fieldItem->appendRow(fieldNameItem);
                uint8_t state = field->hasGetSetNotifier;
                if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasGetting(state))
                {
                    QStandardItem *getterItem1 = new QStandardItem("Getting");
                    QStandardItem *getterItem2 = new QStandardItem(QString::number(field->getting->methodId));
                    fieldNameItem->appendRow({getterItem1, getterItem2});
                }
                if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasSetting(state))
                {
                    QStandardItem *setterItem1 = new QStandardItem("Setting");
                    QStandardItem *setterItem2 = new QStandardItem(QString::number(field->setting->methodId));
                    fieldNameItem->appendRow({setterItem1, setterItem2});
                }
                if(AppSingleton<ArxmlServiceInfo>::instance().isFieldHasNotifier(state))
                {
                    QStandardItem *notifierItem1 = new QStandardItem("Notifier");
                    QStandardItem *notifierItem2 = new QStandardItem(QString::number(field->notifier->eventId));
                    fieldNameItem->appendRow({notifierItem1, notifierItem2});
                }
            }
            QStandardItem *methodItem = new QStandardItem("Method");
            p_Model->appendRow(methodItem);
            std::vector<std::shared_ptr<MethodInfo>>* methods = interfaceInfo->method.get();
            for(auto method : *methods)
            {
                QStandardItem *methodNameItem = new QStandardItem(method->shortName.data());
                QStandardItem *methodIdItem = new QStandardItem(QString::number(method->methodId));
                methodItem->appendRow({methodNameItem, methodIdItem});
            }
            item1 = new QStandardItem("EventGroup");
            p_Model->appendRow(item1);
            std::vector<std::shared_ptr<EventGroup>>* eventGroups = interfaceInfo->eventGroup.get();
            for(auto event : *eventGroups)
            {
                QStandardItem *eventGroupNameItem = new QStandardItem(event->shortName.data());
                QStandardItem *eventGroupIdItem = new QStandardItem(QString::number(event->eventGroupId));
                item1->appendRow({eventGroupNameItem, eventGroupIdItem});
                std::vector<std::shared_ptr<Notifier>> *notifiers = event->notifier.get();
                for(auto notifier : *notifiers)
                {
                    QStandardItem *notifierNameItem = new QStandardItem(notifier->shortName.data());
                    QStandardItem *notifierIdItem = new QStandardItem(QString::number(notifier->eventId));
                    eventGroupNameItem->appendRow({notifierNameItem, notifierIdItem});
                }
            }
            auto rsvList = AppSingleton<ArxmlServiceInfo>::instance().getRsvcByIName(m_fileName, m_ServiceName);
            QStandardItem *requireItem = nullptr;
            QStandardItem *provideItem = nullptr;
            if(rsvList.size() != 0)
            {
                requireItem = new QStandardItem("requiredServiceInstance");
            }
            for(auto rsv : rsvList)
            {
                item1 = new QStandardItem(rsv->shortName.data());
                item2 = new QStandardItem(QString::number(rsv->requiredServiceInstanceId, 16));
                requireItem->appendRow({item1, item2});
            }
            auto psvList = AppSingleton<ArxmlServiceInfo>::instance().getPsvcByIName(m_fileName, m_ServiceName);
            if(psvList.size() != 0)
            {
                provideItem = new QStandardItem("providedServiceInstance");
            }
            for(auto psv : psvList)
            {
                item1 = new QStandardItem(psv->shortName.data());
                item2 = new QStandardItem(QString::number(psv->serviceInstanceId, 16));
                provideItem->appendRow({item1, item2});
            }
        }

    }
}

int ServicePropertiesDialog::exec()
{
    return QDialog::exec();
}
