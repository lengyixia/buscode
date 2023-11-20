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

void InterfacePage::setChannelNum(Channel::ChannelType type, int num)
{
    if(type == Channel::CanChannel)
    {
        ui->canNumCmb->setCurrentIndex(num);
    }
}

void InterfacePage::onCanCmbIdxChange(int idx)
{
    //导致需要删除界面的提示后面再加
    qDebug() << __func__ << "," << idx;
    AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::CanChannel,idx);
}

void InterfacePage::onLinCmbIdxChange(int idx)
{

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

    //连接数量切换的信号
    connect(ui->canNumCmb,QOverload<int>::of(&QComboBox::currentIndexChanged),this,&InterfacePage::onCanCmbIdxChange);
    connect(ui->linNumCmb,QOverload<int>::of(&QComboBox::currentIndexChanged),this,&InterfacePage::onLinCmbIdxChange);

    /// @date: 2023.09.28 change by whm
    /// @brief:需要修改
    /// 设置数量的调用时机应该在最后，最好在mainwindow构造的最后一行
    //设置各个总线数量的默认值
//    const int canNum = 2;
//    const int linNum = 2;
//    ui->canNumCmb->setCurrentIndex(canNum);
//    ui->linNumCmb->setCurrentIndex(linNum);
}
