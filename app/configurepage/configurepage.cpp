#include "configurepage.h"
#include "ui_configurepage.h"
#include <QDebug>
#include <QButtonGroup>
#include "interfacepage.h"
#include "databasepage.h"
#include "mappingpage.h"
#include "projectobject.h"
#include "connobject.h"

ConfigurePage::ConfigurePage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ConfigurePage)
{
    ui->setupUi(this);

    //初始化按钮组
    m_topBtnGroup = new QButtonGroup(this);
    m_topBtnGroup->addButton(ui->interfaceBtn,0);
    m_topBtnGroup->addButton(ui->mappingBtn,1);
    m_topBtnGroup->addButton(ui->databaseBtn,2);
    m_topBtnGroup->addButton(ui->hardwareBtn,3);
    connect(m_topBtnGroup,QOverload<int>::of(&QButtonGroup::buttonClicked),this,&ConfigurePage::onTopBtnsClicked);

    //初始化子页面
    InterfacePage *interfacepage = new InterfacePage;
    MappingPage *mappingpage = new MappingPage;
    DatabasePage *databasepage = new DatabasePage;

    ui->stackedWidget->insertWidget(0,interfacepage);
    ui->stackedWidget->insertWidget(1,mappingpage);
    ui->stackedWidget->insertWidget(2,databasepage);

    ui->stackedWidget->setCurrentIndex(0);

    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::canNumChange,this,&ConfigurePage::canNumchange);
}

ConfigurePage::~ConfigurePage()
{
    delete ui;
}

void ConfigurePage::canNumchange(int nums)
{
    cannums = nums;
    ConnObject &conobject= AppSingleton<ConnObject>::instance();
    int i_num=0;
    for (int i= 0;i<cannums;i++)
    {
        if(!conobject.getRealName(QString("CAN-%1").arg(i_num+1)).isEmpty())
        {
            conobject.m_devConnected = true;
            return;
        }
        else
        {
            continue;
        }
    }
}

void ConfigurePage::onTopBtnsClicked(int idx)
{
    ui->stackedWidget->setCurrentIndex(idx);

    if (idx == 3)
    {
        if (m_devConfig == nullptr)
        {

            m_devConfig = new DeviceConfig(this,cannums);
            m_devConfig->setModal(false);
            ProjectObject &obj = AppSingleton<ProjectObject>::instance();
            connect(&obj,&ProjectObject::canNumChange,m_devConfig,&DeviceConfig::onUpdatecanChnList);
            m_devConfig->initAndShow();
        }
        else
        {
            m_devConfig->initAndShow();
        }

    }
}

//void ConfigurePage::on_treeWidget_itemClicked(QTreeWidgetItem *item, int column)
//{
//    if(!item->parent() || column!=0) return;
//    QString curText = item->text(0);
//    int parentIndex = ui->treeWidget->indexOfTopLevelItem(item->parent());
//    ui->stackedWidget_2->setCurrentIndex(parentIndex+1);
//    if(parentIndex==0)
//        ui->canChnNameLabel->setText(curText + "：");
//    else if(parentIndex==1)
//        ui->linChnNameLabel->setText(curText + "：");
//    else if(parentIndex==2)
//        ui->flexrayChnNameLabel->setText(curText + "：");
//    else if(parentIndex==3)
//        ui->ethernetChnNameLabel->setText(curText + "：");
//}

