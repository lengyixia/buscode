#include "mappingpage.h"
#include "ui_mappingpage.h"
#include "projectobject.h"
#include "mappingloadrow.h"
#include "devicelinkmanager.h"
#include "appmessagebox.h"
#include <QSet>
#include "Debus_Common.h"
#include "Debus_CAN.h"
#include "Debus_LIN.h"
#include "Debus_FLEXRAY.h"
#include "Debus_ETHERNET.h"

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
    connect(&obj, &ProjectObject::a2bNumChange, this, &MappingPage::onA2BNumChange);
    //初始化数量
    ui->canNumberSbox->setValue(obj.getChannelNum(CAN));
    ui->linNumberSbox->setValue(obj.getChannelNum(LIN));
    ui->frNumberSbox->setValue(obj.getChannelNum(FLEXRAY));
    ui->ethNumberSbox->setValue(obj.getChannelNum(ETHERNET));
    ui->a2bNumberSbox->setValue(obj.getChannelNum(A2B));
}

MappingPage::~MappingPage()
{
    delete ui;
}

//加载新项目时会调用该函数
//根据项目文件存储的映射信息，重新设置映射

void MappingPage::resetMapping(const QMap<QString,QString> &vrMap)
{
    char allchn[20000];
    GetAvaliableChns(allchn,20000);
    QStringList list=QString(allchn).split(",",Qt::SkipEmptyParts);
    if(!vrMap.empty())
    {
        for(auto &mapRow : m_mappingLoadRowList)
        {
            QString vName = mapRow->getVName();
            QString rname=vrMap.value(vName,QString());
            if(!list.contains(rname))
                continue;
            mapRow->setRName(rname);
        }
    }

    autobindOnLoadingProject();
    on_okBtn_clicked();
}

void MappingPage::setBindChannelWhenOpen(ChannelType tp, const QStringList& list)
{

    int index=0;
    for(auto &mapRow : m_mappingLoadRowList)
    {
        QString vName = mapRow->getVName();
        QString rName = mapRow->getRName();
        if(!rName.isEmpty()) continue;

        ChannelType type = Channel::getTypeByStr(vName);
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
    QStringList changeChannelList;
    for(auto &mapRow : m_mappingLoadRowList)
    {
        QString vName = mapRow->getVName();
        QString rName = mapRow->getRName();
        if(rName.isEmpty())
        {
            if(connMap.contains(vName))
            {
                dlManager.unbindChannel(vName);
                changeChannelList.push_back(vName);
            }
        }
        else
        {
            if(rName != connMap[vName])
            {
                dlManager.unbindChannel(vName);
                flag = dlManager.bindChannel(vName,rName) && flag;
                changeChannelList.push_back(vName);
            }
        }
    }
    flag = dlManager.openAllChannel() && flag;
}

//为了确保上一次修改了设置但点击了取消，再次打开会还原
// 根据ProjectObject获取不同协议类型通道数量
// 根据DeviceLinkManager获取vname与rname映射Map
void MappingPage::showEvent(QShowEvent *)
{
    int canNum = AppSingleton<ProjectObject>::instance().getChannelNum(CAN);
    int linNum = AppSingleton<ProjectObject>::instance().getChannelNum(LIN);
    int flexrayNum = AppSingleton<ProjectObject>::instance().getChannelNum(FLEXRAY);
    int ethNum = AppSingleton<ProjectObject>::instance().getChannelNum(ETHERNET);
    int a2BNum = AppSingleton<ProjectObject>::instance().getChannelNum(A2B);

    ui->canNumberSbox->setValue(canNum);
    ui->linNumberSbox->setValue(linNum);
    ui->frNumberSbox->setValue(flexrayNum);
    ui->ethNumberSbox->setValue(ethNum);
    ui->a2bNumberSbox->setValue(a2BNum);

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
    setControlRowNum(CAN,ui->canLayout,"CAN",num);
    ui->canNumberSbox->setValue(num);
}

//当项目重新设置可用的LIN接口时会调用的槽函数
//界面会重新设置加载LIN映射控件的行数
void MappingPage::onLinNumChange(int num)
{
    setControlRowNum(LIN,ui->linLayout,"LIN",num);
    ui->linNumberSbox->setValue(num);
}

//当项目重新设置可用的FlexRay接口时会调用的槽函数
//界面会重新设置加载FlexRay映射控件的行数
void MappingPage::onFxrNumChange(int num)
{
    setControlRowNum(FLEXRAY,ui->flexrayLayout,"FlexRay",num);
    ui->frNumberSbox->setValue(num);
}

//当项目重新设置可用的Ethernet接口时会调用的槽函数
//界面会重新设置加载Ethernet映射控件的行数
void MappingPage::onEthNumChange(int num)
{
    setControlRowNum(ETHERNET,ui->ethernetLayout,"Ethernet",num);
    ui->ethNumberSbox->setValue(num);
}

void MappingPage::onA2BNumChange(int num)
{
    setControlRowNum(A2B,ui->ethernetLayout_5,"A2B",num);
    ui->a2bNumberSbox->setValue(num);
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
    qDebug()<<"unusedList"<<unusedList.size();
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
    QList<Channel> a2bList;
    for(auto &chn : unusedList)
    {
        if(chn.type==CAN) canList.push_back(chn);
        else if(chn.type==LIN) linList.push_back(chn);
        else if(chn.type==FLEXRAY) fxrList.push_back(chn);
        else if(chn.type==ETHERNET) ethList.push_back(chn);
        else if(chn.type==A2B) a2bList.push_back(chn);
    }
    int canIdx = 0;
    int linIdx = 0;
    int fxrIdx = 0;
    int ethIdx = 0;
    int a2bIdx = 0;

    for(auto &mapRow : m_mappingLoadRowList)
    {
        QString vName = mapRow->getVName();
        QString rName = mapRow->getRName();
        if(!rName.isEmpty()) continue;

        ChannelType type = Channel::getTypeByStr(vName);
        if(type==CAN)
        {
            if(canIdx>=canList.size()) continue;
            mapRow->setRName(canList[canIdx++].name);
        }
        else if(type==LIN)
        {
            if(linIdx>=linList.size()) continue;
            mapRow->setRName(linList[linIdx++].name);
        }
        else if(type==FLEXRAY)
        {
            if(fxrIdx>=fxrList.size()) continue;
            mapRow->setRName(fxrList[fxrIdx++].name);
        }
        else if(type==ETHERNET)
        {
            if(ethIdx>=ethList.size()) continue;
            mapRow->setRName(ethList[ethIdx++].name);
        }
        else if(type==A2B)
        {
            if(a2bIdx>=a2bList.size()) continue;
            mapRow->setRName(a2bList[a2bIdx++].name);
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
    AppSingleton<ProjectObject>::instance().resetChannelNum(CAN, ui->canNumberSbox->value());
    AppSingleton<ProjectObject>::instance().resetChannelNum(LIN, ui->linNumberSbox->value());
    AppSingleton<ProjectObject>::instance().resetChannelNum(FLEXRAY, ui->frNumberSbox->value());
    AppSingleton<ProjectObject>::instance().resetChannelNum(ETHERNET, ui->ethNumberSbox->value());
    AppSingleton<ProjectObject>::instance().resetChannelNum(A2B, ui->a2bNumberSbox->value());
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
    m_mappingPara.clear();
    for(auto &mapRow : m_mappingLoadRowList)
    {
        QString vName = mapRow->getVName();
        QString rName = mapRow->getRName();
        if(rName.isEmpty())
        {
            if(connMap.contains(vName))
            {
                dlManager.unbindChannel(vName);
                m_mappingPara.insert(vName, {rName, connMap[vName]});
            }
        }
        else
        {
            if(rName != connMap[vName])
            {
                dlManager.unbindChannel(vName);
                flag = dlManager.bindChannel(vName,rName) && flag;
                m_mappingPara.insert(vName, {rName, connMap[vName]});
            }
        }
    }
    flag = dlManager.openAllChannel() && flag;
    emit dlManager.channelUnloadDataBase(m_mappingPara);

    if(!flag)
    {
        AppMessageBox::warning(this,tr("Bind Error"),tr("Some ports failed to bind."));
    }
}

/// @date: 2024.04.26 change by whm
/// @brief:传入协议类型前缀(如CAN、LIN)和接口数量
/// 将加载数据库控件的行数增加或缩减至该数量
void MappingPage::setControlRowNum(ChannelType type, QVBoxLayout *layout, const QString &prefix, int num)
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

void MappingPage::autobindOnLoadingProject()
{
    QList<Channel> unusedList = AppSingleton<DeviceLinkManager>::instance().getUnusedChnList();
    for(const auto &mapRow: m_mappingLoadRowList)
    {
        QString rName{mapRow->getRName()};
        if (rName.isEmpty())
            continue;
        for (const auto &unusedChannel: unusedList)
        {
            if (unusedChannel.name == rName)
            {
                unusedList.removeOne(unusedChannel);
                break;
            }
        }
    }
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
    QList<Channel> a2bList;
    for(auto &chn : unusedList)
    {
        if(chn.type==CAN) canList.push_back(chn);
        else if(chn.type==LIN) linList.push_back(chn);
        else if(chn.type==FLEXRAY) fxrList.push_back(chn);
        else if(chn.type==ETHERNET) ethList.push_back(chn);
        else if(chn.type==A2B) a2bList.push_back(chn);
    }
    int canIdx = 0;
    int linIdx = 0;
    int fxrIdx = 0;
    int ethIdx = 0;
    int a2bIdx = 0;

    for(auto &mapRow : m_mappingLoadRowList)
    {
        QString vName = mapRow->getVName();
        QString rName = mapRow->getRName();
        if(!rName.isEmpty()) continue;

        ChannelType type = Channel::getTypeByStr(vName);
        if(type==CAN)
        {
            if(canIdx>=canList.size()) continue;
            mapRow->setRName(canList[canIdx++].name);
        }
        else if(type==LIN)
        {
            if(linIdx>=linList.size()) continue;
            mapRow->setRName(linList[linIdx++].name);
        }
        else if(type==FLEXRAY)
        {
            if(fxrIdx>=fxrList.size()) continue;
            mapRow->setRName(fxrList[fxrIdx++].name);
        }
        else if(type==ETHERNET)
        {
            if(ethIdx>=ethList.size()) continue;
            mapRow->setRName(ethList[ethIdx++].name);
        }
        else if(type==A2B)
        {
            if(a2bIdx>=a2bList.size()) continue;
            mapRow->setRName(a2bList[a2bIdx++].name);
        }
    }
}

void MappingPage::on_canNumberSbox_editingFinished()
{
    auto num=ui->canNumberSbox->value();
    onCanNumChange(num);
}


void MappingPage::on_linNumberSbox_editingFinished()
{
    auto linmum=ui->linNumberSbox->value();
    onLinNumChange(linmum);
}


void MappingPage::on_frNumberSbox_editingFinished()
{
    auto fxrNum=ui->frNumberSbox->value();
    onFxrNumChange(fxrNum);
}


void MappingPage::on_ethNumberSbox_editingFinished()
{
    auto ethNum=ui->ethNumberSbox->value();
    onEthNumChange(ethNum);
}


void MappingPage::on_a2bNumberSbox_editingFinished()
{
    auto a2BNum=ui->a2bNumberSbox->value();
    onA2BNumChange(a2BNum);
}

void MappingPage::on_unbindAllChannel_clicked()
{
    for(const auto &mapRow: m_mappingLoadRowList)
    {
        mapRow->setRName("");
    }
}
