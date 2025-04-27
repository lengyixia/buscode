#include "RequestMappingModel.h"
#include"lasaLog.h"
#include"RequestWidget.h"
#include<QColor>

QMap<QString,QString> RequestMappingModel::m_mapping
{
    {"1001","defaultSession"},
    {"1002","ProgrammingSession"},
    {"1003","extendedDiagnosticSession"},
    {"1004","safetySystemDiagnosticSession"},
    //11服务
    {"1101","hardReset"},
    {"1102","keyOffOnReset"},
    {"1103","softReset"},
    {"1104","enableRapidPowerShutDown"},
    {"1105","disableRapidPowerShutDown"},
    //27服务
    {"2701","requestSeed1"},
    {"2702","sendKey2"},
    {"2703","requestSeed2"},
    {"2704","sendKey2"},
    //28服务
    {"280001","enableRxAndTx,normalCommunicationMessages"},
    {"280101","enableRxAndDisableTx,normalCommunicationMessages"},
    {"280201","disableRxAndEnableTx,normalCommunicationMessages"},
    {"280301","disableRxAndTx,normalCommunicationMessages"},
    {"280401","enableRxAndDisableTxWithEnhancedAddressInformation,normalCommunicationMessages"},
    {"280501","enableRxAndTxWithEnhancedAddressInformation,normalCommunicationMessages"},

    {"280002","enableRxAndTx,networkManagementCommunicationMessages"},
    {"280102","enableRxAndDisableTx,networkManagementCommunicationMessages"},
    {"280202","disableRxAndEnableTx,networkManagementCommunicationMessages"},
    {"280302","disableRxAndTx,networkManagementCommunicationMessages"},
    {"280402","enableRxAndDisableTxWithEnhancedAddressInformation,networkManagementCommunicationMessages"},
    {"280502","enableRxAndTxWithEnhancedAddressInformation,networkManagementCommunicationMessages"},

    {"280003","enableRxAndTx,networkManagementCommunicationMessages and normalCommunicationMessages"},
    {"280103","enableRxAndDisableTx,networkManagementCommunicationMessages and normalCommunicationMessages"},
    {"280203","disableRxAndEnableTx,networkManagementCommunicationMessages and normalCommunicationMessages"},
    {"280303","disableRxAndTx,networkManagementCommunicationMessages and normalCommunicationMessages"},
    {"280403","enableRxAndDisableTxWithEnhancedAddressInformation,networkManagementCommunicationMessages and normalCommunicationMessages"},
    {"280503","enableRxAndTxWithEnhancedAddressInformation, networkManagementCommunicationMessages and normalCommunicationMessages"},
    //3e
    {"3e00","TesterPresent,suppressPosRspMsgIndicationBit=false"},
    {"3e80","TesterPresent,suppressPosRspMsgIndicationBit=true"},
    //83
    {"8301","readExtendedTimingParameterSet"},
    {"8302","setTimingParametersToDefaultValues"},
    {"8303","readCurrentlyActiveTimingParameters"},
    {"83040a","setTimingParametersToGivenValues,given time=10"},
    //84
    {"840000","SecuredDataTransmission,data=0000"},
    //85
    {"8501","ControlDTCSetting on"},
    {"8502","ControlDTCSetting off"},
    //86
    {"86010801190101","ResponseOnEvent-doNotStoreEvent,eventWindowTime=80s,eventTypeRecord=testFailed,[ReadDTCInformation,reportNumberOfDTCByStatusMask,testFailed]"},
    {"860508","startResponseOnEvent,eventWindowTime=80s"},
    {"860408","reportActivatedEvents"},
    {"86010201190101","ResponseOnEvent-doNotStoreEvent,eventWindowTime=infinite,eventTypeRecord=testFailed,[ReadDTCInformation,reportNumberOfDTCByStatusMask,testFailed]"},
    {"860502","startResponseOnEvent,infinite time"},
    //87
    {"870105","verifyModeTransitionWithFixedParameter,parameter=PC115200Baud"},
    {"87020249F0","verifyModeTransitionWithSpecificParameter,modeParameter=0x0249F0"},
    {"8783","transitionMode,suppressPosRspMsgIndicationBit=True"},
    {"8703","transitionMode,suppressPosRspMsgIndicationBit=False"},
    //22
    {"22f190","ReadDataByIdentifier,dataIdentifier=f190(VIN number)"},
    //23
    {"2324204813920002","ReadMemoryByAddress(32bit),memoryAddress=0x20481392,memorySize=2bytes)"},
    {"23232048130003","ReadMemoryByAddress(24bit),memoryAddress=0x204813,memorySize=3bytes)"},
    {"2312481305","ReadMemoryByAddress(16bit),memoryAddress=0x4813,memorySize=5bytes)"}
    //24
};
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
//    m_mapping.insert("1001","defaultSession");
//    m_mapping.insert("1002","ProgrammingSession");
//    m_mapping.insert("1003","extendedDiagnosticSession");
//    m_mapping.insert("1004","safetySystemDiagnosticSession");
//    //11服务
//    m_mapping.insert("1101","hardReset");
//    m_mapping.insert("1102","keyOffOnReset");
//    m_mapping.insert("1103","softReset");
//    m_mapping.insert("1104","enableRapidPowerShutDown");
//    m_mapping.insert("1105","disableRapidPowerShutDown");
//    //27服务
//    m_mapping.insert("2701","requestSeed1");
//    m_mapping.insert("2702","sendKey2");
//    m_mapping.insert("2703","requestSeed2");
//    m_mapping.insert("2704","sendKey2");
//    //28服务
//    m_mapping.insert("280001","enableRxAndTx,normalCommunicationMessages");
//    m_mapping.insert("280101","enableRxAndDisableTx,normalCommunicationMessages");
//    m_mapping.insert("280201","disableRxAndEnableTx,normalCommunicationMessages");
//    m_mapping.insert("280301","disableRxAndTx,normalCommunicationMessages");
//    m_mapping.insert("280401","enableRxAndDisableTxWithEnhancedAddressInformation,normalCommunicationMessages");
//    m_mapping.insert("280501","enableRxAndTxWithEnhancedAddressInformation,normalCommunicationMessages");

//    m_mapping.insert("280002","enableRxAndTx,networkManagementCommunicationMessages");
//    m_mapping.insert("280102","enableRxAndDisableTx,networkManagementCommunicationMessages");
//    m_mapping.insert("280202","disableRxAndEnableTx,networkManagementCommunicationMessages");
//    m_mapping.insert("280302","disableRxAndTx,networkManagementCommunicationMessages");
//    m_mapping.insert("280402","enableRxAndDisableTxWithEnhancedAddressInformation,networkManagementCommunicationMessages");
//    m_mapping.insert("280502","enableRxAndTxWithEnhancedAddressInformation,networkManagementCommunicationMessages");

//    m_mapping.insert("280003","enableRxAndTx,networkManagementCommunicationMessages and normalCommunicationMessages");
//    m_mapping.insert("280103","enableRxAndDisableTx,networkManagementCommunicationMessages and normalCommunicationMessages");
//    m_mapping.insert("280203","disableRxAndEnableTx,networkManagementCommunicationMessages and normalCommunicationMessages");
//    m_mapping.insert("280303","disableRxAndTx,networkManagementCommunicationMessages and normalCommunicationMessages");
//    m_mapping.insert("280403","enableRxAndDisableTxWithEnhancedAddressInformation,networkManagementCommunicationMessages and normalCommunicationMessages");
//    m_mapping.insert("280503","enableRxAndTxWithEnhancedAddressInformation, networkManagementCommunicationMessages and normalCommunicationMessages");
//    //3e
//    m_mapping.insert("3e00","TesterPresent,suppressPosRspMsgIndicationBit=false");
//    m_mapping.insert("3e80","TesterPresent,suppressPosRspMsgIndicationBit=true");
//    //83
//    m_mapping.insert("8301","readExtendedTimingParameterSet");
//    m_mapping.insert("8302","setTimingParametersToDefaultValues");
//    m_mapping.insert("8303","readCurrentlyActiveTimingParameters");
//    m_mapping.insert("83040a","setTimingParametersToGivenValues,given time=10");
//    //84
//    m_mapping.insert("840000","SecuredDataTransmission,data=0000");
//    //85
//    m_mapping.insert("8501","ControlDTCSetting on");
//    m_mapping.insert("8502","ControlDTCSetting off");
//    //86
//    m_mapping.insert("86010801190101","ResponseOnEvent-doNotStoreEvent,eventWindowTime=80s,eventTypeRecord=testFailed,[ReadDTCInformation,reportNumberOfDTCByStatusMask,testFailed]");
//    m_mapping.insert("860508","startResponseOnEvent,eventWindowTime=80s");
//    m_mapping.insert("860408","reportActivatedEvents");
//    m_mapping.insert("86010201190101","ResponseOnEvent-doNotStoreEvent,eventWindowTime=infinite,eventTypeRecord=testFailed,[ReadDTCInformation,reportNumberOfDTCByStatusMask,testFailed]");
//    m_mapping.insert("860502","startResponseOnEvent,infinite time");
//    //87
//    m_mapping.insert("870105","verifyModeTransitionWithFixedParameter,parameter=PC115200Baud");
//    m_mapping.insert("87020249F0","verifyModeTransitionWithSpecificParameter,modeParameter=0x0249F0");
//    m_mapping.insert("8783","transitionMode,suppressPosRspMsgIndicationBit=True");
//    m_mapping.insert("8703","transitionMode,suppressPosRspMsgIndicationBit=False");
//    //22
//    m_mapping.insert("22f190","ReadDataByIdentifier,dataIdentifier=f190(VIN number)");
//    //23
//    m_mapping.insert("2324204813920002","ReadMemoryByAddress(32bit),memoryAddress=0x20481392,memorySize=2bytes)");
//    m_mapping.insert("23232048130003","ReadMemoryByAddress(24bit),memoryAddress=0x204813,memorySize=3bytes)");
//    m_mapping.insert("2312481305","ReadMemoryByAddress(16bit),memoryAddress=0x4813,memorySize=5bytes)");
    //24

}





















