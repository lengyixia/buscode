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
#include "EthArxmlGlobalDefine.h"
#include "dbdisplaytreeitem.h"
#include "someiphelp.h"
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include <DBCHelper.h>
#include <QVariant>
#include <QTimer>

Q_DECLARE_METATYPE(std::shared_ptr<Cpp>)

#define IDENTIFIER_ROLE Qt::UserRole + 1 // 该UserRole用于存储消息id
#define SIGNAL_TYPE Qt::UserRole + 2 // 标识信号是连续量还是离散量还是字符串,存储signalType的值
#define SIGNAL_PROTOCOL Qt::UserRole + 3 // 标识信号是CAN、LIN、Flexray、Ethernet或者系统变量
#define SOMEIP_VALUETYPE Qt::UserRole + 4 // 标识一个ITEM中存储的someio元素的值类型
#define SOMEIP_ITEMTYPE Qt::UserRole + 5 // 标识SOMEIP信号有关节点类型interface、instance、file
#define RESTORE_FILENAME Qt::UserRole + 6 // 标识该节点通过枚举值存储Arxml文件名称
#define RESTORE_INTERFACENAME Qt::UserRole + 7 // 标识该节点通过枚举值存储interface名称
#define RESTORE_ITEMPATH Qt::UserRole + 8 // 标识该节点通过枚举值存储节点路径
#define RESTORE_CPPSTRUCT Qt::UserRole + 9 // 标识该节点通过枚举值存储cpp结构体

enum SIGNALPROTOCOL_ENUM
{
    SYSTEMVAR=1, CAN_FRM, LIN_FRM,FR_FRM,SOMEIP_FRM
};

enum  SOMEIP_ITEM_VALUETYPE{
   SOMEIP_TYPEREFERENCE,SOMEIP_STRING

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

SelectedResult PanelSiganalDisplayDialog::getAllSignalInfo(SelectType type,DbDisplayDialog::ChannelFlag flag)
{
    resetChnList(getProtocolChannels(flag));
    return getAllResult(type);
}

SelectSignalGroupResult PanelSiganalDisplayDialog::getSignalGroupInfo(DbDisplayDialog::ChannelFlag flag)
{
    resetChnList(getProtocolChannels(flag));
    return getSignalGroup();
}

SelectedResult PanelSiganalDisplayDialog::getAllSignalInfo(const Channel &chn, SelectType type)
{
    resetChnList(QList<Channel>()<<chn);
    return getAllResult(type);
}

QStandardItem *PanelSiganalDisplayDialog::getSomeipItem(const QString &itemInfo)
{

    buildTree(itemInfo);
    return findItemByUserRoleData(m_ethRootItem, itemInfo);
}

void PanelSiganalDisplayDialog::fillSignalInfo(signalInfo &sigInfo,const QString& vname, const QString& signame, quint32 id)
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


        if(sigInfo.m_valueList.size() < 2)
        {
            sigInfo.type = ItemOfSignalType::signalContinuous;
            QString tmp = QString::number(defaultValue, 'f', 6);
            sigInfo.m_valueList.append(tmp);
        }
        else
        {
            sigInfo.type = ItemOfSignalType::signalDiscrete;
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
                sigInfo.m_valueList.append(QString("[%1]%2").arg((double)value.first).arg(value.second.data()));
            }
            std::sort(sigInfo.m_valueList.begin(), sigInfo.m_valueList.end(),
                      [](const QString& a, const QString& b) {
                          if (((!a.contains('['))&&(!a.contains(']'))) || ((!b.contains('['))&&(!b.contains(']'))))
                              return false;
                          int l1index{a.indexOf('[')};
                          int r1index{a.indexOf(']')};
                          int l2index{b.indexOf('[')};
                          int r2index{b.indexOf(']')};
                          int index1{a.midRef(l1index + 1, r1index - l1index - 1).toInt()};
                          int index2{b.midRef(l2index + 1, r2index - l2index - 1).toInt()};
                          return index1 < index2;
                      });
            sigInfo.m_minPhyValue=signal->minimumPhyValue();
            sigInfo.m_maxPhyValue=signal->maximumPhyValue();
            defaultValue=signal->convertRawToPhysical(0);
            if(!signal->isDiscrete())
            {
                sigInfo.type = ItemOfSignalType::signalContinuous;
                QString tmp=QString::number(defaultValue, 'f', 6);
                sigInfo.m_valueList.append(tmp);
            }
            else
            {
                sigInfo.type=ItemOfSignalType::signalDiscrete;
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
            sigInfo.m_baseCycle = flexrayFrame->offset;
                    sigInfo.m_cycleRepetition = flexrayFrame->repetation;
            sigInfo.m_vname=vname;
            sigInfo.m_sigName=signame;
            auto signalDescriptions=signal->getSignalDescriptionValues();
            for(const auto &value:signalDescriptions)
            {
                sigInfo.m_valueList.append(QString("[%1]%2").arg((double)value.first).arg(value.second.data()));
            }
            std::sort(sigInfo.m_valueList.begin(), sigInfo.m_valueList.end(),
                      [](const QString& a, const QString& b) {
                          if (((!a.contains('['))&&(!a.contains(']'))) || ((!b.contains('['))&&(!b.contains(']'))))
                              return false;
                          int l1index{a.indexOf('[')};
                          int r1index{a.indexOf(']')};
                          int l2index{b.indexOf('[')};
                          int r2index{b.indexOf(']')};
                          int index1{a.midRef(l1index + 1, r1index - l1index - 1).toInt()};
                          int index2{b.midRef(l2index + 1, r2index - l2index - 1).toInt()};
                          return index1 < index2;
                      });
            sigInfo.m_minPhyValue=signal->minimumPhyValue();
            sigInfo.m_maxPhyValue=signal->maximumPhyValue();
            defaultValue=signal->convertRawToPhysical(0);
            if(signal->isDiscrete())
            {
                sigInfo.type=ItemOfSignalType::signalDiscrete;
                sigInfo.defaultText=signal->getSignalDescriptionValue(defaultValue).data();
            }
            else
            {
                sigInfo.type=ItemOfSignalType::signalContinuous;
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
            sigInfo.m_unit = sig->m_unit == "Unitless"? "": sig->m_unit;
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
    auto fieldItem{findFieldItem(item)};
    if (!fieldItem)
        return;
    auto filename{fieldItem->data(RESTORE_FILENAME).toString()};
    // iteminfoinstancename.fieldname.item ...
    auto iteminfo{item->data(RESTORE_ITEMPATH).toString()};
    sigInfo.m_itemInfo=iteminfo;
    sigInfo.m_instanceName=iteminfo.split('.').at(0);
    sigInfo.m_fieldName=fieldItem->text();
    sigInfo.m_fileName=filename;
    auto serviceinterface{arxmlService.getInterfaceByInsName(sigInfo.m_fileName, sigInfo.m_instanceName)};
    if(!serviceinterface)
        return;
    sigInfo.m_serviceId = serviceinterface->serviceInterfaceId;
    auto cpp{item->data(RESTORE_CPPSTRUCT).value<std::shared_ptr<Cpp>>()};
    if(!cpp)
        return;
    sigInfo.m_cpp = cpp;
     if(cpp->type == type_double)
         sigInfo.decimalNumber = 6;
     else if(cpp->type == type_float)
         sigInfo.decimalNumber = 2;
     else
         sigInfo.decimalNumber=0;
    auto compumethod{cpp->computhed};
    if (!compumethod)
        return;
    auto methodCategory{compumethod->category};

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
    sigInfo.defaultValue = cpp->getPhyValue().getValueNum();
    sigInfo.defaultText = cpp->getPhyValue().getValueString().c_str();
    sigInfo.m_vname = "Eth";
    if(sigInfo.m_valueList.empty())
    {
        sigInfo.type = ItemOfSignalType::signalContinuous;
        QString tmp = QString::number(sigInfo.defaultValue, 'f', 6);
        sigInfo.m_valueList.append(tmp);
    }
    else
    {
        sigInfo.type = ItemOfSignalType::signalDiscrete;
    }
}

void PanelSiganalDisplayDialog::fillsigGroupInfo(QMap<QString, QList<signalInfo> > &sigGroup, const QString &groupName , const QString &vname, quint32 id)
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
        for(const QString &signal : std::as_const(sig->signal))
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
                for(const auto &message : std::as_const(signal->m_signals))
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
                for(const auto &message : std::as_const(frame->m_signals))
                {
                    fillSignalInfo(tmp,vname,message->name(),id);
                    sigGroup[groupName].append(tmp);
                }
            }
        }
    }
}

void PanelSiganalDisplayDialog::showEsPanelSiganelDisDialog(bool update, SelectType type)
{
    bool isSlectGroupItem=false;
    if(lastSelectType!=type||update)
    {
      lastSelectType = type;
      QByteArray visal;
      switch (lastSelectType) {
      case selectAll:
          visal.append(1).append(1).append(1);
          break;
      case selectContinuous:
          visal.append(1).append((char)0).append((char)0);
          break;
      case selectDiscrete:
          visal.append((char)0).append((char)1).append((char)0);
          break;
      case selectContinuousAndDiscrete:
          visal.append((char)1).append((char)1).append((char)0);
          break;
      case selectString:
          visal.append((char)0).append((char)0).append((char)1);
          break;
      case selectSignalGroup:
          isSlectGroupItem=true;
          visal.append((char)0).append((char)0).append((char)0);
          break;
      default:
          qDebug()<<"invalid seletct type!";
          return;
          break;
      }
      setSystemVarItemVisibility(visal);
      setMsgSignalItemVisibility(visal,isSlectGroupItem);
    }
 }

void PanelSiganalDisplayDialog::setSystemVarItemVisibility(const QByteArray &visibleArray)
{
    auto proxyRow=m_sortModel->rowCount();
    if(!proxyRow)
        return;
    QModelIndex sysvarroot=m_sortModel->index(0, 0);
    if(!sysvarroot.isValid())
        return;
    auto childRow=m_sortModel->rowCount(sysvarroot);
    for(int i=0;i<childRow;i++)
    {
        QModelIndex childindex=m_sortModel->index(i,0,sysvarroot);
        auto index=m_sortModel->mapToSource(childindex);
        auto item = m_model->itemFromIndex(index);
        auto type=item->data(SIGNAL_TYPE).toInt();
        setItemVisibilityFlags(item,visibleArray.at(type));
    }
}

void PanelSiganalDisplayDialog::setMsgSignalItemVisibility(const QByteArray &visibleArray,
                                                           bool isSelectGroupSignal)
{
    //除了第一个为system var，其他都为通道的数据库信息
    //不能直接操作model了，要操作代理的model
    auto row=m_sortModel->rowCount();
    if(!row)
        return;
    auto sysIndex=m_sortModel->index(0,0);
    ui->treeView->setExpanded(sysIndex,!isSelectGroupSignal);

    for(int i=1;i<row;i++)
    {
        auto chnIdex=m_sortModel->index(i,0);
        auto msgIndex=m_sortModel->index(0,0,chnIdex);
        auto sigGroupIndex=m_sortModel->index(1,0,chnIdex);
        auto msgNum=m_sortModel->rowCount(msgIndex);
        for(auto j=0;j<msgNum;j++)
        {
            auto chnMsg=m_sortModel->index(j,0,msgIndex);
            auto sigNum=m_sortModel->rowCount(chnMsg);
            for(auto s=0;s<sigNum;s++)
            {
                auto sigIndex=m_sortModel->index(s,0,chnMsg);
                auto srcSigIndex=m_sortModel->mapToSource(sigIndex);
                auto item = m_model->itemFromIndex(srcSigIndex);
                if(item->data(SIGNAL_PROTOCOL).toInt()!=SOMEIP_FRM)
                {
                    auto type=item->data(SIGNAL_TYPE).toInt();
                    if (type == 255)
                        return;
                    setItemVisibilityFlags(item,visibleArray.at(type));
                }
                else //对于someip，这一层为field
                {
                    setSomeItemVisibilityFlags(sigIndex,visibleArray);
                }
            }

        }
        ui->treeView->setExpanded(msgIndex,!isSelectGroupSignal);

        if(!sigGroupIndex.isValid()) //没有信号组
            return;
        auto groupNum=m_sortModel->rowCount(sigGroupIndex);
        for(auto g=0;g<groupNum;g++){
            auto groupIndex=m_sortModel->index(g,0,sigGroupIndex);
            auto sigNum= m_sortModel->rowCount(groupIndex);
            for(auto s=0;s<sigNum;s++)
            {
                auto sigIndex=m_sortModel->index(s,0,groupIndex);
                auto srcSigIndex=m_sortModel->mapToSource(sigIndex);
                auto item = m_model->itemFromIndex(srcSigIndex);
                auto type=item->data(SIGNAL_TYPE).toInt();
                if(isSelectGroupSignal)
                {
                   setItemVisibilityFlags(item,true);
                }
                else
                {
                    setItemVisibilityFlags(item,visibleArray.at(type));
                }
            }

        }
        ui->treeView->setExpanded(sigGroupIndex,isSelectGroupSignal);
    }
}


void PanelSiganalDisplayDialog::setItemVisibilityFlags(QStandardItem *item, bool visible)
{
    qDebug()<<item->text();
    if (visible)
    {
        item->setFlags(item->flags() | Qt::ItemIsEnabled | Qt::ItemIsSelectable);
    }
    else
    {
        item->setFlags(item->flags() & ~Qt::ItemIsEnabled & ~Qt::ItemIsSelectable);
    }
}

void PanelSiganalDisplayDialog::setSomeItemVisibilityFlags(const QModelIndex &index, const QByteArray &visibleArray)
{
    if(!index.isValid())
        return;
    auto childNum=m_sortModel->rowCount(index);
    if(!childNum)//为叶子节点
    {
        auto srcSigIndex=m_sortModel->mapToSource(index);
        auto item = m_model->itemFromIndex(srcSigIndex);
        auto someipitemtype=item->data(SOMEIP_ITEMTYPE).toInt();
        if(someipitemtype!=VECTORSIZE_ITEM) //不是设置VECTORSIZE的节点
        {
            auto type=item->data(SIGNAL_TYPE).toInt();
            setItemVisibilityFlags(item,visibleArray.at(type));
        }
    }
    else
    {
        for(auto i=0;i<childNum;i++)
        {
            auto subIndex=m_sortModel->index(i,0,index);
            setSomeItemVisibilityFlags(subIndex,visibleArray);
        }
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
    m_sysVarRootItem=new QStandardItem(tr("System Variables"));
    m_model->appendRow(m_sysVarRootItem);
    createSysVarItems(m_sysVarRootItem);
    auto &dbObj = AppSingleton<DataBaseManager>::instance();
    m_model->setHorizontalHeaderLabels(QStringList()<<tr("Name")<<tr("Tx Node")<<tr("Id")<<tr("Comment"));
    for(const auto &chn : std::as_const(m_chnList))
    {
        if(chn.type==ETHERNET)
        {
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
    auto &arxmlService{AppSingleton<ArxmlServiceInfo>::instance()};
    if(!arxmlService.getFileListLoaded().isEmpty())
    {
        QStandardItem *chnNameItem{createNodeItemAndSetParamit("Eth")};
        m_ethRootItem=chnNameItem;
        m_model->appendRow(chnNameItem);
        createSomeIpMessageItem(chnNameItem);
    }

    return mp;
}

//CAN...
//信号组
void PanelSiganalDisplayDialog::createCanMessageSigGroupItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(CAN,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(chnNameItem->text());
        QList<UserRolePair> userRoles;
        userRoles.append({SIGNAL_TYPE, ItemOfSignalType::NotSignalItem});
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
                        userRoles.append({SIGNAL_PROTOCOL, CAN_FRM});
                        QStandardItem *groupItem = createNodeItemAndSetParamit(signalGroup->name.data(), userRoles);
                        msgItem->appendRow(groupItem);
                        for(const auto &signal:signalGroup->containSignals)
                        {
                            if (signal->isDiscrete())
                            {
                                userRoles.append({SIGNAL_TYPE, ItemOfSignalType::signalDiscrete});
                                QStandardItem *signalItem = createNodeItemAndSetParamit(signal->name.data(), userRoles);
                                groupItem->appendRow(signalItem);
                            }
                            else
                            {
                                userRoles.append({SIGNAL_TYPE, ItemOfSignalType::signalContinuous});
                                QStandardItem *signalItem = createNodeItemAndSetParamit(signal->name.data(), userRoles);
                                groupItem->appendRow(signalItem);
                            }
                        }
                    }
                }
            }
        }
    }
    else
    {
        QList<UserRolePair> userRoles;
        userRoles.append({SIGNAL_TYPE, ItemOfSignalType::NotSignalItem});
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
        QStandardItem *messagesItem = createNodeItemAndSetParamit("Signal Groups", userRoles);
        chnNameItem->appendRow(messagesItem);
        for(const auto &message : std::as_const(network->messages))
        {
            if(message->signalGroups.size() !=0 )
            {
                QStandardItem *msgItem = createNodeItemAndSetParamit(message->name);
                messagesItem->appendRow(msgItem);
                messagesItem->setChild(msgItem->index().row(), 2, new QStandardItem(Utils::Base::formatHexNum(message->id)));
                for(const auto &sig : std::as_const(message->signalGroups))
                {
                    userRoles.clear();
                    userRoles.append({IDENTIFIER_ROLE, message->id});
                    userRoles.append({SIGNAL_PROTOCOL, CAN_FRM});
                    QStandardItem *signalItem = createNodeItemAndSetParamit(sig.name, userRoles);
                    msgItem->appendRow(signalItem);
                    for(const auto &signal : sig.signal)
                    {
                        auto signalPtr = network->findSignalByName(signal);
                        auto isDiscrete=signalPtr->getValueDescriptionTextAll().size() < 2? 0: 1;
                        if(!isDiscrete)
                        {
                            QList<UserRolePair> userRoles;
                            userRoles.append({SIGNAL_TYPE, ItemOfSignalType::signalContinuous});
                            QStandardItem *signalItem = createNodeItemAndSetParamit(signal, userRoles);
                            signalItem->appendRow(signalItem);
                        }
                        else
                        {
                            QList<UserRolePair> userRoles;
                            userRoles.append({SIGNAL_TYPE, ItemOfSignalType::signalDiscrete});
                            QStandardItem *signalItem = createNodeItemAndSetParamit(signal, userRoles);
                            signalItem->appendRow(signalItem);
                        }
                    }
                }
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
                        userRoles.append({SIGNAL_PROTOCOL, CAN_FRM});
                        userRoles.append({SIGNAL_TYPE, ItemOfSignalType::signalContinuous});
                        QStandardItem *signalItem = createNodeItemAndSetParamit(signal->name.data(), userRoles);
                        msgItem->appendRow(signalItem);
                    }
                    else
                    {
                        QList<UserRolePair> userRoles;
                        userRoles.append({IDENTIFIER_ROLE, canFrame->identifier});
                        userRoles.append({SIGNAL_PROTOCOL, CAN_FRM});
                        userRoles.append({SIGNAL_TYPE, ItemOfSignalType::signalDiscrete});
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
        for(const auto &message : std::as_const(network->messages))
        {
            QStandardItem *msgItem = createNodeItemAndSetParamit(message->name);
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(), 2, new QStandardItem(Utils::Base::formatHexNum(message->id)));
            for(const auto &sig : std::as_const(message->m_signals))
            {
                if(sig->getValueDescriptionTextAll().size() < 2)
                {
                    QList<UserRolePair> userRoles;
                    userRoles.append({IDENTIFIER_ROLE, message->id});
                    userRoles.append({SIGNAL_PROTOCOL, CAN_FRM});
                    userRoles.append({SIGNAL_TYPE, ItemOfSignalType::signalContinuous});
                    QStandardItem *signalItem = createNodeItemAndSetParamit(sig->name, userRoles);
                    msgItem->appendRow(signalItem);
                }else
                {
                    QList<UserRolePair> userRoles;
                    userRoles.append({IDENTIFIER_ROLE, message->id});
                    userRoles.append({SIGNAL_PROTOCOL, CAN_FRM});
                    userRoles.append({SIGNAL_TYPE, ItemOfSignalType::signalDiscrete});
                    QStandardItem *signalItem = createNodeItemAndSetParamit(sig->name, userRoles);
                    msgItem->appendRow(signalItem);
                }
            }
        }
    }
}

//FLEXRAY...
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
                if (signal->isDiscrete())
                {
                    QList<UserRolePair> userRoles;
                    if (signal->belongFrame)
                    {
                        userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(signal->belongFrame->slotId,signal->belongFrame->offset,signal->belongFrame->repetation))});
                    }
                   userRoles.append({SIGNAL_TYPE, ItemOfSignalType::signalDiscrete});
                   userRoles.append({SIGNAL_PROTOCOL, FR_FRM});
                   QStandardItem *signalItem = createNodeItemAndSetParamit(signal->name.data(), userRoles);
                   msgItem->appendRow(signalItem);
                }
                else
                {
                    QList<UserRolePair> userRoles;
                    if (signal->belongFrame)
                    {
                        userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(signal->belongFrame->slotId,signal->belongFrame->offset,signal->belongFrame->repetation))});
                    }
                    userRoles.append({SIGNAL_PROTOCOL, FR_FRM});
                    userRoles.append({SIGNAL_TYPE, ItemOfSignalType::signalContinuous});
                    QStandardItem *signalItem = createNodeItemAndSetParamit(signal->name.data(), userRoles);
                    msgItem->appendRow(signalItem);
                }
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
                    userRoles.append({SIGNAL_PROTOCOL, FR_FRM});
                    auto infoPair = network->findSignalAndFrameByName(sig->name());
                    if (infoPair.first && infoPair.second)
                    {
                        userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(infoPair.second->m_slotId,infoPair.second->m_baseCycle,infoPair.second->m_cycleRepetition))});
                    }
                    if (sig->getValueDescriptionTextAll().size() < 2)
                    {
                        userRoles.append({SIGNAL_TYPE, ItemOfSignalType::signalContinuous});
                        QStandardItem *signalItem=createNodeItemAndSetParamit(sig->name(), userRoles);
                        msgItem->appendRow(signalItem);
                    }
                    else
                    {
                        userRoles.append({SIGNAL_TYPE, ItemOfSignalType::signalDiscrete});
                        QStandardItem *signalItem=createNodeItemAndSetParamit(sig->name(), userRoles);
                        msgItem->appendRow(signalItem);
                    }
                }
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
                        userRoles.append({SIGNAL_TYPE, ItemOfSignalType::signalDiscrete});
                        userRoles.append({SIGNAL_PROTOCOL, FR_FRM});

                        QStandardItem *signalItem=createNodeItemAndSetParamit(signal->name.data(), userRoles);
                        msgItem->appendRow(signalItem);
                    }
                    else
                    {
                        QList<UserRolePair> userRoles;
                        userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(flexrayFrame->slotId,flexrayFrame->offset,flexrayFrame->repetation))});
                        userRoles.append({SIGNAL_TYPE, ItemOfSignalType::signalContinuous});
                        userRoles.append({SIGNAL_PROTOCOL, FR_FRM});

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
                    userRoles.append({SIGNAL_TYPE, ItemOfSignalType::signalContinuous});
                    userRoles.append({SIGNAL_PROTOCOL, FR_FRM});

                    QStandardItem *signalItem = createNodeItemAndSetParamit(sig->name(), userRoles);
                    msgItem->appendRow(signalItem);
                }else
                {
                    QList<UserRolePair> userRoles;
                    userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(message->m_slotId, message->m_baseCycle, message->m_cycleRepetition))});
                    userRoles.append({SIGNAL_TYPE, ItemOfSignalType::signalDiscrete});
                    userRoles.append({SIGNAL_PROTOCOL, FR_FRM});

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
        auto str=var.typeStr();
        if(str=="String")
            userRoles.append({SIGNAL_TYPE, signalString});
        else if(str=="TextTable")
            userRoles.append({SIGNAL_TYPE, signalDiscrete});
        else
            userRoles.append({SIGNAL_TYPE, signalContinuous});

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
    fieldItem->setData(SOMEIP_FRM, SIGNAL_PROTOCOL);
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
    QString vectorInfo2St{getVector2StName(cpp)};
    auto vectorEle1_2{createNodeItemAndSetParamit(vectorInfo2St + QString("[%1]").arg(vectorMaxSize), userRoles, true)};
    parentItem->appendRow({vectorEle1_1, vectorEle1_2});
    auto vectorEle2_1{createNodeItemAndSetParamit("Items", userRoles, true)};
    auto eleCppList{cpp->subElements};
    userRoles.append({SOMEIP_ITEMTYPE, VECTORSIZE_ITEM});
    userRoles.append({RESTORE_ITEMPATH, tmpItemInfo});
    userRoles.append({RESTORE_CPPSTRUCT, QVariant::fromValue(cpp)});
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
                auto typeItem_1{createNodeItemAndSetParamit(QString("Item[%1]").arg(i), userRoles, true)};
                auto typeItem_2{createNodeItemAndSetParamit(vectorEle->shortName.data())};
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
                userRoles.append({SIGNAL_TYPE, signalString});
                userRoles.append({SIGNAL_PROTOCOL, SOMEIP_FRM});
                userRoles.append({SOMEIP_VALUETYPE, SOMEIP_STRING});
                auto strItem{createNodeItemAndSetParamit(QString("Item[%1]").arg(i), userRoles, true)};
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
    QString vectorInfo2St{getVector2StName(cpp)};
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
            auto typeItem_1{createNodeItemAndSetParamit(QString("Item[%1]").arg(i), userRoles, true)};
            userRoles.clear();
            auto typeItem_2{createNodeItemAndSetParamit(eleCpp->shortName.data())};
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
            userRoles.append({SIGNAL_PROTOCOL, SOMEIP_FRM});
            userRoles.append({SOMEIP_VALUETYPE, SOMEIP_STRING});
            userRoles.append({SIGNAL_TYPE, signalString});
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
        QString tmpItemInfoStr{tmpItemInfo + "." + subEle->shortName.data()};
        structItem_1->setData(tmpItemInfoStr, RESTORE_ITEMPATH);
        auto vecItemCategry{subEle->categry};
        switch (vecItemCategry)
        {
        case TYPE_REFERENCE:
        {
            userRoles.clear();
            userRoles.append({RESTORE_ITEMPATH, tmpItemInfoStr});

            auto typeItem_1{createNodeItemAndSetParamit(subEle->shortName.data(), userRoles, true)};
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
            userRoles.append({SIGNAL_PROTOCOL, SOMEIP_FRM});
            userRoles.append({SOMEIP_VALUETYPE, SOMEIP_STRING});
            userRoles.append({SIGNAL_TYPE, signalString});
            auto strItem{createNodeItemAndSetParamit(subEle->shortName.data(), userRoles, true)};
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
        parentItem->setData(SOMEIP_FRM, SIGNAL_PROTOCOL);
        parentItem->setData(SOMEIP_TYPEREFERENCE, SOMEIP_VALUETYPE);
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
        parentItem->setData(SOMEIP_FRM, SIGNAL_PROTOCOL);
        parentItem->setData(SOMEIP_STRING, SOMEIP_VALUETYPE);
        parentItem->setData(signalString, SIGNAL_TYPE);
    }
    default:
    {
        break;
    }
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
        item->setData(ItemOfSignalType::signalContinuous, SIGNAL_TYPE); // 用作过滤
        break;
    }
    case TextTable_Type:
    {
        item->setData(ItemOfSignalType::signalDiscrete, SIGNAL_TYPE);
        break;
    }
    default:
    {
        item->setData(ItemOfSignalType::NotSignalItem, SIGNAL_TYPE);
        break;
    }
    }
    item->setData(SOMEIP_FRM, SIGNAL_PROTOCOL);
    item->setData(SOMEIP_TYPEREFERENCE, SOMEIP_VALUETYPE);
    item->setData(QVariant::fromValue(cpp), RESTORE_CPPSTRUCT);
}

void PanelSiganalDisplayDialog::updateItemVisable()
{
    showEsPanelSiganelDisDialog(false,lastSelectType);
}

void PanelSiganalDisplayDialog::setItemFlagsRecursively(QStandardItem *rootItem, ItemOfSignalType type, bool enableItem)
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

SelectedResult PanelSiganalDisplayDialog::getAllResult(SelectType type)
{
    currentUsedType=type;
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
        switch ((SIGNALPROTOCOL_ENUM)itemtype) {
        case SYSTEMVAR:
        {
            sigInfo.m_sysVarName=item->text();
            return std::make_pair(true,sigInfo);
        }
        case CAN_FRM:
        case LIN_FRM:
        case FR_FRM:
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
            fillSignalInfo(sigInfo, vname, signame, id);
            return std::make_pair(true,sigInfo);
            break;
        }

        break;
        case SOMEIP_FRM:
        {
            auto someipvaluetype{item->data(SOMEIP_VALUETYPE).toInt()};
            switch ((SOMEIP_ITEM_VALUETYPE)someipvaluetype) {
            case SOMEIP_TYPEREFERENCE:
                fillSomeIpFieldInfo(sigInfo, item);
                return std::make_pair(true,sigInfo);
                break;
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
                sigInfo.m_serviceId=AppSingleton<ArxmlServiceInfo>::instance().getInterfaceByInsName(sigInfo.m_fileName, sigInfo.m_instanceName)->serviceInterfaceId;
                return std::make_pair(true,sigInfo);
                break;
            }
            default:
                break;
            }

        }
        default:break;
        }
    }
 return std::make_pair(false,sigInfo);
}

SelectSignalGroupResult PanelSiganalDisplayDialog::getSignalGroup()
{
    currentUsedType=selectSignalGroup;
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

void PanelSiganalDisplayDialog::buildTree(const QString &itemInfo)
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
            m_sortModel->invalidate();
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
}
