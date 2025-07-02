#include "ResponseMappingModel.h"
#include"lasaLog.h"
#include"RequestWidget.h"
#include<QColor>


const QMap<int,QPair<QString,QString>> ResponseMappingModel::m_responseList
{
    //10
    {0,{"5001","defaultSession positive response."}},
    {1,{"5002009600c8","ProgrammingSession positive response.P2Server_max=150ms,P2*Server_max=2000ms"}},
    {2,{"5003009600c8","extendedDiagnosticSession positive response.(150ms,2000ms)"}},
    {3,{"5004","safetySystemDiagnosticSession positive response."}},
    {4,{"7f1012","sub-functionNotSupported"}},
    {5,{"7f1013","incorrectMessageLengthOrInvalidFormat"}},
    {6,{"7f1022","conditionsNotCorrect"}},
    //11
    {7,{"5101","hardReset positive response."}},
    {8,{"5102","keyOffOnReset positive response."}},
    {9,{"5103","softReset positive response."}},
    {10,{"51040a","enableRapidPowerShutDown positive response.powerDownTime=10s"}},
    {11,{"5105","disableRapidPowerShutDown positive response."}},
    {12,{"7f1112","sub-functionNotSupported"}},
    {13,{"7f1113","incorrectMessageLengthOrInvalidFormat"}},
    {14,{"7f1122","conditionsNotCorrect"}},
    {15,{"7f1133","securityAccessDenied"}},
    //27
    {16,{"67013657","requestSeed1 positive response.Seed=3657"}},
    {17,{"6702","requestSeed1 positive response.key=c9a9"}},
    {18,{"67033657","requestSeed2 positive response.Seed=3657"}},
    {19,{"6704","requestSeed2 positive response.key=c9a9"}},
    {20,{"7f2712","sub-functionNotSupported"}},
    {21,{"7f2713","incorrectMessageLengthOrInvalidFormat"}},
    {22,{"7f2722","conditionsNotCorrect"}},
    {23,{"7f2724","requestSequenceError"}},
    {24,{"7f2731","requestOutOfRange"}},
    {25,{"7f2735","invalidKey"}},
    {26,{"7f2736","exceededNumberOfAttempts"}},
    {27,{"7f2737","requiredTimeDelayNotExpired"}},
    //28
    {28,{"6800","enableRxAndTx positive response"}},
    {29,{"6801","enableRxAndDisableTx positive response"}},
    {30,{"6802","disableRxAndEnableTx positive response"}},
    {31,{"6803","disableRxAndTx positive response"}},
    {32,{"6804","enableRxAndDisableTxWithEnhancedAddressInformation positive response"}},
    {33,{"6805","enableRxAndTxWithEnhancedAddressInformation positive response"}},
    {34,{"7f2812","sub-functionNotSupported"}},
    {35,{"7f2813","incorrectMessageLengthOrInvalidFormat"}},
    {36,{"7f2822","conditionsNotCorrect"}},
    {37,{"7f2831","requestOutOfRange"}},
    //3e
    {38,{"7e00","TesterPresent positive response"}},
    {39,{"7f3e12","sub-functionNotSupported"}},
    {40,{"7f3e13","incorrectMessageLengthOrInvalidFormat"}},
    //83
    {41,{"c3010a","readExtendedTimingParameterSet positive response,time=10"}},
    {42,{"c302","setTimingParametersToDefaultValues positive response"}},
    {43,{"c3030a","readCurrentlyActiveTimingParameters positive response,time=10"}},
    {44,{"c304","setTimingParametersToGivenValues positive response"}},
    {45,{"7f8312","sub-functionNotSupported"}},
    {46,{"7f8313","incorrectMessageLengthOrInvalidFormat"}},
    {47,{"7f8322","conditionsNotCorrect"}},
    {48,{"7f8331","requestOutOfRange"}},
    //84
    {49,{"c4ffff","SecuredDataTransmission positive response,data=ffff"}},
    {50,{"7f8413","incorrectMessageLengthOrInvalidFormat"}},
    //85
    {51,{"c501","ControlDTCSetting on  positive response"}},
    {52,{"c502","ControlDTCSetting off positive response"}},
    {53,{"7f8512","sub-functionNotSupported"}},
    {54,{"7f8513","incorrectMessageLengthOrInvalidFormat"}},
    {55,{"7f8522","conditionsNotCorrect"}},
    {56,{"7f8531","requestOutOfRange"}},
    //86
    {57,{"c601000801190101","ResponseOnEvent positive response,numberOfIdentifiedEvents=0,eventWindowTime=80s,eventTypeRecord=testFailed,[ReadDTCInformation,reportNumberOfDTCByStatusMask,testFailed]"}},
    {58,{"c6010008","startResponseOnEvent positive response,numberOfIdentifiedEvents=0,eventWindowTime=80s"}},
    {59,{"c60401010801190101","reportActivatedEvents positive response,numberOfIdentifiedEvents=1"}},
    {60,{"c601000201190101","ResponseOnEvent positive response,numberOfIdentifiedEvents=0,eventWindowTime=infinite,eventTypeRecord=testFailed,[ReadDTCInformation,reportNumberOfDTCByStatusMask,testFailed]"}},
    {61,{"c6010002","startResponseOnEvent positive response,numberOfIdentifiedEvents=0,eventWindowTime=infinite"}},
    {62,{"7f8612","sub-functionNotSupported"}},
    {63,{"7f8613","incorrectMessageLengthOrInvalidFormat"}},
    {64,{"7f8622","conditionsNotCorrect"}},
    {65,{"7f8631","requestOutOfRange"}},
    //87
    {66,{"c701","verifyModeTransitionWithFixedParameter  positive response"}},
    {67,{"c702","verifyModeTransitionWithSpecificParameter positive response"}},
    {68,{"7f8712","sub-functionNotSupported"}},
    {69,{"7f8713","incorrectMessageLengthOrInvalidFormat"}},
    {70,{"7f8722","conditionsNotCorrect"}},
    {71,{"7f8724","requestSequenceError"}},
    {72,{"7f8731","requestOutOfRange"}},
    {73,{"c703","transitionMode  positive response"}},
    //22
    {74,{"62f19057304c3030303034334d42353431333236","ReadDataByIdentifier  positive response,VIN=W0L000043MB541326"}},
    {75,{"7f2213","incorrectMessageLengthOrInvalidFormat"}},
    {76,{"7f2214","responseTooLong"}},
    {77,{"7f2222","conditionsNotCorrect"}},
    {78,{"7f2231","requestOutOfRange"}},
    {79,{"7f2233","securityAccessDenied"}},
    //23
    {80,{"63eedd","ReadMemoryByAddress(32bit)  positive response,data=eedd"}},
    {81,{"6300018c","ReadMemoryByAddress(24bit)  positive response,data=00018c"}},
    {82,{"63432a072a55","ReadMemoryByAddress(16bit)  positive response,data=432a072a55"}},
    {83,{"7f2313","incorrectMessageLengthOrInvalidFormat"}},
    {84,{"7f2322","conditionsNotCorrect"}},
    {85,{"7f2331","requestOutOfRange"}},
    {86,{"7f2333","securityAccessDenied"}},
    //24
    {87,{"64f1906f62","ReadScalingDataByIdentifier f190 positive response"}},
    {88,{"640105019500e04b001ea130","ReadScalingDataByIdentifier 0105 positive response"}},
    {89,{"7f2413","incorrectMessageLengthOrInvalidFormat"}},
    {90,{"7f2422","conditionsNotCorrect"}},
    {91,{"7f2431","requestOutOfRange"}},
    {92,{"7f2433","securityAccessDenied"}},
    //2a
    {93,{"6a","ReadDataByPeriodicIdentifier positive response"}},
    {94,{"e3a666075000","ReadScalingDataByIdentifier e3 positive response"}},
    {95,{"248c201a634a","ReadScalingDataByIdentifier 24 positive response"}},
    {96,{"7f2a13","incorrectMessageLengthOrInvalidFormat"}},
    {97,{"7f2a22","conditionsNotCorrect"}},
    {98,{"7f2a31","requestOutOfRange"}},
    {99,{"7f2a33","securityAccessDenied"}},
    //2c
    {100,{"6c01f301","DynamicallyDefineDataIdentifier f301 positive response"}},
    {101,{"6c01f302","DynamicallyDefineDataIdentifier f302 positive response"}},
    {102,{"6c02f302","DynamicallyDefineDataIdentifier f302 positive response"}},
    {103,{"6c03f303","DynamicallyDefineDataIdentifier clear f303 positive response"}},
    {104,{"7f2c12","sub-functionNotSupported"}},
    {105,{"7f2c13","incorrectMessageLengthOrInvalidFormat"}},
    {106,{"7f2c22","conditionsNotCorrect"}},
    {107,{"7f2c31","requestOutOfRange"}},
    {108,{"7f2c33","securityAccessDenied"}},
    //2e
    {109,{"6ef190","DynamicallyDefineDataIdentifier f301 positive response"}},
    {110,{"7f2e13","incorrectMessageLengthOrInvalidFormat"}},
    {111,{"7f2e22","conditionsNotCorrect"}},
    {112,{"7f2e31","requestOutOfRange"}},
    {113,{"7f2e33","securityAccessDenied"}},
    {114,{"7f2e72","generalProgrammingFailure"}},
    //3d
    {115,{"7d12204802","WriteMemoryByAddress positive response"}},
    {116,{"7f3d13","incorrectMessageLengthOrInvalidFormat"}},
    {117,{"7f3d22","conditionsNotCorrect"}},
    {118,{"7f3d31","requestOutOfRange"}},
    {119,{"7f3d33","securityAccessDenied"}},
    {120,{"7f3d72","generalProgrammingFailure"}},
    //14
    {121,{"54","ClearDiagnosticInformation positive response"}},
    {122,{"7f1413","incorrectMessageLengthOrInvalidFormat"}},
    {123,{"7f1422","conditionsNotCorrect"}},
    {124,{"7f1431","requestOutOfRange"}},
    {125,{"7f1472","generalProgrammingFailure"}},
    //2f
    {126,{"6f9b00030c","InputOutputControlByIdentifier 0x9b00 positive response"}},
    {127,{"6f0155030702ee1259","InputOutputControlByIdentifier 0x0155,controlEnableMask=0x80(control parameter#1 only) positive response"}},
    {128,{"7f2f13","incorrectMessageLengthOrInvalidFormat"}},
    {129,{"7f2f22","conditionsNotCorrect"}},
    {130,{"7f2f31","requestOutOfRange"}},
    {131,{"7f2f33","securityAccessDenied"}},
    //31
    {132,{"7101020132","startRoutine 0x0201 positive response"}},
    {133,{"7102020130","stopRoutine 0x0201 positive response"}},
    {134,{"71030201303336398f","requestRoutineResults 0x0201 positive response,result=0x303336398f"}},
    {135,{"7101020232338f","startRoutine 0x0202 with routineControlOption=0x0601 positive response"}},
    {136,{"7f3112","sub-functionNotSupported"}},
    {137,{"7f3113","incorrectMessageLengthOrInvalidFormat"}},
    {138,{"7f3122","conditionsNotCorrect"}},
    {139,{"7f3124","requestSequenceError"}},
    {140,{"7f3131","requestOutOfRange"}},
    {141,{"7f3133","securityAccessDenied"}},
    {142,{"7f3172","GeneralProgrammingFailure"}},
    //34
    {143,{"74200081","RequestDownload positive response,maxNumberOfBlockLength=0x0081"}},
    {144,{"7f3413","incorrectMessageLengthOrInvalidFormat"}},
    {145,{"7f3422","conditionsNotCorrect"}},
    {146,{"7f3431","requestOutOfRange"}},
    {147,{"7f3433","securityAccessDenied"}},
    {148,{"7f3470","uploadDownloadNotAccepted"}},
    //35
    {149,{"75200081","RequestUpload positive response,maxNumberOfBlockLength=0x0081"}},
    {150,{"7f3513","incorrectMessageLengthOrInvalidFormat"}},
    {151,{"7f3522","conditionsNotCorrect"}},
    {152,{"7f3531","requestOutOfRange"}},
    {153,{"7f3533","securityAccessDenied"}},
    {154,{"7f3570","uploadDownloadNotAccepted"}},
    //36
    {155,{"7601","TransferData download positive response"}},
    {156,{"7601ffffff","TransferData upload  positive response,data=0xffffff"}},
    {157,{"7f3613","incorrectMessageLengthOrInvalidFormat"}},
    {158,{"7f3624","requestSequenceError"}},
    {159,{"7f3631","requestOutOfRange"}},
    {160,{"7f3671","transferDataSuspended"}},
    {161,{"7f3672","GeneralProgrammingFailure"}},
    {162,{"7f3673","wrongBlockSequenceCounter"}},
    {163,{"7f3692","voltageTooHigh"}},
    {164,{"7f3693","voltageTooLow"}},
    //37
    {165,{"77","RequestTransferExit positive response"}},
    {166,{"7f3713","incorrectMessageLengthOrInvalidFormat"}},
    {167,{"7f3724","requestSequenceError"}},
    {168,{"7f3731","requestOutOfRange"}},
    {169,{"7f3772","GeneralProgrammingFailure"}},
    //38
    {170,{"780102c35011","RequestFileTransfer positive response"}},
    {171,{"7f3813","incorrectMessageLengthOrInvalidFormat"}},
    {172,{"7f3822","conditionsNotCorrect"}},
    {173,{"7f3831","requestOutOfRange"}},
    {174,{"7f3833","securityAccessDenied"}},
    {175,{"7f3870","uploadDownloadNotAccepted"}},
};

const QMultiMap<QString,QPair<QString,QString>> ResponseMappingModel::m_mapping
{
    {"1001",m_responseList.value(0)},
    {"1001",m_responseList.value(4)},
    {"1001",m_responseList.value(5)},
    {"1001",m_responseList.value(6)},

    {"1002",m_responseList.value(1)},
    {"1002",m_responseList.value(4)},
    {"1002",m_responseList.value(5)},
    {"1002",m_responseList.value(6)},

    {"1003",m_responseList.value(2)},
    {"1003",m_responseList.value(4)},
    {"1003",m_responseList.value(5)},
    {"1003",m_responseList.value(6)},


    {"1004",m_responseList.value(3)},
    {"1004",m_responseList.value(4)},
    {"1004",m_responseList.value(5)},
    {"1004",m_responseList.value(6)},

    //11
    {"1101",m_responseList.value(7)},
    {"1101",m_responseList.value(12)},
    {"1101",m_responseList.value(13)},
    {"1101",m_responseList.value(14)},
    {"1101",m_responseList.value(15)},

    {"1102",m_responseList.value(8)},
    {"1102",m_responseList.value(12)},
    {"1102",m_responseList.value(13)},
    {"1102",m_responseList.value(14)},
    {"1102",m_responseList.value(15)},

    {"1103",m_responseList.value(9)},
    {"1103",m_responseList.value(12)},
    {"1103",m_responseList.value(13)},
    {"1103",m_responseList.value(14)},
    {"1103",m_responseList.value(15)},

    {"1104",m_responseList.value(10)},
    {"1104",m_responseList.value(12)},
    {"1104",m_responseList.value(13)},
    {"1104",m_responseList.value(14)},
    {"1104",m_responseList.value(15)},

    {"1105",m_responseList.value(11)},
    {"1105",m_responseList.value(12)},
    {"1105",m_responseList.value(13)},
    {"1105",m_responseList.value(14)},
    {"1105",m_responseList.value(15)},

    //27
    {"2701",m_responseList.value(16)},
    {"2701",m_responseList.value(20)},
    {"2701",m_responseList.value(21)},
    {"2701",m_responseList.value(22)},
    {"2701",m_responseList.value(23)},
    {"2701",m_responseList.value(24)},
    {"2701",m_responseList.value(25)},
    {"2701",m_responseList.value(26)},
    {"2701",m_responseList.value(27)},

    {"2702",m_responseList.value(17)},
    {"2702",m_responseList.value(20)},
    {"2702",m_responseList.value(21)},
    {"2702",m_responseList.value(22)},
    {"2702",m_responseList.value(23)},
    {"2702",m_responseList.value(24)},
    {"2702",m_responseList.value(25)},
    {"2702",m_responseList.value(26)},
    {"2702",m_responseList.value(27)},

    {"2703",m_responseList.value(18)},
    {"2703",m_responseList.value(20)},
    {"2703",m_responseList.value(21)},
    {"2703",m_responseList.value(22)},
    {"2703",m_responseList.value(23)},
    {"2703",m_responseList.value(24)},
    {"2703",m_responseList.value(25)},
    {"2703",m_responseList.value(26)},
    {"2703",m_responseList.value(27)},

    {"2704",m_responseList.value(19)},
    {"2704",m_responseList.value(20)},
    {"2704",m_responseList.value(21)},
    {"2704",m_responseList.value(22)},
    {"2704",m_responseList.value(23)},
    {"2704",m_responseList.value(24)},
    {"2704",m_responseList.value(25)},
    {"2704",m_responseList.value(26)},
    {"2704",m_responseList.value(27)},

    //28
    {"280001",m_responseList.value(28)},
    {"280001",m_responseList.value(34)},
    {"280001",m_responseList.value(35)},
    {"280001",m_responseList.value(36)},
    {"280001",m_responseList.value(37)},

    {"280101",m_responseList.value(29)},
    {"280101",m_responseList.value(34)},
    {"280101",m_responseList.value(35)},
    {"280101",m_responseList.value(36)},
    {"280101",m_responseList.value(37)},

    {"280201",m_responseList.value(30)},
    {"280201",m_responseList.value(34)},
    {"280201",m_responseList.value(35)},
    {"280201",m_responseList.value(36)},
    {"280201",m_responseList.value(37)},

    {"280301",m_responseList.value(31)},
    {"280301",m_responseList.value(34)},
    {"280301",m_responseList.value(35)},
    {"280301",m_responseList.value(36)},
    {"280301",m_responseList.value(37)},

    {"280401",m_responseList.value(32)},
    {"280401",m_responseList.value(34)},
    {"280401",m_responseList.value(35)},
    {"280401",m_responseList.value(36)},
    {"280401",m_responseList.value(37)},

    {"280501",m_responseList.value(33)},
    {"280501",m_responseList.value(34)},
    {"280501",m_responseList.value(35)},
    {"280501",m_responseList.value(36)},
    {"280501",m_responseList.value(37)},

    {"280002",m_responseList.value(28)},
    {"280002",m_responseList.value(34)},
    {"280002",m_responseList.value(35)},
    {"280002",m_responseList.value(36)},
    {"280002",m_responseList.value(37)},

    {"280102",m_responseList.value(29)},
    {"280102",m_responseList.value(34)},
    {"280102",m_responseList.value(35)},
    {"280102",m_responseList.value(36)},
    {"280102",m_responseList.value(37)},

    {"280202",m_responseList.value(30)},
    {"280202",m_responseList.value(34)},
    {"280202",m_responseList.value(35)},
    {"280202",m_responseList.value(36)},
    {"280202",m_responseList.value(37)},

    {"280302",m_responseList.value(31)},
    {"280302",m_responseList.value(34)},
    {"280302",m_responseList.value(35)},
    {"280302",m_responseList.value(36)},
    {"280302",m_responseList.value(37)},

    {"280402",m_responseList.value(32)},
    {"280402",m_responseList.value(34)},
    {"280402",m_responseList.value(35)},
    {"280402",m_responseList.value(36)},
    {"280402",m_responseList.value(37)},

    {"280502",m_responseList.value(33)},
    {"280502",m_responseList.value(34)},
    {"280502",m_responseList.value(35)},
    {"280502",m_responseList.value(36)},
    {"280502",m_responseList.value(37)},

    {"280003",m_responseList.value(28)},
    {"280003",m_responseList.value(34)},
    {"280003",m_responseList.value(35)},
    {"280003",m_responseList.value(36)},
    {"280003",m_responseList.value(37)},

    {"280103",m_responseList.value(29)},
    {"280103",m_responseList.value(34)},
    {"280103",m_responseList.value(35)},
    {"280103",m_responseList.value(36)},
    {"280103",m_responseList.value(37)},

    {"280203",m_responseList.value(30)},
    {"280203",m_responseList.value(34)},
    {"280203",m_responseList.value(35)},
    {"280203",m_responseList.value(36)},
    {"280203",m_responseList.value(37)},

    {"280303",m_responseList.value(31)},
    {"280303",m_responseList.value(34)},
    {"280303",m_responseList.value(35)},
    {"280303",m_responseList.value(36)},
    {"280303",m_responseList.value(37)},

    {"280403",m_responseList.value(32)},
    {"280403",m_responseList.value(34)},
    {"280403",m_responseList.value(35)},
    {"280403",m_responseList.value(36)},
    {"280403",m_responseList.value(37)},

    {"280503",m_responseList.value(33)},
    {"280503",m_responseList.value(34)},
    {"280503",m_responseList.value(35)},
    {"280503",m_responseList.value(36)},
    {"280503",m_responseList.value(37)},

    //3e
    {"3e00",m_responseList.value(38)},
    {"3e00",m_responseList.value(39)},
    {"3e00",m_responseList.value(40)},
    {"3e80",m_responseList.value(39)},
    {"3e80",m_responseList.value(40)},

    //83
    {"8301",m_responseList.value(41)},
    {"8301",m_responseList.value(45)},
    {"8301",m_responseList.value(46)},
    {"8301",m_responseList.value(47)},
    {"8301",m_responseList.value(48)},

    {"8302",m_responseList.value(42)},
    {"8302",m_responseList.value(45)},
    {"8302",m_responseList.value(46)},
    {"8302",m_responseList.value(47)},
    {"8302",m_responseList.value(48)},

    {"8303",m_responseList.value(43)},
    {"8303",m_responseList.value(45)},
    {"8303",m_responseList.value(46)},
    {"8303",m_responseList.value(47)},
    {"8303",m_responseList.value(48)},

    {"83040a",m_responseList.value(44)},
    {"83040a",m_responseList.value(45)},
    {"83040a",m_responseList.value(46)},
    {"83040a",m_responseList.value(47)},
    {"83040a",m_responseList.value(48)},
    //84
    {"840000",m_responseList.value(49)},
    {"840000",m_responseList.value(50)},
    //85
    {"8501",m_responseList.value(51)},
    {"8501",m_responseList.value(53)},
    {"8501",m_responseList.value(54)},
    {"8501",m_responseList.value(55)},
    {"8501",m_responseList.value(56)},

    {"8502",m_responseList.value(52)},
    {"8502",m_responseList.value(53)},
    {"8502",m_responseList.value(54)},
    {"8502",m_responseList.value(55)},
    {"8502",m_responseList.value(56)},
    //86
    {"86010801190101",m_responseList.value(57)},
    {"86010801190101",m_responseList.value(62)},
    {"86010801190101",m_responseList.value(63)},
    {"86010801190101",m_responseList.value(64)},
    {"86010801190101",m_responseList.value(65)},

    {"860508",m_responseList.value(58)},
    {"860508",m_responseList.value(62)},
    {"860508",m_responseList.value(63)},
    {"860508",m_responseList.value(64)},
    {"860508",m_responseList.value(65)},

    {"860408",m_responseList.value(59)},
    {"860408",m_responseList.value(62)},
    {"860408",m_responseList.value(63)},
    {"860408",m_responseList.value(64)},
    {"860408",m_responseList.value(65)},

    {"86010201190101",m_responseList.value(60)},
    {"86010201190101",m_responseList.value(62)},
    {"86010201190101",m_responseList.value(63)},
    {"86010201190101",m_responseList.value(64)},
    {"86010201190101",m_responseList.value(65)},

    {"860502",m_responseList.value(61)},
    {"860502",m_responseList.value(62)},
    {"860502",m_responseList.value(63)},
    {"860502",m_responseList.value(64)},
    {"860502",m_responseList.value(65)},
    //87
    {"870105",m_responseList.value(66)},
    {"870105",m_responseList.value(68)},
    {"870105",m_responseList.value(69)},
    {"870105",m_responseList.value(70)},
    {"870105",m_responseList.value(71)},
    {"870105",m_responseList.value(72)},

    {"87020249F0",m_responseList.value(67)},
    {"87020249F0",m_responseList.value(68)},
    {"87020249F0",m_responseList.value(69)},
    {"87020249F0",m_responseList.value(70)},
    {"87020249F0",m_responseList.value(71)},
    {"87020249F0",m_responseList.value(72)},

    {"8703",m_responseList.value(73)},
    {"8703",m_responseList.value(68)},
    {"8703",m_responseList.value(69)},
    {"8703",m_responseList.value(70)},
    {"8703",m_responseList.value(71)},
    {"8703",m_responseList.value(72)},

    {"8783",m_responseList.value(73)},
    {"8783",m_responseList.value(68)},
    {"8783",m_responseList.value(69)},
    {"8783",m_responseList.value(70)},
    {"8783",m_responseList.value(71)},
    {"8783",m_responseList.value(72)},
    //22
    {"22f190",m_responseList.value(74)},
    {"22f190",m_responseList.value(75)},
    {"22f190",m_responseList.value(76)},
    {"22f190",m_responseList.value(77)},
    {"22f190",m_responseList.value(78)},
    {"22f190",m_responseList.value(79)},
    //23
    {"2324204813920002",m_responseList.value(80)},
    {"2324204813920002",m_responseList.value(83)},
    {"2324204813920002",m_responseList.value(84)},
    {"2324204813920002",m_responseList.value(85)},
    {"2324204813920002",m_responseList.value(86)},

    {"23232048130003",m_responseList.value(81)},
    {"23232048130003",m_responseList.value(83)},
    {"23232048130003",m_responseList.value(84)},
    {"23232048130003",m_responseList.value(85)},
    {"23232048130003",m_responseList.value(86)},

    {"2312481305",m_responseList.value(82)},
    {"2312481305",m_responseList.value(83)},
    {"2312481305",m_responseList.value(84)},
    {"2312481305",m_responseList.value(85)},
    {"2312481305",m_responseList.value(86)},

    //24
    {"24f190",m_responseList.value(87)},
    {"24f190",m_responseList.value(89)},
    {"24f190",m_responseList.value(90)},
    {"24f190",m_responseList.value(91)},
    {"24f190",m_responseList.value(92)},

    {"240105",m_responseList.value(88)},
    {"240105",m_responseList.value(89)},
    {"240105",m_responseList.value(90)},
    {"240105",m_responseList.value(91)},
    {"240105",m_responseList.value(92)},
    //2a
    {"2a02e324",m_responseList.value(93)},
    {"2a02e324",m_responseList.value(94)},
    {"2a02e324",m_responseList.value(95)},
    {"2a02e324",m_responseList.value(96)},
    {"2a02e324",m_responseList.value(97)},
    {"2a02e324",m_responseList.value(98)},
    {"2a02e324",m_responseList.value(99)},

    {"2a04e3",m_responseList.value(93)},
    {"2a04e3",m_responseList.value(96)},
    {"2a04e3",m_responseList.value(97)},
    {"2a04e3",m_responseList.value(98)},
    {"2a04e3",m_responseList.value(99)},

    //2c
    {"2c01f30112340102567801019abc0104",m_responseList.value(100)},
    {"2c01f30112340102567801019abc0104",m_responseList.value(104)},
    {"2c01f30112340102567801019abc0104",m_responseList.value(105)},
    {"2c01f30112340102567801019abc0104",m_responseList.value(106)},
    {"2c01f30112340102567801019abc0104",m_responseList.value(107)},
    {"2c01f30112340102567801019abc0104",m_responseList.value(108)},

    {"2c01f302010a0201010a0402010a0b01050b0201",m_responseList.value(101)},
    {"2c01f302010a0201010a0402010a0b01050b0201",m_responseList.value(104)},
    {"2c01f302010a0201010a0402010a0b01050b0201",m_responseList.value(105)},
    {"2c01f302010a0201010a0402010a0b01050b0201",m_responseList.value(106)},
    {"2c01f302010a0201010a0402010a0b01050b0201",m_responseList.value(107)},
    {"2c01f302010a0201010a0402010a0b01050b0201",m_responseList.value(108)},

    {"2c02f3021421091969012109196b021310199501",m_responseList.value(102)},
    {"2c02f3021421091969012109196b021310199501",m_responseList.value(104)},
    {"2c02f3021421091969012109196b021310199501",m_responseList.value(105)},
    {"2c02f3021421091969012109196b021310199501",m_responseList.value(106)},
    {"2c02f3021421091969012109196b021310199501",m_responseList.value(107)},
    {"2c02f3021421091969012109196b021310199501",m_responseList.value(108)},

    {"2c03f303",m_responseList.value(103)},
    {"2c03f303",m_responseList.value(104)},
    {"2c03f303",m_responseList.value(105)},
    {"2c03f303",m_responseList.value(106)},
    {"2c03f303",m_responseList.value(107)},
    {"2c03f303",m_responseList.value(108)},
    //2e
    {"2ef19057304c3030303034334d42353431333236",m_responseList.value(109)},
    {"2ef19057304c3030303034334d42353431333236",m_responseList.value(110)},
    {"2ef19057304c3030303034334d42353431333236",m_responseList.value(111)},
    {"2ef19057304c3030303034334d42353431333236",m_responseList.value(112)},
    {"2ef19057304c3030303034334d42353431333236",m_responseList.value(113)},
    {"2ef19057304c3030303034334d42353431333236",m_responseList.value(114)},
    //3d
    {"3d12204802008c",m_responseList.value(115)},
    {"3d12204802008c",m_responseList.value(116)},
    {"3d12204802008c",m_responseList.value(117)},
    {"3d12204802008c",m_responseList.value(118)},
    {"3d12204802008c",m_responseList.value(119)},
    {"3d12204802008c",m_responseList.value(120)},
    //14
    {"14ffff33",m_responseList.value(121)},
    {"14ffff33",m_responseList.value(122)},
    {"14ffff33",m_responseList.value(123)},
    {"14ffff33",m_responseList.value(124)},
    {"14ffff33",m_responseList.value(125)},
    //2f
    {"2f9b00033c",m_responseList.value(126)},
    {"2f9b00033c",m_responseList.value(128)},
    {"2f9b00033c",m_responseList.value(129)},
    {"2f9b00033c",m_responseList.value(130)},
    {"2f9b00033c",m_responseList.value(131)},

    {"2f01550307ffffffff80",m_responseList.value(127)},
    {"2f01550307ffffffff80",m_responseList.value(128)},
    {"2f01550307ffffffff80",m_responseList.value(129)},
    {"2f01550307ffffffff80",m_responseList.value(130)},
    {"2f01550307ffffffff80",m_responseList.value(131)},
    //31
    {"31010201",m_responseList.value(132)},
    {"31010201",m_responseList.value(136)},
    {"31010201",m_responseList.value(137)},
    {"31010201",m_responseList.value(138)},
    {"31010201",m_responseList.value(139)},
    {"31010201",m_responseList.value(140)},
    {"31010201",m_responseList.value(141)},
    {"31010201",m_responseList.value(142)},

    {"31020201",m_responseList.value(133)},
    {"31020201",m_responseList.value(136)},
    {"31020201",m_responseList.value(137)},
    {"31020201",m_responseList.value(138)},
    {"31020201",m_responseList.value(139)},
    {"31020201",m_responseList.value(140)},
    {"31020201",m_responseList.value(141)},
    {"31020201",m_responseList.value(142)},

    {"31030201",m_responseList.value(134)},
    {"31030201",m_responseList.value(136)},
    {"31030201",m_responseList.value(137)},
    {"31030201",m_responseList.value(138)},
    {"31030201",m_responseList.value(139)},
    {"31030201",m_responseList.value(140)},
    {"31030201",m_responseList.value(141)},
    {"31030201",m_responseList.value(142)},

    {"310102020601",m_responseList.value(135)},
    {"310102020601",m_responseList.value(136)},
    {"310102020601",m_responseList.value(137)},
    {"310102020601",m_responseList.value(138)},
    {"310102020601",m_responseList.value(139)},
    {"310102020601",m_responseList.value(140)},
    {"310102020601",m_responseList.value(141)},
    {"310102020601",m_responseList.value(142)},
    //34
    {"34113360200000ffff",m_responseList.value(143)},
    {"34113360200000ffff",m_responseList.value(144)},
    {"34113360200000ffff",m_responseList.value(145)},
    {"34113360200000ffff",m_responseList.value(146)},
    {"34113360200000ffff",m_responseList.value(147)},
    {"34113360200000ffff",m_responseList.value(148)},
    //35
    {"3511332010000001ff",m_responseList.value(149)},
    {"3511332010000001ff",m_responseList.value(150)},
    {"3511332010000001ff",m_responseList.value(151)},
    {"3511332010000001ff",m_responseList.value(152)},
    {"3511332010000001ff",m_responseList.value(153)},
    {"3511332010000001ff",m_responseList.value(154)},
    //36
    {"3601ffffff",m_responseList.value(155)},
    {"3601ffffff",m_responseList.value(157)},
    {"3601ffffff",m_responseList.value(158)},
    {"3601ffffff",m_responseList.value(159)},
    {"3601ffffff",m_responseList.value(160)},
    {"3601ffffff",m_responseList.value(161)},
    {"3601ffffff",m_responseList.value(162)},
    {"3601ffffff",m_responseList.value(163)},
    {"3601ffffff",m_responseList.value(164)},

    {"3601",m_responseList.value(156)},
    {"3601",m_responseList.value(157)},
    {"3601",m_responseList.value(158)},
    {"3601",m_responseList.value(159)},
    {"3601",m_responseList.value(160)},
    {"3601",m_responseList.value(161)},
    {"3601",m_responseList.value(162)},
    {"3601",m_responseList.value(163)},
    {"3601",m_responseList.value(164)},
    //37
    {"37",m_responseList.value(165)},
    {"37",m_responseList.value(166)},
    {"37",m_responseList.value(167)},
    {"37",m_responseList.value(168)},
    {"37",m_responseList.value(169)},
    //38
    {"3801001e443a5c6d6170646174615c6575726f70655c6765726d616e79312e79787a1102c3507530",m_responseList.value(170)},
    {"3801001e443a5c6d6170646174615c6575726f70655c6765726d616e79312e79787a1102c3507530",m_responseList.value(171)},
    {"3801001e443a5c6d6170646174615c6575726f70655c6765726d616e79312e79787a1102c3507530",m_responseList.value(172)},
    {"3801001e443a5c6d6170646174615c6575726f70655c6765726d616e79312e79787a1102c3507530",m_responseList.value(173)},
    {"3801001e443a5c6d6170646174615c6575726f70655c6765726d616e79312e79787a1102c3507530",m_responseList.value(174)},
    {"3801001e443a5c6d6170646174615c6575726f70655c6765726d616e79312e79787a1102c3507530",m_responseList.value(175)},

};

ResponseMappingModel::ResponseMappingModel(QObject *parent):
    QAbstractTableModel{parent}
{
}

int ResponseMappingModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_mappingResultList.count();
}

int ResponseMappingModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return m_columnCount;
}

QVariant ResponseMappingModel::data(const QModelIndex &index, int role) const
{
    if(!index.isValid())
    {
        return QVariant{};
    }
    auto row{index.row()};
    auto column{index.column()};
    if(role==Qt::DisplayRole)
    {
        auto tmp{m_mappingResultList.cbegin()+row};
        if(column==(int)TableColumn::Value)
        {
            return tmp->first;
        }
        else
        {
            return tmp->second;
        }
    }
    return QVariant{};
}

QVariant ResponseMappingModel::headerData(int section, Qt::Orientation orientation, int role) const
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

bool ResponseMappingModel::removeRows(int position, int rows, const QModelIndex &index)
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

Qt::ItemFlags ResponseMappingModel::flags(const QModelIndex &index) const
{
    if(!index.isValid())
    {
        return Qt::ItemIsEnabled;
    }
    return QAbstractTableModel::flags(index)&(~Qt::ItemIsEditable);
}

bool ResponseMappingModel::appendRow(const QPair<QString, QString> &newPair)
{
//    emit AppSingleton<BsCore>::instance().sigSysVarUpdated();
//    beginInsertRows(QModelIndex{},m_sysVarList->length(),m_sysVarList->length());
//    m_sysVarList->append(variable);
//    updateFilteredList();
//    endInsertRows();
//    updataPythonSrc();
//    return insertRows(m_sysVarList->length(),1,QModelIndex{});
    //m_mapping.insert(newPair.first,newPair.second);
    return true;
}

QPair<QString, QString> ResponseMappingModel::getData(const QModelIndex &index)
{
    auto dataIterator(m_mappingResultList.cbegin()+index.row());
    return qMakePair<QString,QString>(dataIterator->first,dataIterator->second);
}

void ResponseMappingModel::setRequestDataItem(const QTableWidgetItem * requestDataItem)
{
    m_requestDataItem=requestDataItem;
    beginResetModel();
    m_mappingResultList=m_mapping.values(m_requestDataItem->text());
    endResetModel();
    sabug<<"m_requestDataItem->text():"<<m_requestDataItem->text();
}

//void ResponseMappingModel::initMapping()
//{
//    m_mapping.insert("1001",m_responseList.value(0));
//    m_mapping.insert("1001",m_responseList.value(4));
//    m_mapping.insert("1001",m_responseList.value(5));
//    m_mapping.insert("1001",m_responseList.value(6));

//    m_mapping.insert("1002",m_responseList.value(1));
//    m_mapping.insert("1002",m_responseList.value(4));
//    m_mapping.insert("1002",m_responseList.value(5));
//    m_mapping.insert("1002",m_responseList.value(6));

//    m_mapping.insert("1003",m_responseList.value(2));
//    m_mapping.insert("1003",m_responseList.value(4));
//    m_mapping.insert("1003",m_responseList.value(5));
//    m_mapping.insert("1003",m_responseList.value(6));
//}

