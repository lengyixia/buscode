#include "DiagnosticParser.h"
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
//    {"3E", {false, {"TesterPresent(3E)", DiagnosticParser::m_3ESubfunctionMapping}}},
//    {"10", {false, {"DiagnosticSessionControl(10)", DiagnosticParser::m_10SubfunctionMapping}}},
//    {"11", {false, {"ECUReset(11)", DiagnosticParser::m_11SubfunctionMapping}}},
//    {"27", {false, {"SecurityAccess(27)", DiagnosticParser::m_27SubfunctionMapping}}},
//    {"28", {false, {"CommunicationControl(28)", DiagnosticParser::m_28SubfunctionMapping}}},
//    {"83", {false, {"AccessTimingParameter(83)", DiagnosticParser::m_83SubfunctionMapping}}},
//    {"84", {false, {"SecuredDataTransmission(84)", DiagnosticParser::m_84SubfunctionMapping}}},
//    {"85", {false, {"ControlDTCSetting(85)", DiagnosticParser::m_85SubfunctionMapping}}},
//    {"86", {false, {"ResponseOnEvent(86)", DiagnosticParser::m_86SubfunctionMapping}}},
//    {"87", {false, {"LinkControl(87)", DiagnosticParser::m_87SubfunctionMapping}}},

//    // Data transmission
//    {"22", {false, {"ReadDataByIdentifier(22)", QHash<QString, QString>()}}},
//    {"23", {false, {"ReadMemoryByAddress(23)", QHash<QString, QString>()}}},
//    {"24", {false, {"ReadScalingDataByIdentifier(24)", QHash<QString, QString>()}}},
//    {"2A", {false, {"ReadDataPeriodicByIdentifier(2A)", DiagnosticParser::m_2ASubfunctionMapping}}},
//    {"2C", {false, {"DynamicallyDefineDataIdentifier(2C)", DiagnosticParser::m_2CSubfunctionMapping}}},
//    {"2E", {false, {"WriteDataByIdentifier(2E)", QHash<QString, QString>()}}},
//    {"2F", {false, {"InputOutputControlByIdentifier(2F)", DiagnosticParser::m_2FSubfunctionMapping}}},
//    {"3D", {false, {"WriteMemoryByAddress(3D)", QHash<QString, QString>()}}},

//    // Stored data transmission (DTC-related)
//    {"14", {false, {"ClearDiagnosticInformation(14)", QHash<QString, QString>()}}},
//    {"19", {false, {"ReadDTCInformation(19)", DiagnosticParser::m_19SubfunctionMapping}}},

//    // Routine control
//    {"31", {false, {"RoutineControl(31)", DiagnosticParser::m_31SubfunctionMapping}}},

//    // Upload/Download
//    {"34", {false, {"RequestDownload(34)", DiagnosticParser::m_34SubfunctionMapping}}},
//    {"35", {false, {"RequestUpload(35)", DiagnosticParser::m_35SubfunctionMapping}}},
//    {"36", {false, {"TransferData(36)", DiagnosticParser::m_36SubfunctionMapping}}},
//    {"37", {false, {"RequestTransferExit(37)", DiagnosticParser::m_37SubfunctionMapping}}},
//    {"38", {false, {"RequestFileTransfer(38)", DiagnosticParser::m_38SubfunctionMapping}}},

//    // Programming and extended services
//    {"A0", {false, {"ReportProgrammingState(A0)", DiagnosticParser::m_A0SubfunctionMapping}}},
//    {"A2", {false, {"ReportProgrammedState(A2)", DiagnosticParser::m_A2SubfunctionMapping}}},
//    {"A5", {false, {"ProgrammingActivation(A5)", DiagnosticParser::m_A5SubfunctionMapping}}},
//    {"A9", {false, {"ReportNumberOfSessions(A9)", DiagnosticParser::m_A9SubfunctionMapping}}},
//    {"AA", {false, {"ReportNumberOfConfiguration(AA)", DiagnosticParser::m_AASubfunctionMapping}}}
//};

const QMap<QString,QPair<bool,QString>> DiagnosticParser::m_mapping
{
    //    {"1001","Diagnostic-->defaultSession"},
    //    {"1002","Diagnostic-->ProgrammingSession"},
    //    {"1003","Diagnostic-->extendedDiagnosticSession"},
    //    {"1004","Diagnostic-->safetySystemDiagnosticSession"},
    //    //11服务
    //    {"1101","Diagnostic-->hardReset"},
    //    {"1102","Diagnostic-->keyOffOnReset"},
    //    {"1103","Diagnostic-->softReset"},
    //    {"1104","Diagnostic-->enableRapidPowerShutDown"},
    //    {"1105","Diagnostic-->disableRapidPowerShutDown"},
    //    //27服务
    //    {"2701","Diagnostic-->requestSeed1"},
    //    {"2702","Diagnostic-->sendKey2"},
    //    {"2703","Diagnostic-->requestSeed2"},
    //    {"2704","Diagnostic-->sendKey2"},
    //    //28服务
    //    {"280001","Diagnostic-->enableRxAndTx,normalCommunicationMessages"},
    //    {"280101","Diagnostic-->enableRxAndDisableTx,normalCommunicationMessages"},
    //    {"280201","Diagnostic-->disableRxAndEnableTx,normalCommunicationMessages"},
    //    {"280301","Diagnostic-->disableRxAndTx,normalCommunicationMessages"},
    //    {"280401","Diagnostic-->enableRxAndDisableTxWithEnhancedAddressInformation,normalCommunicationMessages"},
    //    {"280501","Diagnostic-->enableRxAndTxWithEnhancedAddressInformation,normalCommunicationMessages"},

    //    {"280002","Diagnostic-->enableRxAndTx,networkManagementCommunicationMessages"},
    //    {"280102","Diagnostic-->enableRxAndDisableTx,networkManagementCommunicationMessages"},
    //    {"280202","Diagnostic-->disableRxAndEnableTx,networkManagementCommunicationMessages"},
    //    {"280302","Diagnostic-->disableRxAndTx,networkManagementCommunicationMessages"},
    //    {"280402","Diagnostic-->enableRxAndDisableTxWithEnhancedAddressInformation,networkManagementCommunicationMessages"},
    //    {"280502","Diagnostic-->enableRxAndTxWithEnhancedAddressInformation,networkManagementCommunicationMessages"},

    //    {"280003","Diagnostic-->enableRxAndTx,networkManagementCommunicationMessages and normalCommunicationMessages"},
    //    {"280103","Diagnostic-->enableRxAndDisableTx,networkManagementCommunicationMessages and normalCommunicationMessages"},
    //    {"280203","Diagnostic-->disableRxAndEnableTx,networkManagementCommunicationMessages and normalCommunicationMessages"},
    //    {"280303","Diagnostic-->disableRxAndTx,networkManagementCommunicationMessages and normalCommunicationMessages"},
    //    {"280403","Diagnostic-->enableRxAndDisableTxWithEnhancedAddressInformation,networkManagementCommunicationMessages and normalCommunicationMessages"},
    //    {"280503","Diagnostic-->enableRxAndTxWithEnhancedAddressInformation, networkManagementCommunicationMessages and normalCommunicationMessages"},
    //    //3e
    //    {"3e00","Diagnostic-->TesterPresent,suppressPosRspMsgIndicationBit=false"},
    //    {"3e80","Diagnostic-->TesterPresent,suppressPosRspMsgIndicationBit=true"},
    //    //83
    //    {"8301","Diagnostic-->readExtendedTimingParameterSet"},
    //    {"8302","Diagnostic-->setTimingParametersToDefaultValues"},
    //    {"8303","Diagnostic-->readCurrentlyActiveTimingParameters"},
    //    {"83040a","Diagnostic-->setTimingParametersToGivenValues,given time=10"},
    //    //84
    //    {"840000","Diagnostic-->SecuredDataTransmission,data=0000"},
    //    //85
    //    {"8501","Diagnostic-->ControlDTCSetting on"},
    //    {"8502","Diagnostic-->ControlDTCSetting off"},
    //    //86
    //    {"86010801190101","Diagnostic-->ResponseOnEvent-doNotStoreEvent,eventWindowTime=80s,eventTypeRecord=testFailed,[ReadDTCInformation,reportNumberOfDTCByStatusMask,testFailed]"},
    //    {"860508","Diagnostic-->startResponseOnEvent,eventWindowTime=80s"},
    //    {"860408","Diagnostic-->reportActivatedEvents"},
    //    {"86010201190101","Diagnostic-->ResponseOnEvent-doNotStoreEvent,eventWindowTime=infinite,eventTypeRecord=testFailed,[ReadDTCInformation,reportNumberOfDTCByStatusMask,testFailed]"},
    //    {"860502","Diagnostic-->startResponseOnEvent,infinite time"},
    //    //87
    //    {"870105","Diagnostic-->verifyModeTransitionWithFixedParameter,parameter=PC115200Baud"},
    //    {"87020249F0","Diagnostic-->verifyModeTransitionWithSpecificParameter,modeParameter=0x0249F0"},
    //    {"8783","Diagnostic-->transitionMode,suppressPosRspMsgIndicationBit=True"},
    //    {"8703","Diagnostic-->transitionMode,suppressPosRspMsgIndicationBit=False"},
    //    //22
    //    {"22f190","Diagnostic-->ReadDataByIdentifier,dataIdentifier=f190(VIN number)"},
    //    //23
    //    {"2324204813920002","Diagnostic-->ReadMemoryByAddress(32bit),memoryAddress=0x20481392,memorySize=2bytes)"},
    //    {"23232048130003","Diagnostic-->ReadMemoryByAddress(24bit),memoryAddress=0x204813,memorySize=3bytes)"},
    //    {"2312481305","Diagnostic-->ReadMemoryByAddress(16bit),memoryAddress=0x4813,memorySize=5bytes)"},

    //    //response
    //    {"5001","Diagnostic<--defaultSession positive response."},
    //    {"5002009600c8","Diagnostic<--ProgrammingSession positive response.P2Server_max=150ms,P2*Server_max=2000ms"},
    //    {"5003009600c8","Diagnostic<--extendedDiagnosticSession positive response.(150ms,2000ms)"},
    //    {"5004","Diagnostic<--safetySystemDiagnosticSession positive response."},
    //    {"7f0112","Diagnostic<--sub-functionNotSupported"},
    //    {"7f0113","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    //    {"7f0122","Diagnostic<--conditionsNotCorrect"},
    //    {"5101","Diagnostic<--hardReset positive response."},
    //    {"5102","Diagnostic<--keyOffOnReset positive response."},
    //    {"5103","Diagnostic<--softReset positive response."},
    //    {"51040a","Diagnostic<--enableRapidPowerShutDown positive response.powerDownTime=10s"},
    //    {"5105","Diagnostic<--disableRapidPowerShutDown positive response."},
    //    {"7f1112","Diagnostic<--sub-functionNotSupported"},
    //    {"7f1113","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    //    {"7f1122","Diagnostic<--conditionsNotCorrect"},
    //    {"7f1133","Diagnostic<--securityAccessDenied"},
    //    {"67013657","Diagnostic<--requestSeed1.Seed=3657"},
    //    {"6702","Diagnostic<--requestSeed1 positive response.key=c9a9"},
    //    {"67033657","Diagnostic<--requestSeed2.Seed=3657"},
    //    {"6704","Diagnostic<--requestSeed2 positive response.key=c9a9"},
    //    {"7f2712","Diagnostic<--sub-functionNotSupported"},
    //    {"7f2713","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    //    {"7f2722","Diagnostic<--conditionsNotCorrect"},
    //    {"7f2724","Diagnostic<--requestSequenceError"},
    //    {"7f2731","Diagnostic<--requestOutOfRange"},
    //    {"7f2735","Diagnostic<--invalidKey"},
    //    {"7f2736","Diagnostic<--exceededNumberOfAttempts"},
    //    {"7f2737","Diagnostic<--requiredTimeDelayNotExpired"},
    //    {"6800","Diagnostic<--enableRxAndTx positive response"},
    //    {"6801","Diagnostic<--enableRxAndDisableTx positive response"},
    //    {"6802","Diagnostic<--disableRxAndEnableTx positive response"},
    //    {"6803","Diagnostic<--disableRxAndTx positive response"},
    //    {"6804","Diagnostic<--enableRxAndDisableTxWithEnhancedAddressInformation positive response"},
    //    {"6805","Diagnostic<--enableRxAndTxWithEnhancedAddressInformation positive response"},
    //    {"7f2812","Diagnostic<--sub-functionNotSupported"},
    //    {"7f2813","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    //    {"7f2822","Diagnostic<--conditionsNotCorrect"},
    //    {"7f2831","Diagnostic<--requestOutOfRange"},
    //    {"7e00","Diagnostic<--TesterPresent positive response"},
    //    {"7f3e12","Diagnostic<--sub-functionNotSupported"},
    //    {"7f3e13","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    //    {"c3010a","Diagnostic<--readExtendedTimingParameterSet positive response,time=10"},
    //    {"c302","Diagnostic<--setTimingParametersToDefaultValues positive response"},
    //    {"c3030a","Diagnostic<--readCurrentlyActiveTimingParameters positive response,time=10"},
    //    {"c304","Diagnostic<--setTimingParametersToGivenValues positive response"},
    //    {"7f8312","Diagnostic<--sub-functionNotSupported"},
    //    {"7f8313","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    //    {"7f8322","Diagnostic<--conditionsNotCorrect"},
    //    {"7f8331","Diagnostic<--requestOutOfRange"},
    //    {"c4ffff","Diagnostic<--SecuredDataTransmission positive response,data=ffff"},
    //    {"7f8413","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    //    {"c501","Diagnostic<--ControlDTCSetting on  positive response"},
    //    {"c502","Diagnostic<--ControlDTCSetting off positive response"},
    //    {"7f8512","Diagnostic<--sub-functionNotSupported"},
    //    {"7f8513","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    //    {"7f8522","Diagnostic<--conditionsNotCorrect"},
    //    {"7f8531","Diagnostic<--requestOutOfRange"},
    //    {"C601000801190101","Diagnostic<--ResponseOnEvent positive response,numberOfIdentifiedEvents=0,eventWindowTime=80s,eventTypeRecord=testFailed,[ReadDTCInformation,reportNumberOfDTCByStatusMask,testFailed]"},
    //    {"C6010008","Diagnostic<--startResponseOnEvent positive response,numberOfIdentifiedEvents=0,eventWindowTime=80s"},
    //    {"C60401010801190101","Diagnostic<--reportActivatedEvents positive response,numberOfIdentifiedEvents=1"},
    //    {"C601000201190101","Diagnostic<--ResponseOnEvent positive response,numberOfIdentifiedEvents=0,eventWindowTime=infinite,eventTypeRecord=testFailed,[ReadDTCInformation,reportNumberOfDTCByStatusMask,testFailed]"},
    //    {"C6010002","Diagnostic<--startResponseOnEvent positive response,numberOfIdentifiedEvents=0,eventWindowTime=infinite"},
    //    {"7f8612","Diagnostic<--sub-functionNotSupported"},
    //    {"7f8613","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    //    {"7f8622","Diagnostic<--conditionsNotCorrect"},
    //    {"7f8631","Diagnostic<--requestOutOfRange"},
    //    {"C701","Diagnostic<--verifyModeTransitionWithFixedParameter  positive response"},
    //    {"C702","Diagnostic<--verifyModeTransitionWithSpecificParameter positive response"},
    //    {"7f8712","Diagnostic<--sub-functionNotSupported"},
    //    {"7f8713","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    //    {"7f8722","Diagnostic<--conditionsNotCorrect"},
    //    {"7f8724","Diagnostic<--requestSequenceError"},
    //    {"7f8731","Diagnostic<--requestOutOfRange"},
    //    {"C703","Diagnostic<--transitionMode  positive response"},
    //    {"62f19057304c3030303034334d42353431333236","Diagnostic<--ReadDataByIdentifier  positive response,VIN=W0L000043MB541326"},
    //    {"7f2213","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    //    {"7f2214","Diagnostic<--responseTooLong"},
    //    {"7f2222","Diagnostic<--conditionsNotCorrect"},
    //    {"7f2231","Diagnostic<--requestOutOfRange"},
    //    {"7f2233","Diagnostic<--securityAccessDenied"},
    //    {"63eedd","Diagnostic<--ReadMemoryByAddress(32bit)  positive response,data=eedd"},
    //    {"6300018c","Diagnostic<--ReadMemoryByAddress(24bit)  positive response,data=00018c"},
    //    {"63432a072a55","Diagnostic<--ReadMemoryByAddress(16bit)  positive response,data=432a072a55"},
    //    {"7f2313","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    //    {"7f2322","Diagnostic<--conditionsNotCorrect"},
    //    {"7f2331","Diagnostic<--requestOutOfRange"},
    //    {"7f2333","Diagnostic<--securityAccessDenied"}

    {"1001",{true,"defaultSession."}},
    {"1002",{true,"ProgrammingSession."}},
    {"1003",{true,"extendedDiagnosticSession."}},
    {"1004",{true,"safetySystemDiagnosticSession."}},
    //11服务
    {"1101",{true,"hardReset."}},
    {"1102",{true,"keyOffOnReset."}},
    {"1103",{true,"softReset."}},
    {"1104",{true,"enableRapidPowerShutDown."}},
    {"1105",{true,"disableRapidPowerShutDown."}},
    //27服务
    {"2701",{true,"requestSeed1."}},
    {"2702",{true,"sendKey2."}},
    {"2703",{true,"requestSeed2."}},
    {"2704",{true,"sendKey2."}},
    //28服务
    {"280001",{true,"enableRxAndTx,normalCommunicationMessages."}},
    {"280101",{true,"enableRxAndDisableTx,normalCommunicationMessages."}},
    {"280201",{true,"disableRxAndEnableTx,normalCommunicationMessages."}},
    {"280301",{true,"disableRxAndTx,normalCommunicationMessages."}},
    {"280401",{true,"enableRxAndDisableTxWithEnhancedAddressInformation,normalCommunicationMessages."}},
    {"280501",{true,"enableRxAndTxWithEnhancedAddressInformation,normalCommunicationMessages."}},

    {"280002",{true,"enableRxAndTx,networkManagementCommunicationMessages."}},
    {"280102",{true,"enableRxAndDisableTx,networkManagementCommunicationMessages."}},
    {"280202",{true,"disableRxAndEnableTx,networkManagementCommunicationMessages."}},
    {"280302",{true,"disableRxAndTx,networkManagementCommunicationMessages."}},
    {"280402",{true,"enableRxAndDisableTxWithEnhancedAddressInformation,networkManagementCommunicationMessages."}},
    {"280502",{true,"enableRxAndTxWithEnhancedAddressInformation,networkManagementCommunicationMessages."}},

    {"280003",{true,"enableRxAndTx,networkManagementCommunicationMessages and normalCommunicationMessages."}},
    {"280103",{true,"enableRxAndDisableTx,networkManagementCommunicationMessages and normalCommunicationMessages."}},
    {"280203",{true,"disableRxAndEnableTx,networkManagementCommunicationMessages and normalCommunicationMessages."}},
    {"280303",{true,"disableRxAndTx,networkManagementCommunicationMessages and normalCommunicationMessages."}},
    {"280403",{true,"enableRxAndDisableTxWithEnhancedAddressInformation,networkManagementCommunicationMessages and normalCommunicationMessages."}},
    {"280503",{true,"enableRxAndTxWithEnhancedAddressInformation, networkManagementCommunicationMessages and normalCommunicationMessages."}},
    //3e
    {"3e00",{true,"TesterPresent,suppressPosRspMsgIndicationBit=false."}},
    {"3e80",{true,"TesterPresent,suppressPosRspMsgIndicationBit=true."}},
    //83
    {"8301",{true,"readExtendedTimingParameterSet."}},
    {"8302",{true,"setTimingParametersToDefaultValues."}},
    {"8303",{true,"readCurrentlyActiveTimingParameters."}},
    {"8304",{true,"setTimingParametersToGivenValues."}},
    //84
    {"84",{true,"SecuredDataTransmission."}},
    //85
    {"8501",{true,"ControlDTCSetting on."}},
    {"8502",{true,"ControlDTCSetting off."}},
    //86
    {"8601",{true,"ResponseOnEvent-doNotStoreEvent."}},
    {"8605",{true,"startResponseOnEvent."}},
    {"8604",{true,"reportActivatedEvents."}},
    {"8605",{true,"startResponseOnEvent."}},
    //87
    {"8701",{true,"verifyModeTransitionWithFixedParameter."}},
    {"8702",{true,"verifyModeTransitionWithSpecificParameter."}},
    {"8783",{true,"transitionMode,suppressPosRspMsgIndicationBit=True."}},
    {"8703",{true,"transitionMode,suppressPosRspMsgIndicationBit=False."}},
    //22
    {"22",{true,"ReadDataByIdentifier."}},
    //23
    {"2324",{true,"ReadMemoryByAddress(32bit)."}},
    {"2323",{true,"ReadMemoryByAddress(24bit)."}},
    {"2312",{true,"ReadMemoryByAddress(16bit)."}},

    //response
    {"5001",{false,"defaultSession positive response."}},
    {"5002",{false,"ProgrammingSession positive response."}},
    {"5003",{false,"extendedDiagnosticSession positive response."}},
    {"5004",{false,"safetySystemDiagnosticSession positive response."}},
    {"7f0112",{false,"sub-functionNotSupported."}},
    {"7f0113",{false,"incorrectMessageLengthOrInvalidFormat."}},
    {"7f0122",{false,"conditionsNotCorrect"}},
    {"5101",{false,"hardReset positive response."}},
    {"5102",{false,"keyOffOnReset positive response."}},
    {"5103",{false,"softReset positive response."}},
    {"5104",{false,"enableRapidPowerShutDown positive response."}},
    {"5105",{false,"disableRapidPowerShutDown positive response."}},
    {"7f1112",{false,"sub-functionNotSupported."}},
    {"7f1113",{false,"incorrectMessageLengthOrInvalidFormat."}},
    {"7f1122",{false,"conditionsNotCorrect."}},
    {"7f1133",{false,"securityAccessDenied."}},
    {"6701",{false,"requestSeed1."}},
    {"6702",{false,"requestSeed1 positive response."}},
    {"6703",{false,"requestSeed2."}},
    {"6704",{false,"requestSeed2 positive response."}},
    {"7f2712",{false,"sub-functionNotSupported."}},
    {"7f2713",{false,"incorrectMessageLengthOrInvalidFormat."}},
    {"7f2722",{false,"conditionsNotCorrect."}},
    {"7f2724",{false,"requestSequenceError."}},
    {"7f2731",{false,"requestOutOfRange."}},
    {"7f2735",{false,"invalidKey."}},
    {"7f2736",{false,"exceededNumberOfAttempts."}},
    {"7f2737",{false,"requiredTimeDelayNotExpired."}},
    {"6800",{false,"enableRxAndTx positive response."}},
    {"6801",{false,"enableRxAndDisableTx positive response."}},
    {"6802",{false,"disableRxAndEnableTx positive response."}},
    {"6803",{false,"disableRxAndTx positive response."}},
    {"6804",{false,"enableRxAndDisableTxWithEnhancedAddressInformation positive response."}},
    {"6805",{false,"enableRxAndTxWithEnhancedAddressInformation positive response."}},
    {"7f2812",{false,"sub-functionNotSupported."}},
    {"7f2813",{false,"incorrectMessageLengthOrInvalidFormat."}},
    {"7f2822",{false,"conditionsNotCorrect."}},
    {"7f2831",{false,"requestOutOfRange."}},
    {"7e00",{false,"TesterPresent positive response."}},
    {"7f3e12",{false,"sub-functionNotSupported."}},
    {"7f3e13",{false,"incorrectMessageLengthOrInvalidFormat."}},
    {"c301",{false,"readExtendedTimingParameterSet positive response."}},
    {"c302",{false,"setTimingParametersToDefaultValues positive response."}},
    {"c303",{false,"readCurrentlyActiveTimingParameters positive response."}},
    {"c304",{false,"setTimingParametersToGivenValues positive response."}},
    {"7f8312",{false,"sub-functionNotSupported."}},
    {"7f8313",{false,"incorrectMessageLengthOrInvalidFormat."}},
    {"7f8322",{false,"conditionsNotCorrect."}},
    {"7f8331",{false,"requestOutOfRange."}},
    {"c4",{false,"SecuredDataTransmission positive response."}},
    {"7f8413",{false,"incorrectMessageLengthOrInvalidFormat."}},
    {"c501",{false,"ControlDTCSetting on  positive response."}},
    {"c502",{false,"ControlDTCSetting off positive response."}},
    {"7f8512",{false,"sub-functionNotSupported."}},
    {"7f8513",{false,"incorrectMessageLengthOrInvalidFormat."}},
    {"7f8522",{false,"conditionsNotCorrect."}},
    {"7f8531",{false,"requestOutOfRange."}},
    {"C601",{false,"ResponseOnEvent positive response."}},
    {"C604",{false,"reportActivatedEvents positive response."}},
    {"7f8612",{false,"sub-functionNotSupported."}},
    {"7f8613",{false,"incorrectMessageLengthOrInvalidFormat."}},
    {"7f8622",{false,"conditionsNotCorrect."}},
    {"7f8631",{false,"requestOutOfRange."}},
    {"C701",{false,"verifyModeTransitionWithFixedParameter  positive response."}},
    {"C702",{false,"verifyModeTransitionWithSpecificParameter positive response."}},
    {"7f8712",{false,"sub-functionNotSupported."}},
    {"7f8713",{false,"incorrectMessageLengthOrInvalidFormat."}},
    {"7f8722",{false,"conditionsNotCorrect."}},
    {"7f8724",{false,"requestSequenceError."}},
    {"7f8731",{false,"requestOutOfRange."}},
    {"C703",{false,"transitionMode  positive response"}},
    {"62f1",{false,"ReadDataByIdentifier  positive response."}},
    {"7f2213",{false,"incorrectMessageLengthOrInvalidFormat."}},
    {"7f2214",{false,"responseTooLong."}},
    {"7f2222",{false,"conditionsNotCorrect"}},
    {"7f2231",{false,"requestOutOfRange."}},
    {"7f2233",{false,"securityAccessDenied"}},
    {"63",{false,"ReadMemoryByAddress(32bit)  positive response."}},
    {"7f2313",{false,"incorrectMessageLengthOrInvalidFormat."}},
    {"7f2322",{false,"conditionsNotCorrect."}},
    {"7f2331",{false,"requestOutOfRange."}},
    {"7f2333",{false,"securityAccessDenied."}}

};



DiagnosticParser::DiagnosticParser(QObject *parent) : QObject(parent)
{

}

bool DiagnosticParser::parse(DiagnosticData &data)
{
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
        break;
    }
    default:
    {
        return false;
        //error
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

    if((0x63==(quint8)udsData[0])||(0xc4==(quint8)udsData[0])||(0x84==(quint8)udsData[0])||(0x22==(quint8)udsData[0]))
    {
        udsData=udsData.left(1);
    }
    else if(0x7f!=(quint8)udsData[0])
    {
        udsData=udsData.left(2);
    }
    QString udsDataStr{udsData.toHex()};
    auto &&result{m_mapping.value(udsDataStr)};
    if(!result.second.isEmpty())
    {
        data.m_isRequst=result.first;
        data.m_parseResult.append(result.second);
        return true;
    }
    else
    {
        return false;
    }
}
