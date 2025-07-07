#include "DiagnosticParser.h"
#include "lasaLog.h"
#include <QDebug>
#include <QString>
#include <QtEndian>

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
    {"23",{true,"ReadMemoryByAddress(23)->ReadMemoryByAddress"}},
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
    {"190a",{true,"ReadDTCInformation(19)->reportSupportedDTC(0A)"}},
    {"190b",{true,"ReadDTCInformation(19)->reportFirstTestFailedDTC(0B)"}},
    {"190c",{true,"ReadDTCInformation(19)->reportFirstConfirmedDTC(0C)"}},
    {"190d",{true,"ReadDTCInformation(19)->reportMostRecentTestFailedDTC(0D)"}},
    {"190e",{true,"ReadDTCInformation(19)->reportMostRecentConfirmedDTC(0E)"}},
    {"190f",{true,"ReadDTCInformation(19)->reportMirrorMemoryDTCByStatusMask(0F)"}},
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
    {"36",{true,"TransferData(36)->TransferData"}},
    //37
    {"37",{true,"RequestTransferExit(37)->RequestTransferExit"}},
    //38
    {"3801",{true,"RequestFileTransfer(38)->AddFile(01)"}},
    {"3802",{true,"RequestFileTransfer(38)->DeleteFile(02)"}},
    {"3803",{true,"RequestFileTransfer(38)->ReplaceFile(03)"}},
    {"3804",{true,"RequestFileTransfer(38)->ReadFile(04)"}},
    {"3805",{true,"RequestFileTransfer(38)->ReadDir(05)"}},

    //response
    //10
    {"5001",{false,"Positive Ack(50)->defaultSession(01)"}},
    {"5002",{false,"Positive Ack(50)->ProgrammingSession positive response(02)"}},
    {"5003",{false,"Positive Ack(50)->extendedDiagnosticSession positive response(03)"}},
    {"5004",{false,"Positive Ack(01)->safetySystemDiagnosticSession positive response(04)"}},
    {"7f1012",{false,"Negative Ack(10)->sub-functionNotSupported(12)"}},
    {"7f1013",{false,"Negative Ack(10)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f1022",{false,"Negative Ack(10)->conditionsNotCorrect(22)"}},
    //11
    {"5101",{false,"Positive Ack(51)->hardReset positive response(01)"}},
    {"5102",{false,"Positive Ack(51)->keyOffOnReset positive response(02)"}},
    {"5103",{false,"Positive Ack(51)->softReset positive response(03)"}},
    {"5104",{false,"Positive Ack(51)->enableRapidPowerShutDown positive response(04)"}},
    {"5105",{false,"Positive Ack(51)->disableRapidPowerShutDown positive response(05)"}},
    {"7f1112",{false,"Negative Ack(11)->sub-functionNotSupported(12)"}},
    {"7f1113",{false,"Negative Ack(11)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f1122",{false,"Negative Ack(11)->conditionsNotCorrect(22)"}},
    {"7f1133",{false,"Negative Ack(11)->securityAccessDenied(33)"}},
    //27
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
    //28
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
    //3e
    {"7e00",{false,"Positive Ack(7e)->TesterPresent positive response(00)"}},
    {"7f3e12",{false,"Negative Ack(3e)->sub-functionNotSupported(12)"}},
    {"7f3e13",{false,"Negative Ack(3e)->incorrectMessageLengthOrInvalidFormat(13)"}},
    //83
    {"c301",{false,"Positive Ack(c3)->readExtendedTimingParameterSet positive response(01)"}},
    {"c302",{false,"Positive Ack(c3)->setTimingParametersToDefaultValues positive response(02)"}},
    {"c303",{false,"Positive Ack(c3)->readCurrentlyActiveTimingParameters positive response(03)"}},
    {"c304",{false,"Positive Ack(c3)->setTimingParametersToGivenValues positive response(04)"}},
    {"7f8312",{false,"Negative Ack(83)->sub-functionNotSupported(12)"}},
    {"7f8313",{false,"Negative Ack(83)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f8322",{false,"Negative Ack(83)->conditionsNotCorrect(22)"}},
    {"7f8331",{false,"Negative Ack(83)->requestOutOfRange(31)"}},
    //84
    {"c4",{false,"Positive Ack(c4)->SecuredDataTransmission positive response"}},
    {"7f8413",{false,"Negative Ack(84)->incorrectMessageLengthOrInvalidFormat(13)"}},
    //85
    {"c501",{false,"Positive Ack(c5)->ControlDTCSetting on positive response(01)"}},
    {"c502",{false,"Positive Ack(c5)->ControlDTCSetting off positive response(02)"}},
    {"7f8512",{false,"Negative Ack(85)->sub-functionNotSupported(12)"}},
    {"7f8513",{false,"Negative Ack(85)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f8522",{false,"Negative Ack(85)->conditionsNotCorrect(22)"}},
    {"7f8531",{false,"Negative Ack(85)->requestOutOfRange(31)"}},
    //86
    {"c601",{false,"Positive Ack(c6)->ResponseOnEvent positive response(01)"}},
    {"c604",{false,"Positive Ack(c6)->reportActivatedEvents positive response(04)"}},
    {"7f8612",{false,"Negative Ack(86)->sub-functionNotSupported(12)"}},
    {"7f8613",{false,"Negative Ack(86)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f8622",{false,"Negative Ack(86)->conditionsNotCorrect(22)"}},
    {"7f8631",{false,"Negative Ack(86)->requestOutOfRange(31)"}},
    //87
    {"c701",{false,"Positive Ack(c7)->verifyModeTransitionWithFixedParameter positive response(01)"}},
    {"c702",{false,"Positive Ack(c7)->verifyModeTransitionWithSpecificParameter positive response(02)"}},
    {"7f8712",{false,"Negative Ack(87)->sub-functionNotSupported(12)"}},
    {"7f8713",{false,"Negative Ack(87)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f8722",{false,"Negative Ack(87)->conditionsNotCorrect(22)"}},
    {"7f8724",{false,"Negative Ack(87)->requestSequenceError(24)"}},
    {"7f8731",{false,"Negative Ack(87)->requestOutOfRange(31)"}},
    {"c703",{false,"Positive Ack(c7)->transitionMode positive response(03)"}},
    //22
    {"62",{false,"Positive Ack(62)->ReadDataByIdentifier positive response"}},
    {"7f2213",{false,"Negative Ack(22)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f2214",{false,"Negative Ack(22)->responseTooLong(14)"}},
    {"7f2222",{false,"Negative Ack(22)->conditionsNotCorrect(22)"}},
    {"7f2231",{false,"Negative Ack(22)->requestOutOfRange(31)"}},
    {"7f2233",{false,"Negative Ack(22)->securityAccessDenied(33)"}},
    //23
    {"63",{false,"Positive Ack(63)->ReadMemoryByAddress(32bit) positive response"}},
    {"7f2313",{false,"Negative Ack(23)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f2322",{false,"Negative Ack(23)->conditionsNotCorrect(22)"}},
    {"7f2331",{false,"Negative Ack(23)->requestOutOfRange(31)"}},
    {"7f2333",{false,"Negative Ack(23)->securityAccessDenied(33)"}},
    //2a
    {"6a",{false,"Positive Ack(6a)->ReadDataByPeriodicIdentifier"}},
    {"7f2a13",{false,"Negative Ack(2a)->incorrectMessageLengthOrInvalidFormat"}},
    {"7f2a22",{false,"Negative Ack(2a)->conditionsNotCorrect"}},
    {"7f2a31",{false,"Negative Ack(2a)->requestOutOfRange"}},
    {"7f2a33",{false,"Negative Ack(2a)->securityAccessDenied"}},
    //2c
    {"6c01",{false,"Positive Ack(6c)->DynamicallyDefineDataIdentifier defineByIdentifier(01)"}},
    {"6c02",{false,"Positive Ack(6c)->DynamicallyDefineDataIdentifier defineByMemoryAddress(02)"}},
    {"6c03",{false,"Positive Ack(6c)->clearDynamicallyDefinedDataIdentifier(03)"}},
    {"7f2c12",{false,"Negative Ack(2c)->sub-functionNotSupported(12)"}},
    {"7f2c13",{false,"Negative Ack(2c)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f2c22",{false,"Negative Ack(2c)->conditionsNotCorrect(22)"}},
    {"7f2c31",{false,"Negative Ack(2c)->requestOutOfRange(31)"}},
    {"7f2c33",{false,"Negative Ack(2c)->securityAccessDenied(33)"}},
    //2e
    {"6e",{false,"Positive Ack(6e)->WriteDataByIdentifier"}},
    {"7f2e13",{false,"Negative Ack(2e)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f2e22",{false,"Negative Ack(2e)->conditionsNotCorrect(22)"}},
    {"7f2e31",{false,"Negative Ack(2e)->requestOutOfRange(31)"}},
    {"7f2e33",{false,"Negative Ack(2e)->securityAccessDenied(33)"}},
    {"7f2e72",{false,"Negative Ack(2e)->generalProgrammingFailure(72)"}},
    //3d
    {"7d",{false,"Positive Ack(3d)->WriteMemoryByAddress"}},
    {"7f3d13",{false,"Negative Ack(3d)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f3d22",{false,"Negative Ack(3d)->conditionsNotCorrect(22)"}},
    {"7f3d31",{false,"Negative Ack(3d)->requestOutOfRange(31)"}},
    {"7f3d33",{false,"Negative Ack(3d)->securityAccessDenied(33)"}},
    {"7f3d72",{false,"Negative Ack(3d)->generalProgrammingFailure(72)"}},
    //14
    {"54",{false,"Positive Ack(14)->ClearDiagnosticInformation"}},
    {"7f1413",{false,"Negative Ack(14)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f1422",{false,"Negative Ack(14)->conditionsNotCorrect(22)"}},
    {"7f1431",{false,"Negative Ack(14)->requestOutOfRange(31)"}},
    {"7f1472",{false,"Negative Ack(14)->generalProgrammingFailure(72)"}},
    //2f
    {"6f",{false,"Positive Ack(2F)->InputOutputControlByIdentifier"}},
    {"7f2f13",{false,"Negative Ack(2f)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f2f22",{false,"Negative Ack(2f)->conditionsNotCorrect(22)"}},
    {"7f2f31",{false,"Negative Ack(2f)->requestOutOfRange(31)"}},
    {"7f2f33",{false,"Negative Ack(2f)->securityAccessDenied(33)"}},
    //31
    {"7101",{false,"Positive Ack(31)->RoutineControl startRoutine(01)"}},
    {"7102",{false,"Positive Ack(31)->RoutineControl stopRoutine(02)"}},
    {"7103",{false,"Positive Ack(31)->RoutineControl requestRoutineResults(03)"}},
    {"7f3112",{false,"Negative Ack(31)->sub-functionNotSupported(12)"}},
    {"7f3113",{false,"Negative Ack(31)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f3122",{false,"Negative Ack(31)->conditionsNotCorrect(22)"}},
    {"7f3124",{false,"Negative Ack(31)->requestSequenceError(24)"}},
    {"7f3131",{false,"Negative Ack(31)->requestOutOfRange(31)"}},
    {"7f3133",{false,"Negative Ack(31)->securityAccessDenied(33)"}},
    {"7f3172",{false,"Negative Ack(31)->GeneralProgrammingFailure(72)"}},
    //34
    {"74",{false,"Positive Ack(34)->RequestDownload"}},
    {"7f3413",{false,"Negative Ack(34)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f3422",{false,"Negative Ack(34)->conditionsNotCorrect(22)"}},
    {"7f3431",{false,"Negative Ack(34)->requestOutOfRange(31)"}},
    {"7f3433",{false,"Negative Ack(34)->securityAccessDenied(33)"}},
    {"7f3470",{false,"Negative Ack(34)->uploadDownloadNotAccepted(70)"}},
    //35
    {"75",{false,"Positive Ack(35)->RequestUpload"}},
    {"7f3513",{false,"Negative Ack(35)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f3522",{false,"Negative Ack(35)->conditionsNotCorrect(22)"}},
    {"7f3531",{false,"Negative Ack(35)->requestOutOfRange(31)"}},
    {"7f3533",{false,"Negative Ack(35)->securityAccessDenied(33)"}},
    {"7f3570",{false,"Negative Ack(35)->uploadDownloadNotAccepted(70)"}},
    //36
    {"76",{false,"Positive Ack(36)->TransferData"}},
    {"7f3613",{false,"Negative Ack(36)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f3624",{false,"Negative Ack(36)->requestSequenceError(24)"}},
    {"7f3631",{false,"Negative Ack(36)->requestOutOfRange(31)"}},
    {"7f3671",{false,"Negative Ack(36)->transferDataSuspended(71)"}},
    {"7f3672",{false,"Negative Ack(36)->GeneralProgrammingFailure(72)"}},
    {"7f3673",{false,"Negative Ack(36)->wrongBlockSequenceCounter(73)"}},
    {"7f3692",{false,"Negative Ack(36)->voltageTooHigh(92)"}},
    {"7f3693",{false,"Negative Ack(36)->voltageTooLow(93)"}},
    //37
    {"77",{false,"Positive Ack(37)->RequestTransferExit"}},
    {"7f3713",{false,"Negative Ack(37)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f3724",{false,"Negative Ack(37)->requestSequenceError(24)"}},
    {"7f3731",{false,"Negative Ack(37)->requestOutOfRange(31)"}},
    {"7f3772",{false,"Negative Ack(37)->GeneralProgrammingFailure(72)"}},
    //38
    {"78",{false,"Positive Ack(38)->RequestFileTransfer"}},
    {"7f3813",{false,"Negative Ack(38)->incorrectMessageLengthOrInvalidFormat(13)"}},
    {"7f3822",{false,"Negative Ack(38)->conditionsNotCorrect(22)"}},
    {"7f3831",{false,"Negative Ack(38)->requestOutOfRange(31)"}},
    {"7f3833",{false,"Negative Ack(38)->securityAccessDenied(33)"}},
    {"7f3870",{false,"Negative Ack(38)->uploadDownloadNotAccepted(70)"}},
};

const QList<quint8> DiagnosticParser::m_noSubfunctionServiceList
{0x84,0x22,0x23,0x24,0x2a,0x2e,0x3d,0x14,0x2f,0x34,0x35,0x36,0x37};
const QList<quint8> DiagnosticParser::m_noSubfunctionResponseList
{0x64,0xc4,0x63,0x62,0x6e,0x7d,0x54,0x6a,0x6f,0x74,0x75,0x76,0x77};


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
        return parseCanProtocol(data);
        break;
    }
    case PROTOCOL::BusLIN:
    {
        if(!parseLinProtocol(data))
        {
            return false;
        }
        if(!parseUds(data))
        {
            return false;
        }
        break;
    }
    case PROTOCOL::BusETHERNET:
    {
        if(!parseIpProtocol(data))
        {
            return false;
        }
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
        parseUds(data);
        break;
    }
    case 0x10:
    {
        data.m_frameType="FF";
        data.m_rawData=data.m_rawData.mid(1);
        parseUds(data);
        break;
    }
    case 0x20:
    {
        data.m_frameType="CF";
        data.m_otherData=data.m_rawData.mid(1);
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
    else if(m_noSubfunctionResponseList.contains((quint8)udsData[0]))
    {
        data.m_isPositiveAck=true;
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
    sabug<<"udsDataStr:"<<udsDataStr;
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
    /*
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
    */
}
