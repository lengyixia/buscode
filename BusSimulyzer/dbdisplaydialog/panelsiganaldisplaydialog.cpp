#include "panelsiganaldisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "databasemanager.h"
#include "utils.h"
#include "lasaLog.h"
#include "bscore.h"
#include "etharxmlserviceinfo.h"
#include "appsingleton.h"
#include "AutosarArxmlLib.h"
#include "AutosarArxmlHandle.h"
#include "dbdisplaytreeitem.h"
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include <DBCHelper.h>
#include <QVariant>
#include <QTimer>

Q_DECLARE_METATYPE(std::shared_ptr<Cpp>)

#define IDENTIFIER_ROLE Qt::UserRole + 1 // 该UserRole用于存储消息id
#define SIGNAL_TYPE Qt::UserRole + 2 // 标识信号是连续量还是离散量
#define SIGNAL_PROTOCOL Qt::UserRole + 3 // 标识信号是CAN、LIN、Flexray、Ethernet或者系统变量
#define SYSTEMVARANDSOMEIP_TYPE Qt::UserRole + 4 // 标识系统变量为数值类型还是字符串类型
#define SOMEIP_ITEMTYPE Qt::UserRole + 5 // 标识SOMEIP信号有关节点类型interface、instance、file
#define RESTORE_FILENAME Qt::UserRole + 6 // 标识该节点通过枚举值存储Arxml文件名称
#define RESTORE_INTERFACENAME Qt::UserRole + 7 // 标识该节点通过枚举值存储interface名称
#define RESTORE_ITEMPATH Qt::UserRole + 8 // 标识该节点通过枚举值存储节点路径
#define RESTORE_CPPSTRUCT Qt::UserRole + 9 // 标识该节点通过枚举值存储cpp结构体

enum SIGNALPROTOCOL_ENUM
{
    SYSTEMVAR=1, SOMEIP_STRING, SOMEIP_TYPEREFERENCE
};

enum SYSTEMVARANDSOMEIP_ENUM
{
    STRING_TYPE=1, NUMBER_TYPE
};

enum SOMEIP_ITEMTYPE_ENUM
{
    FILE_ITEM=1, INTERFACE_ITEM, INSTANCE_ITEM, FIELD_ITEM, VECTORSIZE_ITEM
};

PanelSiganalDisplayDialog::PanelSiganalDisplayDialog(QWidget *parent)
    : DbDisplayDialog(parent)
{
    ui->treeView->setSelectionMode(QAbstractItemView::ExtendedSelection);

    // 设置选择模式和行为，目前设置为只选择一个，后续需要选择多个再修改（jyq）
    ui->treeView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->treeView->setSelectionBehavior(QAbstractItemView::SelectRows);
    setWindowTitle(tr("Signal Select"));

    auto &arxmlInfo = AppSingleton<ArxmlServiceInfo>::instance();
    connect(&arxmlInfo, &ArxmlServiceInfo::arxmlFileUpdate, this, &DbDisplayDialog::onDatabaseUpdate);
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
        auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(CAN,vname));
        if(isArxml)
        {
            auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(vname);
            auto signal=AutosarArxmlHandle->getCanSignalByName(signame.toUtf8().data());
            if(!signal)
                return;
            double rawvalue=signal->getInitValue();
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
        auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,vname));
        if(isArxml)
        {
            auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(vname);
            auto [signal,flexrayFrame]=AutosarArxmlHandle->findFlexraySignalAndFrameByName(signame.toUtf8().data());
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
    auto &arxmlService{AppSingleton<ArxmlServiceInfo>::instance()};
    double defaultvalue{0.0};
    auto fieldItem{findFieldItem(item)};
    if (!fieldItem)
        return;
    auto filename{fieldItem->data(RESTORE_FILENAME).toString()};
    auto iteminfo{item->data(RESTORE_ITEMPATH).toString()};
    sigInfo.m_itemInfo=iteminfo;
    sigInfo.m_instanceName=iteminfo.split('.').at(0);
    sigInfo.m_fieldName=fieldItem->text();
    sigInfo.m_fileName=filename;

    QStringList pathList{iteminfo.split('.')};
    pathList.pop_front();
    auto interfaceStr{arxmlService.getInterfaceStrByInsName(sigInfo.m_fileName, sigInfo.m_instanceName)};
    sigInfo.m_interfaceName=interfaceStr;
    pathList.push_front(sigInfo.m_interfaceName);
    sigInfo.m_pathName = pathList.join('.');
    auto serviceinterface{AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(sigInfo.m_fileName, sigInfo.m_instanceName)};
    if(!serviceinterface)
        return;
    sigInfo.m_serviceId = serviceinterface->serviceInterfaceId;
    auto cpp{item->data(RESTORE_CPPSTRUCT).value<std::shared_ptr<Cpp>>()};
    if(!cpp)
        return;
    sigInfo.m_cpp = cpp;
    auto compumethod{cpp->computhed};
    auto methodCategory{compumethod->category};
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
    auto instanceType{AppSingleton<ArxmlServiceInfo>::instance().getInstanceType(filename, iteminfo.split('.').at(0))};
    if(instanceType == PROVIDED_INSTANCE)
    {
        auto pInstancee{AppSingleton<ArxmlServiceInfo>::instance().getProvidedInstanceByPIName(filename, iteminfo.split('.').at(0))};
        if(pInstancee == nullptr) return;
        sigInfo.m_serviceInstanceId = pInstancee->serviceInstanceId;
    }
    else if(instanceType == REQUIRED_INSTANCE)
    {
        auto rInstancee = AppSingleton<ArxmlServiceInfo>::instance().getRequiredInstanceByRIName(filename, iteminfo.split('.').at(0));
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
        QString tmp = QString::number(defaultvalue, 'f', 6);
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
            if(signal->name()==groupName)
            {
                for(const auto &message : signal->m_signals)
                {
                    fillSignalInfo(tmp,vname,message->name(),id);
                    sigGroup[groupName].append(tmp);
                }
            }
        }
        auto &frames{network->m_frames};
        foreach(auto &frame,frames)
        {
            if(frame->name()==groupName)
            {
                for(const auto &message : frame->m_signals)
                {
                    fillSignalInfo(tmp,vname,message->name(),id);
                    sigGroup[groupName].append(tmp);
                }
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
            setItemVisibilityFlags(sysVarItem, sysVarItem->data(SYSTEMVARANDSOMEIP_TYPE).toUInt()!=STRING_TYPE);
        }
        break;
    case SysVarType::String:
        for(int i{0};i!=m_sysVarRootItem->rowCount();++i)
        {
            auto &&sysVarItem{m_sysVarRootItem->child(i)};
            setItemVisibilityFlags(sysVarItem, sysVarItem->data(SYSTEMVARANDSOMEIP_TYPE).toString()==STRING_TYPE);
        }
        break;
    default:
        //显示所有...
        break;
    }
 }

void PanelSiganalDisplayDialog::setItemsVisibility(int row1, bool visible, signalType type)
{
    for (int row = 0; row < m_model->rowCount(); ++row)
    {
        QStandardItem *item = m_model->item(row, 0)->child(row1,0);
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
    if (item->data(SIGNAL_TYPE) == type)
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

void PanelSiganalDisplayDialog::setSysVarShowType(const SysVarType &showType)
{
    m_sysVarShowType=showType;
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
        if(chn.type==ETHERNET)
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
        if(chn.type==CAN)
        {
            createCanMessageItem(chnNameItem);
            createCanMessageSigGroupItem(chnNameItem);
        }
        else if(chn.type==LIN)
        {
            //后续需要lin panel再添加...
        }
        else if(chn.type==FLEXRAY)
        {
            createFrxMessageItem(chnNameItem);
            createFxrMessageSigGroupItem(chnNameItem);
        }
        else Q_ASSERT(false);
    }
    if(hasEth)
    {
        QStandardItem *chnNameItem{createNodeItemAndSetParamit("Eth")};
        m_ethRootItem=chnNameItem;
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
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(CAN,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(chnNameItem->text());
        QStandardItem *messagesItem = createNodeItemAndSetParamit("Discrete Signals");
        chnNameItem->appendRow(messagesItem);
        auto canFrames = AutosarArxmlHandle->getAllCanFrames();
        for(const auto &canFrameMp : canFrames)
        {
            auto canFrame = canFrameMp.second;
            if(!canFrame)
                continue;
            QStandardItem *msgItem = createNodeItemAndSetParamit(canFrame->name.data());
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(), 2, new QStandardItem(Utils::Base::formatHexNum(canFrame->identifier)));
            for(const auto &pdu : canFrame->containPdus)
            {
                for(const auto &signal : pdu->containSignals)
                {
                    if(!signal->isDiscrete())
                        continue;
                    QList<UserRolePair> userRoles;
                    userRoles.append({IDENTIFIER_ROLE, canFrame->identifier});
                    QStandardItem *signalItem = createNodeItemAndSetParamit(signal->name.data(), userRoles);
                    msgItem->appendRow(signalItem);
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
        QStandardItem *messagesItem = createNodeItemAndSetParamit("Discrete Signals");
        chnNameItem->appendRow(messagesItem);
        for(const auto &message : network->messages)
        {
            QStandardItem *msgItem = createNodeItemAndSetParamit(message->name);
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->id)));
            for(const auto &sig : message->m_signals)
            {
                if(sig->getValueDescriptionTextAll().size() < 2)
                {
                    continue;
                }
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, message->id});
                QStandardItem *signalItem = createNodeItemAndSetParamit(sig->name, userRoles);
                msgItem->appendRow(signalItem);
            }
        }
    }
}

//模拟量
void PanelSiganalDisplayDialog::createCanMessageSimulationItem(QStandardItem *chnNameItem)
{
    auto isArxml = AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(CAN,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle = AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(chnNameItem->text());
        QStandardItem *messagesItem = createNodeItemAndSetParamit("Analog Signals");
        chnNameItem->appendRow(messagesItem);
        auto canFrames{AutosarArxmlHandle->getAllCanFrames()};
        for(const auto &canFrameMp : canFrames)
        {
            auto canFrame=canFrameMp.second;
            if(!canFrame)
                continue;
            QStandardItem *msgItem = createNodeItemAndSetParamit(canFrame->name.data());
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(canFrame->identifier)));
            for(const auto &pdu:canFrame->containPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    QList<UserRolePair> userRoles;
                    userRoles.append({IDENTIFIER_ROLE, canFrame->identifier});
                    QStandardItem *signalItem = createNodeItemAndSetParamit(signal->name.data(), userRoles);
                    msgItem->appendRow(signalItem);
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
        QStandardItem *messagesItem = createNodeItemAndSetParamit("Analog Signals");
        chnNameItem->appendRow(messagesItem);
        for(const auto &message : network->messages)
        {
            QStandardItem *msgItem = createNodeItemAndSetParamit(message->name);
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->id)));
            for(const auto &sig : message->m_signals)
            {
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, message->id});
                QStandardItem *signalItem = createNodeItemAndSetParamit(sig->name, userRoles);
                msgItem->appendRow(signalItem);
            }
        }
    }
}

//信号组
void PanelSiganalDisplayDialog::createCanMessageSigGroupItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(CAN,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(chnNameItem->text());
        QList<UserRolePair> userRoles;
        userRoles.append({SIGNAL_TYPE, signalType::signalGroup});
        QStandardItem *messagesItem = createNodeItemAndSetParamit("Signal Groups", userRoles);
        chnNameItem->appendRow(messagesItem);
        auto canFrames = AutosarArxmlHandle->getAllCanFrames();
        for(const auto &canFrameMp : canFrames)
        {
            auto canFrame = canFrameMp.second;
            if(!canFrame)
                continue;
            if(canFrame->hasSignalGroup())
            {
                QStandardItem *msgItem = createNodeItemAndSetParamit(canFrame->name.data());
                messagesItem->appendRow(msgItem);
                messagesItem->setChild(msgItem->index().row(), 2, new QStandardItem(Utils::Base::formatHexNum(canFrame->identifier)));
                for(const auto &pdu:canFrame->containPdus)
                {
                    for(const auto &signalGroup:pdu->containSignalGroups)
                    {
                        userRoles.clear();
                        userRoles.append({IDENTIFIER_ROLE, canFrame->identifier});
                        QStandardItem *groupItem = createNodeItemAndSetParamit(signalGroup->name.data(), userRoles);
                        msgItem->appendRow(groupItem);
                        for(const auto &signal:signalGroup->containSignals)
                        {
                            QStandardItem *signalItem = createNodeItemAndSetParamit(signal->name.data(), userRoles);
                            groupItem->appendRow(signalItem);
                        }
                    }
                }
            }
        }
    }
    else
    {
        QList<UserRolePair> userRoles;
        userRoles.append({SIGNAL_TYPE, signalType::signalGroup});
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
        QStandardItem *messagesItem = createNodeItemAndSetParamit("Signal Groups", userRoles);
        chnNameItem->appendRow(messagesItem);
        for(const auto &message : network->messages)
        {
            if(message->signalGroups.size() !=0 )
            {
                QStandardItem *msgItem = createNodeItemAndSetParamit(message->name);
                messagesItem->appendRow(msgItem);
                messagesItem->setChild(msgItem->index().row(), 2, new QStandardItem(Utils::Base::formatHexNum(message->id)));
                for(const auto &sig : message->signalGroups)
                {
                    userRoles.clear();
                    userRoles.append({IDENTIFIER_ROLE, message->id});
                    QStandardItem *signalItem = createNodeItemAndSetParamit(sig.name, userRoles);
                    msgItem->appendRow(signalItem);
                    for(const auto &signal : sig.signal)
                    {
                        userRoles.clear();
                        userRoles.append({IDENTIFIER_ROLE, sig.messageId});
                        QStandardItem *signalGroupItem = createNodeItemAndSetParamit(signal, userRoles);
                        signalItem->appendRow(signalGroupItem);
                    }
                }
            }
        }
    }
}

void PanelSiganalDisplayDialog::createCanSignalItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(CAN,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(chnNameItem->text());
        QStandardItem *signalsItem=createNodeItemAndSetParamit("Signals");
        chnNameItem->appendRow(signalsItem);
        auto canFrames=AutosarArxmlHandle->getAllCanFrames();
        for(const auto &canFrameMp:canFrames)
        {
            auto canFrame=canFrameMp.second;
            if(!canFrame)
                continue;
            for(const auto &pdu:canFrame->containPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    QList<UserRolePair> userRoles;
                    userRoles.append({IDENTIFIER_ROLE, canFrame->identifier});
                    QStandardItem *sigItem=createNodeItemAndSetParamit(signal->name.data(), userRoles);
                    signalsItem->appendRow(sigItem);
                    signalsItem->setChild(sigItem->index().row(), 2, new QStandardItem(Utils::Base::formatHexNum(canFrame->identifier)));
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
        QStandardItem *signalsItem = createNodeItemAndSetParamit("Signals");
        chnNameItem->appendRow(signalsItem);
        for(const auto &message : network->messages)
        {
            for(const auto &sig : message->m_signals)
            {
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, message->id});
                QStandardItem *sigItem = createNodeItemAndSetParamit(sig->name, userRoles);
                signalsItem->appendRow(sigItem);
                signalsItem->setChild(sigItem->index().row(), 2, new QStandardItem(Utils::Base::formatHexNum(message->id)));
            }
        }
    }
}

void PanelSiganalDisplayDialog::createCanMessageItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(CAN,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(chnNameItem->text());
        QStandardItem *messagesItem=createNodeItemAndSetParamit("Messages");
        chnNameItem->appendRow(messagesItem);
        for(const auto &canFrameMp:AutosarArxmlHandle->getAllCanFrames())
        {
            auto canFrame=canFrameMp.second;
            QStandardItem *msgItem=createNodeItemAndSetParamit(canFrame->name.data());
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(), 2, new QStandardItem(Utils::Base::formatHexNum(canFrame->identifier)));
            for(const auto &pdu:canFrame->containPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    auto isDiscrete=signal->isDiscrete();
                    if(!isDiscrete)
                    {
                        QList<UserRolePair> userRoles;
                        userRoles.append({IDENTIFIER_ROLE, canFrame->identifier});
                        userRoles.append({SIGNAL_TYPE, signalType::signalContinuous});
                        QStandardItem *signalItem = createNodeItemAndSetParamit(signal->name.data(), userRoles);
                        msgItem->appendRow(signalItem);
                    }
                    else
                    {
                        QList<UserRolePair> userRoles;
                        userRoles.append({IDENTIFIER_ROLE, canFrame->identifier});
                        userRoles.append({SIGNAL_TYPE, signalType::signalDiscrete});
                        QStandardItem *signalItem = createNodeItemAndSetParamit(signal->name.data(), userRoles);
                        msgItem->appendRow(signalItem);
                    }
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
        QStandardItem *messagesItem = createNodeItemAndSetParamit("Messages");
        chnNameItem->appendRow(messagesItem);
        for(const auto &message : network->messages)
        {
            QStandardItem *msgItem = createNodeItemAndSetParamit(message->name);
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(), 2, new QStandardItem(Utils::Base::formatHexNum(message->id)));
            for(const auto &sig : message->m_signals)
            {
                if(sig->getValueDescriptionTextAll().size() < 2)
                {
                    QList<UserRolePair> userRoles;
                    userRoles.append({IDENTIFIER_ROLE, message->id});
                    userRoles.append({SIGNAL_TYPE, signalType::signalContinuous});
                    QStandardItem *signalItem = createNodeItemAndSetParamit(sig->name, userRoles);
                    msgItem->appendRow(signalItem);
                }else
                {
                    QList<UserRolePair> userRoles;
                    userRoles.append({IDENTIFIER_ROLE, message->id});
                    userRoles.append({SIGNAL_TYPE, signalType::signalDiscrete});
                    QStandardItem *signalItem = createNodeItemAndSetParamit(sig->name, userRoles);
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
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(chnNameItem->text());
        if(!AutosarArxmlHandle)
            return;
        QStandardItem *messagesItem = createNodeItemAndSetParamit("Discrete Signals");
        chnNameItem->appendRow(messagesItem);
        auto flexrayFrames=AutosarArxmlHandle->getAllFlexrayFrames();
        for(const auto &flexrayFrameMp:flexrayFrames)
        {
            auto flexrayFrame=flexrayFrameMp.second;
            QStandardItem *msgItem=createNodeItemAndSetParamit(flexrayFrame->name.data());
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(), 2, new QStandardItem(Utils::Base::formatHexNum(flexrayFrame->slotId)));
            for(const auto &pdu:flexrayFrame->containPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    if(!signal->isDiscrete())
                        continue;
                    QList<UserRolePair> userRoles;
                    userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(flexrayFrame->slotId,flexrayFrame->offset,flexrayFrame->repetation))});
                    QStandardItem *signalItem=createNodeItemAndSetParamit(signal->name.data(), userRoles);
                    msgItem->appendRow(signalItem);
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
        QStandardItem *messagesItem = createNodeItemAndSetParamit("Discrete Signals");
        chnNameItem->appendRow(messagesItem);
        for(const auto &message : network->m_frames)
        {
            QStandardItem *msgItem = createNodeItemAndSetParamit(message->name());
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->m_slotId)));
            for(const auto &sig : message->m_signals)
            {
                if(sig->getValueDescriptionTextAll().size() < 2)
                {
                    continue;
                }
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(message->m_slotId, message->m_baseCycle, message->m_cycleRepetition))});
                QStandardItem *signalItem = createNodeItemAndSetParamit(sig->name(), userRoles);
                msgItem->appendRow(signalItem);
            }
        }
    }
}

//模拟量
void PanelSiganalDisplayDialog::createFxrMessageSimulationItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(chnNameItem->text());
        QStandardItem *messagesItem=createNodeItemAndSetParamit("Analog Signals");
        chnNameItem->appendRow(messagesItem);
        auto flexrayFrames=AutosarArxmlHandle->getAllFlexrayFrames();
        for(const auto &flexrayFrameMp:flexrayFrames)
        {
            auto flexrayFrame=flexrayFrameMp.second;
            if(!flexrayFrame)
                continue;
            QStandardItem *msgItem=createNodeItemAndSetParamit(flexrayFrame->name.data());
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(flexrayFrame->slotId)));
            for(const auto &pdu:flexrayFrame->containPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    QList<UserRolePair> userRoles;
                    userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(flexrayFrame->slotId,flexrayFrame->offset,flexrayFrame->repetation))});
                    QStandardItem *signalItem=createNodeItemAndSetParamit(signal->name.data(), userRoles);
                    msgItem->appendRow(signalItem);
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
        QStandardItem *messagesItem = createNodeItemAndSetParamit("Analog Signals");
        chnNameItem->appendRow(messagesItem);
        for(const auto &message : network->m_frames)
        {
            QStandardItem *msgItem = createNodeItemAndSetParamit(message->name());
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->m_slotId)));
            for(const auto &sig : message->m_signals)
            {
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(message->m_slotId, message->m_baseCycle, message->m_cycleRepetition))});
                QStandardItem *signalItem = createNodeItemAndSetParamit(sig->name(), userRoles);
                msgItem->appendRow(signalItem);
            }
        }
    }
}

//信号组
void PanelSiganalDisplayDialog::createFxrMessageSigGroupItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(chnNameItem->text());
        QStandardItem *messagesItem=createNodeItemAndSetParamit("Signal Groups");
        chnNameItem->appendRow(messagesItem);
        auto signalGroups=AutosarArxmlHandle->getAllFlexraySignalGroups();
        for(const auto &signalGroupMp:signalGroups)
        {
            auto signalGroup=signalGroupMp.second;
            if(!signalGroup)
                continue;
            QStandardItem *msgItem=createNodeItemAndSetParamit(signalGroup->name.data());
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem());
            for(const auto &signal:signalGroup->containSignals)
            {
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, QVariant()});
                QStandardItem *signalItem = createNodeItemAndSetParamit(signal->name.data(), userRoles);
                msgItem->appendRow(signalItem);
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
        QStandardItem *messagesItem = createNodeItemAndSetParamit("Signal Groups");
        chnNameItem->appendRow(messagesItem);
        for(const auto &message : network->m_signalGroups)
        {
            if(message->m_signals.size() != 0)
            {
                QStandardItem *msgItem = createNodeItemAndSetParamit(message->name());
                messagesItem->appendRow(msgItem);
                messagesItem->setChild(msgItem->index().row(),2,new QStandardItem());
                for(const auto &sig : message->m_signals)
                {
                    QList<UserRolePair> userRoles;
                    userRoles.append({IDENTIFIER_ROLE, QVariant()});
                    QStandardItem *signalItem = createNodeItemAndSetParamit(sig->name());
                    msgItem->appendRow(signalItem);
                }
            }
        }
    }
}

void PanelSiganalDisplayDialog::createFxrSignalItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(chnNameItem->text());
        if(!AutosarArxmlHandle)
            return;
        QStandardItem *signalsItem = createNodeItemAndSetParamit("Signals");
        chnNameItem->appendRow(signalsItem);
        for(const auto &flexrayFrameMp:AutosarArxmlHandle->getAllFlexrayFrames())
        {
            auto flexrayFrame=flexrayFrameMp.second;
            if(!flexrayFrame)
                continue;
            for(const auto &pdu:flexrayFrame->containPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    QList<UserRolePair> userRoles;
                    userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(flexrayFrame->slotId,flexrayFrame->offset,flexrayFrame->repetation))});
                    QStandardItem *sigItem=createNodeItemAndSetParamit(signal->name.data(), userRoles);
                    signalsItem->appendRow(sigItem);
                    signalsItem->setChild(sigItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(flexrayFrame->slotId)));
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
        QStandardItem *signalsItem = createNodeItemAndSetParamit("Signals");
        chnNameItem->appendRow(signalsItem);
        for(const auto &message : network->m_frames)
        {
            for(const auto &sig : message->m_signals)
            {
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(message->m_slotId, message->m_baseCycle, message->m_cycleRepetition))});
                QStandardItem *sigItem = createNodeItemAndSetParamit(sig->name());
                signalsItem->appendRow(sigItem);
                signalsItem->setChild(sigItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->m_slotId)));
            }
        }
    }
}

void PanelSiganalDisplayDialog::createFrxMessageItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(chnNameItem->text());
        if(!AutosarArxmlHandle)
            return;
        QStandardItem *messagesItem=createNodeItemAndSetParamit("Messages");
        chnNameItem->appendRow(messagesItem);
        for(const auto &flexrayFrameMp:AutosarArxmlHandle->getAllFlexrayFrames())
        {
            auto flexrayFrame=flexrayFrameMp.second;
            if(!flexrayFrame)
                continue;
            QStandardItem *msgItem=createNodeItemAndSetParamit(flexrayFrame->name.data());
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(flexrayFrame->slotId)));
            for(const auto &pdu:flexrayFrame->containPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    if(signal->isDiscrete())
                    {
                        QList<UserRolePair> userRoles;
                        userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(flexrayFrame->slotId,flexrayFrame->offset,flexrayFrame->repetation))});
                        userRoles.append({SIGNAL_TYPE, signalType::signalDiscrete});
                        QStandardItem *signalItem=createNodeItemAndSetParamit(signal->name.data(), userRoles);
                        msgItem->appendRow(signalItem);
                    }
                    else
                    {
                        QList<UserRolePair> userRoles;
                        userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(flexrayFrame->slotId,flexrayFrame->offset,flexrayFrame->repetation))});
                        userRoles.append({SIGNAL_TYPE, signalType::signalDiscrete});
                        QStandardItem *signalItem=createNodeItemAndSetParamit(signal->name.data(), userRoles);
                        msgItem->appendRow(signalItem);
                    }
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
        QStandardItem *messagesItem = createNodeItemAndSetParamit("Messages");
        chnNameItem->appendRow(messagesItem);
        for(const auto &message : network->m_frames)
        {
            QStandardItem *msgItem = createNodeItemAndSetParamit(message->name());
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->m_slotId)));
            for(const auto &sig : message->m_signals)
            {
                if(sig->getValueDescriptionTextAll().size() < 2)
                {
                    QList<UserRolePair> userRoles;
                    userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(message->m_slotId, message->m_baseCycle, message->m_cycleRepetition))});
                    userRoles.append({SIGNAL_TYPE, signalType::signalContinuous});
                    QStandardItem *signalItem = createNodeItemAndSetParamit(sig->name(), userRoles);
                    msgItem->appendRow(signalItem);
                }else
                {
                    QList<UserRolePair> userRoles;
                    userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(message->m_slotId, message->m_baseCycle, message->m_cycleRepetition))});
                    userRoles.append({SIGNAL_TYPE, signalType::signalDiscrete});
                    QStandardItem *signalItem = createNodeItemAndSetParamit(sig->name(), userRoles);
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
        QList<UserRolePair> userRoles;
        userRoles.append({SIGNAL_PROTOCOL, SYSTEMVAR});
        if(var.typeStr()=="String")
            userRoles.append({SYSTEMVARANDSOMEIP_TYPE, STRING_TYPE});
        else
            userRoles.append({SYSTEMVARANDSOMEIP_TYPE, NUMBER_TYPE});
        QStandardItem *msgItem = createNodeItemAndSetParamit(var.m_name, userRoles);
        sysVarRootItem->appendRow(msgItem);
    }
}

void PanelSiganalDisplayDialog::createSomeIpMessageItem(QStandardItem *chnNameItem)
{
    auto fileNmList{AppSingleton<ArxmlServiceInfo>::instance().getFileListLoaded()};
    for(auto &fileNm : fileNmList)
    {
        QList<UserRolePair> userRoles;
        userRoles.append({SOMEIP_ITEMTYPE, FILE_ITEM});
        QStandardItem *fileNmItem{createNodeItemAndSetParamit(fileNm, userRoles, true)};
        chnNameItem->appendRow(fileNmItem);
        auto interfaceNmList{AppSingleton<ArxmlServiceInfo>::instance().getInterfaceInformationStrsByFName(fileNm)};
        for(auto &interfaceNm : interfaceNmList)
        {
            auto pvsvInstanceList{AppSingleton<ArxmlServiceInfo>::instance().getPsvcStrByIName(fileNm, interfaceNm)};
            for(auto &psvInstanceNm : pvsvInstanceList)
            {
                userRoles.clear();
                userRoles.append({RESTORE_FILENAME, fileNm});
                userRoles.append({RESTORE_INTERFACENAME, interfaceNm});
                userRoles.append({RESTORE_ITEMPATH, psvInstanceNm});
                userRoles.append({SOMEIP_ITEMTYPE, INSTANCE_ITEM});
                QStandardItem *psvItem = createNodeItemAndSetParamit(psvInstanceNm, userRoles, true);
                fileNmItem->appendRow(psvItem);
                expandSomeIpInstanceItem(psvItem);
            }
            auto rvsvInstanceList{AppSingleton<ArxmlServiceInfo>::instance().getRsvcStrByIName(fileNm, interfaceNm)};
            for(auto &rsvInstanceNm : rvsvInstanceList)
            {
                userRoles.clear();
                userRoles.append({RESTORE_FILENAME, fileNm});
                userRoles.append({RESTORE_INTERFACENAME, interfaceNm});
                userRoles.append({RESTORE_ITEMPATH, rsvInstanceNm});
                userRoles.append({SOMEIP_ITEMTYPE, INSTANCE_ITEM});
                QStandardItem *rsvItem = createNodeItemAndSetParamit(rsvInstanceNm, userRoles, true);
                fileNmItem->appendRow(rsvItem);
                expandSomeIpInstanceItem(rsvItem);
            }
        }
    }
}

void PanelSiganalDisplayDialog::expandSomeIpInstanceItem(QStandardItem *instanceItem)
{
    auto &arxmlService{AppSingleton<ArxmlServiceInfo>::instance()};
    auto filename{instanceItem->data(RESTORE_FILENAME).toString()};
    auto interfacename{instanceItem->data(RESTORE_INTERFACENAME).toString()};
    auto fieldnameList{arxmlService.getFieldInfoStrByIName(filename, interfacename)};
    for(auto &fieldName : fieldnameList)
    {
        QList<UserRolePair> userRoles;
        userRoles.append({RESTORE_FILENAME, filename});
        auto fieldItem{createNodeItemAndSetParamit(fieldName, userRoles, true)};
        instanceItem->appendRow(fieldItem);
        makeItemFieldInfo(fieldItem, instanceItem, fieldName);
        expandSomeIpFieldItem(fieldItem);
    }
}

void PanelSiganalDisplayDialog::expandSomeIpFieldItem(QStandardItem *fieldItem)
{
    auto fieldname{fieldItem->text()};
    auto filename{fieldItem->data(RESTORE_FILENAME).toString()};
    auto fieldInfo{AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoByName(filename, fieldname)};
    if(!fieldInfo || !fieldInfo->Cpp)
        return;
    auto cpptype{fieldInfo->Cpp};
    fieldItem->setData(FIELD_ITEM, SOMEIP_ITEMTYPE);
    makeItemByCategory(cpptype, fieldItem);
}

void PanelSiganalDisplayDialog::makeVectorItem(std::shared_ptr<Cpp> cpp, QStandardItem *parentItem, ParentItemType pItemType, const QString &cppName, int index)
{
    QString tmpItemInfo{parentItem->data(RESTORE_ITEMPATH).toString()};
    auto vectorMaxSize{cpp->vectorMaxSize};
    QStandardItem *vectorEle1_1{nullptr};
    QString itemInfo;
    QList<UserRolePair> userRoles;
    if(pItemType == PARENT_IS_NULL)
    {
        vectorEle1_1 = createNodeItemAndSetParamit(QString("%1{min=0,max=%2}").arg(cppName).arg(vectorMaxSize), userRoles, true);
        itemInfo = cpp->shortName.data();
    }
    else if(pItemType == PARENT_IS_VECTOR || pItemType == PARENT_IS_ARRAY)
    {
        vectorEle1_1 = createNodeItemAndSetParamit(QString("Item[%1]{min=0,max=%2}").arg(index).arg(vectorMaxSize), userRoles, true);
        itemInfo = cpp->shortName.data();
        tmpItemInfo.append(QString(".%1").arg(cpp->shortName.data()));
    }
    else
    {
        vectorEle1_1 = createNodeItemAndSetParamit(QString("%1{min=0,max=%2}").arg(cppName).arg(vectorMaxSize), userRoles, true);
        itemInfo = cppName;
    }
    QString vectorInfo2St;
    getVector2StName(cpp, vectorInfo2St);
    auto vectorEle1_2{createNodeItemAndSetParamit(vectorInfo2St + QString("[%1]").arg(vectorMaxSize), userRoles, true)};
    parentItem->appendRow({vectorEle1_1, vectorEle1_2});
    auto vectorEle2_1{createNodeItemAndSetParamit("Items", userRoles, true)};
    auto eleCppList{cpp->subElements};
    userRoles.append({SOMEIP_ITEMTYPE, VECTORSIZE_ITEM});
    userRoles.append({RESTORE_ITEMPATH, tmpItemInfo});
    auto vectorEle2_2{createNodeItemAndSetParamit(QString("0...%1").arg(eleCppList->size()), userRoles, true)};
    vectorEle1_1->appendRow({vectorEle2_1, vectorEle2_2});
    int i{0};
    for(auto &vectorEle : *eleCppList)
    {
        QString tmoItemInfoStr{tmpItemInfo + QString("[%1]").arg(i)};
        vectorEle2_1->setData(tmoItemInfoStr, RESTORE_ITEMPATH);
        auto vecItemCategry{vectorEle->categry};
        switch (vecItemCategry)
        {
            case TYPE_REFERENCE:
            {
                userRoles.clear();
                userRoles.append({RESTORE_ITEMPATH, tmoItemInfoStr});
                userRoles.append({SIGNAL_PROTOCOL, SOMEIP_TYPEREFERENCE});
                auto typeItem_1{new QStandardItem(QString("Item[%1]").arg(i))};
                auto typeItem_2{new QStandardItem(vectorEle->shortName.data())};
                setTypeReferenceItemType(typeItem_1, vectorEle);
                setTypeReferenceItemType(typeItem_2, vectorEle);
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
                userRoles.clear();
                userRoles.append({SYSTEMVARANDSOMEIP_TYPE, STRING_TYPE});
                userRoles.append({SIGNAL_PROTOCOL, SOMEIP_STRING});
                auto strItem{new QStandardItem(QString("Item[%1]").arg(i))};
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
    QString tmpItemInfo{parentItem->data(RESTORE_ITEMPATH).toString()};
    QString itemInfo;
    auto arraySize{cpp->arraySize};
    QStandardItem *arrayEle1_1{nullptr};
    QList<UserRolePair> userRoles;
    if(pItemType == PARENT_IS_NULL)
    {
        arrayEle1_1 = createNodeItemAndSetParamit(QString("Value{min=0,max=%1}").arg(arraySize), userRoles, true);
        itemInfo = cpp->shortName.data();
    }
    else if(pItemType == PARENT_IS_VECTOR || pItemType == PARENT_IS_ARRAY)
    {
        arrayEle1_1 = createNodeItemAndSetParamit(QString("Item[%1]{min=0,max=%2}").arg(index).arg(arraySize), userRoles, true);
        itemInfo = cpp->shortName.data();
        tmpItemInfo.append(QString(".%1").arg(cpp->shortName.data()));
    }
    else
    {
        arrayEle1_1 = createNodeItemAndSetParamit(QString("%1{min=0,max=%2}").arg(cppName).arg(arraySize), userRoles, true);
        itemInfo = cppName;
        tmpItemInfo.append(QString(".%1").arg(cppName));
    }
    auto eleCppList{cpp->subElements};
    if(!eleCppList->size()) return;
    auto eleCpp = eleCppList->at(0);
    QString vectorInfo2St;
    getVector2StName(cpp, vectorInfo2St);
    auto arrayEle1_2{createNodeItemAndSetParamit(vectorInfo2St + QString("[%1]").arg(arraySize), userRoles, true)};
    parentItem->appendRow({arrayEle1_1, arrayEle1_2});
    auto arrayEle2_1{createNodeItemAndSetParamit("Items", userRoles, true)};
    auto arrayEle2_2{createNodeItemAndSetParamit(QString("0...%1").arg(arraySize), userRoles, true)};
    arrayEle1_1->appendRow({arrayEle2_1, arrayEle2_2});
    int i = 0;
    for(auto &arrayEle : *eleCppList)
    {
        QString tmoItemInfoStr{tmpItemInfo + QString("[%1]").arg(i)};
        arrayEle2_1->setData(tmoItemInfoStr, RESTORE_ITEMPATH);
        auto vecItemCategry = arrayEle->categry;
        switch (vecItemCategry)
        {
        case TYPE_REFERENCE:
        {
            userRoles.append({RESTORE_ITEMPATH, tmoItemInfoStr});
            userRoles.append({SIGNAL_PROTOCOL, SOMEIP_TYPEREFERENCE});
            auto typeItem_1{createNodeItemAndSetParamit(QString("Item[%1]").arg(i), userRoles, true)};
            userRoles.clear();
            auto typeItem_2{createNodeItemAndSetParamit(eleCpp->shortName.data(), userRoles, true)};
            setTypeReferenceItemType(typeItem_1, eleCpp);
            setTypeReferenceItemType(typeItem_2, eleCpp);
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
            userRoles.append({SIGNAL_PROTOCOL, SOMEIP_STRING});
            userRoles.append({SYSTEMVARANDSOMEIP_TYPE, STRING_TYPE});
            auto strItem{createNodeItemAndSetParamit(QString("Item[%1]").arg(i), userRoles, true)};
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
    QStandardItem *structItem_1{nullptr};
    QString tmpItemInfo{parentItem->data(RESTORE_ITEMPATH).toString()};
    QList<UserRolePair> userRoles;
    if(pItemType == PARENT_IS_NULL)
    {
        structItem_1 = createNodeItemAndSetParamit(cppName, userRoles, true);
        itemInfo = cpp->shortName.data();
    }
    else if(pItemType == PARENT_IS_ARRAY || pItemType == PARENT_IS_VECTOR)
    {
        userRoles.append({RESTORE_ITEMPATH, parentItem->data(Qt::UserRole + 5)});
        structItem_1 = createNodeItemAndSetParamit(QString("Item[%1]").arg(index), userRoles, true);
        itemInfo = cpp->shortName.data();
    }
    else
    {
        structItem_1 = createNodeItemAndSetParamit(cppName, userRoles, true);
        itemInfo = cppName;
    }
    userRoles.clear();
    QStandardItem *structItem_2{createNodeItemAndSetParamit(cpp->shortName.data(), userRoles, true)};
    parentItem->appendRow({structItem_1, structItem_2});
    auto subElements{cpp->subElements};
    structItem_1->setData(tmpItemInfo, RESTORE_ITEMPATH);
    for(auto &subEle : *subElements)
    {
        QString tmpItemInfoStr{tmpItemInfo + "." + subEle->structEleName.data()};
        structItem_1->setData(tmpItemInfoStr, RESTORE_ITEMPATH);
        auto vecItemCategry{subEle->categry};
        switch (vecItemCategry)
        {
        case TYPE_REFERENCE:
        {
            userRoles.clear();
            userRoles.append({RESTORE_ITEMPATH, tmpItemInfoStr});
            userRoles.append({SIGNAL_PROTOCOL, SOMEIP_TYPEREFERENCE});
            auto typeItem_1{createNodeItemAndSetParamit(subEle->structEleName.data(), userRoles, true)};
            setTypeReferenceItemType(typeItem_1, subEle);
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
            userRoles.clear();
            userRoles.append({SYSTEMVARANDSOMEIP_TYPE, STRING_TYPE});
            userRoles.append({SIGNAL_PROTOCOL, SOMEIP_STRING});
            auto strItem{createNodeItemAndSetParamit(subEle->structEleName.data(), userRoles, true)};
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
    auto fieldName{parentItem->text()};
    auto category{cpp->categry};
    switch (category)
    {
    case TYPE_REFERENCE:
    {
        setTypeReferenceItemType(parentItem, cpp);
        parentItem->setData(SOMEIP_TYPEREFERENCE, SIGNAL_PROTOCOL);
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
        parentItem->setData(STRING_TYPE, SYSTEMVARANDSOMEIP_TYPE);
        parentItem->setData(SOMEIP_STRING, SIGNAL_PROTOCOL);
    }
    default:
    {
        break;
    }
    }
}

void PanelSiganalDisplayDialog::getVector2StName(std::shared_ptr<Cpp> cpp, QString &scName)
{
    auto temCpp{cpp->elementTemplate};
    auto temCppCategory{temCpp->categry};
    QMap<Type, QString> typeMap{{bool_type, "bool"}, {uint8_t_type, "uint8"}, {int8_t_type, "int8"},
                                {uint16_t_type, "uint16"}, {int16_t_type, "int16"}, {uint32_t_type, "uint32"},
                                {int32_t_type, "int32"}, {uint64_t_type, "uint64"}, {int64_t_type, "int64"},
                                {float_type, "float"}, {double_type, "double"}};
    switch (temCppCategory)
    {
    case TYPE_REFERENCE:
    {
        auto type{temCpp->type};
        scName = typeMap.contains(type) ? typeMap[type] : "unknow";
        break;
    }
    case VECTOR:
    case STRUCTURE:
    case ARRAY:
    case STRING:
    {
        scName = temCpp->shortName.data();
        break;
    }
    default:
        break;
    }
}

void PanelSiganalDisplayDialog::makeItemFieldInfo(QStandardItem *item, QStandardItem *parentItem, const QString &info)
{
    QString parentItemInfo = parentItem->data(RESTORE_ITEMPATH).toString();
    item->setData(parentItemInfo + "." + info, RESTORE_ITEMPATH);
}

void PanelSiganalDisplayDialog::setTypeReferenceItemType(QStandardItem *item, std::shared_ptr<Cpp> cpp)
{
    auto method{cpp->computhed};
    auto methodType{method->category};
    switch (methodType)
    {
    case Identical_Type:
    case Linear_Type:
    {
        item->setData(signalType::signalContinuous, SIGNAL_TYPE); // 用作过滤
        break;
    }
    case TextTable_Type:
    {
        item->setData(signalType::signalDiscrete, SIGNAL_TYPE);
        break;
    }
    default:
    {
        item->setData(signalType::noSiganl, SIGNAL_TYPE);
        break;
    }
    }
    item->setData(SOMEIP_TYPEREFERENCE, SIGNAL_PROTOCOL);
    item->setData(QVariant::fromValue(cpp), RESTORE_CPPSTRUCT);
    item->setData(NUMBER_TYPE, SYSTEMVARANDSOMEIP_TYPE);
}

void PanelSiganalDisplayDialog::updateItemVisable()
{
    showEsPanelSiganelDisDialog(m_type);
    ui->treeView->expandAll();
}

void PanelSiganalDisplayDialog::setItemFlagsRecursively(QStandardItem *rootItem, signalType type, bool enableItem)
{
    if (!rootItem) return;

    bool valueMatches{rootItem->data(SIGNAL_TYPE).toInt()==type};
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
    if (item && item->data(RESTORE_ITEMPATH).toString() == itemInfo && !item->hasChildren())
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
        if (!item)
            continue;

        auto itemtype{item->data(SIGNAL_PROTOCOL).toInt()};
        switch (itemtype) {
        case SYSTEMVAR:
        {
            sigInfo.m_sysVarName=item->text();
            return std::make_pair(true,sigInfo);
        }
        case SOMEIP_TYPEREFERENCE:
        {
            fillSomeIpFieldInfo(sigInfo, item);
            return std::make_pair(true,sigInfo);
        }
        case SOMEIP_STRING:
        {
            auto fieldItem{findFieldItem(item)};
            if (!fieldItem)
                continue;
            auto fileName{fieldItem->data(RESTORE_FILENAME).toString()};
            auto itemInfo{item->data(RESTORE_ITEMPATH).toString()};
            sigInfo.m_itemInfo=itemInfo;
            // 实例名称
            sigInfo.m_instanceName=itemInfo.split('.').at(0);
            // field名称
            sigInfo.m_fieldName=fieldItem->text();
            // 文件名称
            sigInfo.m_fileName=fileName;
            QStringList pathList{itemInfo.split('.')};
            pathList.pop_front();
            // interface名称
            sigInfo.m_interfaceName=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceStrByInsName(sigInfo.m_fileName, sigInfo.m_instanceName);
            pathList.push_front(sigInfo.m_interfaceName);
            // SOMEIP元素路径
            sigInfo.m_pathName=pathList.join('.');
            sigInfo.m_serviceId=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(sigInfo.m_fileName, sigInfo.m_instanceName)->serviceInterfaceId;
            return std::make_pair(true,sigInfo);
        }
        default:
        {
            QVariant var = item->data(IDENTIFIER_ROLE);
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
            break;
        }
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
        QVariant var = item->data(IDENTIFIER_ROLE);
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
