#include "interfacepage.h"
#include "ui_interfacepage.h"
#include <QDebug>
#include "projectobject.h"
#include "appsingleton.h"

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

//窗口显示时调用，将控制各个接口数量的combox的当前值，设置为当前项目的数量
//如果上一次修改了设置但点击了取消，再次打开会还原设置
void InterfacePage::showEvent(QShowEvent *)
{
    ProjectObject &proObj = AppSingleton<ProjectObject>::instance();
    int canNum = proObj.getChannelNum(Channel::CanChannel);
    int linNum = proObj.getChannelNum(Channel::LinChannel);
    int fxrNum = proObj.getChannelNum(Channel::FxrChannel);
    int ethNum = proObj.getChannelNum(Channel::EthChannel);
    ui->canNumCmb->setCurrentText(QString::number(canNum));
    ui->linNumCmb->setCurrentText(QString::number(linNum));
    ui->fxrNumCmb->setCurrentText(QString::number(fxrNum));
    ui->ethNumCmb->setCurrentText(QString::number(ethNum));
}

//初始化项目接口可选择的数量
//除了flexray，其他协议类型的接口数量都为2的倍速
void InterfacePage::initBusNumGroupBox()
{
    /// @date: 2024.07.19 change by mahg
    /// @brief:修改CAN通道算法
//    for(int i =0;i<=ProjectObject::m_canMaxNum;i+=2)
//    {
//        ui->canNumCmb->addItem(QString::number(i));
//    }
//    for(int i =0;i<=ProjectObject::m_linMaxNum;i+=2)
//    {
//        ui->linNumCmb->addItem(QString::number(i));
//    }
//    for(int i =0;i<=ProjectObject::m_fxrMaxNum;i++)
//    {
//        ui->fxrNumCmb->addItem(QString::number(i));
//    }
//    for(int i =0;i<=ProjectObject::m_ethMaxNum;i++)
//    {
//        ui->ethNumCmb->addItem(QString::number(i));
//    }
    for(auto i:ProjectObject::CanNumList)
        ui->canNumCmb->addItem(QString::number(i),i);
    for(auto i:ProjectObject::LinNumList)
        ui->linNumCmb->addItem(QString::number(i),i);
    for(auto i:ProjectObject::FrNumList)
        ui->fxrNumCmb->addItem(QString::number(i),i);
    for(auto i:ProjectObject::EthNumList)
        ui->ethNumCmb->addItem(QString::number(i),i);
}

//点击确定按钮执行的槽函数
//将项目的接口数量改为用户新设置的数量
void InterfacePage::on_ok_clicked()
{
    int canNum = ui->canNumCmb->currentData().toInt();
    int linNum = ui->linNumCmb->currentData().toInt();
    int fxrNum = ui->fxrNumCmb->currentData().toInt();
    int ethNum = ui->ethNumCmb->currentData().toInt();
    AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::CanChannel,canNum);
    AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::LinChannel,linNum);
    AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::FxrChannel,fxrNum);
    AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::EthChannel,ethNum);
    close();
}

void InterfacePage::on_cancel_clicked()
{
    close();
}
