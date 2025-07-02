#include "DiagnosticParser.h"
#include "lasaLog.h"
#include <QDebug>
#include <QString>
#include <QtEndian>

//// ==================== Diagnostic and Communication Management ====================
//const QHash<QString, QString> DiagnosticParser::m_10SubfunctionMapping // DiagnosticSessionControl
//{
//    {"01", "defaultSession"},
//    {"02", "programmingSession"},
//    {"03", "extendedDiagnosticSession"},
//    {"04", "safetySystemDiagnosticSession"}
//};

//const QHash<QString, QString> DiagnosticParser::m_11SubfunctionMapping // ECUReset
//{
//    {"01", "hardReset"},
//    {"02", "keyOffOnReset"},
//    {"03", "softReset"},
//    {"04", "enableRapidPowerShutDown"},
//    {"05", "disableRapidPowerShutDown"}
//};

//const QHash<QString, QString> DiagnosticParser::m_27SubfunctionMapping // SecurityAccess
//{
//    {"01", "requestSeed"},
//    {"02", "sendKey"},
//    {"03", "requestSeedLevel3"},
//    {"04", "sendKeyLevel3"}
//};

//const QHash<QString, QString> DiagnosticParser::m_28SubfunctionMapping // CommunicationControl
//{
//    {"00", "enableRxAndTx"},
//    {"01", "disableRxAndTx"},
//    {"02", "disableTxOnly"},
//    {"03", "enableTxOnly"}
//};

//const QHash<QString, QString> DiagnosticParser::m_85SubfunctionMapping // ControlDTCSetting
//{
//    {"01", "on"},
//    {"02", "off"}
//};

//const QHash<QString, QString> DiagnosticParser::m_86SubfunctionMapping // ResponseOnEvent
//{
//    {"01", "stopResponseOnEvent"},
//    {"02", "startResponseOnEvent"},
//    {"03", "clearResponseOnEvent"}
//};

//const QHash<QString, QString> DiagnosticParser::m_87SubfunctionMapping // LinkControl
//{
//    {"01", "verifyBaudrate"},
//    {"02", "switchBaudrate"}
//};

//const QHash<QString, QString> DiagnosticParser::m_3ESubfunctionMapping // TesterPresent
//{
//    {"00", "suppressPosRspMsgIndicationBit = FALSE"},
//    {"80", "suppressPosRspMsgIndicationBit = TRUE"}
//};

//const QHash<QString, QString> DiagnosticParser::m_83SubfunctionMapping // AccessTimingParameter
//{
//    {"01", "readExtendedTimingParameterSet"},
//    {"02", "setTimingParametersToDefaultValues"},
//    {"03", "readCurrentlyActiveTimingParameters"},
//    {"04", "setTimingParametersToGivenValues"}
//};

//const QHash<QString, QString> DiagnosticParser::m_84SubfunctionMapping // SecuredDataTransmission
//{
//    {"00", "securedDataTransmission"}
//};

//// ==================== Data Transmission ====================
//const QHash<QString, QString> DiagnosticParser::m_2FSubfunctionMapping // InputOutputControlByIdentifier
//{
//    {"00", "returnControlToECU"},
//    {"01", "resetToDefault"},
//    {"02", "freezeCurrentState"},
//    {"03", "shortTermAdjustment"}
//};

//const QHash<QString, QString> DiagnosticParser::m_2ASubfunctionMapping // ReadDataPeriodicByIdentifier
//{
//    {"01", "stopPeriodicDataTransmission"},
//    {"02", "transmitSingleDataIdentifier"},
//    {"03", "transmitMultipleDataIdentifiers"}
//};

//const QHash<QString, QString> DiagnosticParser::m_2CSubfunctionMapping // DynamicallyDefineDataIdentifier
//{
//    {"01", "defineByIdentifier"},
//    {"02", "defineByMemoryAddress"},
//    {"03", "clearDynamicallyDefinedDataIdentifier"}
//};

//// ==================== Stored Data Transmission (DTC) ====================
//const QHash<QString, QString> DiagnosticParser::m_19SubfunctionMapping // ReadDTCInformation
//{
//    {"01", "reportNumberOfDTCByStatusMask"},
//    {"02", "reportDTCByStatusMask"},
//    {"03", "reportDTCSnapshotIdentification"},
//    {"04", "reportDTCSnapshotRecordByDTC"},
//    {"06", "reportDTCExtDataRecordByDTC"},
//    {"07", "reportNumberOfDTCBySeverityMask"},
//    {"08", "reportDTCBySeverityMask"},
//    {"0A", "reportSupportedDTC"},
//    {"0B", "reportFirstTestFailedDTC"},
//    {"0C", "reportFirstConfirmedDTC"},
//    {"0F", "reportMirrorMemoryDTCByStatusMask"}
//};

//// ==================== Routine Control ====================
//const QHash<QString, QString> DiagnosticParser::m_31SubfunctionMapping // RoutineControl
//{
//    {"01", "startRoutine"},
//    {"02", "stopRoutine"},
//    {"03", "requestRoutineResults"}
//};

//// ==================== Upload/Download ====================
//const QHash<QString, QString> DiagnosticParser::m_34SubfunctionMapping // RequestDownload
//{
//    {"00", "downloadWithoutAddressAndLength"},
//    {"01", "downloadWithAddressAndLength"}
//};

//const QHash<QString, QString> DiagnosticParser::m_35SubfunctionMapping // RequestUpload
//{
//    {"00", "uploadWithoutAddressAndLength"},
//    {"01", "uploadWithAddressAndLength"}
//};

//const QHash<QString, QString> DiagnosticParser::m_36SubfunctionMapping // TransferData
//{
//    {"00", "transferData"}
//};

//const QHash<QString, QString> DiagnosticParser::m_37SubfunctionMapping // RequestTransferExit
//{
//    {"00", "exitWithoutChecksum"},
//    {"01", "exitWithChecksum"}
//};

//const QHash<QString, QString> DiagnosticParser::m_38SubfunctionMapping // RequestFileTransfer
//{
//    {"00", "addFileToFileSystem"},
//    {"01", "deleteFileFromFileSystem"},
//    {"02", "replaceFileInFileSystem"}
//};

//// ==================== Programming and Extended Services ====================
//const QHash<QString, QString> DiagnosticParser::m_A0SubfunctionMapping // ReportProgrammingState
//{
//    {"01", "reportProgrammingState"}
//};

//const QHash<QString, QString> DiagnosticParser::m_A2SubfunctionMapping // ReportProgrammedState
//{
//    {"01", "reportProgrammedState"}
//};

//const QHash<QString, QString> DiagnosticParser::m_A5SubfunctionMapping // ProgrammingActivation
//{
//    {"01", "enableProgrammingMode"},
//    {"02", "enableDiagnosticMode"}
//};

//const QHash<QString, QString> DiagnosticParser::m_A9SubfunctionMapping // ReportNumberOfSessions
//{
//    {"01", "reportNumberOfSessions"}
//};

//const QHash<QString, QString> DiagnosticParser::m_AASubfunctionMapping // ReportNumberOfConfiguration
//{
//    {"01", "reportNumberOfConfiguration"}
//};

//const QHash<QString, QPair<bool, QPair<QString, QHash<QString, QString>>>> DiagnosticParser::m_serviceMapping
//{
//    // Diagnostic and communication management
//    {"3E", {false, {"TesterPresent(3E)->", DiagnosticParser::m_3ESubfunctionMapping}}},
//    {"10", {false, {"DiagnosticSessionControl(10)", DiagnosticParser::m_10SubfunctionMapping}}},
//    {"11", {false, {"ECUReset(11)", DiagnosticParser::m_11SubfunctionMapping}}},
//    {"27", {false, {"SecurityAccess(27)->", DiagnosticParser::m_27SubfunctionMapping}}},
//    {"28", {false, {"CommunicationControl(28)->", DiagnosticParser::m_28SubfunctionMapping}}},
//    {"83", {false, {"AccessTimingParameter(83)->", DiagnosticParser::m_83SubfunctionMapping}}},
//    {"84", {false, {"SecuredDataTransmission(84)->", DiagnosticParser::m_84SubfunctionMapping}}},
//    {"85", {false, {"ControlDTCSetting(85)->", DiagnosticParser::m_85SubfunctionMapping}}},
//    {"86", {false, {"ResponseOnEvent(86)->", DiagnosticParser::m_86SubfunctionMapping}}},
//    {"87", {false, {"LinkControl(87)->", DiagnosticParser::m_87SubfunctionMapping}}},

//    // Data transmission
//    {"22", {false, {"ReadDataByIdentifier(22)->", QHash<QString, QString>()}}},
//    {"23", {false, {"ReadMemoryByAddress(23)->", QHash<QString, QString>()}}},
//    {"24", {false, {"ReadScalingDataByIdentifier(24)->", QHash<QString, QString>()}}},
//    {"2A", {false, {"ReadDataPeriodicByIdentifier(2A)->", DiagnosticParser::m_2ASubfunctionMapping}}},
//    {"2C", {false, {"DynamicallyDefineDataIdentifier(2C)->", DiagnosticParser::m_2CSubfunctionMapping}}},
//    {"2E", {false, {"WriteDataByIdentifier(2E)->", QHash<QString, QString>()}}},
//    {"2F", {false, {"InputOutputControlByIdentifier(2F)->", DiagnosticParser::m_2FSubfunctionMapping}}},
//    {"3D", {false, {"WriteMemoryByAddress(3D)->", QHash<QString, QString>()}}},

//    // Stored data transmission (DTC-related)
//    {"14", {false, {"ClearDiagnosticInformation(14)->", QHash<QString, QString>()}}},
//    {"19", {false, {"ReadDTCInformation(19)->", DiagnosticParser::m_19SubfunctionMapping}}},

//    // Routine control
//    {"31", {false, {"RoutineControl(31)->", DiagnosticParser::m_31SubfunctionMapping}}},

//    // Upload/Download
//    {"34", {false, {"RequestDownload(34)->", DiagnosticParser::m_34SubfunctionMapping}}},
//    {"35", {false, {"RequestUpload(35)->", DiagnosticParser::m_35SubfunctionMapping}}},
//    {"36", {false, {"TransferData(36)->", DiagnosticParser::m_36SubfunctionMapping}}},
//    {"37", {false, {"RequestTransferExit(37)->", DiagnosticParser::m_37SubfunctionMapping}}},
//    {"38", {false, {"RequestFileTransfer(38)->", DiagnosticParser::m_38SubfunctionMapping}}},

//    // Programming and extended services
//    {"A0", {false, {"ReportProgrammingState(A0)->", DiagnosticParser::m_A0SubfunctionMapping}}},
//    {"A2", {false, {"ReportProgrammedState(A2)->", DiagnosticParser::m_A2SubfunctionMapping}}},
//    {"A5", {false, {"ProgrammingActivation(A5)->", DiagnosticParser::m_A5SubfunctionMapping}}},
//    {"A9", {false, {"ReportNumberOfSessions(A9)->", DiagnosticParser::m_A9SubfunctionMapping}}},
//    {"AA", {false, {"ReportNumberOfConfiguration(AA)->", DiagnosticParser::m_AASubfunctionMapping}}}
//};

const QMap<QString,QPair<bool,QString>> DiagnosticParser::m_mapping
{
    {"1001",{true,"DiagnosticSessionControl(10)->defaultSession(01)"}},
    {"1002",{true,"DiagnosticSessionControl(10)->ProgrammingSession(02)"}},
    {"1003",{true,"DiagnosticSessionControl(10)->extendedDiagnosticSession(03)"}},
    {"1004",{true,"DiagnosticSessionControl(10)->safetySystemDiagnosticSession(04)"}},
    //11服务
    {"1101",{true,"ECUReset(11)->hardReset(01)"}},
    {"1102",{true,"ECUReset(11)->keyOffOnReset(02)"}},
    {"1103",{true,"ECUReset(11)->softReset(03)"}},
    {"1104",{true,"ECUReset(11)->enableRapidPowerShutDown(04)"}},
    {"1105",{true,"ECUReset(11)->disableRapidPowerShutDown(05)"}},
    //27服务
    {"2701",{true,"SecurityAccess(27)->requestSeed1(01)"}},
    {"2702",{true,"SecurityAccess(27)->sendKey2(02)"}},
    {"2703",{true,"SecurityAccess(27)->requestSeed2(03)"}},
    {"2704",{true,"SecurityAccess(27)->sendKey2(04)"}},
    //28服务
    {"280001",{true,"CommunicationControl(28)->enableRxAndTx(00),normalCommunicationMessages(01)"}},
    {"280101",{true,"CommunicationControl(28)->enableRxAndDisableTx(01),normalCommunicationMessages(01)"}},
    {"280201",{true,"CommunicationControl(28)->disableRxAndEnableTx(02),normalCommunicationMessages(01)"}},
    {"280301",{true,"CommunicationControl(28)->disableRxAndTx(03),normalCommunicationMessages(01)"}},
    {"280401",{true,"CommunicationControl(28)->enableRxAndDisableTxWithEnhancedAddressInformation(04),normalCommunicationMessages(01)"}},
    {"280501",{true,"CommunicationControl(28)->enableRxAndTxWithEnhancedAddressInformation(05),normalCommunicationMessages(01)"}},
    {"280002",{true,"CommunicationControl(28)->enableRxAndTx(00),networkManagementCommunicationMessages(02)"}},
    {"280102",{true,"CommunicationControl(28)->enableRxAndDisableTx(01),networkManagementCommunicationMessages(02)"}},
    {"280202",{true,"CommunicationControl(28)->disableRxAndEnableTx(02),networkManagementCommunicationMessages(02)"}},
    {"280302",{true,"CommunicationControl(28)->disableRxAndTx(03),networkManagementCommunicationMessages(02)"}},
    {"280402",{true,"CommunicationControl(28)->enableRxAndDisableTxWithEnhancedAddressInformation(04),networkManagementCommunicationMessages(02)"}},
    {"280502",{true,"CommunicationControl(28)->enableRxAndTxWithEnhancedAddressInformation(05),networkManagementCommunicationMessages(02)"}},
    {"280003",{true,"CommunicationControl(28)->enableRxAndTx(00),networkManagementCommunicationMessages and normalCommunicationMessages(03)"}},
    {"280103",{true,"CommunicationControl(28)->enableRxAndDisableTx(01),networkManagementCommunicationMessages and normalCommunicationMessages(03)"}},
    {"280203",{true,"CommunicationControl(28)->disableRxAndEnableTx(02),networkManagementCommunicationMessages and normalCommunicationMessages(03)"}},
    {"280303",{true,"CommunicationControl(28)->disableRxAndTx(03),networkManagementCommunicationMessages and normalCommunicationMessages(03)"}},
    {"280403",{true,"CommunicationControl(28)->enableRxAndDisableTxWithEnhancedAddressInformation(04),networkManagementCommunicationMessages and normalCommunicationMessages(03)"}},
    {"280503",{true,"CommunicationControl(28)->enableRxAndTxWithEnhancedAddressInformation(05),networkManagementCommunicationMessages and normalCommunicationMessages(03)"}},
    //3e
    {"3e00",{true,"TesterPresent(3E)->TesterPresent,suppressPosRspMsgIndicationBit=false(00)"}},
    {"3e80",{true,"TesterPresent(3E)->TesterPresent,suppressPosRspMsgIndicationBit=true(80)"}},
    //83
    {"8301",{true,"AccessTimingParameter(83)->readExtendedTimingParameterSet(01)"}},
    {"8302",{true,"AccessTimingParameter(83)->setTimingParametersToDefaultValues(02)"}},
    {"8303",{true,"AccessTimingParameter(83)->readCurrentlyActiveTimingParameters(03)"}},
    {"8304",{true,"AccessTimingParameter(83)->setTimingParametersToGivenValues(04)"}},
    //84
    {"84",{true,"SecuredDataTransmission(84)->SecuredDataTransmission"}},
    //85
    {"8501",{true,"ControlDTCSetting(85)->ControlDTCSetting on(01)"}},
    {"8502",{true,"ControlDTCSetting(85)->ControlDTCSetting off(02)"}},
    //86
    {"8601",{true,"ResponseOnEvent(86)->ResponseOnEvent-doNotStoreEvent(01)"}},
    {"8605",{true,"ResponseOnEvent(86)->startResponseOnEvent(05)"}},
    {"8604",{true,"ResponseOnEvent(86)->reportActivatedEvents(04)"}},
    {"8605",{true,"ResponseOnEvent(86)->startResponseOnEvent(05)"}},
    //87
    {"8701",{true,"LinkControl(87)->verifyModeTransitionWithFixedParameter(01)"}},
    {"8702",{true,"LinkControl(87)->verifyModeTransitionWithSpecificParameter(02)"}},
    {"8783",{true,"LinkControl(87)->transitionMode,suppressPosRspMsgIndicationBit=True(83)"}},
    {"8703",{true,"LinkControl(87)->transitionMode,suppressPosRspMsgIndicationBit=False(03)"}},
    //22
    {"22",{true,"ReadDataByIdentifier(22)->ReadDataByIdentifier"}},
    //23
    {"2324",{true,"ReadMemoryByAddress(23)->ReadMemoryByAddress(32bit)(24)"}},
    {"2323",{true,"ReadMemoryByAddress(23)->ReadMemoryByAddress(24bit)(23)"}},
    {"2312",{true,"ReadMemoryByAddress(23)->ReadMemoryByAddress(16bit)(12)"}},
    //24
    {"24",{true,"ReadScalingDataByIdentifier(24)->ReadScalingDataByIdentifier"}},
    //2a
    {"2a02",{true,"ReadDataPeriodicByIdentifier(2A)->ReadDataByPeriodicIdentifier(02)"}},
    {"2a04",{true,"ReadDataPeriodicByIdentifier(2A)->Stop ReadDataByIdentifier(04)"}},
    //2c
    {"2c01",{true,"DynamicallyDefineDataIdentifier(2C)->defineByIdentifier(01)"}},
    {"2c02",{true,"DynamicallyDefineDataIdentifier(2C)->defineByMemoryAddress(02)"}},
    {"2c03",{true,"DynamicallyDefineDataIdentifier(2C)->clearDynamicallyDefinedDataIdentifier(03)"}},
    //2e
    {"2e",{true,"WriteDataByIdentifier(2E)->WriteDataByIdentifier"}},
    //3d
    {"3d",{true,"WriteMemoryByAddress(3D)->WriteMemoryByAddress"}},
    //14
    {"14",{true,"ClearDiagnosticInformation(14)->ClearDiagnosticInformation"}},
    //19
    {"1901",{true,"ReadDTCInformation(19)->reportNumberOfDTCByStatusMask(01)"}},
    {"1902",{true,"ReadDTCInformation(19)->reportDTCByStatusMask(02)"}},
    {"1903",{true,"ReadDTCInformation(19)->reportDTCSnapshotIdentification(03)"}},
    {"1904",{true,"ReadDTCInformation(19)->reportDTCSnapshotRecordByDTCNumber(04)"}},
    {"1905",{true,"ReadDTCInformation(19)->reportDTCSnapshotRecordByRecordNumber(05)"}},
    {"1906",{true,"ReadDTCInformation(19)->reportDTCExtendedDataRecordByDTCNumber(06)"}},
    {"1907",{true,"ReadDTCInformation(19)->reportNumberOfDTCBySeverityMaskRecord(07)"}},
    {"1908",{true,"ReadDTCInformation(19)->reportDTCBySeverityMaskRecord(08)"}},
    {"1909",{true,"ReadDTCInformation(19)->reportDTCSeverityInformation(09)"}},
    {"190A",{true,"ReadDTCInformation(19)->reportSupportedDTC(0A)"}},
    {"190B",{true,"ReadDTCInformation(19)->reportFirstTestFailedDTC(0B)"}},
    {"190C",{true,"ReadDTCInformation(19)->reportFirstConfirmedDTC(0C)"}},
    {"190D",{true,"ReadDTCInformation(19)->reportMostRecentTestFailedDTC(0D)"}},
    {"190E",{true,"ReadDTCInformation(19)->reportMostRecentConfirmedDTC(0E)"}},
    {"190F",{true,"ReadDTCInformation(19)->reportMirrorMemoryDTCByStatusMask(0F)"}},
    {"1910",{true,"ReadDTCInformation(19)->reportMirrorMemoryDTCExtendedDataRecordByDTCNumber(10)"}},
    {"1911",{true,"ReadDTCInformation(19)->reportNumberOfMirrorMemoryDTCByStatusMask(11)"}},
    {"1912",{true,"ReadDTCInformation(19)->reportNumberOfEmissionsRelatedOBDDTCByStatusMask(12)"}},
    {"1913",{true,"ReadDTCInformation(19)->reportEmissionsRelatedOBDDTCByStatusMask(13)"}},
    {"1914",{true,"ReadDTCInformation(19)->reportDTCFaultDetectionCounter(14)"}},
    {"1915",{true,"ReadDTCInformation(19)->reportDTCWithPermanentStatus(15)"}},
    {"1916",{true,"ReadDTCInformation(19)->reportDTCExtendedDataRecordByRecordNumber(16)"}},
    {"1917",{true,"ReadDTCInformation(19)->reportUserDefinedMemoryDTCByStatusMask(17)"}},
    {"1918",{true,"ReadDTCInformation(19)->reportUserDefinedMemoryDTCExtendedDataRecordByDTCNumber(18)"}},
    {"1919",{true,"ReadDTCInformation(19)->reportNumberOfUserDefinedMemoryDTCByStatusMask(19)"}},
    {"1942",{true,"ReadDTCInformation(19)->reportWWHOBDDTCByMaskRecord(42)"}},
    {"1955",{true,"ReadDTCInformation(19)->reportWWHOBDDTCWithPermanentStatus(55)"}},
    //2f
    {"2f",{true,"InputOutputControlByIdentifier(2F)->InputOutputControlByIdentifier"}},
    //31
    {"3101",{true,"RoutineControl(31)->startRoutine(01)"}},
    {"3102",{true,"RoutineControl(31)->stopRoutine(02)"}},
    {"3103",{true,"RoutineControl(31)->requestRoutineResults(03)"}},
    //34
    {"34",{true,"RequestDownload(34)->RequestDownload"}},
    //35
    {"35",{true,"RequestUpload(35)->RequestUpload"}},
    //36
    {"3601",{true,"TransferData(36)->TransferData(01)"}},
    //37
    {"37",{true,"RequestTransferExit(37)->RequestTransferExit"}},
    //38
    {"3801",{true,"RequestFileTransfer(38)->AddFile(01)"}},
    {"3802",{true,"RequestFileTransfer(38)->DeleteFile(02)"}},
    {"3803",{true,"RequestFileTransfer(38)->ReplaceFile(03)"}},
    {"3804",{true,"RequestFileTransfer(38)->ReadFile(04)"}},
    {"3805",{true,"RequestFileTransfer(38)->ReadDir(05)"}},

    //response
    {"5001",{false,"Positive Ack(50)->defaultSession(01)"}},
    {"5002",{false,"Positive Ack(50)->ProgrammingSession positive response(02)"}},
    {"5003",{false,"Positive Ack(50)->extendedDiagnosticSession positive response(03)"}},
    {"5004",{false,"Positive Ack(01)->safetySystemDiagnosticSession positive response(04)"}},
    {"7f1012",{false,"Negative Ack(10)->sub-functionNotSupported(12)"}},
    {"7f1013",{false,"Negative Ack(10)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f1022",{false,"Negative Ack(10)->conditionsNotCorrect(22)"}},
    {"5101",{false,"Positive Ack(51)->hardReset positive response(01)"}},
    {"5102",{false,"Positive Ack(51)->keyOffOnReset positive response(02)"}},
    {"5103",{false,"Positive Ack(51)->softReset positive response(03)"}},
    {"5104",{false,"Positive Ack(51)->enableRapidPowerShutDown positive response(04)"}},
    {"5105",{false,"Positive Ack(51)->disableRapidPowerShutDown positive response(05)"}},
    {"7f1112",{false,"Negative Ack(11)->sub-functionNotSupported(12)"}},
    {"7f1113",{false,"Negative Ack(11)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f1122",{false,"Negative Ack(11)->conditionsNotCorrect(22)"}},
    {"7f1133",{false,"Negative Ack(11)->securityAccessDenied(33)"}},
    {"6701",{false,"Positive Ack(67)->requestSeed1(01)"}},
    {"6702",{false,"Positive Ack(67)->requestSeed1 positive response(02)"}},
    {"6703",{false,"Positive Ack(67)->requestSeed2(03)"}},
    {"6704",{false,"Positive Ack(67)->requestSeed2 positive response(04)"}},
    {"7f2712",{false,"Negative Ack(27)->sub-functionNotSupported(12)"}},
    {"7f2713",{false,"Negative Ack(27)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f2722",{false,"Negative Ack(27)->conditionsNotCorrect(22)"}},
    {"7f2724",{false,"Negative Ack(27)->requestSequenceError(24)"}},
    {"7f2731",{false,"Negative Ack(27)->requestOutOfRange(31)"}},
    {"7f2735",{false,"Negative Ack(27)->invalidKey(35)"}},
    {"7f2736",{false,"Negative Ack(27)->exceededNumberOfAttempts(36)"}},
    {"7f2737",{false,"Negative Ack(27)->requiredTimeDelayNotExpired(37)"}},
    {"6800",{false,"Positive Ack(68)->enableRxAndTx positive response(00)"}},
    {"6801",{false,"Positive Ack(68)->enableRxAndDisableTx positive response(01)"}},
    {"6802",{false,"Positive Ack(68)->disableRxAndEnableTx positive response(02)"}},
    {"6803",{false,"Positive Ack(68)->disableRxAndTx positive response(03)"}},
    {"6804",{false,"Positive Ack(68)->enableRxAndDisableTxWithEnhancedAddressInformation positive response(04)"}},
    {"6805",{false,"Positive Ack(68)->enableRxAndTxWithEnhancedAddressInformation positive response(05)"}},
    {"7f2812",{false,"Negative Ack(28)->sub-functionNotSupported(12)"}},
    {"7f2813",{false,"Negative Ack(28)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f2822",{false,"Negative Ack(28)->conditionsNotCorrect(22)"}},
    {"7f2831",{false,"Negative Ack(28)->requestOutOfRange(31)"}},
    {"7e00",{false,"Positive Ack(7e)->TesterPresent positive response(00)"}},
    {"7f3e12",{false,"Negative Ack(3e)->sub-functionNotSupported(12)"}},
    {"7f3e13",{false,"Negative Ack(3e)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"c301",{false,"Positive Ack(c3)->readExtendedTimingParameterSet positive response(01)"}},
    {"c302",{false,"Positive Ack(c3)->setTimingParametersToDefaultValues positive response(02)"}},
    {"c303",{false,"Positive Ack(c3)->readCurrentlyActiveTimingParameters positive response(03)"}},
    {"c304",{false,"Positive Ack(c3)->setTimingParametersToGivenValues positive response(04)"}},
    {"7f8312",{false,"Negative Ack(83)->sub-functionNotSupported(12)"}},
    {"7f8313",{false,"Negative Ack(83)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f8322",{false,"Negative Ack(83)->conditionsNotCorrect(22)"}},
    {"7f8331",{false,"Negative Ack(83)->requestOutOfRange(31)"}},
    {"c4",{false,"Positive Ack(c4)->SecuredDataTransmission positive response"}},
    {"7f8413",{false,"Negative Ack(84)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"c501",{false,"Positive Ack(c5)->ControlDTCSetting on positive response(01)"}},
    {"c502",{false,"Positive Ack(c5)->ControlDTCSetting off positive response(02)"}},
    {"7f8512",{false,"Negative Ack(85)->sub-functionNotSupported(12)"}},
    {"7f8513",{false,"Negative Ack(85)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f8522",{false,"Negative Ack(85)->conditionsNotCorrect(22)"}},
    {"7f8531",{false,"Negative Ack(85)->requestOutOfRange(31)"}},
    {"C601",{false,"Positive Ack(c6)->ResponseOnEvent positive response(01)"}},
    {"C604",{false,"Positive Ack(c6)->reportActivatedEvents positive response(04)"}},
    {"7f8612",{false,"Negative Ack(86)->sub-functionNotSupported(12)"}},
    {"7f8613",{false,"Negative Ack(86)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f8622",{false,"Negative Ack(86)->conditionsNotCorrect(22)"}},
    {"7f8631",{false,"Negative Ack(86)->requestOutOfRange(31)"}},
    {"C701",{false,"Positive Ack(c7)->verifyModeTransitionWithFixedParameter positive response(01)"}},
    {"C702",{false,"Positive Ack(c7)->verifyModeTransitionWithSpecificParameter positive response(02)"}},
    {"7f8712",{false,"Negative Ack(87)->sub-functionNotSupported(12)"}},
    {"7f8713",{false,"Negative Ack(87)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f8722",{false,"Negative Ack(87)->conditionsNotCorrect(22)"}},
    {"7f8724",{false,"Negative Ack(87)->requestSequenceError(24)"}},
    {"7f8731",{false,"Negative Ack(87)->requestOutOfRange(31)"}},
    {"C703",{false,"Positive Ack(c7)->transitionMode positive response(03)"}},
    {"62f1",{false,"Positive Ack(62)->ReadDataByIdentifier positive response"}},
    {"7f2213",{false,"Negative Ack(22)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f2214",{false,"Negative Ack(22)->responseTooLong(14)"}},
    {"7f2222",{false,"Negative Ack(22)->conditionsNotCorrect(22)"}},
    {"7f2231",{false,"Negative Ack(22)->requestOutOfRange(31)"}},
    {"7f2233",{false,"Negative Ack(22)->securityAccessDenied(33)"}},
    {"63",{false,"Positive Ack(63)->ReadMemoryByAddress(32bit) positive response"}},
    {"7f2313",{false,"Negative Ack(23)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f2322",{false,"Negative Ack(23)->conditionsNotCorrect(22)"}},
    {"7f2331",{false,"Negative Ack(23)->requestOutOfRange(31)"}},
    {"7f2333",{false,"Negative Ack(23)->securityAccessDenied(33)"}}
};

const QList<quint8> DiagnosticParser::m_noSubfunctionServiceList
{0x64,0xc4,0x84,0x22,0x24,0x2e,0x3d,0x14,0x2f,0x34,0x35,0x37,0x63,0x62,0x6e};

DiagnosticParser::DiagnosticParser(QObject *parent) : QObject(parent)
{

}

bool DiagnosticParser::parse(DiagnosticData &data)
{
    if(data.m_rawData.length()<2)
    {
        return false;
    }
    switch (data.m_protocol)
    {
    case PROTOCOL::BusCAN:
    {
        parseCanProtocol(data);
        parseUds(data);
        break;
    }
    case PROTOCOL::BusLIN:
    {
        parseLinProtocol(data);
        parseUds(data);
        break;
    }
    case PROTOCOL::BusETHERNET:
    {
        parseIpProtocol(data);
        break;
    }
    default:
    {
        return false;
    }
    }
    return true;
}

bool DiagnosticParser::parseCanProtocol(DiagnosticData &data)
{
    quint8 frameType=data.m_rawData[0]&0xF0;
    switch (frameType)
    {
    case 0x00:
    {
        data.m_frameType="SF";
        break;
    }
    case 0x10:
    {
        data.m_frameType="FF";
        break;
    }
    case 0x20:
    {
        data.m_frameType="CF";
        break;
    }
    case 0x30:
    {
        data.m_frameType="FC";
        break;
    }
    default:
    {
        return false;
    }
    }
    return true;
}

bool DiagnosticParser::parseLinProtocol(DiagnosticData &data)
{
    data.m_nad=data.m_rawData.mid(0,1);
    quint8 frameType=data.m_rawData[1]&0xF0;
    switch (frameType)
    {
    case 0x00:
    {
        data.m_frameType="SF";
        break;
    }
    case 0x10:
    {
        data.m_frameType="FF";
        break;
    }
    case 0x20:
    {
        data.m_frameType="CF";
        break;
    }
    default:
    {
        return false;
    }
    }
    return true;
}

bool DiagnosticParser::parseIpProtocol(DiagnosticData &data)
{
    /* 0x01: DoIP ISO/IDS 13400-2:2010
     * 0x02: DoIP ISO 13400-2:2012
     * 0x03: DoIP ISO 13400-2:2019
     * 0xFF:车辆识别请求报文默认值
     */
    if(data.m_rawData.length()<12)
    {
        return false;
    }
    data.m_protocolVersion=data.m_rawData.mid(0,1).toHex();

    QByteArray frameType = data.m_rawData.mid(2, 2);  // 按16进制解析
    switch (qFromBigEndian<quint16>(frameType.constData()))
    {
    case 0x0000:
    {
        data.m_frameType = "Generic DoIP header negative acknowledge (0000)";  // 通用 DoIP 头部否定确认（NACK）
        break;
    }
    case 0x0001:
    {
        data.m_frameType = "Vehicle identification request message (0001)";  // 车辆识别请求消息（无参数）
        break;
    }
    case 0x0002:
    {
        data.m_frameType = "Vehicle identification request message with EID (0002)";  // 带 EID（实体标识符）的车辆识别请求
        break;
    }
    case 0x0003:
    {
        data.m_frameType = "Vehicle identification request message with VIN (0003)";  // 带 VIN（车辆识别号）的车辆识别请求
        break;
    }
    case 0x0004:
    {
        data.m_frameType = "Vehicle identification response message (0004)";  // 车辆识别响应消息
        break;
    }
    case 0x0005:
    {
        data.m_frameType = "Routing activation request (0005)";  // 路由激活请求（用于建立诊断会话）
        break;
    }
    case 0x0006:
    {
        data.m_frameType = "Routing activation response (0006)";  // 路由激活响应
        break;
    }
    case 0x0007:
    {
        data.m_frameType = "Alive check request (0007)";  // 存活检测请求（检查 DoIP 实体是否在线）
        break;
    }
    case 0x0008:
    {
        data.m_frameType = "Alive check response (0008)";  // 存活检测响应
        break;
    }
    case 0x4001:
    {
        data.m_frameType = "DoIP entity status request (4001)";  // DoIP 实体状态请求
        break;
    }
    case 0x4002:
    {
        data.m_frameType = "DoIP entity status response (4002)";  // DoIP 实体状态响应
        break;
    }
    case 0x4003:
    {
        data.m_frameType = "Diagnostic power mode information request (4003)";  // 诊断电源模式信息请求
        break;
    }
    case 0x4004:
    {
        data.m_frameType = "Diagnostic power mode information response (4004)";  // 诊断电源模式信息响应
        break;
    }
    case 0x8001:
    {
        data.m_doipLogicSourceAddress=data.m_rawData.mid(8,2);
        data.m_doipLogicTargetAddress=data.m_rawData.mid(10,2);
        data.m_frameType = "Diagnostic message (8001)";  // 诊断消息（如 UDS 报文）
        parseUds(data);
        break;
    }
    case 0x8002:
    {
        data.m_doipLogicSourceAddress=data.m_rawData.mid(8,2);
        data.m_doipLogicTargetAddress=data.m_rawData.mid(10,2);
        data.m_frameType = "Diagnostic message positive acknowledgment (8002)";  // 诊断消息肯定确认（ACK）
        parseUds(data);
        break;
    }
    case 0x8003:
    {
        data.m_doipLogicSourceAddress=data.m_rawData.mid(8,2);
        data.m_doipLogicTargetAddress=data.m_rawData.mid(10,2);
        data.m_frameType = "Diagnostic message negative acknowledgment (8003)";  // 诊断消息否定确认（NACK）
        parseUds(data);
        break;
    }
    default:
    {
        return false;  // 返回 false 表示解析失败
    }
    }
    return true;  // 返回 true 表示解析成功
}

bool DiagnosticParser::parseUds(DiagnosticData &data)
{
    QByteArray udsData;
    if(PROTOCOL::BusCAN==data.m_protocol)
    {
        udsData=data.m_rawData.mid(1);
    }
    else if(PROTOCOL::BusLIN==data.m_protocol)
    {
        udsData=data.m_rawData.mid(2);
    }
    else if(PROTOCOL::BusETHERNET==data.m_protocol)
    {
        udsData=data.m_rawData.mid(12);
    }
    if(m_noSubfunctionServiceList.contains((quint8)udsData[0]))
    {
        data.m_otherData=udsData.mid(1);
        udsData=udsData.left(1);
    }
    else if(0x7f!=(quint8)udsData[0])
    {
        if(0x28==(quint8)udsData[0])
        {
            data.m_otherData=udsData.mid(3);
            udsData=udsData.left(3);
        }
        else
        {
            data.m_otherData=udsData.mid(2);
            udsData=udsData.left(2);
        }
        data.m_isPositiveAck=true;
    }
    else
    {
        data.m_isPositiveAck=false;
    }

    QString udsDataStr{udsData.toHex()};
    auto &&result{m_mapping.value(udsDataStr)};
    if(!result.second.isEmpty())
    {
        data.m_isRequst=result.first;
        if(data.m_isPositiveAck&&data.m_isRequst)
        {
            data.m_isPositiveAck=false;
        }
        auto &&strList{result.second.split("->",Qt::KeepEmptyParts)};
        if(strList.length()>1)
        {
            data.m_service.append(strList[0]);
            data.m_subfunction.append(strList[1]);
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        return false;
    }
}

void DiagnosticData::print()
{
    qDebug()<<"m_rawData:"<<m_rawData.toHex(' ').toUpper();
    qDebug()<<"m_frameType:"<<m_frameType
           <<"m_service:"<<m_service
          <<"m_subfunction:"<<m_subfunction
         <<" is request:"<<m_isRequst
        <<" m_otherData:"<<m_otherData.toHex()
       <<" sa:"<<m_doipLogicSourceAddress.toHex()
      <<" ta:"<<m_doipLogicTargetAddress.toHex()
     <<" nad:"<<m_nad.toHex()
    <<"can ta:"<<Qt::hex<<m_frameId<<Qt::dec
    <<" postive ack:"<<m_isPositiveAck;
}
