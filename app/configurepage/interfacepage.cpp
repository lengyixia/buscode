#include "interfacepage.h"
#include "ui_interfacepage.h"
#include <QDebug>
#include "projectobject.h"

InterfacePage::InterfacePage(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::InterfacePage)
{
    ui->setupUi(this);
    setWindowFlags((windowFlags() | Qt::Drawer) & ~Qt::WindowContextHelpButtonHint);

    initBusNumGroupBox();
}

InterfacePage::~InterfacePage()
{
    delete ui;
}

void InterfacePage::showEvent(QShowEvent *)
{
    ProjectObject &proObj = AppSingleton<ProjectObject>::instance();
    int canNum = proObj.getChannelNum(Channel::CanChannel);
    int linNum = proObj.getChannelNum(Channel::LinChannel);
    int fxrNum = proObj.getChannelNum(Channel::FxrChannel);
    int ethNum = proObj.getChannelNum(Channel::EthChannel);
    ui->canNumCmb->setCurrentIndex(canNum);
    ui->linNumCmb->setCurrentIndex(linNum);
    ui->fxrNumCmb->setCurrentIndex(fxrNum);
    ui->ethNumCmb->setCurrentIndex(ethNum);
}

void InterfacePage::initBusNumGroupBox()
{
    //设置各个总线的最大数量
    for(int i =0;i<=m_canMaxNum;++i)
    {
        ui->canNumCmb->addItem(QString::number(i));
    }
    for(int i =0;i<=m_linMaxNum;++i)
    {
        ui->linNumCmb->addItem(QString::number(i));
    }
    for(int i =0;i<=m_fxrMaxNum;++i)
    {
        ui->fxrNumCmb->addItem(QString::number(i));
    }
    for(int i =0;i<=m_ethMaxNum;++i)
    {
        ui->ethNumCmb->addItem(QString::number(i));
    }
}

void InterfacePage::on_buttonBox_accepted()
{
    int canNum = ui->canNumCmb->currentIndex();
    int linNum = ui->linNumCmb->currentIndex();
    int fxrNum = ui->fxrNumCmb->currentIndex();
    int ethNum = ui->ethNumCmb->currentIndex();
    AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::CanChannel,canNum);
    AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::LinChannel,linNum);
    AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::FxrChannel,fxrNum);
    AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::EthChannel,ethNum);
    close();
}

void InterfacePage::on_buttonBox_rejected()
{
    close();
}
