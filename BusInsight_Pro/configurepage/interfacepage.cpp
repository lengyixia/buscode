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

//窗口显示时调用，将控制各个接口数量的combox的当前值，设置为当前项目的数量
//为了确保上一次修改了设置但点击了取消，再次打开会还原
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

//初始化各个协议可设置的数量值
void InterfacePage::initBusNumGroupBox()
{
    for(int i =0;i<=ProjectObject::m_canMaxNum;i+=2)
    {
        ui->canNumCmb->addItem(QString::number(i));
    }
    for(int i =0;i<=ProjectObject::m_linMaxNum;i+=2)
    {
        ui->linNumCmb->addItem(QString::number(i));
    }
    for(int i =0;i<=ProjectObject::m_fxrMaxNum;i++)
    {
        ui->fxrNumCmb->addItem(QString::number(i));
    }
    for(int i =0;i<=ProjectObject::m_ethMaxNum;i+=2)
    {
        ui->ethNumCmb->addItem(QString::number(i));
    }
}

//根据当前combobox的值来设置各个协议接口的数量
void InterfacePage::on_ok_clicked()
{
    int canNum = ui->canNumCmb->currentText().toInt();
    int linNum = ui->linNumCmb->currentText().toInt();
    int fxrNum = ui->fxrNumCmb->currentText().toInt();
    int ethNum = ui->ethNumCmb->currentText().toInt();
    AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::CanChannel,canNum);
    AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::LinChannel,linNum);
    AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::FxrChannel,fxrNum);
    AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::EthChannel,ethNum);
    close();
}

//取消设置，不保存并关闭窗口
void InterfacePage::on_cancel_clicked()
{
    close();
}
