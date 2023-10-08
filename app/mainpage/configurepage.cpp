#include "configurepage.h"
#include "ui_configurepage.h"
#include <QDebug>
#include <QButtonGroup>
#include "interfacepage.h"
#include "databasepage.h"

ConfigurePage::ConfigurePage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ConfigurePage)
{
    ui->setupUi(this);

    //初始化按钮组
    m_topBtnGroup = new QButtonGroup(this);
    m_topBtnGroup->addButton(ui->interfaceBtn,0);
    m_topBtnGroup->addButton(ui->databaseBtn,1);
    m_topBtnGroup->addButton(ui->hardwareBtn,2);
    connect(m_topBtnGroup,QOverload<int>::of(&QButtonGroup::buttonClicked),this,&ConfigurePage::onTopBtnsClicked);

    //初始化子页面
    InterfacePage *interfacepage = new InterfacePage;
    DatabasePage *databasepage = new DatabasePage;

    ui->stackedWidget->insertWidget(0,interfacepage);
    ui->stackedWidget->insertWidget(1,databasepage);

    ui->stackedWidget->setCurrentIndex(0);
}

ConfigurePage::~ConfigurePage()
{
    delete ui;
}

void ConfigurePage::onTopBtnsClicked(int idx)
{
    ui->stackedWidget->setCurrentIndex(idx);
}

void ConfigurePage::on_treeWidget_itemClicked(QTreeWidgetItem *item, int column)
{
    if(!item->parent() || column!=0) return;
    QString curText = item->text(0);
    int parentIndex = ui->treeWidget->indexOfTopLevelItem(item->parent());
    ui->stackedWidget_2->setCurrentIndex(parentIndex+1);
    if(parentIndex==0)
        ui->canChnNameLabel->setText(curText + "：");
    else if(parentIndex==1)
        ui->linChnNameLabel->setText(curText + "：");
    else if(parentIndex==2)
        ui->flexrayChnNameLabel->setText(curText + "：");
    else if(parentIndex==3)
        ui->ethernetChnNameLabel->setText(curText + "：");
}

