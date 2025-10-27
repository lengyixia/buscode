#include "panelsiganaldisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "databasemanager.h"
#include "utils.h"
#include "lasaLog.h"
#include "bscore.h"
#include "arxmlserviceinfo.h"
#include "appsingleton.h"
#include "arxmllib.h"
#include "arxmlhandle.h"
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include <DBCHelper.h>
#include <QVariant>
#include <QTimer>

Q_DECLARE_METATYPE(std::shared_ptr<Cpp>)


PanelSiganalDisplayDialog::PanelSiganalDisplayDialog(QWidget *parent)
    : DbDisplayDialog(parent)
{
    ui->treeView->setSelectionMode(QAbstractItemView::ExtendedSelection);

    // 设置选择模式和行为，目前设置为只选择一个，后续需要选择多个再修改（jyq）
    ui->treeView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->treeView->setSelectionBehavior(QAbstractItemView::SelectRows);
    setWindowTitle(tr("Signal Select"));

    auto &arxmlInfo=AppSingleton<ArxmlServiceInfo>::instance();
    connect(&arxmlInfo,&ArxmlServiceInfo::arxmlFileUpdate,this,&DbDisplayDialog::onDatabaseUpdate);
}

SelectedResult PanelSiganalDisplayDialog::getAllSignalInfo(DbDisplayDialog::ChannelFlag flag)
{
    resetChnList(getProtocolChannels(flag));
    return getAllResult();
}

SelectSignalGroupResult PanelSiganalDisplayDialog::getSignalGroupInfo(DbDisplayDialog::ChannelFlag flag)
{
    resetChnList(getProtocolChannels(flag));
    return getSignalGroup();
}

SelectedResult PanelSiganalDisplayDialog::getAllSignalInfo(const Channel &chn)
{
    resetChnList(QList<Channel>()<<chn);
    return getAllResult();
}

QStandardItem *PanelSiganalDisplayDialog::getSomeipItem(const QString &itemInfo)
{
    if(itemInfo.contains('['))
        m_needUpdate=true;
    if(m_needUpdate)
    {
        ui->lineEdit->clear();
        bool loadFlag = false;
        do
        {
            m_model->clear();
            m_sortModel->clear();
            resetChnList(getProtocolChannels(kAllFlag));
            auto ret=buildModels();
            if(ret.size()==1)
            {
                auto s=ret.begin().value();
                if(s!=Loaded && !ret.begin().key().name.contains("CAN"))
                {
                    loadFlag = true;
                    continue;
                }
            }
            else
            {
                if(ret.size()>1)
                {
                 DataBaseLoadState st=NotLoad;
                 DataBaseLoadState st2=NotLoad;
                 for(auto& sss:ret)
                 {
                     if(sss>st)
                         st=sss;
                     if(sss==IsLoding) //还有数据库在加载
                        st2=IsLoding;
                 }
                  if(st==IsLoding||(st==Loaded&&st2==IsLoding))
                  {
                      loadFlag = true;
                      continue;
                  }
                }
            }
            loadFlag = false;
        }while(loadFlag);
        m_needUpdate = false;
    }
    return findItemByUserRoleData(m_ethRootItem, itemInfo);
}

void PanelSiganalDisplayDialog::fillSignalInfo(signalInfo &sigInfo,QString vname, QString signame, quint32 id)
{
    double defaultValue = 0.0;

    auto fillSignalDetails = [&](auto sig, auto id) {
        sigInfo.m_msgId = id;
        sigInfo.m_vname = vname;
        sigInfo.m_sigName = signame;
        sigInfo.m_valueList = sig->getValueDescriptionTextAll();
        sigInfo.m_minPhyValue = sig->minimumPhyValue();
        sigInfo.m_maxPhyValue = sig->maximumPhyValue();
        defaultValue = sig->rawToPhysicalValue(0);


        if(sigInfo.m_valueList.empty())
        {
            sigInfo.type = signalType::signalContinuous;
            QString tmp = QString::number(defaultValue, 'f', 6);
            sigInfo.m_valueList.append(tmp);
        }
        else
        {
            sigInfo.type = signalType::signalDiscrete;
            sigInfo.defaultText = sig->getValueDescriptionText(defaultValue);
        }
    };

    if(vname.contains("CAN"))
    {
        auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::CanChannel,vname));
        if(isArxml)
        {
            auto arxmlLib=AppSingleton<DataBaseManager>::instance().getCanArxmlLib(vname);
            if(!arxmlLib||!arxmlLib->getArxmlHandle())
                return;
            auto arxmlHandle=arxmlLib->getArxmlHandle();
            auto signal=arxmlHandle->getCanSignalByName(signame.toUtf8().data());
            if(!signal)
                return;
            double rawvalue=signal->initValue;
            double phyValue=signal->convertRawToPhysical(rawvalue);
            sigInfo.defaultValue=phyValue;
            sigInfo.decimalNumber=signal->getDecimalPlaces();
            sigInfo.m_msgId=id;
            sigInfo.m_vname=vname;
            sigInfo.m_sigName=signame;
            auto valueList=signal->getSignalDescriptionValues();
            for(const auto &value:valueList)
            {
                sigInfo.m_valueList.append(QString("[%1]%2").arg(value.first).arg(value.second.data()));
            }
            sigInfo.m_minPhyValue=signal->minimumPhyValue();
            sigInfo.m_maxPhyValue=signal->maximumPhyValue();
            defaultValue=signal->convertRawToPhysical(0);
            if(!signal->isDiscrete())
            {
                sigInfo.type = signalType::signalContinuous;
                QString tmp=QString::number(defaultValue, 'f', 6);
                sigInfo.m_valueList.append(tmp);
            }
            else
            {
                sigInfo.type=signalType::signalDiscrete;
                sigInfo.defaultText=signal->getSignalDescriptionValue(defaultValue).data();
            }
            sigInfo.m_unit=signal->getUnit().data();
        }
        else
        {
            auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(vname);
            if(!network)
                return;

            auto sig = network->findSignalByName(signame);
            if(!sig)
                return;

            bool ok = false;
            double rawvalue = DBCHelper::getDefaultSignalValue(sig, network, &ok);
            auto phy =  sig->rawToPhysicalValue(rawvalue);
            sigInfo.defaultValue = phy;

            sigInfo.decimalNumber = getDecimalPlaces(phy);

            fillSignalDetails(sig, id);
            sigInfo.m_unit = sig->unit;
        }
    }
    else if(vname.contains("FlexRay"))
    {
        auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::FxrChannel,vname));
        if(isArxml)
        {
            auto arxmlLib=AppSingleton<DataBaseManager>::instance().getFlexrayArxmlLib(vname);
            if(!arxmlLib||!arxmlLib->getArxmlHandle())
                return;
            auto arxmlHandle=arxmlLib->getArxmlHandle();
            auto [signal,flexrayFrame]=arxmlHandle->findFlexraySignalAndFrameByName(signame.toUtf8().data());
            if(!signal||!flexrayFrame)
                return;
            sigInfo.m_msgId=flexrayFrame->slotId;
            sigInfo.m_vname=vname;
            sigInfo.m_sigName=signame;
            auto signalDescriptions=signal->getSignalDescriptionValues();
            for(const auto &signalDescriptionMp:signalDescriptions)
            {
                sigInfo.m_valueList<<signalDescriptionMp.second.data();
            }
            sigInfo.m_minPhyValue=signal->minimumPhyValue();
            sigInfo.m_maxPhyValue=signal->maximumPhyValue();
            defaultValue=signal->convertRawToPhysical(0);
            if(signal->isDiscrete())
            {
                sigInfo.type=signalType::signalDiscrete;
                sigInfo.defaultText=signal->getSignalDescriptionValue(defaultValue).data();
            }
            else
            {
                sigInfo.type=signalType::signalContinuous;
                QString tmp=QString::number(defaultValue, 'f', 6);
                sigInfo.m_valueList.append(tmp);
            }
        }
        else
        {
            auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(vname);
            if(!network)
                return;

            auto [sig, frame] = network->findSignalAndFrameByName(signame);
            if(!sig)
                return;

            fillSignalDetails(sig, frame->m_slotId);
            sigInfo.m_baseCycle = frame->m_baseCycle;
            sigInfo.m_cycleRepetition = frame->m_cycleRepetition;
            sigInfo.m_unit = sig->m_unit;
            sigInfo.flexFrameName = frame->name();
            auto phy = sig->getSigCurPhyValue();
            sigInfo.defaultValue = phy;
            sigInfo.decimalNumber = getDecimalPlaces(phy);
        }
    }
    return;
}

void PanelSiganalDisplayDialog::fillSomeIpFieldInfo(signalInfo &sigInfo, QStandardItem *item)
{
    double defaultValue = 0.0;
    auto fieldItem = getFieldItem(item);
    auto fileName = fieldItem->data(Qt::UserRole + 3).toString();
    auto itemInfo = item->data(Qt::UserRole + 5).toString();
    sigInfo.m_itemInfo = itemInfo;
    sigInfo.m_instanceName = itemInfo.split('.').at(0);
    sigInfo.m_fieldName = fieldItem->text();
    sigInfo.m_fileName = fileName;
    QStringList pathList = itemInfo.split('.');
    pathList.pop_front();
    sigInfo.m_interfaceName = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceStrByInsName(sigInfo.m_fileName, sigInfo.m_instanceName);
    pathList.push_front(sigInfo.m_interfaceName);
    sigInfo.m_pathName = pathList.join('.');
    sigInfo.m_serviceId = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(sigInfo.m_fileName, sigInfo.m_instanceName)->serviceInterfaceId;
    auto cpp = item->data(Qt::UserRole + 22).value<std::shared_ptr<Cpp>>();
    sigInfo.m_cpp = cpp;
    auto compumethod = cpp->computhed;
    auto methodCategory = compumethod->category;
    if(cpp->type == double_type)
    {
        sigInfo.decimalNumber = 6;
    }
    else if(cpp->type == float_type)
    {
        sigInfo.decimalNumber = 2;
    }
    else
        sigInfo.decimalNumber=0;
    if(methodCategory == TextTable_Type)
    {
        auto availValues = compumethod->table->compuScales;
        QStringList valueList;
        for(auto &value : availValues)
        {
            QString valueStr = QString("[%1]%2").arg(value.LowerLimit.value).arg(value.text.data());
            valueList.append(valueStr);
        }
        if(valueList.size() != 0)
        {
            sigInfo.m_valueList =valueList;
        }
    }
    auto instanceType = AppSingleton<ArxmlServiceInfo>::instance().getInstanceType(fileName, itemInfo.split('.').at(0));
    if(instanceType == PROVIDED_INSTANCE)
    {
        auto pInstancee = AppSingleton<ArxmlServiceInfo>::instance().getProvidedInstanceByPIName(fileName, itemInfo.split('.').at(0));
        if(pInstancee == nullptr) return;
        sigInfo.m_serviceInstanceId = pInstancee->serviceInstanceId;
    }
    else if(instanceType == REQUIRED_INSTANCE)
    {
        auto rInstancee = AppSingleton<ArxmlServiceInfo>::instance().getRequiredInstanceByRIName(fileName, itemInfo.split('.').at(0));
        if(rInstancee == nullptr) return;
        sigInfo.m_serviceInstanceId = rInstancee->requiredServiceInstanceId;
    }
    else
    {
        sigInfo.m_fieldName.clear();
        return;
    }
    sigInfo.m_minPhyValue = cpp->dataConstrs->lowerLimit;
    sigInfo.m_maxPhyValue = cpp->dataConstrs->upperLimit;
    sigInfo.defaultValue = cpp->currntValue;
    sigInfo.defaultText = cpp->string.data();
    sigInfo.m_vname = "Eth";
    if(sigInfo.m_valueList.empty())
    {
        sigInfo.type = signalType::signalContinuous;
        QString tmp = QString::number(defaultValue, 'f', 6);
        sigInfo.m_valueList.append(tmp);
    }
    else
    {
        sigInfo.type = signalType::signalDiscrete;
    }
}

void PanelSiganalDisplayDialog::fillsigGroupInfo(QMap<QString, QList<signalInfo> > &sigGroup,QString groupName ,QString vname, quint32 id)
{
    if(vname.contains("CAN"))
    {
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(vname);
        if(!network)
            return;

        auto sig = network->findSigGroupByName(groupName);
        if(!sig)
            return;

        signalInfo tmp;
        for(auto signal : sig->signal)
        {
            fillSignalInfo(tmp,vname,signal,id);
            sigGroup[groupName].append(tmp);
        }
    }
    else if (vname.contains("FlexRay"))
    {
        auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(vname);
        if(!network)
            return;

        auto sig = network->m_signalGroups;
        if(sig.isEmpty())
            return;

        signalInfo tmp;
        for(auto signal : sig)
        {
            for(const auto &message : signal->m_signals)
            {
                fillSignalInfo(tmp,vname,message->name(),id);
                sigGroup[groupName].append(tmp);
            }
        }
    }
}

void PanelSiganalDisplayDialog::showEsPanelSiganelDisDialog(signalType type)
{
    m_type = type;
    switch (m_type)
    {
    case signalType::signalAll:
        setItemsVisibility(0, true, signalType::signalContinuous);   //模拟量可选
        setItemsVisibility(0, true, signalType::signalDiscrete); //离散量可选
        setItemsVisibility(1, false, signalType::signalGroup);   //信号组置灰
        break;
    case signalType::signalDiscrete:
        setItemsVisibility(0, false, signalType::signalContinuous);  //把模拟量置灰
        setItemsVisibility(0, true, signalType::signalDiscrete); //离散量可选
        setItemsVisibility(1, false, signalType::signalGroup);   //信号组置灰
        break;
    case signalType::signalContinuous:
        setItemsVisibility(0, true, signalType::signalContinuous);  //把模拟量置灰
        setItemsVisibility(0, false, signalType::signalDiscrete); //离散量可选
        setItemsVisibility(1, false, signalType::signalGroup);   //信号组置灰
        break;
    case signalType::signalGroup:
        setItemsVisibility(0, false, signalType::signalContinuous);   //模拟量置灰
        setItemsVisibility(0, false, signalType::signalDiscrete); //离散量置灰
        setItemsVisibility(1, true, signalType::signalGroup);    //信号组可选
        break;
    case signalType::noSiganl:
        setItemsVisibility(0, false, signalType::signalContinuous);   //模拟量置灰
        setItemsVisibility(0, false, signalType::signalDiscrete); //离散量置灰
        setItemsVisibility(1, false, signalType::signalGroup);    //信号组置灰
        break;
    default:
        //显示所有...
        break;
    }
    if(nullptr==m_sysVarRootItem)
    {
        return;
    }
    switch (m_sysVarShowType)
    {
    case SysVarType::All:
        for(int i{0};i!=m_sysVarRootItem->rowCount();++i)
        {
            auto &&sysVarItem{m_sysVarRootItem->child(i)};
            setItemVisibilityFlags(sysVarItem, true);
        }
        break;
    case SysVarType::Number:
        for(int i{0};i!=m_sysVarRootItem->rowCount();++i)
        {
            auto &&sysVarItem{m_sysVarRootItem->child(i)};
            setItemVisibilityFlags(sysVarItem, sysVarItem->data(Qt::UserRole+21).toString()!="String");
        }
        break;
    case SysVarType::String:
        for(int i{0};i!=m_sysVarRootItem->rowCount();++i)
        {
            auto &&sysVarItem{m_sysVarRootItem->child(i)};
            setItemVisibilityFlags(sysVarItem, sysVarItem->data(Qt::UserRole+21).toString()=="String");
        }
        break;
    default:
        //显示所有...
        break;
    }
    if(!m_ethRootItem) return;
    updateSomeIpNodeDisplayStateSignalType(m_sysVarShowType);
    updateSomeIpNodeDisplayStateValueType(m_type);
 }

void PanelSiganalDisplayDialog::setItemsVisibility(int row1, bool visible, signalType type)
{
    for (int row = 0; row < m_model->rowCount(); ++row)
    {
        QStandardItem *item = m_model->item(row, 0)->child(row1,0);
        if(item==m_ethRootItem)
            continue;
        if (item)
        {
            //递归进行设置子项的可见性
            setItemAndChildrenVisibility(item, visible, type);
        }
    }
}

void PanelSiganalDisplayDialog::setItemAndChildrenVisibility(QStandardItem *item, bool visible, signalType type)
{
    // 检查项的value2是否匹配 type
    if (item->data(Qt::UserRole+2) == type)
    {
        // 如果匹配，则设置标志
        setItemVisibilityFlags(item, visible);

        // 设置其所有子项的可见性
        setAllChildrenVisibility(item, visible, type);
    }
    else
    {
        // 即使不匹配，也继续检查其子项
        for (int i = 0; i < item->rowCount(); ++i)
        {
            for (int j = 0; j < item->columnCount(); ++j)
            {
                QStandardItem *childItem = item->child(i, j);
                if (childItem)
                {
                    setItemAndChildrenVisibility(childItem, visible, type); // 递归检查子项
                }
            }
        }
    }
}

void PanelSiganalDisplayDialog::setAllChildrenVisibility(QStandardItem *item, bool visible,signalType type)
{
    for (int i = 0; i < item->rowCount(); ++i)
    {
        for (int j = 0; j < item->columnCount(); ++j)
        {
            QStandardItem *childItem = item->child(i, j);
            if (childItem)
            {
                setItemVisibilityFlags(childItem, visible);
                setAllChildrenVisibility(childItem, visible, type); // 递归设置子项
            }
        }
    }
}

void PanelSiganalDisplayDialog::setItemVisibilityFlags(QStandardItem *item, bool visible)
{
    if (visible)
    {
        item->setFlags(item->flags() | Qt::ItemIsEnabled | Qt::ItemIsSelectable);
    }
    else
    {
        item->setFlags(item->flags() & ~Qt::ItemIsEnabled & ~Qt::ItemIsSelectable);
    }
}

void PanelSiganalDisplayDialog::updateSomeIpNodeDisplayStateValueType(signalType type)
{
    ui->treeView->setUpdatesEnabled(false);
    m_type=type;
    if(!m_ethRootItem)
        return;
    switch(m_type)
    {
    case signalType::signalAll:
        setItemFlagsRecursively(m_ethRootItem,signalType::signalContinuous,true);
        setItemFlagsRecursively(m_ethRootItem,signalType::signalDiscrete,true);
        break;
    case signalType::signalDiscrete:
        setItemFlagsRecursively(m_ethRootItem, signalType::signalContinuous, false);  //把模拟量置灰
        setItemFlagsRecursively(m_ethRootItem, signalType::signalDiscrete, true);  //把模拟量置灰
        break;
    case signalType::signalContinuous:
        setItemFlagsRecursively(m_ethRootItem, signalType::signalContinuous, true);
        setItemFlagsRecursively(m_ethRootItem, signalType::signalDiscrete, false);
        break;
    case signalType::noSiganl:
        setItemFlagsRecursively(m_ethRootItem, signalType::signalContinuous, false);
        setItemFlagsRecursively(m_ethRootItem, signalType::signalDiscrete, false);
        break;
    default:
        break;
    }
    ui->treeView->setUpdatesEnabled(true);
}

void PanelSiganalDisplayDialog::setSomeipItemVisibility(QStandardItem *item, const QString &target)
{
    if(nullptr == item) return;
    if(item->rowCount() == 0)
    {
        QVariant value = item->data(Qt::UserRole + 21);
        if(value.type() == QVariant::String && value.toString() == target)
        {
            setItemVisibilityFlags(item, true);
        }
        else
        {
            setItemVisibilityFlags(item, false);
        }
    }
    else
    {
        for(int i = 0; i < item->rowCount(); ++i)
        {
            for(int j = 0; j < item->columnCount(); ++j)
            {
                QStandardItem *child = item->child(i, j);
                if(child) setSomeipItemVisibility(child, target);
            }
        }
    }
}

void PanelSiganalDisplayDialog::setSysVarShowType(const SysVarType &showType)
{
    m_sysVarShowType=showType;
}

void PanelSiganalDisplayDialog::updateSomeIpNodeDisplayStateSignalType(const SysVarType &showType)
{
    switch (showType)
    {
    case SysVarType::All:
        setAllNodenable();
        break;
    case SysVarType::String:
        setTextNodeEnable();
    case SysVarType::Number:
        setNumberNodeEnable();
    }
}

int PanelSiganalDisplayDialog::getDecimalPlaces(double factor) const
{
    // 将 double 转换为字符串
    std::ostringstream out;
    out << std::setprecision(16) << factor; // 设定精度为16位
    std::string factorStr = out.str();

    // 找到小数点的位置
    size_t decimalPos = factorStr.find('.');
    if (decimalPos == std::string::npos) {
        // 如果没有小数点，返回 0
        return 0;
    }

    // 计算小数点后面的位数
    size_t decimalPlaces = factorStr.length() - decimalPos - 1;

    // 去掉末尾的零
    while (factorStr.back() == '0') {
        factorStr.pop_back();
        decimalPlaces--;
    }

    return decimalPlaces;
}

StateMap PanelSiganalDisplayDialog::buildModels()
{
    StateMap mp ;  //如果m_chnList中有一个加载数据库就为true
    bool hasEth = false;
    m_sysVarRootItem=new QStandardItem(tr("System Variables"));
    m_model->appendRow(m_sysVarRootItem);
    createSysVarItems(m_sysVarRootItem);
    //ui->treeViewSymbols->expand(m_symbolSortModel->index(sysVarRootItem->row(),sysVarRootItem->column()));
    auto &dbObj = AppSingleton<DataBaseManager>::instance();
    m_model->setHorizontalHeaderLabels(QStringList()<<tr("Name")<<tr("Tx Node")<<tr("Id")<<tr("Comment"));
    for(const auto &chn : m_chnList)
    {
        if(chn.type==Channel::EthChannel)
        {
            hasEth = true;
            mp[chn]=DataBaseLoadState::Loaded;
            continue;
        }
        DataBaseLoadState state=dbObj.getDataBaseLoadState(chn);
        mp[chn]=state;
        if(state!=Loaded)
            continue;

        QStandardItem *chnNameItem = new QStandardItem(chn.name);
        m_model->appendRow(chnNameItem);
        if(chn.type==Channel::CanChannel)
        {
            createCanMessageItem(chnNameItem);
            createCanMessageSigGroupItem(chnNameItem);
        }
        else if(chn.type==Channel::LinChannel)
        {
            //后续需要lin panel再添加...
        }
        else if(chn.type==Channel::FxrChannel)
        {
            createFrxMessageItem(chnNameItem);
            createFxrMessageSigGroupItem(chnNameItem);
        }
        else Q_ASSERT(false);
    }
    if(hasEth)
    {
        QStandardItem *chnNameItem = new QStandardItem("Eth");
        m_ethRootItem = chnNameItem;
        m_model->appendRow(chnNameItem);
        createSomeIpMessageItem(chnNameItem);
    }
    showEsPanelSiganelDisDialog(m_type);
    return mp;
}

//CAN...
//离散量
void PanelSiganalDisplayDialog::createCanMessageDispersedItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::CanChannel,chnNameItem->text()));
    if(isArxml)
    {
        auto arxmlLib=AppSingleton<DataBaseManager>::instance().getCanArxmlLib(chnNameItem->text());
        if(!arxmlLib||!arxmlLib->getArxmlHandle())
            return;
        auto arxmlHandle=arxmlLib->getArxmlHandle();
        QStandardItem *messagesItem=new QStandardItem("Discrete Signals");
        chnNameItem->appendRow(messagesItem);
        auto canFrames=arxmlHandle->getAllCanFrames();
        for(const auto &canFrameMp:canFrames)
        {
            auto canFrame=canFrameMp.second;
            if(!canFrame)
                continue;
            QStandardItem *msgItem=new QStandardItem(canFrame->name.data());
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(canFrame->identifier)));
            for(const auto &pdu:canFrame->containPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    if(!signal->isDiscrete())
                        continue;
                    QStandardItem *signalItem=new QStandardItem(signal->name.data());
                    signalItem->setData(canFrame->identifier,Qt::UserRole+1);
                    msgItem->appendRow(signalItem);
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
        QStandardItem *messagesItem = new QStandardItem("Discrete Signals");
        chnNameItem->appendRow(messagesItem);
        for(const auto &message : network->messages)
        {
            QStandardItem *msgItem = new QStandardItem(message->name);
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->id)));
            for(const auto &sig : message->m_signals)
            {
                if(sig->getValueDescriptionTextAll().size() < 2)
                {
                    continue;
                }
                QStandardItem *signalItem = new QStandardItem(sig->name);
                signalItem->setData(message->id, Qt::UserRole+1);
                msgItem->appendRow(signalItem);
            }
        }
    }
}

//模拟量
void PanelSiganalDisplayDialog::createCanMessageSimulationItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::CanChannel,chnNameItem->text()));
    if(isArxml)
    {
        auto arxmlLib=AppSingleton<DataBaseManager>::instance().getCanArxmlLib(chnNameItem->text());
        if(!arxmlLib||!arxmlLib->getArxmlHandle())
            return;
        auto arxmlHandle=arxmlLib->getArxmlHandle();
        QStandardItem *messagesItem=new QStandardItem("Analog Signals");
        chnNameItem->appendRow(messagesItem);
        auto canFrames=arxmlHandle->getAllCanFrames();
        for(const auto &canFrameMp:canFrames)
        {
            auto canFrame=canFrameMp.second;
            if(!canFrame)
                continue;
            QStandardItem *msgItem = new QStandardItem(canFrame->name.data());
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(canFrame->identifier)));
            for(const auto &pdu:canFrame->containPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    QStandardItem *signalItem=new QStandardItem(signal->name.data());
                    signalItem->setData(canFrame->identifier,Qt::UserRole+1);
                    msgItem->appendRow(signalItem);
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
        QStandardItem *messagesItem = new QStandardItem("Analog Signals");
        chnNameItem->appendRow(messagesItem);
        for(const auto &message : network->messages)
        {
            QStandardItem *msgItem = new QStandardItem(message->name);
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->id)));
            for(const auto &sig : message->m_signals)
            {
                QStandardItem *signalItem = new QStandardItem(sig->name);
                signalItem->setData(message->id, Qt::UserRole+1);
                msgItem->appendRow(signalItem);
            }
        }
    }
}

//信号组
void PanelSiganalDisplayDialog::createCanMessageSigGroupItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::CanChannel,chnNameItem->text()));
    if(isArxml)
    {
        auto arxmlLib=AppSingleton<DataBaseManager>::instance().getCanArxmlLib(chnNameItem->text());
        if(!arxmlLib||!arxmlLib->getArxmlHandle())
            return;
        auto arxmlHandle=arxmlLib->getArxmlHandle();
        QStandardItem *messagesItem = new QStandardItem("Signal Groups");
        messagesItem->setData(signalType::signalGroup,Qt::UserRole+2);
        chnNameItem->appendRow(messagesItem);
        auto canFrames=arxmlHandle->getAllCanFrames();
        for(const auto &canFrameMp:canFrames)
        {
            auto canFrame=canFrameMp.second;
            if(!canFrame)
                continue;
            if(canFrame->hasSignalGroup())
            {
                QStandardItem *msgItem = new QStandardItem(canFrame->name.data());
                messagesItem->appendRow(msgItem);
                messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(canFrame->identifier)));
                for(const auto &pdu:canFrame->containPdus)
                {
                    for(const auto &signalGroup:pdu->containSignalGroups)
                    {
                        QStandardItem *groupItem=new QStandardItem(signalGroup->name.data());
                        groupItem->setData(canFrame->identifier,Qt::UserRole+1);
                        msgItem->appendRow(groupItem);
                        for(const auto &signal:signalGroup->containSignals)
                        {
                            QStandardItem *signalItem = new QStandardItem(signal->name.data());
                            signalItem->setData(canFrame->identifier,Qt::UserRole+1);
                            groupItem->appendRow(signalItem);
                        }
                    }
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
        QStandardItem *messagesItem = new QStandardItem("Signal Groups");
        messagesItem->setData(signalType::signalGroup,Qt::UserRole+2);
        chnNameItem->appendRow(messagesItem);
        for(const auto &message : network->messages)
        {
            if(message->signalGroups.size() !=0 )
            {
                QStandardItem *msgItem = new QStandardItem(message->name);
                messagesItem->appendRow(msgItem);
                messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->id)));
                for(const auto &sig : message->signalGroups)
                {
                    QStandardItem *signalItem = new QStandardItem(sig.name);
                    signalItem->setData(message->id, Qt::UserRole+1);
                    msgItem->appendRow(signalItem);
                    for(const auto &signal : sig.signal)
                    {
                        QStandardItem *signalGroupItem = new QStandardItem(signal);
                        signalGroupItem->setData(sig.messageId,Qt::UserRole+1);
                        signalItem->appendRow(signalGroupItem);
                    }
                }
            }
        }
    }
}

void PanelSiganalDisplayDialog::createCanSignalItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::CanChannel,chnNameItem->text()));
    if(isArxml)
    {
        auto arxmlLib=AppSingleton<DataBaseManager>::instance().getCanArxmlLib(chnNameItem->text());
        if(!arxmlLib||!arxmlLib->getArxmlHandle())
            return;
        auto arxmlHandle=arxmlLib->getArxmlHandle();
        QStandardItem *signalsItem=new QStandardItem("Signals");
        chnNameItem->appendRow(signalsItem);
        auto canFrames=arxmlHandle->getAllCanFrames();
        for(const auto &canFrameMp:canFrames)
        {
            auto canFrame=canFrameMp.second;
            if(!canFrame)
                continue;
            for(const auto &pdu:canFrame->containPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    QStandardItem *sigItem=new QStandardItem(signal->name.data());
                    sigItem->setData(canFrame->identifier,Qt::UserRole+1);
                    signalsItem->appendRow(sigItem);
                    signalsItem->setChild(sigItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(canFrame->identifier)));
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
        QStandardItem *signalsItem = new QStandardItem("Signals");
        chnNameItem->appendRow(signalsItem);
        for(const auto &message : network->messages)
        {
            for(const auto &sig : message->m_signals)
            {
                QStandardItem *sigItem = new QStandardItem(sig->name);
                sigItem->setData(message->id, Qt::UserRole+1);
                signalsItem->appendRow(sigItem);
                signalsItem->setChild(sigItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->id)));
            }
        }
    }
}

void PanelSiganalDisplayDialog::createCanMessageItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::CanChannel,chnNameItem->text()));
    if(isArxml)
    {
        auto arxmlLib=AppSingleton<DataBaseManager>::instance().getCanArxmlLib(chnNameItem->text());
        if(!arxmlLib||!arxmlLib->getArxmlHandle())
            return;
        auto arxmlHandle=arxmlLib->getArxmlHandle();
        QStandardItem *messagesItem=new QStandardItem("Messages");
        chnNameItem->appendRow(messagesItem);
        for(const auto &canFrameMp:arxmlHandle->getAllCanFrames())
        {
            auto canFrame=canFrameMp.second;
            QStandardItem *msgItem=new QStandardItem(canFrame->name.data());
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(canFrame->identifier)));
            for(const auto &pdu:canFrame->containPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    auto isDiscrete=signal->isDiscrete();
                    if(!isDiscrete)
                    {
                        QStandardItem *signalItem = new QStandardItem(signal->name.data());
                        signalItem->setData(canFrame->identifier,Qt::UserRole+1);
                        signalItem->setData(signalType::signalContinuous,Qt::UserRole+2);
                    }
                    else
                    {
                        QStandardItem *signalItem = new QStandardItem(signal->name.data());
                        signalItem->setData(canFrame->identifier,Qt::UserRole+1);
                        signalItem->setData(signalType::signalDiscrete,Qt::UserRole+2);
                        msgItem->appendRow(signalItem);
                    }
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
        QStandardItem *messagesItem = new QStandardItem("Messages");
        chnNameItem->appendRow(messagesItem);
        for(const auto &message : network->messages)
        {
            QStandardItem *msgItem = new QStandardItem(message->name);
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->id)));
            for(const auto &sig : message->m_signals)
            {
                if(sig->getValueDescriptionTextAll().size() < 2)
                {
                    QStandardItem *signalItem = new QStandardItem(sig->name);
                    signalItem->setData(message->id,Qt::UserRole+1);
                    signalItem->setData(signalType::signalContinuous,Qt::UserRole+2);
                    msgItem->appendRow(signalItem);
                }else
                {
                    QStandardItem *signalItem = new QStandardItem(sig->name);
                    signalItem->setData(message->id, Qt::UserRole+1);
                    signalItem->setData(signalType::signalDiscrete,Qt::UserRole+2);
                    msgItem->appendRow(signalItem);
                }
            }
        }
    }
}

//FLEXRAY...
//离散量
void PanelSiganalDisplayDialog::createFxrMessageDispersedItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::FxrChannel,chnNameItem->text()));
    if(isArxml)
    {
        auto arxmlLib=AppSingleton<DataBaseManager>::instance().getCanArxmlLib(chnNameItem->text());
        if(!arxmlLib||!arxmlLib->getArxmlHandle())
            return;
        QStandardItem *messagesItem = new QStandardItem("Discrete Signals");
        chnNameItem->appendRow(messagesItem);
        auto arxmlHandle=arxmlLib->getArxmlHandle();
        auto flexrayFrames=arxmlHandle->getAllFlexrayFrames();
        for(const auto &flexrayFrameMp:flexrayFrames)
        {
            auto flexrayFrame=flexrayFrameMp.second;
            QStandardItem *msgItem=new QStandardItem(flexrayFrame->name.data());
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(flexrayFrame->slotId)));
            for(const auto &pdu:flexrayFrame->containPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    if(!signal->isDiscrete())
                        continue;
                    QStandardItem *signalItem=new QStandardItem(signal->name.data());
                    signalItem->setData(QVariant::fromValue(FibexFrameKey(flexrayFrame->slotId,flexrayFrame->offset,flexrayFrame->repetation)),Qt::UserRole+1);
                    msgItem->appendRow(signalItem);
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
        QStandardItem *messagesItem = new QStandardItem("Discrete Signals");
        chnNameItem->appendRow(messagesItem);
        for(const auto &message : network->m_frames)
        {
            QStandardItem *msgItem = new QStandardItem(message->name());
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->m_slotId)));
            for(const auto &sig : message->m_signals)
            {
                if(sig->getValueDescriptionTextAll().size() < 2)
                {
                    continue;
                }
                QStandardItem *signalItem = new QStandardItem(sig->name());
                signalItem->setData(QVariant::fromValue(FibexFrameKey(message->m_slotId, message->m_baseCycle, message->m_cycleRepetition)),Qt::UserRole+1);
                msgItem->appendRow(signalItem);
            }
        }
    }
}

//模拟量
void PanelSiganalDisplayDialog::createFxrMessageSimulationItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::FxrChannel,chnNameItem->text()));
    if(isArxml)
    {
        auto arxmlLib=AppSingleton<DataBaseManager>::instance().getFlexrayArxmlLib(chnNameItem->text());
        if(!arxmlLib||!arxmlLib->getArxmlHandle())
            return;
        auto arxmlHandle=arxmlLib->getArxmlHandle();
        QStandardItem *messagesItem=new QStandardItem("Analog Signals");
        chnNameItem->appendRow(messagesItem);
        auto flexrayFrames=arxmlHandle->getAllFlexrayFrames();
        for(const auto &flexrayFrameMp:flexrayFrames)
        {
            auto flexrayFrame=flexrayFrameMp.second;
            if(!flexrayFrame)
                continue;
            QStandardItem *msgItem=new QStandardItem(flexrayFrame->name.data());
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(flexrayFrame->slotId)));
            for(const auto &pdu:flexrayFrame->containPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    QStandardItem *signalItem=new QStandardItem(signal->name.data());
                    signalItem->setData(QVariant::fromValue(FibexFrameKey(flexrayFrame->slotId,flexrayFrame->offset,flexrayFrame->repetation)),Qt::UserRole+1);
                    msgItem->appendRow(signalItem);
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
        QStandardItem *messagesItem = new QStandardItem("Analog Signals");
        chnNameItem->appendRow(messagesItem);
        for(const auto &message : network->m_frames)
        {
            QStandardItem *msgItem = new QStandardItem(message->name());
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->m_slotId)));
            for(const auto &sig : message->m_signals)
            {
                QStandardItem *signalItem = new QStandardItem(sig->name());
                signalItem->setData(QVariant::fromValue(FibexFrameKey(message->m_slotId, message->m_baseCycle, message->m_cycleRepetition)),Qt::UserRole+1);
                msgItem->appendRow(signalItem);
            }
        }
    }
}

//信号组
void PanelSiganalDisplayDialog::createFxrMessageSigGroupItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::FxrChannel,chnNameItem->text()));
    if(isArxml)
    {
        auto arxmlLib=AppSingleton<DataBaseManager>::instance().getFlexrayArxmlLib(chnNameItem->text());
        if(!arxmlLib||!arxmlLib->getArxmlHandle())
            return;
        auto arxmlHandle=arxmlLib->getArxmlHandle();
        QStandardItem *messagesItem=new QStandardItem("Signal Groups");
        chnNameItem->appendRow(messagesItem);
        auto signalGroups=arxmlHandle->getAllFlexraySignalGroups();
        for(const auto &signalGroupMp:signalGroups)
        {
            auto signalGroup=signalGroupMp.second;
            if(!signalGroup)
                continue;
            QStandardItem *msgItem=new QStandardItem(signalGroup->name.data());
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem());
            for(const auto &signal:signalGroup->containSignals)
            {
                QStandardItem *signalItem = new QStandardItem(signal->name.data());
                signalItem->setData(Qt::UserRole+1);
                msgItem->appendRow(signalItem);
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
        QStandardItem *messagesItem = new QStandardItem("Signal Groups");
        chnNameItem->appendRow(messagesItem);
        for(const auto &message : network->m_signalGroups)
        {
            if(message->m_signals.size() != 0)
            {
                QStandardItem *msgItem = new QStandardItem(message->name());
                messagesItem->appendRow(msgItem);
                messagesItem->setChild(msgItem->index().row(),2,new QStandardItem());
                for(const auto &sig : message->m_signals)
                {
                    QStandardItem *signalItem = new QStandardItem(sig->name());
                    signalItem->setData(Qt::UserRole+1);
                    msgItem->appendRow(signalItem);
                }
            }
        }
    }
}

void PanelSiganalDisplayDialog::createFxrSignalItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::FxrChannel,chnNameItem->text()));
    if(isArxml)
    {
        auto arxmlLib=AppSingleton<DataBaseManager>::instance().getFlexrayArxmlLib(chnNameItem->text());
        if(!arxmlLib||!arxmlLib->getArxmlHandle())
            return;
        auto arxmlHandle=arxmlLib->getArxmlHandle();
        QStandardItem *signalsItem = new QStandardItem("Signals");
        chnNameItem->appendRow(signalsItem);
        for(const auto &flexrayFrameMp:arxmlHandle->getAllFlexrayFrames())
        {
            auto flexrayFrame=flexrayFrameMp.second;
            if(!flexrayFrame)
                continue;
            for(const auto &pdu:flexrayFrame->containPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    QStandardItem *sigItem=new QStandardItem(signal->name.data());
                    sigItem->setData(QVariant::fromValue(FibexFrameKey(flexrayFrame->slotId,flexrayFrame->offset,flexrayFrame->repetation)),Qt::UserRole+1);
                    signalsItem->appendRow(sigItem);
                    signalsItem->setChild(sigItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(flexrayFrame->slotId)));
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
        QStandardItem *signalsItem = new QStandardItem("Signals");
        chnNameItem->appendRow(signalsItem);
        for(const auto &message : network->m_frames)
        {
            for(const auto &sig : message->m_signals)
            {
                QStandardItem *sigItem = new QStandardItem(sig->name());
                sigItem->setData(QVariant::fromValue(FibexFrameKey(message->m_slotId, message->m_baseCycle, message->m_cycleRepetition)),Qt::UserRole+1);
                signalsItem->appendRow(sigItem);
                signalsItem->setChild(sigItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->m_slotId)));
            }
        }
    }
}

void PanelSiganalDisplayDialog::createFrxMessageItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(Channel::ChannelType::FxrChannel,chnNameItem->text()));
    if(isArxml)
    {
        auto arxmlLib=AppSingleton<DataBaseManager>::instance().getFlexrayArxmlLib(chnNameItem->text());
        if(!arxmlLib||!arxmlLib->getArxmlHandle())
            return;
        auto arxmlHandle=arxmlLib->getArxmlHandle();
        QStandardItem *messagesItem=new QStandardItem("Messages");
        chnNameItem->appendRow(messagesItem);
        for(const auto &flexrayFrameMp:arxmlHandle->getAllFlexrayFrames())
        {
            auto flexrayFrame=flexrayFrameMp.second;
            if(!flexrayFrame)
                continue;
            QStandardItem *msgItem=new QStandardItem(flexrayFrame->name.data());
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(flexrayFrame->slotId)));
            for(const auto &pdu:flexrayFrame->containPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    if(signal->isDiscrete())
                    {
                        QStandardItem *signalItem=new QStandardItem(signal->name.data());
                        signalItem->setData(QVariant::fromValue(FibexFrameKey(flexrayFrame->slotId,flexrayFrame->offset,flexrayFrame->repetation)),Qt::UserRole+1);
                        signalItem->setData(signalType::signalDiscrete,Qt::UserRole+2);
                        msgItem->appendRow(signalItem);
                    }
                    else
                    {
                        QStandardItem *signalItem=new QStandardItem(signal->name.data());
                        signalItem->setData(QVariant::fromValue(FibexFrameKey(flexrayFrame->slotId,flexrayFrame->offset,flexrayFrame->repetation)),Qt::UserRole+1);
                        signalItem->setData(signalType::signalContinuous,Qt::UserRole+2);
                        msgItem->appendRow(signalItem);
                    }
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
        QStandardItem *messagesItem = new QStandardItem("Messages");
        chnNameItem->appendRow(messagesItem);
        for(const auto &message : network->m_frames)
        {
            QStandardItem *msgItem = new QStandardItem(message->name());
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->m_slotId)));
            for(const auto &sig : message->m_signals)
            {
                if(sig->getValueDescriptionTextAll().size() < 2)
                {
                    QStandardItem *signalItem = new QStandardItem(sig->name());
                    signalItem->setData(QVariant::fromValue(FibexFrameKey(message->m_slotId, message->m_baseCycle, message->m_cycleRepetition)),Qt::UserRole+1);
                    signalItem->setData(signalType::signalContinuous,Qt::UserRole+2);
                    msgItem->appendRow(signalItem);
                }else
                {
                    QStandardItem *signalItem = new QStandardItem(sig->name());
                    signalItem->setData(QVariant::fromValue(FibexFrameKey(message->m_slotId, message->m_baseCycle, message->m_cycleRepetition)),Qt::UserRole+1);
                    signalItem->setData(signalType::signalDiscrete,Qt::UserRole+2);
                    msgItem->appendRow(signalItem);
                }
            }
        }
    }
}

void PanelSiganalDisplayDialog::createSysVarItems(QStandardItem *sysVarRootItem)
{
    auto &sysVarList{AppSingleton<BsCore>::instance().m_sysVarList};
    for(auto &var : sysVarList)
    {
        QStandardItem *msgItem = new QStandardItem(var.m_name);
        msgItem->setData(23,Qt::UserRole+20);
        if(var.typeStr()=="String")
        {
           msgItem->setData("String",Qt::UserRole+21);//标记String类型
        }
        else
        {
           msgItem->setData("Number",Qt::UserRole+21);//标记String类型
        }
        sysVarRootItem->appendRow(msgItem);
    }
}

void PanelSiganalDisplayDialog::createSomeIpMessageItem(QStandardItem *chnNameItem)
{
    auto fileNmList{AppSingleton<ArxmlServiceInfo>::instance().getFileListLoaded()};
    if(fileNmList.empty()) return;
    for(auto &fileNm : fileNmList)
    {
        QStandardItem *fileNmItem = new QStandardItem(fileNm);
        fileNmItem->setToolTip(fileNm);
        fileNmItem->setData("File", Qt::UserRole + 6);
        chnNameItem->appendRow(fileNmItem);
        auto interfaceNmList{AppSingleton<ArxmlServiceInfo>::instance().getInterfaceInformationStrsByFName(fileNm)};
        for(auto &interfaceNm : interfaceNmList)
        {
            auto pvsvInstanceList{AppSingleton<ArxmlServiceInfo>::instance().getPsvcStrByIName(fileNm, interfaceNm)};
            for(auto &psvInstanceNm : pvsvInstanceList)
            {
                QStandardItem *psvItem = new QStandardItem(psvInstanceNm);
                psvItem->setToolTip(psvInstanceNm);
                psvItem->setData(fileNm, Qt::UserRole + 3); // 存储文件名
                psvItem->setData(interfaceNm, Qt::UserRole + 4); // 存储interfaceName
                psvItem->setData(psvInstanceNm, Qt::UserRole + 5); // 存储使用.连接而成的instanceName
                psvItem->setData("Instance", Qt::UserRole + 6);
                fileNmItem->appendRow(psvItem);
                expandSomeIpInstanceItem(psvItem);
            }
            auto rvsvInstanceList{AppSingleton<ArxmlServiceInfo>::instance().getRsvcStrByIName(fileNm, interfaceNm)};
            for(auto &rsvInstanceNm : rvsvInstanceList)
            {
                QStandardItem *rsvItem = new QStandardItem(rsvInstanceNm);
                rsvItem->setToolTip(rsvInstanceNm);
                rsvItem->setData(fileNm, Qt::UserRole + 3);
                rsvItem->setData(interfaceNm, Qt::UserRole + 4);
                rsvItem->setData(rsvInstanceNm, Qt::UserRole + 5);
                rsvItem->setData("Instance", Qt::UserRole + 6);
                fileNmItem->appendRow(rsvItem);
                expandSomeIpInstanceItem(rsvItem);
            }
        }
    }
}

void PanelSiganalDisplayDialog::expandSomeIpInstanceItem(QStandardItem *instanceItem)
{
    auto fileNm = instanceItem->data(Qt::UserRole + 3).toString();
    auto interfaceNm = instanceItem->data(Qt::UserRole + 4).toString();
    auto fieldNmList = AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoStrByIName(fileNm, interfaceNm);
    for(auto &fieldNm : fieldNmList)
    {
        auto fieldItem = new QStandardItem(fieldNm);
        fieldItem->setToolTip(fieldNm);
        instanceItem->appendRow(fieldItem);
        makeItemFieldInfo(fieldItem, instanceItem, fieldNm);
        fieldItem->setData(fileNm, Qt::UserRole + 3);
        expandSomeIpFieldItem(fieldItem);
    }
}

void PanelSiganalDisplayDialog::expandSomeIpFieldItem(QStandardItem *fieldItem)
{
    auto fieldNm = fieldItem->text();
    auto fileNm = fieldItem->data(Qt::UserRole + 3).toString();
    auto fieldInfo = AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoByName(fileNm, fieldNm);
    auto cpptype = fieldInfo->Cpp;
    if(cpptype == nullptr) return;
    fieldItem->setData("Field", Qt::UserRole + 6);
    makeItemByCategory(cpptype, fieldItem);
}

void PanelSiganalDisplayDialog::makeVectorItem(std::shared_ptr<Cpp> cpp, QStandardItem *parentItem, ParentItemType pItemType, const QString &cppName, int index)
{
    QString tmpItemInfo = parentItem->data(Qt::UserRole + 5).toString();
    auto vectorMaxSize = cpp->vectorMaxSize;
    QStandardItem *vectorEle1_1 = nullptr;
    QString itemInfo;
    if(pItemType == PARENT_IS_NULL)
    {
        vectorEle1_1 = new QStandardItem(QString("%1{min=0,max=%2}").arg(cppName).arg(vectorMaxSize));
        itemInfo = cpp->shortName.data();
    }
    else if(pItemType == PARENT_IS_VECTOR || pItemType == PARENT_IS_ARRAY)
    {
        vectorEle1_1 = new QStandardItem(QString("Item[%1]{min=0,max=%2}").arg(index).arg(vectorMaxSize));
        itemInfo = cpp->shortName.data();
        tmpItemInfo.append(QString(".%1").arg(cpp->shortName.data()));
    }
    else
    {
        vectorEle1_1 = new QStandardItem(QString("%1{min=0,max=%2}").arg(cppName).arg(vectorMaxSize));
        itemInfo = cppName;
    }
    vectorEle1_1->setToolTip(vectorEle1_1->text());
    QString vectorInfo2St;
    getVector2StName(cpp, vectorInfo2St);
    auto vectorEle1_2 = new QStandardItem(vectorInfo2St + QString("[%1]").arg(vectorMaxSize));
    vectorEle1_2->setToolTip(vectorEle1_2->text());
    parentItem->appendRow({vectorEle1_1, vectorEle1_2});
    auto vectorEle2_1 = new QStandardItem("Items");
    vectorEle2_1->setToolTip(vectorEle2_1->text());
    auto eleCppList= cpp->subElements;
    auto vectorEle2_2 = new QStandardItem(QString("0...%1").arg(eleCppList->size()));
    vectorEle2_2->setData("VECTOR_SIZE", Qt::UserRole + 10);
    vectorEle2_2->setToolTip(vectorEle2_2->text());
    vectorEle2_2->setData(tmpItemInfo, Qt::UserRole + 5);
    vectorEle1_1->appendRow({vectorEle2_1, vectorEle2_2});
    if(eleCppList->size() == 0) return;
    int i = 0;
    for(auto &vectorEle : *eleCppList)
    {
        QString tmoItemInfoStr = tmpItemInfo + QString("[%1]").arg(i);
        vectorEle2_1->setData(tmoItemInfoStr, Qt::UserRole + 5);
        auto vecItemCategry = vectorEle->categry;
        switch (vecItemCategry)
        {
        case TYPE_REFERENCE:
        {
            auto typeItem_1 = new QStandardItem(QString("Item[%1]").arg(i));
            auto typeItem_2 = new QStandardItem(vectorEle->shortName.data());
            setTypeReferenceItemType(typeItem_1, vectorEle);
            setTypeReferenceItemType(typeItem_2, vectorEle);
            typeItem_1->setData(tmoItemInfoStr, Qt::UserRole + 5);
            typeItem_1->setData(24, Qt::UserRole + 20);
            vectorEle2_1->appendRow({typeItem_1, typeItem_2});
            i++;
            break;
        }
        case VECTOR:
        {
            makeVectorItem(vectorEle, vectorEle2_1, PARENT_IS_VECTOR, "", i++);
            break;
        }
        case STRUCTURE:
        {
            makeStructureItem(vectorEle, vectorEle2_1, PARENT_IS_VECTOR, "", i++);
            break;
        }
        case ARRAY:
        {
            makeArrayItem(vectorEle, vectorEle2_1, PARENT_IS_VECTOR, "", i++);
            break;
        }
        case STRING:
        {
            auto strItem=new QStandardItem(QString("Item[%1]").arg(i));
            strItem->setData(25,Qt::UserRole+20);
            strItem->setData("STRING",Qt::UserRole+21);
            vectorEle2_1->appendRow(strItem);
            break;
        }
        default:
        {
            break;
        }
        }
    }
}

void PanelSiganalDisplayDialog::makeArrayItem(std::shared_ptr<Cpp> cpp, QStandardItem *parentItem, ParentItemType pItemType, const QString &cppName, int index)
{
    QString tmpItemInfo = parentItem->data(Qt::UserRole + 5).toString();
    QString itemInfo;
    auto arraySize = cpp->arraySize;
    QStandardItem *arrayEle1_1 = nullptr;
    if(pItemType == PARENT_IS_NULL)
    {
        arrayEle1_1 = new QStandardItem(QString("Value{min=0,max=%1}").arg(arraySize));
        itemInfo = cpp->shortName.data();
    }
    else if(pItemType == PARENT_IS_VECTOR || pItemType == PARENT_IS_ARRAY)
    {
        arrayEle1_1 = new QStandardItem(QString("Item[%1]{min=0,max=%2}").arg(index).arg(arraySize));
        itemInfo = cpp->shortName.data();
        tmpItemInfo.append(QString(".%1").arg(cpp->shortName.data()));
    }
    else
    {
        arrayEle1_1 = new QStandardItem(QString("%1{min=0,max=%2}").arg(cppName).arg(arraySize));
        itemInfo = cppName;
        tmpItemInfo.append(QString(".%1").arg(cppName));
    }
    arrayEle1_1->setToolTip(arrayEle1_1->text());
    auto eleCppList= cpp->subElements;
    if(eleCppList->size() == 0) return;
    auto eleCpp = eleCppList->at(0);
    QString vectorInfo2St;
    getVector2StName(cpp, vectorInfo2St);
    auto arrayEle1_2 = new QStandardItem(vectorInfo2St + QString("[%1]").arg(arraySize));
    arrayEle1_2->setToolTip(arrayEle1_2->text());
    parentItem->appendRow({arrayEle1_1, arrayEle1_2});
    auto arrayEle2_1 = new QStandardItem("Items");
    arrayEle2_1->setToolTip(arrayEle2_1->text());
    auto arrayEle2_2 = new QStandardItem(QString("0...%1").arg(arraySize));
    arrayEle2_2->setToolTip(arrayEle2_2->text());
    arrayEle1_1->appendRow({arrayEle2_1, arrayEle2_2});
    int i = 0;
    for(auto &arrayEle : *eleCppList)
    {
        QString tmoItemInfoStr = tmpItemInfo + QString("[%1]").arg(i);
        arrayEle2_1->setData(tmoItemInfoStr, Qt::UserRole + 5);
        auto vecItemCategry = arrayEle->categry;
        switch (vecItemCategry)
        {
        case TYPE_REFERENCE:
        {
            auto typeItem_1 = new QStandardItem(QString("Item[%1]").arg(i));
            auto typeItem_2 = new QStandardItem(eleCpp->shortName.data());
            setTypeReferenceItemType(typeItem_1, eleCpp);
            setTypeReferenceItemType(typeItem_2, eleCpp);
            typeItem_1->setData(tmoItemInfoStr, Qt::UserRole + 5);
            typeItem_1->setData(24, Qt::UserRole + 20);
            arrayEle2_1->appendRow({typeItem_1, typeItem_2});
            i++;
            break;
        }
        case VECTOR:
        {
            makeVectorItem(eleCpp, arrayEle2_1, PARENT_IS_ARRAY, "", i++);
            break;
        }
        case STRUCTURE:
        {
            makeStructureItem(eleCpp, arrayEle2_1, PARENT_IS_ARRAY, "", i++);
            break;
        }
        case ARRAY:
        {
            makeArrayItem(eleCpp, arrayEle2_1, PARENT_IS_ARRAY, "", i++);
            break;
        }
        case STRING:
        {
            auto strItem=new QStandardItem(QString("Item[%1]").arg(i));
            strItem->setData(25,Qt::UserRole+20);
            strItem->setData("STRING",Qt::UserRole+21);
            arrayEle2_1->appendRow(strItem);
            break;
        }
        default:
        {
            break;
        }

        }
    }
}

void PanelSiganalDisplayDialog::makeStructureItem(std::shared_ptr<Cpp> cpp, QStandardItem *parentItem, ParentItemType pItemType, const QString &cppName, int index)
{
    QString itemInfo;
    QStandardItem *structItem_1 = nullptr;
    QString tmpItemInfo = parentItem->data(Qt::UserRole + 5).toString();
    if(pItemType == PARENT_IS_NULL)
    {
        structItem_1 = new QStandardItem(cppName);
        itemInfo = cpp->shortName.data();
    }
    else if(pItemType == PARENT_IS_ARRAY || pItemType == PARENT_IS_VECTOR)
    {
        structItem_1 = new QStandardItem(QString("Item[%1]").arg(index));
        structItem_1->setData(parentItem->data(Qt::UserRole + 5), Qt::UserRole + 5);
        itemInfo = cpp->shortName.data();
    }
    else
    {
        structItem_1 = new QStandardItem(cppName);
        itemInfo = cppName;
    }
    structItem_1->setToolTip(structItem_1->text());
    QStandardItem *structItem_2 = new QStandardItem(cpp->shortName.data());
    structItem_2->setToolTip(structItem_2->text());
    parentItem->appendRow({structItem_1, structItem_2});
    auto subElements = cpp->subElements;
    structItem_1->setData(tmpItemInfo, Qt::UserRole + 5);
    for(auto &subEle : *subElements)
    {
        QString tmpItemInfoStr = tmpItemInfo + "." + subEle->structEleName.data();
        structItem_1->setData(tmpItemInfoStr, Qt::UserRole + 5);
        auto vecItemCategry = subEle->categry;
        switch (vecItemCategry)
        {
        case TYPE_REFERENCE:
        {
            auto typeItem_1 = new QStandardItem(subEle->structEleName.data());
            setTypeReferenceItemType(typeItem_1, subEle);
            typeItem_1->setData(tmpItemInfoStr, Qt::UserRole + 5);
            typeItem_1->setData(24, Qt::UserRole + 20);
            structItem_1->appendRow(typeItem_1);
            break;
        }
        case VECTOR:
        {
            makeVectorItem(subEle, structItem_1, PARENT_IS_STRUCTURE, subEle->shortName.data());
            break;
        }
        case STRUCTURE:
        {
            makeStructureItem(subEle, structItem_1, PARENT_IS_STRUCTURE, subEle->shortName.data());
            break;
        }
        case ARRAY:
        {
            makeArrayItem(subEle, structItem_1, PARENT_IS_STRUCTURE, subEle->shortName.data());
            break;
        }
        case STRING:
        {
            auto strItem=new QStandardItem(subEle->structEleName.data());
            strItem->setData(25,Qt::UserRole+20);
            strItem->setData("STRING",Qt::UserRole+21);
            structItem_1->appendRow(strItem);
            break;
        }
        default:
        {
            break;
        }

        }
    }
}

void PanelSiganalDisplayDialog::makeItemByCategory(std::shared_ptr<Cpp> cpp, QStandardItem *parentItem)
{
    auto fieldName = parentItem->text();
    auto category = cpp->categry;
    switch (category)
    {
    case TYPE_REFERENCE:
    {
        setTypeReferenceItemType(parentItem, cpp);
        parentItem->setData(24, Qt::UserRole + 20);
        break;
    }
    case VECTOR:
    {
        makeVectorItem(cpp, parentItem, PARENT_IS_NULL, fieldName);
        break;
    }
    case STRUCTURE:
    {
        makeStructureItem(cpp, parentItem, PARENT_IS_NULL, fieldName);
        break;
    }
    case ARRAY:
    {
        makeArrayItem(cpp, parentItem, PARENT_IS_NULL, fieldName);
        break;
    }
    case STRING:
    {
        parentItem->setData("STRING",Qt::UserRole+21);
    }
    default:
    {
        break;
    }
    }
}

void PanelSiganalDisplayDialog::getVector2StName(std::shared_ptr<Cpp> cpp, QString &scName)
{
    auto temCpp = cpp->elementTemplate;
    auto temCppCategory = temCpp->categry;
    switch (temCppCategory)
    {
    case TYPE_REFERENCE:
    {
        auto type = temCpp->type;
        switch (type)
        {
        case bool_type:
        {
            scName = "bool";
            break;
        }
        case uint8_t_type:
        {
            scName = "uint8";
            break;
        }
        case int8_t_type:
        {
            scName = "int8";
            break;
        }
        case uint16_t_type:
        {
            scName = "uint16";
            break;
        }
        case int16_t_type:
        {
            scName = "int16";
            break;
        }
        case uint32_t_type:
        {
            scName = "uint32";
            break;
        }
        case int32_t_type:
        {
            scName = "int32";
            break;
        }
        case uint64_t_type:
        {
            scName = "uint64";
            break;
        }
        case int64_t_type:
        {
            scName = "int64";
            break;
        }
        case float_type:
        {
            scName = "float";
            break;
        }
        case double_type:
        {
            scName = "double";
            break;
        }
        default:
        {
            scName = "unknow";
            break;
        }
        }
        break;
    }
    case VECTOR:
    {
        scName = temCpp->shortName.data();
        break;
    }
    case STRUCTURE:
    {
        scName = temCpp->shortName.data();
        break;
    }
    case ARRAY:
    {
        scName = temCpp->shortName.data();
        break;
    }
    case STRING:
    {
        scName = temCpp->shortName.data();
        break;
    }
    default:
    {
        break;
    }
    }
}

void PanelSiganalDisplayDialog::makeItemFieldInfo(QStandardItem *item, QStandardItem *parentItem, const QString &info)
{
    QString parentItemInfo = parentItem->data(Qt::UserRole + 5).toString();
    item->setData(parentItemInfo + "." + info, Qt::UserRole + 5);
}

void PanelSiganalDisplayDialog::setTypeReferenceItemType(QStandardItem *item, std::shared_ptr<Cpp> cpp)
{
    item->setToolTip(item->text());
    auto method = cpp->computhed;
    auto methodType = method->category;
    switch (methodType)
    {
    case Identical_Type:
    case Linear_Type:
    {
        item->setData(signalType::signalContinuous, Qt::UserRole + 2); // 用作过滤
        break;
    }
    case TextTable_Type:
    {
        item->setData(signalType::signalDiscrete, Qt::UserRole + 2);
        break;
    }
    default:
    {
        item->setData(signalType::noSiganl, Qt::UserRole + 2);
        break;
    }
    }
    item->setData(QVariant::fromValue(cpp), Qt::UserRole + 22);
    item->setData("Number", Qt::UserRole + 21);
}

void PanelSiganalDisplayDialog::updateItemVisable()
{
    showEsPanelSiganelDisDialog(m_type);
}

void PanelSiganalDisplayDialog::setItemFlagsRecursively(QStandardItem *rootItem, signalType type, bool enableItem)
{
    if (!rootItem) return;

    bool valueMatches=(rootItem->data(Qt::UserRole + 2).toInt()==type);
    if(rootItem->data(Qt::UserRole + 2).toString()=="VECTOR_SIZE")
    {
        valueMatches=false;
    }
    if (valueMatches&&rootItem->rowCount()==0&&rootItem->column()==0)
    {
        QStandardItem* parent=rootItem->parent();
        if (!parent) return;
        int row=rootItem->row();
        for (int col=0;col<parent->columnCount();++col)
        {
            QStandardItem* siblingItem=parent->child(row,col);
            if (siblingItem)
            {
                if (enableItem)
                {
                    siblingItem->setFlags(siblingItem->flags()|Qt::ItemIsEnabled|Qt::ItemIsSelectable);
                    siblingItem->setData(QVariant(),Qt::ForegroundRole); // 恢复默认文本颜色
                }
                else
                {
                    // 禁用节点并禁止选择
                    siblingItem->setFlags(siblingItem->flags()&~Qt::ItemIsEnabled&~Qt::ItemIsSelectable);
                    siblingItem->setData(QColor(Qt::gray), Qt::ForegroundRole); // 设置灰色文本
                }
            }
        }
    }
    // 递归处理所有子节点
    for (int row=0;row<rootItem->rowCount();++row)
    {
        QStandardItem* childItem=rootItem->child(row,0);
        if (childItem)
            setItemFlagsRecursively(childItem,type,enableItem);
    }
}

QStandardItem *PanelSiganalDisplayDialog::findItemByUserRoleData(QStandardItem *item, const QString &itemInfo)
{
    // 检查当前节点
        if (item && item->data(Qt::UserRole + 5).toString() == itemInfo && !item->hasChildren())
        {
            return item;
        }
        // 当前节点不匹配，递归检查子节点
        if (item && item->hasChildren())
        {
            for (int row = 0; row < item->rowCount(); ++row)
            {
                for (int col = 0; col < item->columnCount(); ++col)
                {
                    QStandardItem *child = item->child(row, col);
                    if (child)
                    {
                        QStandardItem *result = findItemByUserRoleData(child, itemInfo);
                        if (result)
                        {
                            return result; // 找到匹配的子节点，立即返回
                        }
                    }
                }
            }
        }
        // 未找到匹配节点
        return nullptr;
}

 void PanelSiganalDisplayDialog::setTextNodeEnable()
{
    if(!m_ethRootItem)
        return;
    setRecursiveTextNodeEnable(m_ethRootItem);
}

void PanelSiganalDisplayDialog::setRecursiveTextNodeEnable(QStandardItem *item)
{
    if(!item) return;  // 空指针检查

        // 处理叶子节点（仅判断是否为叶子节点，去掉column()判断，或根据实际需求保留）
        if(item->rowCount() == 0)  // 仅判断是否为叶子节点（无子项）
        {
            QString typeFlag = item->data(Qt::UserRole+21).toString().toUpper();  // 统一转为大写，避免大小写问题
            QStandardItem* parent = item->parent();
            if(!parent) return;

            int row = item->row();
            // 处理同一行的所有列
            for(int col = 0; col < parent->columnCount(); ++col)
            {
                QStandardItem* siblingItem = parent->child(row, col);
                if(!siblingItem) continue;

                // 基于siblingItem自身的标志修改，而非当前item
                if(typeFlag == "NUMBER")
                {
                    siblingItem->setFlags(siblingItem->flags() & ~Qt::ItemIsEnabled & ~Qt::ItemIsSelectable);
                }
                else // 统一大写，与toUpper()对应
                {
                    siblingItem->setFlags(siblingItem->flags() | Qt::ItemIsEnabled | Qt::ItemIsSelectable);
                }
            }
        }

        // 递归处理子项（修正参数，传入子项tmpItem）
        int rowCount = item->rowCount();
        for(int i = 0; i < rowCount; ++i)
        {
            QStandardItem* tmpItem = item->child(i, 0);  // 获取子项
            if(tmpItem)
                setRecursiveTextNodeEnable(tmpItem);  // 传入子项，而非当前item
        }
}

void PanelSiganalDisplayDialog::setNumberNodeEnable()
{
    if(!m_ethRootItem)
        return;
    setRecursiveNumberNodeEnable(m_ethRootItem);
}

void PanelSiganalDisplayDialog::setRecursiveNumberNodeEnable(QStandardItem *item)
{
    if(!item) return;
    if(item->rowCount()==0&&item->column()==0)
    {
        QString typeFlag=item->data(Qt::UserRole+21).toString();
        QStandardItem* parent=item->parent();
        if (!parent) return;
        int row=item->row();
        for (int col=0;col<parent->columnCount();++col)
        {
            QStandardItem* siblingItem=parent->child(row,col);
            if(!siblingItem)
                continue;
            if(typeFlag=="STRING")
                siblingItem->setFlags(siblingItem->flags()&~Qt::ItemIsEnabled&~Qt::ItemIsSelectable);
            else
                siblingItem->setFlags(siblingItem->flags()|Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        }
    }
    int rowCount=item->rowCount();
    for(int i=0;i<rowCount;i++)
    {
        QStandardItem *tmpItem=item->child(i,0);
        if(tmpItem)
            setRecursiveTextNodeEnable(item);
    }
}

void PanelSiganalDisplayDialog::setAllNodenable()
{
    if(!m_ethRootItem)
        return;
    setRecursiveAllNodenable(m_ethRootItem);
}

void PanelSiganalDisplayDialog::setRecursiveAllNodenable(QStandardItem *item)
{
    if(!item) return;
    if(item->rowCount()==0&&item->column()==0)
    {
        QString typeFlag=item->data(Qt::UserRole+21).toString();
        QStandardItem* parent=item->parent();
        if (!parent) return;
        int row=item->row();
        for (int col=0;col<parent->columnCount();++col)
        {
            QStandardItem* siblingItem=parent->child(row,col);
            if(!siblingItem)
                continue;
            siblingItem->setFlags(siblingItem->flags()|Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        }
    }
    int rowCount=item->rowCount();
    for(int i=0;i<rowCount;i++)
    {
        QStandardItem *tmpItem=item->child(i,0);
        if(tmpItem)
            setRecursiveTextNodeEnable(item);
    }
}

SelectedResult PanelSiganalDisplayDialog::getAllResult()
{
    signalInfo sigInfo;
    if(exec() != QDialog::Accepted)
        return std::make_pair(false,sigInfo);
    QModelIndexList indexes = ui->treeView->selectionModel()->selection().indexes();

    QString vname;
    QString signame;
    quint32 id = 0;

    for(const auto &index : indexes)
    {
        if(index.column() != 0)
            continue;

        QModelIndex sourceIndex = m_sortModel->mapToSource(index);
        if(!sourceIndex.isValid())
            continue;

        QModelIndex sourceIndexC0 = sourceIndex.sibling(sourceIndex.row(), 0);
        if(!sourceIndexC0.isValid())
            continue;

        QStandardItem *item = m_model->itemFromIndex(sourceIndexC0);
        if(23==item->data(Qt::UserRole+20).toInt())
        {

            sigInfo.m_sysVarName=item->text();
            return std::make_pair(true,sigInfo);
        }
        else if(24 == item->data(Qt::UserRole + 20).toInt())
        {
            fillSomeIpFieldInfo(sigInfo, item);
            return std::make_pair(true,sigInfo);
        }
        else if(25 == item->data(Qt::UserRole + 20).toInt())
        {
            auto fieldItem=getFieldItem(item);
            auto fileName=fieldItem->data(Qt::UserRole + 3).toString();
            auto itemInfo=item->data(Qt::UserRole + 5).toString();
            sigInfo.m_itemInfo=itemInfo;
            sigInfo.m_instanceName=itemInfo.split('.').at(0);
            sigInfo.m_fieldName=fieldItem->text();
            sigInfo.m_fileName=fileName;
            QStringList pathList = itemInfo.split('.');
            pathList.pop_front();
            sigInfo.m_interfaceName = AppSingleton<ArxmlServiceInfo>::instance().getInterfaceStrByInsName(sigInfo.m_fileName, sigInfo.m_instanceName);
            pathList.push_front(sigInfo.m_interfaceName);
            sigInfo.m_pathName=pathList.join('.');
            sigInfo.m_serviceId=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(sigInfo.m_fileName, sigInfo.m_instanceName)->serviceInterfaceId;
            return std::make_pair(true,sigInfo);
        }
        else
        {
            QVariant var = item->data(Qt::UserRole + 1);
            if(!var.isValid())
                continue;

            QStandardItem *p = item->parent();
            while(p != nullptr)
            {
                vname = p->text();
                p = p->parent();
            }

            // 获取信号名称和ID
            signame = sourceIndexC0.data().toString();
            id = var.value<quint32>();
        }
    }
    fillSignalInfo(sigInfo, vname, signame, id);
    return std::make_pair(true,sigInfo);
}

SelectSignalGroupResult PanelSiganalDisplayDialog::getSignalGroup()
{
    QMap<QString,QList<signalInfo>> sigInfoList;
    if(exec() != QDialog::Accepted)
        return std::make_pair(false,sigInfoList);

    QModelIndexList indexes = ui->treeView->selectionModel()->selection().indexes();

    QString signalGroupName;
    QString vname;
    quint32 id = 0;

    for(const auto &index : indexes)
    {
        if(index.column() != 0)
            continue;

        QModelIndex sourceIndex = m_sortModel->mapToSource(index);
        if(!sourceIndex.isValid())
            continue;

        QModelIndex sourceIndexC0 = sourceIndex.sibling(sourceIndex.row(), 0);
        if(!sourceIndexC0.isValid())
            continue;

        QStandardItem *item = m_model->itemFromIndex(sourceIndexC0);
        QVariant var = item->data(Qt::UserRole + 1);
        if(!var.isValid())
            continue;

        QStandardItem *p = item->parent();

        //获取信号组名
        signalGroupName = p->text();
        sigInfoList.insert(signalGroupName,QList<signalInfo>());

        //获取vchnname
        while(p != nullptr)
        {
            vname = p->text();
            p = p->parent();
        }
        \
        //获取id
        id = var.value<quint32>();

        p = item->parent();
        for(int i = 0;i < p->rowCount(); ++i)
        {
            QStandardItem *childItem = p->child(i);
            if(childItem)
            {
                signalInfo info;
                fillSignalInfo(info, vname, childItem->text(), id);
                sigInfoList[signalGroupName].append(info);
            }
        }
    }
    return std::make_pair(true,sigInfoList);
}
