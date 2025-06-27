#include "RequestMappingModel.h"
#include "lasaLog.h"
#include "RequestWidget.h"
#include <QColor>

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
    {"2312481305","ReadMemoryByAddress(16bit),memoryAddress=0x4813,memorySize=5bytes)"},
    //24
    {"24f190","ReadScalingDataByIdentifier f190"},
    {"240105","ReadScalingDataByIdentifier 0105"},
    //2a，缺少以表格的形式配置的功能
    {"2a02e324","ReadDataByPeriodicIdentifier e3 and 24,transmissionMode =sendAtMediumRate"},
    {"2a04e3","Stop ReadDataByIdentifier e3,transmissionMode = stopSending"},
    //2c
    {"2c01f30112340102567801019abc0104","DynamicallyDefineDataIdentifier defineByIdentifier f301,sourceDataIdentifier 0x1234 0x5678 0x9abc"},
    {"2c01f302010a0201010a0402010a0b01050b0201","DynamicallyDefineDataIdentifier defineByIdentifier f302,sourceDataIdentifier 0x010a 0x050b"},
    {"2c02f3021421091969012109196b021310199501","DynamicallyDefineDataIdentifier f302,defineByMemoryAddress memoryAddress 0x21091969 0x2109196b 0x13101995"},
    {"2c03f303","clearDynamicallyDefinedDataIdentifier f303"},
    //2e
    {"2ef19057304c3030303034334d42353431333236","WriteDataByIdentifier,dataIdentifier=0xf190(VIN),value=W0L000043MB541326"},
    //3d
    {"3d12204802008c","WriteMemoryByAddress,memoryAddress=0x2048,value=008c"},
    //14
    {"14ffff33","ClearDiagnosticInformation"},
    //2f
    {"2f9b00033c","InputOutputControlByIdentifier 0x9b00"},
    {"2f01550307ffffffff80","InputOutputControlByIdentifier 0x0155,controlEnableMask=0x80(control parameter#1 only)"},
    //31
    {"31010201","startRoutine 0x0201"},
    {"31020201","stopRoutine 0x0201"},
    {"31030201","requestRoutineResults 0x0201"},
    {"310102020601","startRoutine 0x0202 with routineControlOption=0x0601"},
    //34
    {"34113360200000ffff","RequestDownload 0x00ffff bytes start at 0x602000"},
    //35
    {"3511332010000001ff","RequestUpload 0x0001ff bytes start at 0x201000"},
    //36
    {"3601ffffff","TransferData download 0xffffff,blockSequenceCounter=0x01"},
    {"3601","TransferData upload,blockSequenceCounter=0x01"},
    //37
    {"37","RequestTransferExit"},
    //38
    {"3801001e443a5c6d6170646174615c6575726f70655c6765726d616e79312e79787a1102c3507530","RequestFileTransfer,path=D:\\mapdata\\europe\\germany1.yxz"},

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





















