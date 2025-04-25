#include "RequestMappingModel.h"
#include"lasaLog.h"
#include"RequestWidget.h"
#include<QColor>

RequestMappingModel::RequestMappingModel(QObject *parent):
    QAbstractTableModel{parent}
{
    initMapping();
}

int RequestMappingModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_mapping.count();
}

int RequestMappingModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_columnCount;
}

QVariant RequestMappingModel::data(const QModelIndex &index, int role) const
{
    if(!index.isValid())
    {
        return QVariant{};
    }
    auto row{index.row()};
    auto column{index.column()};
    if(role==Qt::DisplayRole)
    {
        auto tmp{m_mapping.cbegin()+row};
        if(column==(int)TableColumn::Value)
        {
            return tmp.key();
        }
        else
        {
            return tmp.value();
        }
    }
    return QVariant{};
}

QVariant RequestMappingModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if(Qt::DisplayRole!=role)
    {
        return QVariant{};
    }
    if(Qt::Horizontal==orientation)
    {
        switch ((TableColumn)section)
        {
        case TableColumn::Value:
        {
            return tr("Value");
            break;
        }
        case TableColumn::Description:
        {
            return tr("Description");
            break;
        }
        }
    }
    return QVariant{};
}

bool RequestMappingModel::removeRows(int position, int rows, const QModelIndex &index)
{
//    beginRemoveRows(index,position,position+rows-1);
//    for(auto row{0};row<rows;++row)
//    {
//        m_sysVarList->removeAt(position+row);
//    }
//    updateFilteredList();
//    endRemoveRows();
//    updataPythonSrc();
    return true;
}

Qt::ItemFlags RequestMappingModel::flags(const QModelIndex &index) const
{
    if(!index.isValid())
    {
        return Qt::ItemIsEnabled;
    }
    return QAbstractTableModel::flags(index)&(~Qt::ItemIsEditable);
}

bool RequestMappingModel::appendRow(const QPair<QString, QString> &newPair)
{
//    emit AppSingleton<BsCore>::instance().sigSysVarUpdated();
//    beginInsertRows(QModelIndex{},m_sysVarList->length(),m_sysVarList->length());
//    m_sysVarList->append(variable);
//    updateFilteredList();
//    endInsertRows();
//    updataPythonSrc();
//    return insertRows(m_sysVarList->length(),1,QModelIndex{});
    m_mapping.insert(newPair.first,newPair.second);
    return true;
}

QPair<QString, QString> RequestMappingModel::getData(const QModelIndex &index)
{
    auto dataIterator(m_mapping.cbegin()+index.row());
    return qMakePair<QString,QString>(dataIterator.key(),dataIterator.value());
}

void RequestMappingModel::initMapping()
{
    m_mapping.insert("1001","defaultSession");
    m_mapping.insert("1002","ProgrammingSession");
    m_mapping.insert("1003","extendedDiagnosticSession");
    m_mapping.insert("1004","safetySystemDiagnosticSession");
    //11服务
    m_mapping.insert("1101","hardReset");
    m_mapping.insert("1102","keyOffOnReset");
    m_mapping.insert("1103","softReset");
    m_mapping.insert("1104","enableRapidPowerShutDown");
    m_mapping.insert("1105","disableRapidPowerShutDown");
    //27服务
    m_mapping.insert("2701","requestSeed1");
    m_mapping.insert("2702","sendKey2");
    m_mapping.insert("2703","requestSeed2");
    m_mapping.insert("2704","sendKey2");
    //28服务
    m_mapping.insert("280001","enableRxAndTx,normalCommunicationMessages");
    m_mapping.insert("280101","enableRxAndDisableTx,normalCommunicationMessages");
    m_mapping.insert("280201","disableRxAndEnableTx,normalCommunicationMessages");
    m_mapping.insert("280301","disableRxAndTx,normalCommunicationMessages");
    m_mapping.insert("280401","enableRxAndDisableTxWithEnhancedAddressInformation,normalCommunicationMessages");
    m_mapping.insert("280501","enableRxAndTxWithEnhancedAddressInformation,normalCommunicationMessages");

    m_mapping.insert("280002","enableRxAndTx,networkManagementCommunicationMessages");
    m_mapping.insert("280102","enableRxAndDisableTx,networkManagementCommunicationMessages");
    m_mapping.insert("280202","disableRxAndEnableTx,networkManagementCommunicationMessages");
    m_mapping.insert("280302","disableRxAndTx,networkManagementCommunicationMessages");
    m_mapping.insert("280402","enableRxAndDisableTxWithEnhancedAddressInformation,networkManagementCommunicationMessages");
    m_mapping.insert("280502","enableRxAndTxWithEnhancedAddressInformation,networkManagementCommunicationMessages");

    m_mapping.insert("280003","enableRxAndTx,networkManagementCommunicationMessages and normalCommunicationMessages");
    m_mapping.insert("280103","enableRxAndDisableTx,networkManagementCommunicationMessages and normalCommunicationMessages");
    m_mapping.insert("280203","disableRxAndEnableTx,networkManagementCommunicationMessages and normalCommunicationMessages");
    m_mapping.insert("280303","disableRxAndTx,networkManagementCommunicationMessages and normalCommunicationMessages");
    m_mapping.insert("280403","enableRxAndDisableTxWithEnhancedAddressInformation,networkManagementCommunicationMessages and normalCommunicationMessages");
    m_mapping.insert("280503","enableRxAndTxWithEnhancedAddressInformation, networkManagementCommunicationMessages and normalCommunicationMessages");
    //3e
    m_mapping.insert("3e00","TesterPresent,suppressPosRspMsgIndicationBit=false");
    m_mapping.insert("3e80","TesterPresent,suppressPosRspMsgIndicationBit=true");
    //3e
    m_mapping.insert("8301","readExtendedTimingParameterSet");
    m_mapping.insert("8302","setTimingParametersToDefaultValues");
    m_mapping.insert("8303","readCurrentlyActiveTimingParameters");
    m_mapping.insert("83040a","setTimingParametersToGivenValues,given time=10");
}





















