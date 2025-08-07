#include "ethernetconfigurationwidget.h"
#include "ui_ethernetconfigurationwidget.h"

#include "ethernetservicemodel.h"
#include "fieldmodel.h"
#include "fielddelegate.h"
#include "hierarchicalheaderview.h"
#include "ethernetperiodicmessage.h"
#include "projectobject.h"
#include "ethernetmsgdisplaydialog.h"
#include "arxmlserviceinfo.h"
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
            m->removeInstanceByArxml(FileName, instanceName);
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
