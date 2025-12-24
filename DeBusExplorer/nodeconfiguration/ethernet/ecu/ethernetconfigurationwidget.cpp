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

void EthernetConfigurationWidget::disableAll()
{
    for (int i = 0; i < m_periodicMessages.size(); ++i)
    {
        QString arxmlfilePath{m_periodicMessages[i]->getFileName()};
        QString instanceName{m_periodicMessages[i]->getInstanceName()};
        removeInstanceByArxml(arxmlfilePath, instanceName);
    }
}

void EthernetConfigurationWidget::initMsgView()
{
    HierarchicalHeaderView *hv = new HierarchicalHeaderView(Qt::Horizontal, ui->msgTableView);
    hv->setHighlightSections(true);
    hv->setSectionsClickable(true);
    ui->msgTableView->setHorizontalHeader(hv);
    m_msgmodel = new EthernetServiceModel(m_periodicMessages, this);
    ui->msgTableView->setModel(m_msgmodel);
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
}

void EthernetConfigurationWidget::on_msgTableView_clicked(const QModelIndex &index)
{
    if(!index.isValid()) return;
    QString instanceNm = m_msgmodel->getInstanceName(index);
    if(instanceNm.isEmpty()) return;
    QString fileName = m_msgmodel->getFileName(index);
    if(fileName.isEmpty()) return;
    m_PtModel->removeAllData();
    m_PtModel->updateUi();
    ui->ptTreeView->expandAll();
}

bool EthernetConfigurationWidget::configInstanceByArxml(const QString &fileName, const QString &instanceName)
{
    /// @date: 2025.12.08 change by wtf
    /// @brief: panel绑定ARXML元素时不再更改示例在网络中的角色，如果示例未曾添加就根据数据库定义进行配置
    auto someipManager{SomeIpManager::Instance()};
    auto &arxmlInfo{AppSingleton<ArxmlServiceInfo>::instance()};
    /// @date: 2025.04.30 change by wtf
    /// @brief: realInstanceType用于指示当前运行环境下，instance实际的角色，如果返回值为unknow，
    /// 就代表没有添加过按照数据库的role对instance进行添加
    int ret{0};
    auto isInstanceExisting{someipManager->isInstanceExisting(fileName, instanceName)};
    if (isInstanceExisting)
    {
        auto roleInNetwork{someipManager->getInstanceRole(fileName, instanceName)};
        if(roleInNetwork == Server)
            ret = someipManager->addOfferService(winId(), fileName, instanceName);
        else
        {
            EventGroupInfoForSuscript script;
            ret = someipManager->addRequiredService(winId(), fileName, instanceName, script);
        }
    }
    else
    {
        ret = someipManager->configInstanceArxmlDefault(winId(), fileName, instanceName);
    }

    return ret;
}

void EthernetConfigurationWidget::removeInstanceByArxml(const QString &fileName, const QString &instanceName)
{
    /// @date: 2025.04.30 change by wtf
    /// @brief: 首先获取配置的intance实际运行的角色，去决定调用rmRequired还是rmOffer
    auto someipManager{SomeIpManager::Instance()};
    auto &arxmlInfo{AppSingleton<ArxmlServiceInfo>::instance()};
    auto interface{arxmlInfo.getInterfaceByInsName(fileName, instanceName)};
    auto roleInArxml{arxmlInfo.getInstanceType(fileName, instanceName)};
    if (roleInArxml == UNKNOW_INSTANCE || !interface)
        return;
    auto roleInNetwork {someipManager->getInstanceRole(fileName, instanceName)};
    if (roleInNetwork == Server)
    {
        someipManager->removeOfferService(WindowId(), interface->serviceInterfaceId);
    }
    else if(roleInNetwork == Client)
    {
        someipManager->removeRequiredService(WindowId(), interface->serviceInterfaceId);
    }
}
