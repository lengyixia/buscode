#include "mappingpage.h"
#include "ui_mappingpage.h"
#include "projectobject.h"
#include "mappingloadrow.h"
#include "devicelinkmanager.h"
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

void MappingPage::resetMapping(const QVariantMap &saveMap)
{
    bool flag = true;
    for(auto &mapRow : m_mappingLoadRowList)
    {
        auto [vName,rName] = mapRow->getRowData();
        if(!rName.isEmpty())
        {
            mapRow->unbind();
        }
        if(saveMap.contains(vName))
        {
            flag = mapRow->bind(saveMap[vName].toString(),false) && flag;
        }
    }

    if(!flag)
    {
        AppMessageBox::warning(this,tr("Bind Error"),tr("Some ports failed to bind."));
    }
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

//void MappingPage::on_Ok_clicked()
//{
//    DeviceLinkManager &obj = AppSingleton<DeviceLinkManager>::instance();
//    obj.unbindAllChannel();
//    bool flag = true;
//    for(int i =0;i<m_mappingLoadRowList.size();++i)
//    {
//        auto [vName,rName] = m_mappingLoadRowList[i]->getRowData();
//        if(rName.isEmpty()) continue;
//        flag = obj.bindChannel(vName,rName) && flag;
//    }
//    emit obj.bindChnChanged();
//    close();

//    if(!flag)
//    {
//        QString name = isChinese ? "绑定错误" : "Bind Error";
//        QString info = isChinese ? "绑定时出现错误。" : "An error occurred while binding hardware.";
//        AppMessageBox::critical(this,name,info);
//    }
//}

void MappingPage::on_autoBtn_clicked()
{
    QList<Channel> unusedList = AppSingleton<DeviceLinkManager>::instance().getUnusedChnList();
    if(unusedList.isEmpty())
    {
        AppMessageBox::information(this,tr("Tip"),tr("No idle ports detected."));
        return;
    }

    QList<Channel> canList;
    QList<Channel> linList;
    QList<Channel> fxrList;
    for(auto &chn : unusedList)
    {
        if(chn.type==Channel::CanChannel) canList.push_back(chn);
        else if(chn.type==Channel::LinChannel) linList.push_back(chn);
        else if(chn.type==Channel::FxrChannel) fxrList.push_back(chn);
    }
    int canIdx = 0;
    int linIdx = 0;
    int fxrIdx = 0;

    bool flag = true;
    for(auto &mapRow : m_mappingLoadRowList)
    {
        auto [vName,rName] = mapRow->getRowData();
        if(!rName.isEmpty()) continue;

        Channel::ChannelType type = Channel::getTypeByStr(vName);
        if(type==Channel::CanChannel)
        {
            if(canIdx>=canList.size()) continue;
            flag = mapRow->bind(canList[canIdx++].name,false) && flag;
        }
        else if(type==Channel::LinChannel)
        {
            if(linIdx>=linList.size()) continue;
            flag = mapRow->bind(linList[linIdx++].name,false) && flag;
        }
        else if(type==Channel::FxrChannel)
        {
            if(fxrIdx>=fxrList.size()) continue;
            flag = mapRow->bind(fxrList[fxrIdx++].name,false) && flag;
        }
    }

    if(!flag)
    {
        AppMessageBox::warning(this,tr("Bind Error"),tr("Some ports failed to bind."));
    }
}

void MappingPage::on_closeBtn_clicked()
{
    close();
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
