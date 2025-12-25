#include "signaldisplaydialog.h"
#include "ui_dbdisplaydialog.h"
#include "databasemanager.h"
#include "utils.h"
#include "etharxmlserviceinfo.h"
#include "ethernetarxmlfile.h"
#include "GlobalDefine.h"
#include "autosararxmllib.h"
#include "autosarArxmlHandle.h"

#include <QStandardItemModel>
#include <QSortFilterProxyModel>

Q_DECLARE_METATYPE(std::shared_ptr<Cpp>)

#define IDENTIFIER_ROLE Qt::UserRole + 1 // 信号节点会存储id，用以与其他类型节点做区分
#define RESTORE_FILE_NAME Qt::UserRole + 2 // 存储Arxml文件名称
#define RESTORE_INTERFACE_NAME Qt::UserRole + 7 // 存储interface名称
#define SIGNALDIALOG_PROPERTY_PATH Qt::UserRole + 8 // 存储元素路径
#define SIGNALDIALOG_ITEMROLE Qt::UserRole + 5 // 存储SOMEIP相关节点类型，FIELD_ITEM、FILE_ITEM...
#define RESTORE_CPPSTRUCT Qt::UserRole + 9 // 标识该节点通过枚举值存储cpp结构体
#define DIFFERENCE_ITEMTYPE Qt::UserRole + 3 //区分该节点是CAN、LIN...节点还是SOMEIP信号节点

enum SOMEIP_ITEMTYPE_ENUM
{
    FILE_ITEM=1, INTERFACE_ITEM, INSTANCE_ITEM, FIELD_ITEM, VECTORSIZE_ITEM
};

enum SIGNALPROTOCOL_ENUM
{
    SOMEIP_STRING=1, SOMEIP_TYPEREFERENCE
};

enum SYSTEMVARANDSOMEIP_ENUM
{
    STRING_TYPE=1, NUMBER_TYPE
};


SignalDisplayDialog::SignalDisplayDialog(QWidget *parent)
    : DbDisplayDialog(parent)
{
    ui->treeView->setSelectionMode(QAbstractItemView::ExtendedSelection);
}

QList<std::pair<QString, SigInfo> > SignalDisplayDialog::getBaseSignalInfo(DbDisplayDialog::ChannelFlag flag)
{
    resetChnList(getProtocolChannels(flag));
    return getBaseResult();
}

QList<std::pair<QString, SigInfo> > SignalDisplayDialog::getBaseFrameSignalInfo(ChannelFlag flag)
{
    resetChnList(getProtocolChannels(flag));
    return getBaseFSResult();
}

QList<std::pair<QString, SigInfo> > SignalDisplayDialog::getBaseSignalInfo(const Channel &chn)
{
    resetChnList(QList<Channel>()<<chn);
    return getBaseResult();
}

QList<std::tuple<QString, QString, quint32> > SignalDisplayDialog::getAllSignalInfo(DbDisplayDialog::ChannelFlag flag)
{
    resetChnList(getProtocolChannels(flag));
    return getAllResult();
}

QList<std::tuple<QString, QString, quint32> > SignalDisplayDialog::getAllSignalInfo(const Channel &chn)
{
    resetChnList(QList<Channel>()<<chn);
    return getAllResult();
}

StateMap SignalDisplayDialog::buildModels()
{
    StateMap mp;

    auto &dbObj = AppSingleton<DataBaseManager>::instance();
    m_model->setHorizontalHeaderLabels(QStringList()<<tr("Name")<<tr("Tx Node")<<tr("Id")<<tr("Comment"));
    bool hasEthChn=false;
    if (!AppSingleton<ArxmlServiceInfo>::instance().getFileListLoaded().isEmpty())
        hasEthChn = true;
    for(const auto &chn : m_chnList)
    {
        DataBaseLoadState state=dbObj.getDataBaseLoadState(chn);
        mp[chn]=state;
        if(state!=Loaded)
            continue;

        QStandardItem *chnNameItem{createNodeItemAndSetParamit(chn.name)};
        m_model->appendRow(chnNameItem);
        if(chn.type==CAN)
        {
            createCanMessageItem(chnNameItem);
            createCanSignalItem(chnNameItem);
        }
        else if(chn.type==LIN)
        {
            createLinMessageItem(chnNameItem);
            createLinSignalItem(chnNameItem);
        }
        else if(chn.type==FLEXRAY)
        {
            createFxrMessageItem(chnNameItem);
            createFxrSignalItem(chnNameItem);
        }
        else Q_ASSERT(false);
    }
    if(hasEthChn)
    {
        QStandardItem *chnNameItem{createNodeItemAndSetParamit("Eth")};
        m_ethRootItem = chnNameItem;
        m_model->appendRow(chnNameItem);
        createSomeIpMessageItem(chnNameItem);
    }
    return mp;
}

void SignalDisplayDialog::createCanMessageItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(CAN,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(chnNameItem->text());
        if(!AutosarArxmlHandle)
            return;
        QStandardItem *messagesItem{createNodeItemAndSetParamit("Messages")};
        chnNameItem->appendRow(messagesItem);
        auto canFrames=AutosarArxmlHandle->getAllCanFrames();
        for(const auto &canFrameMp:canFrames)
        {
            auto canFrame=canFrameMp.second;
            if(!canFrame)
                continue;
            QStandardItem *msgItem{createNodeItemAndSetParamit(canFrame->name.data())};
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(canFrame->identifier)));
            for(const auto &pdu:canFrame->containPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    QList<UserRolePair> userRoles;
                    userRoles.append({IDENTIFIER_ROLE, canFrame->identifier});
                    QStandardItem *signalItem{createNodeItemAndSetParamit(signal->name.data(), userRoles)};
                    msgItem->appendRow(signalItem);
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
        QStandardItem *messagesItem{createNodeItemAndSetParamit("Messages")};
        chnNameItem->appendRow(messagesItem);
        for(const auto &message : network->messages)
        {
            QStandardItem *msgItem{createNodeItemAndSetParamit(message->name)};
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->id)));
            for(const auto &sig : message->m_signals)
            {
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, message->id});
                QStandardItem *signalItem{createNodeItemAndSetParamit(sig->name, userRoles)};
                msgItem->appendRow(signalItem);
            }
        }
    }
}

void SignalDisplayDialog::createCanSignalItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(CAN,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(chnNameItem->text());

        if(!AutosarArxmlHandle)
            return;
        QStandardItem *signalsItem{createNodeItemAndSetParamit("Signals")};
        chnNameItem->appendRow(signalsItem);
        auto linFrames=AutosarArxmlHandle->getAllLinFrames();
        for(const auto &linFrameMp:linFrames)
        {
            auto linFrame=linFrameMp.second;
            if(!linFrame)
                continue;
            for(const auto &pdu:linFrame->containPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    QList<UserRolePair> userRoles;
                    userRoles.append({IDENTIFIER_ROLE, linFrame->identifier});
                    QStandardItem *sigItem{createNodeItemAndSetParamit(signal->name.data(), userRoles)};
                    signalsItem->appendRow(sigItem);
                    signalsItem->setChild(sigItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(linFrame->identifier)));
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(chnNameItem->text());
        QStandardItem *signalsItem{createNodeItemAndSetParamit("Signals")};
        chnNameItem->appendRow(signalsItem);
        for(const auto &message : network->messages)
        {
            for(const auto &sig : message->m_signals)
            {
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, message->id});
                QStandardItem *sigItem{createNodeItemAndSetParamit(sig->name, userRoles)};
                signalsItem->appendRow(sigItem);
                signalsItem->setChild(sigItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->id)));
            }
        }
    }
}

void SignalDisplayDialog::createLinMessageItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(LIN,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getLinAutosarArxmlHandle(chnNameItem->text());
        if(!AutosarArxmlHandle)
            return;
        QStandardItem *messagesItem{createNodeItemAndSetParamit("Messages")};
        chnNameItem->appendRow(messagesItem);
        auto linFrames=AutosarArxmlHandle->getAllLinFrames();
        for(const auto &linFrameMp:linFrames)
        {
            auto linFrame=linFrameMp.second;
            if(!linFrame)
                continue;
            QStandardItem *msgItem{createNodeItemAndSetParamit(linFrame->name.data())};
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(linFrame->identifier)));
            for(const auto &pdu:linFrame->containPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    QList<UserRolePair> userRoles;
                    userRoles.append({IDENTIFIER_ROLE, linFrame->identifier});
                    QStandardItem *signalItem{createNodeItemAndSetParamit(signal->name.data(), userRoles)};
                    msgItem->appendRow(signalItem);
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(chnNameItem->text());
        QStandardItem *messagesItem{createNodeItemAndSetParamit("Messages")};
        chnNameItem->appendRow(messagesItem);
        for (const auto &message : network->frames())
        {
            QStandardItem *msgItem{createNodeItemAndSetParamit(message->name())};
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->id())));
            for(const auto &sig : message->mySignals())
            {
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, message->id()});
                QStandardItem *signalItem{createNodeItemAndSetParamit(sig.signal->name(), userRoles)};
                msgItem->appendRow(signalItem);
            }
        }
    }
}

void SignalDisplayDialog::createLinSignalItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(LIN,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getLinAutosarArxmlHandle(chnNameItem->text());
        if(!AutosarArxmlHandle)
            return;
        QStandardItem *signalsItem{createNodeItemAndSetParamit("Signals")};
        chnNameItem->appendRow(signalsItem);
        auto linFrames=AutosarArxmlHandle->getAllLinFrames();
        for(const auto &linFrameMp:linFrames)
        {
            auto linFrame=linFrameMp.second;
            if(!linFrame)
                continue;
            for(const auto &pdu:linFrame->containPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    QList<UserRolePair> userRoles;
                    userRoles.append({IDENTIFIER_ROLE, linFrame->identifier});
                    QStandardItem *sigItem{createNodeItemAndSetParamit(signal->name.data(), userRoles)};
                    signalsItem->appendRow(sigItem);
                    signalsItem->setChild(sigItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(linFrame->identifier)));
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(chnNameItem->text());
        QStandardItem *signalsItem{createNodeItemAndSetParamit("Signals")};
        chnNameItem->appendRow(signalsItem);
        for(const auto &message : network->frames())
        {
            for(const auto &sig : message->mySignals())
            {
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, message->id()});
                QStandardItem *sigItem{createNodeItemAndSetParamit(sig.signal->name(), userRoles)};
                signalsItem->appendRow(sigItem);
                signalsItem->setChild(sigItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->id())));
            }
        }
    }
}

void SignalDisplayDialog::createFxrMessageItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getLinAutosarArxmlHandle(chnNameItem->text());
        if(!AutosarArxmlHandle)
            return;
        QStandardItem *messagesItem{createNodeItemAndSetParamit("Messages")};
        chnNameItem->appendRow(messagesItem);
        auto flexrayFrames=AutosarArxmlHandle->getAllFlexrayFrames();
        for(const auto &flexrayFrameMp:flexrayFrames)
        {
            auto flexrayFrame=flexrayFrameMp.second;
            if(!flexrayFrame)
                continue;
            QStandardItem *msgItem{createNodeItemAndSetParamit(flexrayFrame->name.data())};
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(flexrayFrame->slotId)));
            for(const auto &pdu:flexrayFrame->containPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    QList<UserRolePair> userRoles;
                    userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(flexrayFrame->slotId,flexrayFrame->offset,flexrayFrame->repetation))});
                    QStandardItem *signalItem{createNodeItemAndSetParamit(signal->name.data(), userRoles)};
                    msgItem->appendRow(signalItem);
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
        QStandardItem *messagesItem{createNodeItemAndSetParamit("Messages")};
        chnNameItem->appendRow(messagesItem);
        for(const auto &message : network->m_frames)
        {
            QStandardItem *msgItem{createNodeItemAndSetParamit(message->name())};
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->m_slotId)));
            for(const auto &sig : message->m_signals)
            {
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(message->m_slotId, message->m_baseCycle, message->m_cycleRepetition))});
                QStandardItem *signalItem{createNodeItemAndSetParamit(sig->name(), userRoles)};
                msgItem->appendRow(signalItem);
            }
        }
    }
}

void SignalDisplayDialog::createFxrSignalItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(chnNameItem->text());
        if(!AutosarArxmlHandle)
            return;
        auto flexrayFrames=AutosarArxmlHandle->getAllFlexrayFrames();
        QStandardItem *signalsItem{createNodeItemAndSetParamit("Signals")};
        chnNameItem->appendRow(signalsItem);
        for(const auto &flexrayFrameMp:flexrayFrames)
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
                    QStandardItem *sigItem{createNodeItemAndSetParamit(signal->name.data(), userRoles)};
                    signalsItem->appendRow(sigItem);
                    signalsItem->setChild(sigItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(flexrayFrame->slotId)));
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(chnNameItem->text());
        QStandardItem *signalsItem{createNodeItemAndSetParamit("Signals")};
        chnNameItem->appendRow(signalsItem);
        for(const auto &message : network->m_frames)
        {
            for(const auto &sig : message->m_signals)
            {
                QList<UserRolePair> userRoles;
                userRoles.append({IDENTIFIER_ROLE, QVariant::fromValue(FibexFrameKey(message->m_slotId, message->m_baseCycle, message->m_cycleRepetition))});
                QStandardItem *sigItem{createNodeItemAndSetParamit(sig->name(), userRoles)};
                signalsItem->appendRow(sigItem);
                signalsItem->setChild(sigItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->m_slotId)));
            }
        }
    }
}

void SignalDisplayDialog::createSomeIpMessageItem(QStandardItem *ethRootItem)
{
    auto &arxmlInfo=AppSingleton<ArxmlServiceInfo>::instance();
    auto arxmlFiles=arxmlInfo.getFileListLoaded();
    for(QString &fileName:arxmlFiles)
    {
        QStandardItem *fileItem{createNodeItemAndSetParamit(fileName)};
        fileItem->setToolTip(fileName);
        fileItem->setData(FILE_ITEM,SIGNALDIALOG_ITEMROLE);
        ethRootItem->appendRow(fileItem);
        QStringList serviceList=arxmlInfo.getInterfaceInformationStrsByFName(fileName);
        for(QString &service:serviceList)
        {
            // 查看一个service下是否有Server实例
            QStringList serverInstances=arxmlInfo.getPsvcStrByIName(fileName,service);
            QStringList clientInstances=arxmlInfo.getRsvcStrByIName(fileName,service);
            for(auto &serverInstance:serverInstances)
            {
                QList<UserRolePair> userRoles;
                userRoles.append({RESTORE_FILE_NAME, fileName});
                userRoles.append({RESTORE_INTERFACE_NAME, service});
                userRoles.append({SIGNALDIALOG_PROPERTY_PATH, serverInstance});
                userRoles.append({SIGNALDIALOG_ITEMROLE, INSTANCE_ITEM});
                QStandardItem *serverItem{createNodeItemAndSetParamit(serverInstance, userRoles, true)};
                fileItem->appendRow(serverItem);
                // 展开Instance节点
                expandSomeIpInstanceItem(serverItem);
            }
            for(auto &clientInstance:clientInstances)
            {
                QList<UserRolePair> userRoles;
                userRoles.append({RESTORE_FILE_NAME, fileName});
                userRoles.append({RESTORE_INTERFACE_NAME, service});
                userRoles.append({SIGNALDIALOG_PROPERTY_PATH, clientInstance});
                userRoles.append({SIGNALDIALOG_ITEMROLE, INSTANCE_ITEM});
                QStandardItem *clientItem{createNodeItemAndSetParamit(clientInstance, userRoles, true)};
                fileItem->appendRow(clientItem);
                // 展开Instance节点
                expandSomeIpInstanceItem(clientItem);
            }
        }
    }
}

void SignalDisplayDialog::expandSomeIpInstanceItem(QStandardItem *instanceItem)
{
    auto &arxmlInfo=AppSingleton<ArxmlServiceInfo>::instance();
    QString fileName=instanceItem->data(RESTORE_FILE_NAME).toString();
    QString serviceName=instanceItem->data(RESTORE_INTERFACE_NAME).toString();
    QStringList fieldList=arxmlInfo.getFieldInfoStrByIName(fileName,serviceName);
    for(auto &field:fieldList)
    {
        QList<UserRolePair> userRoles;
        userRoles.append({RESTORE_FILE_NAME, fileName});
        userRoles.append({SIGNALDIALOG_ITEMROLE, FIELD_ITEM});
        userRoles.append({RESTORE_INTERFACE_NAME, serviceName});
        QStandardItem *fieldItem{createNodeItemAndSetParamit(field, userRoles, true)};
        // Path格式：instance.field
        constructPathInfo(instanceItem,fieldItem,field);
        instanceItem->appendRow(fieldItem);
        expandSomeIpFieldItem(fieldItem);
    }
}

void SignalDisplayDialog::expandSomeIpFieldItem(QStandardItem *fieldItem)
{
    auto &arxmlInfo=AppSingleton<ArxmlServiceInfo>::instance();
    QString fieldName=fieldItem->text();
    QString fileName=fieldItem->data(RESTORE_FILE_NAME).toString();
    auto fieldInfo=arxmlInfo.getFieldInfoByName(fileName,fieldName);
    if(!fieldInfo)
        return;
    auto cppSt=fieldInfo->Cpp;
    if(!cppSt)
        return;
    makeItemByCategory(cppSt,fieldItem);
}

void SignalDisplayDialog::makeItemByCategory(std::shared_ptr<Cpp> cpp, QStandardItem *item)
{
    QString fieldName=item->text();
    auto cppCategory=cpp->categry;
    switch (cppCategory)
    {
    case TYPE_REFERENCE:
    {
        configTypeReferenceItem(item, cpp);
        break;
    }
    case VECTOR:
    {
        makeVectorItem(cpp,item,PARENT_ISNULL,fieldName);
        break;
    }
    case STRUCTURE:
    {
        makeStructureItem(cpp,item,PARENT_ISNULL,fieldName);
        break;
    }
    case ARRAY:
    {
        makeArrayItem(cpp,item,PARENT_ISNULL,fieldName);
        break;
    }
    case STRING:
    {
        break;
    }
    default:
    {
        break;
    }
    }
}

void SignalDisplayDialog::makeVectorItem(std::shared_ptr<Cpp> cpp, QStandardItem *parentItem,PARENT_ITEM_TYPE pItemType,const QString &cppName,int index)
{
    QString tmpItemInfo=parentItem->data(SIGNALDIALOG_PROPERTY_PATH).toString();
    auto vectorMaxSize=cpp->vectorMaxSize;
    QStandardItem *vectorEle1_1 = nullptr;
    QList<UserRolePair> userRoles;
    if(pItemType==PARENT_ISNULL||pItemType==PARENT_ISSTRUCT)
    {
        vectorEle1_1=createNodeItemAndSetParamit(QString("%1{min=0,max=%2}").arg(cppName).arg(vectorMaxSize), userRoles, true);
    }
    else if(pItemType==PARENT_ISARRAY||pItemType==PARENT_ISVECTOR)
    {
        vectorEle1_1=createNodeItemAndSetParamit(QString("Item[%1]{min=0,max=%2}").arg(index).arg(vectorMaxSize), userRoles, true);
        tmpItemInfo.append(QString(".%1").arg(cpp->shortName.data()));
    }
    if(!vectorEle1_1)
        return;
    QString vectorInfo2St=getVector2StName(cpp);
    auto vectorEle1_2=createNodeItemAndSetParamit(vectorInfo2St+QString("[%1]").arg(vectorMaxSize), userRoles, true);
    parentItem->appendRow({vectorEle1_1,vectorEle1_2});

    auto vectorEle2_1=createNodeItemAndSetParamit("Items");
    vectorEle2_1->setToolTip(vectorEle2_1->text());
    auto eleCppList=cpp->subElements;
    userRoles.append({SIGNALDIALOG_ITEMROLE, VECTORSIZE_ITEM});
    userRoles.append({SIGNALDIALOG_PROPERTY_PATH, tmpItemInfo});
    userRoles.append({RESTORE_CPPSTRUCT, QVariant::fromValue(cpp)});
    auto vectorEle2_2=createNodeItemAndSetParamit(QString("0...%1").arg(eleCppList->size()), userRoles, true);
    vectorEle1_1->appendRow({vectorEle2_1,vectorEle2_2});
    int vectorIndex=0;
    for(auto &vectorEle:*eleCppList)
    {
        QString tmoItemInfoStr=tmpItemInfo+QString("[%1]").arg(vectorIndex);
        vectorEle2_1->setData(tmoItemInfoStr,SIGNALDIALOG_PROPERTY_PATH);
        auto vecItemCategry=vectorEle->categry;
        switch (vecItemCategry)
        {
        case TYPE_REFERENCE:
        {
            userRoles.clear();
            userRoles.append({SIGNALDIALOG_PROPERTY_PATH, tmoItemInfoStr});
            userRoles.append({SIGNALDIALOG_PROPERTY_PATH, tmoItemInfoStr});
            auto typeItem_1=createNodeItemAndSetParamit(QString("Item[%1]").arg(vectorIndex), userRoles, true);
            auto typeItem_2=createNodeItemAndSetParamit(vectorEle->shortName.data());
            configTypeReferenceItem(typeItem_1,vectorEle);
            configTypeReferenceItem(typeItem_2,vectorEle);
            vectorEle2_1->appendRow({typeItem_1,typeItem_2});
            vectorIndex++;
            break;
        }
        case VECTOR:
        {
            makeVectorItem(vectorEle,vectorEle2_1,PARENT_ISVECTOR,"",vectorIndex++);
            break;
        }
        case STRUCTURE:
        {
            makeStructureItem(vectorEle,vectorEle2_1,PARENT_ISVECTOR,"",vectorIndex++);
            break;
        }
        case ARRAY:
        {
            makeArrayItem(vectorEle,vectorEle2_1,PARENT_ISVECTOR,"",vectorIndex++);
            break;
        }
        case STRING:
        {
            break;
        }
        default:
        {
            break;
        }
        }
    }
}

void SignalDisplayDialog::makeArrayItem(std::shared_ptr<Cpp> cpp, QStandardItem *parentItem, PARENT_ITEM_TYPE pItemType, const QString &cppName, int index)
{
    QString tmpItemInfo=parentItem->data(SIGNALDIALOG_PROPERTY_PATH).toString();
    auto arraySize=cpp->arraySize;
    QStandardItem *arrayEle1_1=nullptr;
    QList<UserRolePair> userRoles;
    if(pItemType==PARENT_ISNULL)
    {
        arrayEle1_1=createNodeItemAndSetParamit(QString("Value{min=0,max=%1}").arg(arraySize), userRoles, true);
    }
    else if(pItemType==PARENT_ISARRAY||pItemType==PARENT_ISVECTOR)
    {
        arrayEle1_1=createNodeItemAndSetParamit(QString("Item[%1]{min=0,max=%2}").arg(index).arg(arraySize), userRoles, true);
        tmpItemInfo.append(QString(".%1").arg(cpp->shortName.data()));
    }
    else
    {
        arrayEle1_1=createNodeItemAndSetParamit(QString("%1{min=0,max=%2}").arg(cppName).arg(arraySize), userRoles, true);
        tmpItemInfo.append(QString(".%1").arg(cppName));
    }
    auto eleCppList= cpp->subElements;
    if(eleCppList->size()==0) return;
    QString vectorInfo2St=getVector2StName(cpp);
    auto arrayEle1_2=createNodeItemAndSetParamit(vectorInfo2St+QString("[%1]").arg(arraySize), userRoles, true);
    parentItem->appendRow({arrayEle1_1,arrayEle1_2});
    auto arrayEle2_1=createNodeItemAndSetParamit("Items", userRoles, true);
    auto arrayEle2_2=createNodeItemAndSetParamit(QString("0...%1").arg(arraySize), userRoles, true);
    arrayEle1_1->appendRow({arrayEle2_1,arrayEle2_2});

    int arrayIndex=0;
    for(auto &arrayEle:*eleCppList)
    {
        QString tmoItemInfoStr=tmpItemInfo+QString("[%1]").arg(arrayIndex);
        arrayEle2_1->setData(tmoItemInfoStr,SIGNALDIALOG_PROPERTY_PATH);
        auto vecItemCategry=arrayEle->categry;
        switch (vecItemCategry)
        {
        case TYPE_REFERENCE:
        {
            userRoles.clear();
            userRoles.append({SIGNALDIALOG_PROPERTY_PATH, tmoItemInfoStr});
            auto typeItem_1=createNodeItemAndSetParamit(QString("Item[%1]").arg(arrayIndex), userRoles, true);
            auto typeItem_2=createNodeItemAndSetParamit(arrayEle->shortName.data());
            configTypeReferenceItem(typeItem_1,arrayEle);
            configTypeReferenceItem(typeItem_2,arrayEle);
            arrayEle2_1->appendRow({typeItem_1,typeItem_2});
            arrayIndex++;
            break;
        }
        case VECTOR:
        {
            makeVectorItem(arrayEle,arrayEle2_1,PARENT_ISARRAY,"",arrayIndex++);
            break;
        }
        case STRUCTURE:
        {
            makeStructureItem(arrayEle,arrayEle2_1,PARENT_ISARRAY,"",arrayIndex++);
            break;
        }
        case ARRAY:
        {
            makeArrayItem(arrayEle,arrayEle2_1,PARENT_ISARRAY,"",arrayIndex++);
            break;
        }
        case STRING:
        {
            break;
        }
        default:
        {
            break;
        }
        }
    }
}

void SignalDisplayDialog::makeStructureItem(std::shared_ptr<Cpp> cpp, QStandardItem *parentItem, PARENT_ITEM_TYPE pItemType, const QString &cppName, int index)
{
    QString tmpItemInfo=parentItem->data(SIGNALDIALOG_PROPERTY_PATH).toString();
    QStandardItem *structItem_1=nullptr;
    QList<UserRolePair> userRoles;
    userRoles.append({SIGNALDIALOG_PROPERTY_PATH, tmpItemInfo});
    if(pItemType==PARENT_ISNULL||pItemType==PARENT_ISSTRUCT)
    {
        structItem_1=createNodeItemAndSetParamit(cppName, userRoles, true);
    }
    else if(pItemType==PARENT_ISARRAY||pItemType==PARENT_ISVECTOR)
    {
        structItem_1=createNodeItemAndSetParamit(QString("Item[%1]").arg(index), userRoles, true);
    }
    userRoles.clear();
    QStandardItem *structItem_2=createNodeItemAndSetParamit(cpp->shortName.data(), userRoles, true);
    parentItem->appendRow({structItem_1,structItem_2});
    auto subElements=cpp->subElements;

    for(auto &subEle:*subElements)
    {
        QString tmpItemInfoStr=tmpItemInfo+"."+subEle->shortName.data();
        structItem_1->setData(tmpItemInfoStr,SIGNALDIALOG_PROPERTY_PATH);
        auto vecItemCategry=subEle->categry;
        switch (vecItemCategry)
        {
        case TYPE_REFERENCE:
        {
            userRoles.clear();
            userRoles.append({SIGNALDIALOG_PROPERTY_PATH, tmpItemInfoStr});
            auto typeItem_1=createNodeItemAndSetParamit(subEle->shortName.data(), userRoles, true);
            configTypeReferenceItem(typeItem_1,subEle);
            structItem_1->appendRow(typeItem_1);
            break;
        }
        case VECTOR:
        {
            makeVectorItem(subEle,structItem_1,PARENT_ISSTRUCT,subEle->shortName.data());
            break;
        }
        case STRUCTURE:
        {
            makeStructureItem(subEle,structItem_1,PARENT_ISSTRUCT,subEle->shortName.data());
            break;
        }
        case ARRAY:
        {
            makeArrayItem(subEle,structItem_1,PARENT_ISSTRUCT,subEle->shortName.data());
            break;
        }
        case STRING:
        {
            break;
        }
        default:
        {
            break;
        }
        }
    }
}

void SignalDisplayDialog::configTypeReferenceItem(QStandardItem *item, std::shared_ptr<Cpp> cpp)
{
    item->setToolTip(item->text());
    item->setData(QVariant::fromValue(cpp),RESTORE_CPPSTRUCT);
    item->setData(111,IDENTIFIER_ROLE);
    item->setData('true', DIFFERENCE_ITEMTYPE);
}

void SignalDisplayDialog::constructPathInfo(QStandardItem *parentItem,QStandardItem *item,const QString &addString)
{
    QString pathInfo=parentItem->data(SIGNALDIALOG_PROPERTY_PATH).toString();
    item->setData(pathInfo+"."+addString,SIGNALDIALOG_PROPERTY_PATH);
}

QList<std::pair<QString, SigInfo> > SignalDisplayDialog::getBaseResult()
{
    QList<std::pair<QString, SigInfo>> ret;
    if(exec()!=QDialog::Accepted) return ret;
    SigInfo sigInfo;

    QModelIndexList indexes = ui->treeView->selectionModel()->selection().indexes();
    for(const auto& index : std::as_const(indexes))
    {
        if (index.column() != 0) continue;
        QModelIndex sourceIndex = m_sortModel->mapToSource(index);
        if (!sourceIndex.isValid()) continue;

        QModelIndex sourceIndexC0 = sourceIndex.sibling(sourceIndex.row(), 0);
        if (!sourceIndexC0.isValid()) continue;

        QStandardItem *item = m_model->itemFromIndex(sourceIndexC0);
        QVariant var = item->data(Qt::UserRole+1);
        if (!var.isValid()) continue;

        QString vname;
        QString signame;
        QStandardItem *p = item->parent();
        while(p!=nullptr)
        {
            vname = p->text();
            p = p->parent();
        }
        if(!item->data(DIFFERENCE_ITEMTYPE).isValid())
        {
            sigInfo.m_sigName = sourceIndexC0.data().toString();
            sigInfo.m_fileName=AppSingleton<DataBaseManager>::instance().getFrameNameByIdVarient(vname,var);
        }
        else
        {
            sigInfo.m_sigName=item->data(SIGNALDIALOG_PROPERTY_PATH).toString();
            sigInfo.m_cpp=item->data(RESTORE_CPPSTRUCT).value<std::shared_ptr<Cpp>>();
            sigInfo.m_isField=true;
            QStandardItem *fieldItem=findFieldItem(item);
            if(fieldItem)
            {
                sigInfo.m_serviceName = fieldItem->data(RESTORE_INTERFACE_NAME).toString();
                sigInfo.m_fileName=fieldItem->data(RESTORE_FILE_NAME).toString();
                sigInfo.m_fieldName=fieldItem->text();
            }
        }
        ret.append(std::make_pair(vname,sigInfo));
    }
    return ret;
}

QList<std::pair<QString, SigInfo> > SignalDisplayDialog::getBaseFSResult()
{
    QList<std::pair<QString, SigInfo>> ret;
    if(exec()!=QDialog::Accepted) return ret;
    SigInfo sigInfo;

    QModelIndexList indexes = ui->treeView->selectionModel()->selection().indexes();
    for(const auto& index : std::as_const(indexes))
    {
        if (index.column() != 0) continue;
        QModelIndex sourceIndex = m_sortModel->mapToSource(index);
        if (!sourceIndex.isValid()) continue;

        QModelIndex sourceIndexC0 = sourceIndex.sibling(sourceIndex.row(), 0);
        if (!sourceIndexC0.isValid()) continue;

        QStandardItem *item = m_model->itemFromIndex(sourceIndexC0);
        QVariant var = item->data(IDENTIFIER_ROLE);
        if (!var.isValid()) continue;

        QString vname;
        QString signame;
        QStandardItem *p = item->parent();
        while(p!=nullptr)
        {
            vname = p->text();
            p = p->parent();
        }
        if(!item->data(DIFFERENCE_ITEMTYPE).isValid())
        {
            sigInfo.m_sigName = sourceIndexC0.data().toString();
            sigInfo.m_fileName=AppSingleton<DataBaseManager>::instance().getFrameNameByIdVarient(vname,var);
        }
        else
        {
            sigInfo.m_sigName=item->data(SIGNALDIALOG_PROPERTY_PATH).toString();
            sigInfo.m_cpp=item->data(RESTORE_CPPSTRUCT).value<std::shared_ptr<Cpp>>();
            sigInfo.m_isField=true;
            QStandardItem *fieldItem=findFieldItem(item);
            if(fieldItem)
            {
                sigInfo.m_serviceName = fieldItem->data(RESTORE_INTERFACE_NAME).toString();
                sigInfo.m_fileName=fieldItem->data(RESTORE_FILE_NAME).toString();
                sigInfo.m_fieldName=fieldItem->text();
            }
        }
        ret.append(std::make_pair(vname,sigInfo));
    }
    return ret;
}

QList<std::tuple<QString, QString, quint32>> SignalDisplayDialog::getAllResult()
{
    QList<std::tuple<QString, QString, quint32>> ret;
    if(exec()!=QDialog::Accepted) return ret;

    QModelIndexList indexes = ui->treeView->selectionModel()->selection().indexes();
    for(const auto &index : indexes)
    {
        if (index.column() != 0) continue;
        QModelIndex sourceIndex = m_sortModel->mapToSource(index);
        if (!sourceIndex.isValid()) continue;

        QModelIndex sourceIndexC0 = sourceIndex.sibling(sourceIndex.row(), 0);
        if (!sourceIndexC0.isValid()) continue;

        QStandardItem *item = m_model->itemFromIndex(sourceIndexC0);
        QVariant var = item->data(IDENTIFIER_ROLE);
        if (!var.isValid()) continue;

        QString vname;
        QString signame;
        quint32 id;
        QStandardItem *p = item->parent();
        while(p!=nullptr)
        {
            vname = p->text();
            p = p->parent();
        }
        signame = sourceIndexC0.data().toString();
        id = var.value<quint32>();
        ret.append(std::make_tuple(vname,signame,id));
    }
    return ret;
}
