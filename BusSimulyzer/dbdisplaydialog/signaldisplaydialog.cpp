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
    for(const auto &chn : m_chnList)
    {
        if(chn.name.contains("Ethernet"))
        {
            mp.insert(chn,DataBaseLoadState::Loaded);
            hasEthChn=true;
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
        QStandardItem *chnNameItem = new QStandardItem("Eth");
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
        QStandardItem *messagesItem=new QStandardItem("Messages");
        chnNameItem->appendRow(messagesItem);
        auto canFrames=AutosarArxmlHandle->getAllCanFrames();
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
        QStandardItem *messagesItem = new QStandardItem("Messages");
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

void SignalDisplayDialog::createCanSignalItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(CAN,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getCanAutosarArxmlHandle(chnNameItem->text());

        if(!AutosarArxmlHandle)
            return;
        QStandardItem *signalsItem=new QStandardItem("Signals");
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
                    QStandardItem *sigItem=new QStandardItem(signal->name.data());
                    sigItem->setData(linFrame->identifier,Qt::UserRole+1);
                    signalsItem->appendRow(sigItem);
                    signalsItem->setChild(sigItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(linFrame->identifier)));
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

void SignalDisplayDialog::createLinMessageItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(LIN,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getLinAutosarArxmlHandle(chnNameItem->text());
        if(!AutosarArxmlHandle)
            return;
        QStandardItem *messagesItem = new QStandardItem("Messages");
        chnNameItem->appendRow(messagesItem);
        auto linFrames=AutosarArxmlHandle->getAllLinFrames();
        for(const auto &linFrameMp:linFrames)
        {
            auto linFrame=linFrameMp.second;
            if(!linFrame)
                continue;
            QStandardItem *msgItem=new QStandardItem(linFrame->name.data());
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(linFrame->identifier)));
            for(const auto &pdu:linFrame->containPdus)
            {
                for(const auto &signal:pdu->containSignals)
                {
                    QStandardItem *signalItem=new QStandardItem(signal->name.data());
                    signalItem->setData(linFrame->identifier,Qt::UserRole+1);
                    msgItem->appendRow(signalItem);
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(chnNameItem->text());
        QStandardItem *messagesItem = new QStandardItem("Messages");
        chnNameItem->appendRow(messagesItem);
        for (const auto &message : network->frames())
        {
            QStandardItem *msgItem = new QStandardItem(message->name());
            messagesItem->appendRow(msgItem);
            messagesItem->setChild(msgItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(message->id())));
            for(const auto &sig : message->mySignals())
            {
                QStandardItem *signalItem = new QStandardItem(sig.signal->name());
                signalItem->setData(message->id(), Qt::UserRole+1);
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
        QStandardItem *signalsItem=new QStandardItem("Signals");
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
                    QStandardItem *sigItem=new QStandardItem(signal->name.data());
                    sigItem->setData(linFrame->identifier,Qt::UserRole+1);
                    signalsItem->appendRow(sigItem);
                    signalsItem->setChild(sigItem->index().row(),2,new QStandardItem(Utils::Base::formatHexNum(linFrame->identifier)));
                }
            }
        }
    }
    else
    {
        auto network = AppSingleton<DataBaseManager>::instance().getLdfNetwork(chnNameItem->text());
        QStandardItem *signalsItem = new QStandardItem("Signals");
        chnNameItem->appendRow(signalsItem);
        for(const auto &message : network->frames())
        {
            for(const auto &sig : message->mySignals())
            {
                QStandardItem *sigItem = new QStandardItem(sig.signal->name());
                sigItem->setData(message->id(), Qt::UserRole+1);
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
        QStandardItem *messagesItem=new QStandardItem("Messages");
        chnNameItem->appendRow(messagesItem);
        auto flexrayFrames=AutosarArxmlHandle->getAllFlexrayFrames();
        for(const auto &flexrayFrameMp:flexrayFrames)
        {
            auto flexrayFrame=flexrayFrameMp.second;
            if(!flexrayFrame)
                continue;
            QStandardItem *msgItem = new QStandardItem(flexrayFrame->name.data());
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
        QStandardItem *messagesItem = new QStandardItem("Messages");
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

void SignalDisplayDialog::createFxrSignalItem(QStandardItem *chnNameItem)
{
    auto isArxml=AppSingleton<DataBaseManager>::instance().isLoadArxml(Channel(FLEXRAY,chnNameItem->text()));
    if(isArxml)
    {
        auto AutosarArxmlHandle=AppSingleton<DataBaseManager>::instance().getFlexrayAutosarArxmlHandle(chnNameItem->text());
        if(!AutosarArxmlHandle)
            return;
        auto flexrayFrames=AutosarArxmlHandle->getAllFlexrayFrames();
        QStandardItem *signalsItem=new QStandardItem("Signals");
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

void SignalDisplayDialog::createSomeIpMessageItem(QStandardItem *ethRootItem)
{
    auto &arxmlInfo=AppSingleton<ArxmlServiceInfo>::instance();
    auto arxmlFiles=arxmlInfo.getFileListLoaded();
    for(QString &fileName:arxmlFiles)
    {
        QStandardItem *fileItem = new QStandardItem(fileName);
        fileItem->setToolTip(fileName);
        fileItem->setData("File",SIGNALDIALOG_ITEMROLE);
        ethRootItem->appendRow(fileItem);
        QStringList serviceList=arxmlInfo.getInterfaceInformationStrsByFName(fileName);
        for(QString &service:serviceList)
        {
            // 查看一个service下是否有Server实例
            QStringList serverInstances=arxmlInfo.getPsvcStrByIName(fileName,service);
            QStringList clientInstances=arxmlInfo.getRsvcStrByIName(fileName,service);
            for(auto &serverInstance:serverInstances)
            {
                QStandardItem *serverItem=new QStandardItem(serverInstance);
                serverItem->setToolTip(serverInstance);
                serverItem->setData(fileName,RESTORE_FILE_NAME);
                serverItem->setData(service,RESTORE_INTERFACE_NAME);
                serverItem->setData(serverInstance,SIGNALDIALOG_PROPERTY_PATH);
                serverItem->setData("Instance",SIGNALDIALOG_ITEMROLE);
                fileItem->appendRow(serverItem);
                // 展开Instance节点
                expandSomeIpInstanceItem(serverItem);
            }
            for(auto &clientInstance:clientInstances)
            {
                QStandardItem *clientItem=new QStandardItem(clientInstance);
                clientItem->setToolTip(clientInstance);
                clientItem->setData(fileName,RESTORE_FILE_NAME);
                clientItem->setData(service,RESTORE_INTERFACE_NAME);
                clientItem->setData(clientInstance,SIGNALDIALOG_PROPERTY_PATH);
                clientItem->setData("Instance",SIGNALDIALOG_ITEMROLE);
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
        QStandardItem *fieldItem=new QStandardItem(field);
        fieldItem->setToolTip(field);
        fieldItem->setData(fileName,RESTORE_FILE_NAME);
        fieldItem->setData("Field",SIGNALDIALOG_ITEMROLE);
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
        item->setData(24, Qt::UserRole + 20);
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
    if(pItemType==PARENT_ISNULL||pItemType==PARENT_ISSTRUCT)
    {
        vectorEle1_1=new QStandardItem(QString("%1{min=0,max=%2}").arg(cppName).arg(vectorMaxSize));
    }
    else if(pItemType==PARENT_ISARRAY||pItemType==PARENT_ISVECTOR)
    {
        vectorEle1_1=new QStandardItem(QString("Item[%1]{min=0,max=%2}").arg(index).arg(vectorMaxSize));
        tmpItemInfo.append(QString(".%1").arg(cpp->shortName.data()));
    }
    if(!vectorEle1_1)
        return;
    vectorEle1_1->setToolTip(vectorEle1_1->text());
    QString vectorInfo2St=getVector2StName(cpp);
    auto vectorEle1_2=new QStandardItem(vectorInfo2St+QString("[%1]").arg(vectorMaxSize));
    vectorEle1_2->setToolTip(vectorEle1_2->text());
    parentItem->appendRow({vectorEle1_1,vectorEle1_2});

    auto vectorEle2_1=new QStandardItem("Items");
    vectorEle2_1->setToolTip(vectorEle2_1->text());
    auto eleCppList=cpp->subElements;
    auto vectorEle2_2=new QStandardItem(QString("0...%1").arg(eleCppList->size()));
    vectorEle2_2->setData("VECTOR_SIZE",Qt::UserRole+10);
    vectorEle2_2->setToolTip(vectorEle2_2->text());
    vectorEle2_2->setData(tmpItemInfo,SIGNALDIALOG_PROPERTY_PATH);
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
            auto typeItem_1=new QStandardItem(QString("Item[%1]").arg(vectorIndex));
            auto typeItem_2=new QStandardItem(vectorEle->shortName.data());
            configTypeReferenceItem(typeItem_1,vectorEle);
            configTypeReferenceItem(typeItem_2,vectorEle);
            typeItem_1->setData(tmoItemInfoStr,SIGNALDIALOG_PROPERTY_PATH);
            typeItem_1->setData(24,Qt::UserRole+20);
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
    if(pItemType==PARENT_ISNULL)
    {
        arrayEle1_1=new QStandardItem(QString("Value{min=0,max=%1}").arg(arraySize));
    }
    else if(pItemType==PARENT_ISARRAY||pItemType==PARENT_ISVECTOR)
    {
        arrayEle1_1=new QStandardItem(QString("Item[%1]{min=0,max=%2}").arg(index).arg(arraySize));
        tmpItemInfo.append(QString(".%1").arg(cpp->shortName.data()));
    }
    else
    {
        arrayEle1_1=new QStandardItem(QString("%1{min=0,max=%2}").arg(cppName).arg(arraySize));
        tmpItemInfo.append(QString(".%1").arg(cppName));
    }
    arrayEle1_1->setToolTip(arrayEle1_1->text());
    auto eleCppList= cpp->subElements;
    if(eleCppList->size()==0) return;
    QString vectorInfo2St=getVector2StName(cpp);
    auto arrayEle1_2=new QStandardItem(vectorInfo2St+QString("[%1]").arg(arraySize));
    arrayEle1_2->setToolTip(arrayEle1_2->text());
    parentItem->appendRow({arrayEle1_1,arrayEle1_2});
    auto arrayEle2_1=new QStandardItem("Items");
    arrayEle2_1->setToolTip(arrayEle2_1->text());
    auto arrayEle2_2=new QStandardItem(QString("0...%1").arg(arraySize));
    arrayEle2_2->setToolTip(arrayEle2_2->text());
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
            auto typeItem_1=new QStandardItem(QString("Item[%1]").arg(arrayIndex));
            auto typeItem_2=new QStandardItem(arrayEle->shortName.data());
            configTypeReferenceItem(typeItem_1,arrayEle);
            configTypeReferenceItem(typeItem_2,arrayEle);
            typeItem_1->setData(tmoItemInfoStr,SIGNALDIALOG_PROPERTY_PATH);
            typeItem_1->setData(24,Qt::UserRole+20);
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
    if(pItemType==PARENT_ISNULL||pItemType==PARENT_ISSTRUCT)
    {
        structItem_1=new QStandardItem(cppName);
    }
    else if(pItemType==PARENT_ISARRAY||pItemType==PARENT_ISVECTOR)
    {
        structItem_1=new QStandardItem(QString("Item[%1]").arg(index));
    }
    structItem_1->setToolTip(structItem_1->text());
    QStandardItem *structItem_2=new QStandardItem(cpp->shortName.data());
    structItem_2->setToolTip(structItem_2->text());
    parentItem->appendRow({structItem_1,structItem_2});
    auto subElements=cpp->subElements;
    structItem_1->setData(tmpItemInfo,SIGNALDIALOG_PROPERTY_PATH);

    for(auto &subEle:*subElements)
    {
        QString tmpItemInfoStr=tmpItemInfo+"."+subEle->structEleName.data();
        structItem_1->setData(tmpItemInfoStr,SIGNALDIALOG_PROPERTY_PATH);
        auto vecItemCategry=subEle->categry;
        switch (vecItemCategry)
        {
        case TYPE_REFERENCE:
        {
            auto typeItem_1=new QStandardItem(subEle->structEleName.data());
            configTypeReferenceItem(typeItem_1,subEle);
            typeItem_1->setData(tmpItemInfoStr,SIGNALDIALOG_PROPERTY_PATH);
            typeItem_1->setData(24,Qt::UserRole+20);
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
    auto compuMethod=cpp->computhed;
    if(!compuMethod)
        return;
    auto methodType=compuMethod->category;
    switch (methodType)
    {
    // 视为连续信号量
    case Identical_Type:
    case Linear_Type:
    {
        item->setData(signalType::signalContinuous,ITEM_TYPE); // 用作过滤
        break;
    }
    case TextTable_Type:
    {
        item->setData(signalType::signalDiscrete,ITEM_TYPE); // 用作过滤
        break;
    }
    default:
    {
        item->setData(signalType::noSiganl,ITEM_TYPE);
        break;
    }
    }
    item->setData(QVariant::fromValue(cpp),STORAGE_CPPSTRUCT);
    item->setData("Number", Qt::UserRole + 21);
    item->setData(111,Qt::UserRole+1);
}

void SignalDisplayDialog::constructPathInfo(QStandardItem *parentItem,QStandardItem *item,const QString &addString)
{
    QString pathInfo=parentItem->data(SIGNALDIALOG_PROPERTY_PATH).toString();
    item->setData(pathInfo+"."+addString,SIGNALDIALOG_PROPERTY_PATH);
}

QString SignalDisplayDialog::getVector2StName(std::shared_ptr<Cpp> cpp)
{
    auto temCpp=cpp->elementTemplate;
    auto temCppCategory=temCpp->categry;
    switch (temCppCategory)
    {
    case TYPE_REFERENCE:
    {
        auto type = temCpp->type;
        switch (type)
        {
        case bool_type:
            return "bool";
        case uint8_t_type:
            return "uint8";
        case int8_t_type:
            return "int8";
        case uint16_t_type:
            return "uint16";
        case int16_t_type:
            return "int16";
        case uint32_t_type:
            return "uint32";
        case int32_t_type:
            return "int32";
        case uint64_t_type:
            return "uint64";
        case int64_t_type:
            return "int64";
        case float_type:
            return "float";
        case double_type:
            return "double";
        default:
            return "Unknow";
        }
        break;
    }
    case VECTOR:
    case STRUCTURE:
    case ARRAY:
    case STRING:
        return temCpp->shortName.data();
    default:
    {
        break;
    }
    }
    return "";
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
        if(!item->data(Qt::UserRole+21).isValid())
            sigInfo.m_sigName = sourceIndexC0.data().toString();
        else
        {
            sigInfo.m_sigName=item->data(SIGNALDIALOG_PROPERTY_PATH).toString();
            sigInfo.m_cpp=item->data(STORAGE_CPPSTRUCT).value<std::shared_ptr<Cpp>>();
            sigInfo.m_isField=true;
            QStandardItem *fieldItem=findFieldItem(item);
            if(fieldItem)
            {
                sigInfo.m_fileName=fieldItem->data(RESTORE_FILE_NAME).toString();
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
        if(!item->data(Qt::UserRole+21).isValid())
        {
            sigInfo.m_sigName = sourceIndexC0.data().toString();
            sigInfo.m_fileName=AppSingleton<DataBaseManager>::instance().getFrameNameByIdVarient(vname,var);
        }
        else
        {
            sigInfo.m_sigName=item->data(SIGNALDIALOG_PROPERTY_PATH).toString();
            sigInfo.m_cpp=item->data(STORAGE_CPPSTRUCT).value<std::shared_ptr<Cpp>>();
            sigInfo.m_isField=true;
            QStandardItem *fieldItem=findFieldItem(item);
            if(fieldItem)
            {
                sigInfo.m_fileName=fieldItem->data(RESTORE_FILE_NAME).toString();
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
        QVariant var = item->data(Qt::UserRole+1);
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
