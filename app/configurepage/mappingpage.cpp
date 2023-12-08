#include "mappingpage.h"
#include "ui_mappingpage.h"
#include "projectobject.h"
#include "mappingloadrow.h"
#include "connobject.h"
#include "appmessagebox.h"
#include <QSet>

extern bool isChinese;
MappingPage::MappingPage(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::MappingPage)
{
    ui->setupUi(this);
    setWindowFlags((windowFlags() | Qt::Drawer) & ~Qt::WindowContextHelpButtonHint);

    ProjectObject &obj = AppSingleton<ProjectObject>::instance();
    connect(&obj,&ProjectObject::canNumChange,this,&MappingPage::onCanNumChange);
    connect(&obj,&ProjectObject::linNumChange,this,&MappingPage::onLinNumChange);
    connect(&obj,&ProjectObject::fxrNumChange,this,&MappingPage::onFxrNumChange);
    connect(&obj,&ProjectObject::ethNumChange,this,&MappingPage::onEthNumChange);

    //初始化数量
    onCanNumChange(obj.getChannelNum(Channel::CanChannel));
    onLinNumChange(obj.getChannelNum(Channel::LinChannel));
    onFxrNumChange(obj.getChannelNum(Channel::FxrChannel));
    onEthNumChange(obj.getChannelNum(Channel::EthChannel));

}

MappingPage::~MappingPage()
{
    delete ui;
}

void MappingPage::onCanNumChange(int num)
{
    setControlRowNum(Channel::CanChannel,ui->canLayout,"CAN",num);
}

void MappingPage::onLinNumChange(int num)
{
    setControlRowNum(Channel::LinChannel,ui->linLayout,"LIN",num);
}

void MappingPage::onFxrNumChange(int num)
{
    setControlRowNum(Channel::FxrChannel,ui->flexrayLayout,"FlexRay",num);
}

void MappingPage::onEthNumChange(int num)
{
    setControlRowNum(Channel::EthChannel,ui->ethernetLayout,"Ethernet",num);
}

void MappingPage::on_Ok_clicked()
{
    ConnObject &obj = AppSingleton<ConnObject>::instance();
    QList<QPair<QString,QString>> pairList;
    for(int i =0;i<m_mappingLoadRowList.size();++i)
    {
        pairList.append(m_mappingLoadRowList[i]->getRowData());
    }
    bool flag = obj.bindChannels(pairList);
    close();

    if(!flag)
    {
        QString name = isChinese ? "绑定错误" : "Bind Error";
        QString info = isChinese ? "绑定时出现错误。" : "An error occurred while binding hardware.";
        AppMessageBox::critical(this,name,info);
    }
}

void MappingPage::on_Cancel_clicked()
{
    close();
}

void MappingPage::showEvent(QShowEvent *)
{
    QMap<QString,QString> m = AppSingleton<ConnObject>::instance().getRToVMap();
    MappingLoadRow::m_curUsedRname.clear();
    for(auto it = m.cbegin();it!=m.cend();++it)
    {
        MappingLoadRow::m_curUsedRname.insert(it.key());
    }
}

void MappingPage::setControlRowNum(Channel::ChannelType type, QVBoxLayout *layout, const QString &prefix,int num)
{
    int count = layout->count();
    if(num == count) return;
    if(num > count)
    {
        for(int i=count;i<num;++i)
        {
            const QString chnName = QString("%1-%2").arg(prefix).arg(i+1);
            MappingLoadRow *m = new MappingLoadRow(Channel(type,chnName),this);
            layout->addWidget(m);
            m_mappingLoadRowList.append(m);
        }
    }
    else
    {
        while( (count = layout->count()) != num )
        {
            QLayoutItem *item = layout->itemAt(count-1);
            layout->removeItem(item);

            MappingLoadRow *m = static_cast<MappingLoadRow*>(item->widget());
            m_mappingLoadRowList.removeOne(m);
            delete m;
        }
    }
}
