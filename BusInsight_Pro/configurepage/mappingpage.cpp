#include "mappingpage.h"
#include "ui_mappingpage.h"
#include "projectobject.h"
#include "mappingloadrow.h"
#include "devicelinkmanager.h"
#include "appmessagebox.h"
#include <QSet>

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

    ui->canNumCmb->blockSignals(true);
    ui->linNumCmb->blockSignals(true);
    ui->fxrNumCmb->blockSignals(true);
    ui->ethNumCmb->blockSignals(true);

    for(auto i:ProjectObject::CanNumList)
        ui->canNumCmb->addItem(QString::number(i),i);
    for(auto i:ProjectObject::LinNumList)
        ui->linNumCmb->addItem(QString::number(i),i);
    for(auto i:ProjectObject::FrNumList)
        ui->fxrNumCmb->addItem(QString::number(i),i);
    for(auto i:ProjectObject::EthNumList)
        ui->ethNumCmb->addItem(QString::number(i),i);

    ui->canNumCmb->blockSignals(false);
    ui->linNumCmb->blockSignals(false);
    ui->fxrNumCmb->blockSignals(false);
    ui->ethNumCmb->blockSignals(false);

    //初始化数量
    ui->canNumCmb->setCurrentText(QString::number(obj.getChannelNum(Channel::CanChannel)));
    ui->linNumCmb->setCurrentText(QString::number(obj.getChannelNum(Channel::LinChannel)));
    ui->fxrNumCmb->setCurrentText(QString::number(obj.getChannelNum(Channel::FxrChannel)));
    ui->ethNumCmb->setCurrentText(QString::number(obj.getChannelNum(Channel::EthChannel)));
}

MappingPage::~MappingPage()
{
    delete ui;
}

//加载新项目时会调用该函数
//根据项目文件存储的映射信息，重新设置映射
void MappingPage::resetMapping(const QMap<QString,QString> &vrMap)
{
    for(auto &mapRow : m_mappingLoadRowList)
    {
        QString vName = mapRow->getVName();
        mapRow->setRName(vrMap.value(vName,QString()));
    }
    bindAll();
}

void MappingPage::setBindChannelWhenOpen(Channel::ChannelType tp,const QStringList& list)
{

    int index=0;
    for(auto &mapRow : m_mappingLoadRowList)
    {
        QString vName = mapRow->getVName();
        QString rName = mapRow->getRName();
        if(!rName.isEmpty()) continue;

        Channel::ChannelType type = Channel::getTypeByStr(vName);
        if(type!=tp)
            continue;

        if(index>=list.size()) break;
        mapRow->setRName(list[index++]);
    }
}

void MappingPage::autoBind()
{
    DeviceLinkManager &dlManager = AppSingleton<DeviceLinkManager>::instance();
    QMap<QString,QString> connMap = dlManager.getDevConnMap();

    bool flag = true;
    for(auto &mapRow : m_mappingLoadRowList)
    {
        QString vName = mapRow->getVName();
        QString rName = mapRow->getRName();
        if(rName.isEmpty())
        {
            if(connMap.contains(vName))
            {
                dlManager.unbindChannel(vName);
            }
        }
        else
        {
            if(rName != connMap[vName])
            {
                dlManager.unbindChannel(vName);
                flag = dlManager.bindChannel(vName,rName) && flag;
            }
        }
    }
}

//为了确保上一次修改了设置但点击了取消，再次打开会还原
// 根据ProjectObject获取不同协议类型通道数量
// 根据DeviceLinkManager获取vname与rname映射Map
void MappingPage::showEvent(QShowEvent *)
{
    int canNum = AppSingleton<ProjectObject>::instance().getChannelNum(Channel::CanChannel);
    int linNum = AppSingleton<ProjectObject>::instance().getChannelNum(Channel::LinChannel);
    int flexrayNum = AppSingleton<ProjectObject>::instance().getChannelNum(Channel::FxrChannel);
    int ethNum = AppSingleton<ProjectObject>::instance().getChannelNum(Channel::EthChannel);

    ui->canNumCmb->setCurrentText(QString::number(canNum));
    ui->linNumCmb->setCurrentText(QString::number(linNum));
    ui->fxrNumCmb->setCurrentText(QString::number(flexrayNum));
    ui->ethNumCmb->setCurrentText(QString::number(ethNum));

    QMap<QString,QString> connMap = AppSingleton<DeviceLinkManager>::instance().getDevConnMap();
    for(auto &mapRow : m_mappingLoadRowList)
    {
        QString vName = mapRow->getVName();
        mapRow->setRName(connMap.value(vName,""));
    }
}

//当项目重新设置可用的CAN接口时会调用的槽函数
//界面会重新设置加载CAN映射控件的行数
void MappingPage::onCanNumChange(int num)
{
    ui->canNumCmb->blockSignals(true);
    ui->canNumCmb->setCurrentText(QString::number(num));
    setControlRowNum(Channel::CanChannel,ui->canLayout,"CAN",num);
    ui->canNumCmb->blockSignals(false);
}

//当项目重新设置可用的LIN接口时会调用的槽函数
//界面会重新设置加载LIN映射控件的行数
void MappingPage::onLinNumChange(int num)
{
    ui->linNumCmb->blockSignals(true);
    ui->linNumCmb->setCurrentText(QString::number(num));
    setControlRowNum(Channel::LinChannel,ui->linLayout,"LIN",num);
    ui->linNumCmb->blockSignals(false);
}

//当项目重新设置可用的FlexRay接口时会调用的槽函数
//界面会重新设置加载FlexRay映射控件的行数
void MappingPage::onFxrNumChange(int num)
{
    ui->fxrNumCmb->blockSignals(true);
    ui->fxrNumCmb->setCurrentText(QString::number(num));
    setControlRowNum(Channel::FxrChannel,ui->flexrayLayout,"FlexRay",num);
    ui->fxrNumCmb->blockSignals(false);
}

//当项目重新设置可用的Ethernet接口时会调用的槽函数
//界面会重新设置加载Ethernet映射控件的行数
void MappingPage::onEthNumChange(int num)
{
    ui->ethNumCmb->blockSignals(true);
    ui->ethNumCmb->setCurrentText(QString::number(num));
    setControlRowNum(Channel::EthChannel,ui->ethernetLayout,"Ethernet",num);
    ui->ethNumCmb->blockSignals(false);
}

//找到没有被绑定的真实端口，并根据协议类型，填写到真实端口为空的控件上
void MappingPage::on_autoBtn_clicked()
{
    bool hasPortBeenBind=false;
    for(auto & item:m_mappingLoadRowList)
        if(item->hasBeenBind())
        {
            hasPortBeenBind = true;
            break;
        }
    if(hasPortBeenBind)
    {
        ButtonNames list;
        list<<qMakePair(QString("Yes"),ButtonValue::Yes)<<qMakePair(QString("No"),ButtonValue::No);
        auto bt=AppMessageBox::question(this,tr("rebind?"),tr("Some channels have been mapped.would you like to remap?"),list);
        if(bt==ButtonValue::No)
            return;
    }
    QList<Channel> unusedList = AppSingleton<DeviceLinkManager>::instance().getUnusedChnList();
    if(unusedList.isEmpty())
    {
        /// @date: 2024.06.24 change by MAHG
        /// @brief: 没端口需要绑定时不提示
//        AppMessageBox::information(this,tr("Tip"),tr("No idle ports detected."));
        return;
    }

    QList<Channel> canList;
    QList<Channel> linList;
    QList<Channel> fxrList;
    QList<Channel> ethList;
    for(auto &chn : unusedList)
    {
        if(chn.type==Channel::CanChannel) canList.push_back(chn);
        else if(chn.type==Channel::LinChannel) linList.push_back(chn);
        else if(chn.type==Channel::FxrChannel) fxrList.push_back(chn);
        else if(chn.type==Channel::EthChannel) ethList.push_back(chn);
    }
    int canIdx = 0;
    int linIdx = 0;
    int fxrIdx = 0;
    int ethIdx = 0;

    for(auto &mapRow : m_mappingLoadRowList)
    {
        QString vName = mapRow->getVName();
        QString rName = mapRow->getRName();
        if(!rName.isEmpty()) continue;

        Channel::ChannelType type = Channel::getTypeByStr(vName);
        if(type==Channel::CanChannel)
        {
            if(canIdx>=canList.size()) continue;
            mapRow->setRName(canList[canIdx++].name);
        }
        else if(type==Channel::LinChannel)
        {
            if(linIdx>=linList.size()) continue;
            mapRow->setRName(linList[linIdx++].name);
        }
        else if(type==Channel::FxrChannel)
        {
            if(fxrIdx>=fxrList.size()) continue;
            mapRow->setRName(fxrList[fxrIdx++].name);
        }
        else if(type==Channel::EthChannel)
        {
            if(ethIdx>=ethList.size()) continue;
            mapRow->setRName(ethList[ethIdx++].name);
        }
    }
}

//根据界面上的设置对端口的绑定重新设置
void MappingPage::on_okBtn_clicked()
{
    bool flag = true;
    QPair<QString,QString> errorPair;
    QMap<QString,QString> rvMap;
    for(auto &mapRow : m_mappingLoadRowList)
    {
        QString vName = mapRow->getVName();
        QString rName = mapRow->getRName();
        if(rName.isEmpty())
        {
            continue;
        }
        if(rvMap.contains(rName))
        {
            flag = false;
            errorPair = qMakePair(rvMap[rName],vName);
            break;
        }
        rvMap.insert(rName,vName);
    }

    if(!flag)
    {
        AppMessageBox::information(this,tr("Bind Error"),tr("%1 and %2 are bound to the same channel.").arg(errorPair.first,errorPair.second));
        return;
    }

    AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::CanChannel, ui->canNumCmb->currentText().toUInt());
    AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::LinChannel, ui->linNumCmb->currentText().toUInt());
    AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::FxrChannel, ui->fxrNumCmb->currentText().toUInt());
    AppSingleton<ProjectObject>::instance().resetChannelNum(Channel::EthChannel, ui->ethNumCmb->currentText().toUInt());
    close();
    bindAll();
}

void MappingPage::on_closeBtn_clicked()
{
    close();
}

/// @date: 2024.04.26 change by whm
/// @brief:遍历所有端口绑定的控件，如果真实Channel名称为空就解绑；如果没有重新设置就跳过；如果重新设置就绑定为新的Channel
void MappingPage::bindAll()
{
    DeviceLinkManager &dlManager = AppSingleton<DeviceLinkManager>::instance();
    QMap<QString,QString> connMap = dlManager.getDevConnMap();

    bool flag = true;
    for(auto &mapRow : m_mappingLoadRowList)
    {
        QString vName = mapRow->getVName();
        QString rName = mapRow->getRName();
        if(rName.isEmpty())
        {
            if(connMap.contains(vName))
            {
                dlManager.unbindChannel(vName);
            }
        }
        else
        {
            if(rName != connMap[vName])
            {
                dlManager.unbindChannel(vName);
                flag = dlManager.bindChannel(vName,rName) && flag;
            }
        }
    }

    if(!flag)
    {
        AppMessageBox::warning(this,tr("Bind Error"),tr("Some ports failed to bind."));
    }
}

/// @date: 2024.04.26 change by whm
/// @brief:传入协议类型前缀(如CAN、LIN)和接口数量
/// 将加载数据库控件的行数增加或缩减至该数量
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

void MappingPage::on_canNumCmb_currentIndexChanged(const QString &arg1)
{
    int canNum = arg1.toUInt();
    onCanNumChange(canNum);
}

void MappingPage::on_linNumCmb_currentIndexChanged(const QString &arg1)
{
    int linNum = arg1.toUInt();
    onLinNumChange(linNum);
}

void MappingPage::on_fxrNumCmb_currentIndexChanged(const QString &arg1)
{
    int fxrNum = arg1.toUInt();
    onFxrNumChange(fxrNum);
}

void MappingPage::on_ethNumCmb_currentIndexChanged(const QString &arg1)
{
    int ethNum = arg1.toUInt();
    onEthNumChange(ethNum);
}
