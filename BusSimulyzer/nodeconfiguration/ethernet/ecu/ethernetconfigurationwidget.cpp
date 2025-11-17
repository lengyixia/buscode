#include "ethernetconfigurationwidget.h"
#include "ui_ethernetconfigurationwidget.h"

#include <QMessageBox>

#include "ethernetservicemodel.h"
#include "fieldmodel.h"
#include "fielddelegate.h"
#include "hierarchicalheaderview.h"
#include "ethernetperiodicmessage.h"
#include "projectobject.h"
#include "ethernetmsgdisplaydialog.h"
#include "etharxmlserviceinfo.h"
#include "someipmanager.h"
#include "ethernetservicedelegate.h"


EthernetConfigurationWidget::EthernetConfigurationWidget(QList<EthernetPeriodicMessage*> &periodicMessages, QWidget *parent)
    : QWidget(parent)
    , m_periodicMessages(periodicMessages)
    , ui(new Ui::EthernetConfigurationWidget)
{
    ui->setupUi(this);
    initMsgView();
    initPtView();
}

EthernetConfigurationWidget::~EthernetConfigurationWidget()
{
    delete ui;
}

bool EthernetConfigurationWidget::addMessage(const QString &FileName, const QString &instanceName)
{
    m_msgmodel->addNewRow(m_periodicMessages.size());
    if(!m_periodicMessages.last()->configInstanceByArxml(FileName, instanceName))
    {
        m_msgmodel->removeRow(m_msgmodel->rowCount()-1);
        return false;
    }
    configInstanceByArxml(FileName,instanceName);
    return true;
}

void EthernetConfigurationWidget::delMessage(const QString &FileName, const QString &instanceName)
{
    for (int i = 0; i < m_periodicMessages.size(); ++i)
    {
        if (m_periodicMessages[i]->getFileName() == FileName && m_periodicMessages[i]->getInstanceName() == instanceName)
        {
            EthernetPeriodicMessage *m = m_periodicMessages[i];
            removeInstanceByArxml(FileName, instanceName);
            m_periodicMessages.removeAt(i);
            delete m;
            m_msgmodel->refresh();
            break;
        }
    }
}

void EthernetConfigurationWidget::initMsgView()
{
    HierarchicalHeaderView *hv = new HierarchicalHeaderView(Qt::Horizontal, ui->msgTableView);
    hv->setHighlightSections(true);
    hv->setSectionsClickable(true);
    ui->msgTableView->setHorizontalHeader(hv);

    ui->msgTableView->setEditTriggers(QAbstractItemView::DoubleClicked);
    m_msgmodel = new EthernetServiceModel(m_periodicMessages, this);
    ui->msgTableView->setModel(m_msgmodel);
    m_msgdelegate=new EthernetServiceDelegate(m_periodicMessages,this);
    ui->msgTableView->setItemDelegate(m_msgdelegate);
    //设置列宽
    ui->msgTableView->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    ui->msgTableView->verticalHeader()->setDefaultSectionSize(24);
    ui->msgTableView->verticalHeader()->setMinimumWidth(24);

    ui->msgTableView->horizontalHeader()->setStretchLastSection(true);

    QVector<int> msgTableWidths = {
        111,70,70,70,70,120,120,70,70,70,70
    };

    const int num = static_cast<int>(EthernetServiceColumn::WorkMode);
    for(int i =0;i<num;++i)
    {
        if(i<msgTableWidths.size())
        {
            ui->msgTableView->setColumnWidth(i,msgTableWidths[i]);
        }
        else
        {
            ui->msgTableView->setColumnWidth(i,29);
        }
    }

}

void EthernetConfigurationWidget::initPtView()
{
    m_PtModel = new FieldModel(ui->ptTreeView, this);
    ui->ptTreeView->setModel(m_PtModel);
    m_PtDelegate = new FieldDelegate(this);
    ui->ptTreeView->setItemDelegate(m_PtDelegate);
}

void EthernetConfigurationWidget::setSericeFromDb()
{
}

void EthernetConfigurationWidget::on_msgTableView_clicked(const QModelIndex &index)
{
    if(!index.isValid()) return;
    QString instanceNm = m_msgmodel->getInstanceName(index);
    if(instanceNm.isEmpty()) return;
    QString fileName = m_msgmodel->getFileName(index);
    if(fileName.isEmpty()) return;
    m_PtModel->removeAllData();
    m_PtModel->makePanelSomeIpMessgaeItem(fileName, instanceNm);
    m_PtModel->updateUi();
    ui->ptTreeView->expandAll();
}

bool EthernetConfigurationWidget::configInstanceByArxml(const QString &fileName, const QString &instanceName)
{
    auto instanceType = AppSingleton<ArxmlServiceInfo>::instance().getInstanceType(fileName, instanceName);
    std::shared_ptr<ProvidedServiceInstaceInfo> providedService = nullptr;
    std::shared_ptr<RequiredServiceInstaceInfo> requiredService = nullptr;
    if(instanceType == PROVIDED_INSTANCE)
    {
        providedService = AppSingleton<ArxmlServiceInfo>::instance().getProvidedInstanceByPIName(fileName, instanceName);
    }
    else if(instanceType == REQUIRED_INSTANCE)
    {
        requiredService = AppSingleton<ArxmlServiceInfo>::instance().getRequiredInstanceByRIName(fileName, instanceName);
    }
    else
        return false;
    auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName, instanceName);
    if(interface == nullptr)
        return false;
    if(providedService == nullptr && requiredService == nullptr)
        return false;
    auto someIpManager = SomeIpManager::Instance();
    /// @date: 2025.04.30 change by wtf
    /// @brief: realInstanceType用于指示当前运行环境下，instance实际的角色，如果返回值为unknow，
    /// 就代表没有添加过按照数据库的role对instance进行添加
    auto realInstanceType = someIpManager->getInstanceRole(fileName, instanceName);
    bool ret=false;
    if(realInstanceType == UnKnown)
    {
        if(instanceType == PROVIDED_INSTANCE)
        {
            ret=someIpManager->configInstance(WindowId(), fileName, providedService, Client, AllGroup, 0);
        }
        else if(instanceType == REQUIRED_INSTANCE)
        {
            ret=someIpManager->configInstance(WindowId(), fileName, requiredService, Server, AllGroup, 0);
        }
    }
    else if(realInstanceType == Server)
    {
        if(instanceType == PROVIDED_INSTANCE)
        {
            ret=someIpManager->configInstance(WindowId(), fileName, providedService, Server, AllGroup, 0);
        }
        else if(instanceType == REQUIRED_INSTANCE)
        {
            ret=someIpManager->configInstance(WindowId(), fileName, requiredService, Server, AllGroup, 0);
        }
    }
    else if(realInstanceType == Client)
    {
        if(instanceType == PROVIDED_INSTANCE)
        {
            ret=someIpManager->configInstance(WindowId(), fileName, providedService, Client, AllGroup, 0);
        }
        else if(instanceType == REQUIRED_INSTANCE)
        {
            ret=someIpManager->configInstance(WindowId(), fileName, requiredService, Client, AllGroup, 0);
        }
    }
    return ret;
}

void EthernetConfigurationWidget::removeInstanceByArxml(const QString &fileName, const QString &instanceName)
{
    /// @date: 2025.04.30 change by wtf
    /// @brief: 首先获取配置的intance实际运行的角色，去决定调用rmRequired还是rmOffer
    auto interface = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(fileName, instanceName);
    auto instanceRole = AppSingleton<ArxmlServiceInfo>::instance().getInstanceType(fileName, instanceName);
    if(instanceRole == UNKNOW_INSTANCE) return;
    if(interface == nullptr) return;
    auto someIpManager = SomeIpManager::Instance();
    auto realInstanceRole = someIpManager->getInstanceRole(fileName, instanceName);
    if(realInstanceRole == UnKnown)
    {
        if(instanceRole == REQUIRED_INSTANCE)
        {
            someIpManager->rmOfferService(WindowId(), interface->serviceInterfaceId);
        }
        else
        {
            someIpManager->rmRequiredService(WindowId(), interface->serviceInterfaceId);
        }
    }
    else if(realInstanceRole == Server)
    {
        someIpManager->rmOfferService(WindowId(), interface->serviceInterfaceId);
    }
    else if(realInstanceRole == Client)
    {
        someIpManager->rmRequiredService(WindowId(), interface->serviceInterfaceId);
    }
}


bool EthernetConfigurationWidget::switchToClient(const QString &fileName, const QString &instanceName)
{

    bool ret=SomeIpManager::Instance()->switchInstanceTClient(WindowId(),fileName,instanceName,EventGroupMode::AllGroup);
    if(!ret)
    {
        QMessageBox::warning(nullptr,tr("Warning"),tr("Instance Config Error"));
        return false;
    }
    return true;
}

bool EthernetConfigurationWidget::switchToServer(const QString &fileName, const QString &instanceName)
{
    bool ret=SomeIpManager::Instance()->switchInstanceToServer(WindowId(),fileName,instanceName);
    if(!ret)
    {
        QMessageBox::warning(nullptr,tr("Warning"),tr("Instance Config Error"));
        return false;
    }
    return true;
}
