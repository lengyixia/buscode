#include "panelsiganaldisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "databasemanager.h"
#include "arxmlserviceinfo.h"
#include "utils.h"
#include "lasaLog.h"
#include "bscore.h"
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include <DBCHelper.h>

PanelSiganalDisplayDialog::PanelSiganalDisplayDialog(QWidget *parent)
    : DbDisplayDialog(parent)
{
    ui->treeView->setSelectionMode(QAbstractItemView::ExtendedSelection);

    // 设置选择模式和行为，目前设置为只选择一个，后续需要选择多个再修改（jyq）
    ui->treeView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->treeView->setSelectionBehavior(QAbstractItemView::SelectRows);
    setWindowTitle(tr("Signal Select"));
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
    else if(vname.contains("FlexRay"))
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

    return;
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
    m_sysVarRootItem=new QStandardItem(tr("System Variables"));
    m_model->appendRow(m_sysVarRootItem);
    createSysVarItems(m_sysVarRootItem);
    //ui->treeViewSymbols->expand(m_symbolSortModel->index(sysVarRootItem->row(),sysVarRootItem->column()));
    auto &dbObj = AppSingleton<DataBaseManager>::instance();
    m_model->setHorizontalHeaderLabels(QStringList()<<tr("Name")<<tr("Tx Node")<<tr("Id")<<tr("Comment"));
    for(const auto &chn : m_chnList)
    {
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
    showEsPanelSiganelDisDialog(m_type);
    return mp;
}

//CAN...
//离散量
void PanelSiganalDisplayDialog::createCanMessageDispersedItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
    QStandardItem *messagesItem = new QStandardItem("Discrete Signals");
    chnNameItem->appendRow(messagesItem);
    for(const auto &message : network->messages)
    {
        QStandardItem *msgItem = new QStandardItem(message.name);
        messagesItem->appendRow(msgItem);
        messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message.id)));
        for(const auto &sig : message.m_signals)
        {
            if(sig.getValueDescriptionTextAll().size() < 2)
            {
                continue;
            }
            QStandardItem *signalItem = new QStandardItem(sig.name);
            signalItem->setData(message.id, Qt::UserRole+1);
            msgItem->appendRow(signalItem);
        }
    }
}

//模拟量
void PanelSiganalDisplayDialog::createCanMessageSimulationItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
    QStandardItem *messagesItem = new QStandardItem("Analog Signals");
    chnNameItem->appendRow(messagesItem);
    for(const auto &message : network->messages)
    {
        QStandardItem *msgItem = new QStandardItem(message.name);
        messagesItem->appendRow(msgItem);
        messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message.id)));
        for(const auto &sig : message.m_signals)
        {
            QStandardItem *signalItem = new QStandardItem(sig.name);
            signalItem->setData(message.id, Qt::UserRole+1);
            msgItem->appendRow(signalItem);
        }
    }
}

//信号组
void PanelSiganalDisplayDialog::createCanMessageSigGroupItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
    QStandardItem *messagesItem = new QStandardItem("Signal Groups");
    messagesItem->setData(signalType::signalGroup,Qt::UserRole+2);
    chnNameItem->appendRow(messagesItem);
    for(const auto &message : network->messages)
    {
        if(message.signalGroups.size() !=0 )
        {
            QStandardItem *msgItem = new QStandardItem(message.name);
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message.id)));
            for(const auto &sig : message.signalGroups)
            {
                QStandardItem *signalItem = new QStandardItem(sig.name);
                signalItem->setData(message.id, Qt::UserRole+1);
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

void PanelSiganalDisplayDialog::createCanSignalItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
    QStandardItem *signalsItem = new QStandardItem("Signals");
    chnNameItem->appendRow(signalsItem);
    for(const auto &message : network->messages)
    {
        for(const auto &sig : message.m_signals)
        {
            QStandardItem *sigItem = new QStandardItem(sig.name);
            sigItem->setData(message.id, Qt::UserRole+1);
            signalsItem->appendRow(sigItem);
            signalsItem->setChild(sigItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message.id)));
        }
    }
}

void PanelSiganalDisplayDialog::createCanMessageItem(QStandardItem *chnNameItem)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
    QStandardItem *messagesItem = new QStandardItem("Messages");
    chnNameItem->appendRow(messagesItem);
    for(const auto &message : network->messages)
    {
        QStandardItem *msgItem = new QStandardItem(message.name);
        messagesItem->appendRow(msgItem);
        messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message.id)));
        for(const auto &sig : message.m_signals)
        {
            if(sig.getValueDescriptionTextAll().size() < 2)
            {
                QStandardItem *signalItem = new QStandardItem(sig.name);
                signalItem->setData(message.id,Qt::UserRole+1);
                signalItem->setData(signalType::signalContinuous,Qt::UserRole+2);
                msgItem->appendRow(signalItem);
            }else
            {
                QStandardItem *signalItem = new QStandardItem(sig.name);
                signalItem->setData(message.id, Qt::UserRole+1);
                signalItem->setData(signalType::signalDiscrete,Qt::UserRole+2);
                msgItem->appendRow(signalItem);
            }
        }
    }
}

//FLEXRAY...
//离散量
void PanelSiganalDisplayDialog::createFxrMessageDispersedItem(QStandardItem *chnNameItem)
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

//模拟量
void PanelSiganalDisplayDialog::createFxrMessageSimulationItem(QStandardItem *chnNameItem)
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

//信号组
void PanelSiganalDisplayDialog::createFxrMessageSigGroupItem(QStandardItem *chnNameItem)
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

void PanelSiganalDisplayDialog::createFxrSignalItem(QStandardItem *chnNameItem)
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

void PanelSiganalDisplayDialog::createFrxMessageItem(QStandardItem *chnNameItem)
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
        chnNameItem->appendRow(fileNmItem);
        auto interfaceNmList{AppSingleton<ArxmlServiceInfo>::instance().getInterfaceInformationStrsByFName(fileNm)};
        for(auto &interfaceNm : interfaceNmList)
        {
            auto pvsvInstanceList{AppSingleton<ArxmlServiceInfo>::instance().getPsvcStrByIName(fileNm, interfaceNm)};
            for(auto &psvInstanceNm : pvsvInstanceList)
            {
                QStandardItem *psvItem = new QStandardItem(psvInstanceNm);
                psvItem->setData(fileNm, Qt::UserRole + 3);
                psvItem->setData(interfaceNm, Qt::UserRole + 4);
                fileNmItem->appendRow(psvItem);
            }
            auto rvsvInstanceList{AppSingleton<ArxmlServiceInfo>::instance().getRsvcStrByIName(fileNm, interfaceNm)};
            for(auto &rsvInstanceNm : rvsvInstanceList)
            {
                QStandardItem *rsvItem = new QStandardItem(rsvInstanceNm);
                rsvItem->setData(fileNm, Qt::UserRole + 3);
                rsvItem->setData(interfaceNm, Qt::UserRole + 4);
                fileNmItem->appendRow(rsvItem);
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
        fieldItem->setData(fileNm, Qt::UserRole + 3);
    }
}

void PanelSiganalDisplayDialog::expandSomeIpFieldItem(QStandardItem *fieldItem)
{
    auto fieldNm = fieldItem->text();
    auto fileNm = fieldItem->data(Qt::UserRole + 3).toString();
    auto fieldInfo = AppSingleton<ArxmlServiceInfo>::instance().getFieldInfoByName(fileNm, fieldNm);
    auto cpptype = fieldInfo->Cpp;
    if(cpptype == nullptr) return;
    auto category = cpptype->categry;
    switch (category)
    {
    case TYPE_REFERENCE:
    {

        break;
    }
    case VECTOR:
    case STRUCTURE:
    case ARRAY:
    case STRING:
        break;
    }
}

void PanelSiganalDisplayDialog::makeTypeReferenceItem(std::shared_ptr<Cpp> cpp, QStandardItem *parentItem)
{
    auto typeReferenceItem = new QStandardItem(QString::fromStdString(cpp->shortName));
    parentItem->appendRow(typeReferenceItem);
}

void PanelSiganalDisplayDialog::makeVectorItem(std::shared_ptr<Cpp> cpp, QStandardItem *parentItem)
{
    auto vectorMaxSize = cpp->vectorMaxSize;
    auto vectorSize = cpp->vectorSize;
    auto vectorEle1 = new QStandardItem(QString(cpp->shortName) + QString("{min=0,max=%1").arg(vectorMaxSize));
    auto vectorEle2 = new QStandardItem(QString("0...%1").arg(vectorSize));
    parentItem->appendRow({vectorEle1, vectorEle2});
    auto eleCppList= cpp->temArgument;
    if(eleCppList->size() == 0) return;
    auto eleCpp = eleCppList->at(0);
    for(int i = 0; i < vectorSize; i++)
    {
        auto eleCategory = eleCpp->categry;
        switch ()
        {

        }
    }
}

void PanelSiganalDisplayDialog::makeItemByCategory(FieldCategory categrory, QStandardItem *parentItem)
{
    swit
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
