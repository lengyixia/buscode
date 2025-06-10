#include "Ecu.h"
#include <iostream>
#include <vector>
#include <cctype>
#include <sstream>
#include <iomanip>
#include <string>

using namespace  std;
std::map<std::string,std::string> Ecu::m_mapping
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
const std::map<int,std::pair<std::string,std::string>> Ecu::m_responseList
{
    //10
    {0,{"5001","defaultSession positive response."}},
    {1,{"5002009600c8","ProgrammingSession positive response.P2Server_max=150ms,P2*Server_max=2000ms"}},
    {2,{"5003009600c8","extendedDiagnosticSession positive response.(150ms,2000ms)"}},
    {3,{"5004","safetySystemDiagnosticSession positive response."}},
    {4,{"7f0112","sub-functionNotSupported"}},
    {5,{"7f0113","incorrectMessageLengthOrInvalidFormat"}},
    {6,{"7f0122","conditionsNotCorrect"}},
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
    {57,{"C601000801190101","ResponseOnEvent positive response,numberOfIdentifiedEvents=0,eventWindowTime=80s,eventTypeRecord=testFailed,[ReadDTCInformation,reportNumberOfDTCByStatusMask,testFailed]"}},
    {58,{"C6010008","startResponseOnEvent positive response,numberOfIdentifiedEvents=0,eventWindowTime=80s"}},
    {59,{"C60401010801190101","reportActivatedEvents positive response,numberOfIdentifiedEvents=1"}},
    {60,{"C601000201190101","ResponseOnEvent positive response,numberOfIdentifiedEvents=0,eventWindowTime=infinite,eventTypeRecord=testFailed,[ReadDTCInformation,reportNumberOfDTCByStatusMask,testFailed]"}},
    {61,{"C6010002","startResponseOnEvent positive response,numberOfIdentifiedEvents=0,eventWindowTime=infinite"}},
    {62,{"7f8612","sub-functionNotSupported"}},
    {63,{"7f8613","incorrectMessageLengthOrInvalidFormat"}},
    {64,{"7f8622","conditionsNotCorrect"}},
    {65,{"7f8631","requestOutOfRange"}},
    //87
    {66,{"C701","verifyModeTransitionWithFixedParameter  positive response"}},
    {67,{"C702","verifyModeTransitionWithSpecificParameter positive response"}},
    {68,{"7f8712","sub-functionNotSupported"}},
    {69,{"7f8713","incorrectMessageLengthOrInvalidFormat"}},
    {70,{"7f8722","conditionsNotCorrect"}},
    {71,{"7f8724","requestSequenceError"}},
    {72,{"7f8731","requestOutOfRange"}},
    {73,{"C703","transitionMode  positive response"}},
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
};

const std::multimap<std::string,std::pair<std::string,std::string>> Ecu::m_responseMapping
{
    {"1001",m_responseList.at(0)},
    {"1001",m_responseList.at(4)},
    {"1001",m_responseList.at(5)},
    {"1001",m_responseList.at(6)},

    {"1002",m_responseList.at(1)},
    {"1002",m_responseList.at(4)},
    {"1002",m_responseList.at(5)},
    {"1002",m_responseList.at(6)},

    {"1003",m_responseList.at(2)},
    {"1003",m_responseList.at(4)},
    {"1003",m_responseList.at(5)},
    {"1003",m_responseList.at(6)},
    //11
    {"1101",m_responseList.at(7)},
    {"1101",m_responseList.at(12)},
    {"1101",m_responseList.at(13)},
    {"1101",m_responseList.at(14)},
    {"1101",m_responseList.at(15)},

    {"1102",m_responseList.at(8)},
    {"1102",m_responseList.at(12)},
    {"1102",m_responseList.at(13)},
    {"1102",m_responseList.at(14)},
    {"1102",m_responseList.at(15)},

    {"1103",m_responseList.at(9)},
    {"1103",m_responseList.at(12)},
    {"1103",m_responseList.at(13)},
    {"1103",m_responseList.at(14)},
    {"1103",m_responseList.at(15)},

    {"1104",m_responseList.at(10)},
    {"1104",m_responseList.at(12)},
    {"1104",m_responseList.at(13)},
    {"1104",m_responseList.at(14)},
    {"1104",m_responseList.at(15)},

    {"1105",m_responseList.at(11)},
    {"1105",m_responseList.at(12)},
    {"1105",m_responseList.at(13)},
    {"1105",m_responseList.at(14)},
    {"1105",m_responseList.at(15)},

    //27
    {"2701",m_responseList.at(16)},
    {"2701",m_responseList.at(20)},
    {"2701",m_responseList.at(21)},
    {"2701",m_responseList.at(22)},
    {"2701",m_responseList.at(23)},
    {"2701",m_responseList.at(24)},
    {"2701",m_responseList.at(25)},
    {"2701",m_responseList.at(26)},
    {"2701",m_responseList.at(27)},

    {"2702",m_responseList.at(17)},
    {"2702",m_responseList.at(20)},
    {"2702",m_responseList.at(21)},
    {"2702",m_responseList.at(22)},
    {"2702",m_responseList.at(23)},
    {"2702",m_responseList.at(24)},
    {"2702",m_responseList.at(25)},
    {"2702",m_responseList.at(26)},
    {"2702",m_responseList.at(27)},

    {"2703",m_responseList.at(18)},
    {"2703",m_responseList.at(20)},
    {"2703",m_responseList.at(21)},
    {"2703",m_responseList.at(22)},
    {"2703",m_responseList.at(23)},
    {"2703",m_responseList.at(24)},
    {"2703",m_responseList.at(25)},
    {"2703",m_responseList.at(26)},
    {"2703",m_responseList.at(27)},

    {"2704",m_responseList.at(19)},
    {"2704",m_responseList.at(20)},
    {"2704",m_responseList.at(21)},
    {"2704",m_responseList.at(22)},
    {"2704",m_responseList.at(23)},
    {"2704",m_responseList.at(24)},
    {"2704",m_responseList.at(25)},
    {"2704",m_responseList.at(26)},
    {"2704",m_responseList.at(27)},

    //28
    {"280001",m_responseList.at(28)},
    {"280001",m_responseList.at(34)},
    {"280001",m_responseList.at(35)},
    {"280001",m_responseList.at(36)},
    {"280001",m_responseList.at(37)},

    {"280101",m_responseList.at(29)},
    {"280101",m_responseList.at(34)},
    {"280101",m_responseList.at(35)},
    {"280101",m_responseList.at(36)},
    {"280101",m_responseList.at(37)},

    {"280201",m_responseList.at(30)},
    {"280201",m_responseList.at(34)},
    {"280201",m_responseList.at(35)},
    {"280201",m_responseList.at(36)},
    {"280201",m_responseList.at(37)},

    {"280301",m_responseList.at(31)},
    {"280301",m_responseList.at(34)},
    {"280301",m_responseList.at(35)},
    {"280301",m_responseList.at(36)},
    {"280301",m_responseList.at(37)},

    {"280401",m_responseList.at(32)},
    {"280401",m_responseList.at(34)},
    {"280401",m_responseList.at(35)},
    {"280401",m_responseList.at(36)},
    {"280401",m_responseList.at(37)},

    {"280501",m_responseList.at(33)},
    {"280501",m_responseList.at(34)},
    {"280501",m_responseList.at(35)},
    {"280501",m_responseList.at(36)},
    {"280501",m_responseList.at(37)},

    {"280002",m_responseList.at(28)},
    {"280002",m_responseList.at(34)},
    {"280002",m_responseList.at(35)},
    {"280002",m_responseList.at(36)},
    {"280002",m_responseList.at(37)},

    {"280102",m_responseList.at(29)},
    {"280102",m_responseList.at(34)},
    {"280102",m_responseList.at(35)},
    {"280102",m_responseList.at(36)},
    {"280102",m_responseList.at(37)},

    {"280202",m_responseList.at(30)},
    {"280202",m_responseList.at(34)},
    {"280202",m_responseList.at(35)},
    {"280202",m_responseList.at(36)},
    {"280202",m_responseList.at(37)},

    {"280302",m_responseList.at(31)},
    {"280302",m_responseList.at(34)},
    {"280302",m_responseList.at(35)},
    {"280302",m_responseList.at(36)},
    {"280302",m_responseList.at(37)},

    {"280402",m_responseList.at(32)},
    {"280402",m_responseList.at(34)},
    {"280402",m_responseList.at(35)},
    {"280402",m_responseList.at(36)},
    {"280402",m_responseList.at(37)},

    {"280502",m_responseList.at(33)},
    {"280502",m_responseList.at(34)},
    {"280502",m_responseList.at(35)},
    {"280502",m_responseList.at(36)},
    {"280502",m_responseList.at(37)},

    {"280003",m_responseList.at(28)},
    {"280003",m_responseList.at(34)},
    {"280003",m_responseList.at(35)},
    {"280003",m_responseList.at(36)},
    {"280003",m_responseList.at(37)},

    {"280103",m_responseList.at(29)},
    {"280103",m_responseList.at(34)},
    {"280103",m_responseList.at(35)},
    {"280103",m_responseList.at(36)},
    {"280103",m_responseList.at(37)},

    {"280203",m_responseList.at(30)},
    {"280203",m_responseList.at(34)},
    {"280203",m_responseList.at(35)},
    {"280203",m_responseList.at(36)},
    {"280203",m_responseList.at(37)},

    {"280303",m_responseList.at(31)},
    {"280303",m_responseList.at(34)},
    {"280303",m_responseList.at(35)},
    {"280303",m_responseList.at(36)},
    {"280303",m_responseList.at(37)},

    {"280403",m_responseList.at(32)},
    {"280403",m_responseList.at(34)},
    {"280403",m_responseList.at(35)},
    {"280403",m_responseList.at(36)},
    {"280403",m_responseList.at(37)},

    {"280503",m_responseList.at(33)},
    {"280503",m_responseList.at(34)},
    {"280503",m_responseList.at(35)},
    {"280503",m_responseList.at(36)},
    {"280503",m_responseList.at(37)},

    //3e
    {"3e00",m_responseList.at(38)},
    {"3e00",m_responseList.at(39)},
    {"3e00",m_responseList.at(40)},
    {"3e80",m_responseList.at(39)},
    {"3e80",m_responseList.at(40)},

    //83
    {"8301",m_responseList.at(41)},
    {"8301",m_responseList.at(45)},
    {"8301",m_responseList.at(46)},
    {"8301",m_responseList.at(47)},
    {"8301",m_responseList.at(48)},

    {"8302",m_responseList.at(42)},
    {"8302",m_responseList.at(45)},
    {"8302",m_responseList.at(46)},
    {"8302",m_responseList.at(47)},
    {"8302",m_responseList.at(48)},

    {"8303",m_responseList.at(43)},
    {"8303",m_responseList.at(45)},
    {"8303",m_responseList.at(46)},
    {"8303",m_responseList.at(47)},
    {"8303",m_responseList.at(48)},

    {"8304",m_responseList.at(44)},
    {"8304",m_responseList.at(45)},
    {"8304",m_responseList.at(46)},
    {"8304",m_responseList.at(47)},
    {"8304",m_responseList.at(48)},
    //84
    {"840000",m_responseList.at(49)},
    {"840000",m_responseList.at(50)},
    //85
    {"8501",m_responseList.at(51)},
    {"8501",m_responseList.at(53)},
    {"8501",m_responseList.at(54)},
    {"8501",m_responseList.at(55)},
    {"8501",m_responseList.at(56)},

    {"8502",m_responseList.at(52)},
    {"8502",m_responseList.at(53)},
    {"8502",m_responseList.at(54)},
    {"8502",m_responseList.at(55)},
    {"8502",m_responseList.at(56)},
    //86
    {"86010801190101",m_responseList.at(57)},
    {"86010801190101",m_responseList.at(62)},
    {"86010801190101",m_responseList.at(63)},
    {"86010801190101",m_responseList.at(64)},
    {"86010801190101",m_responseList.at(65)},

    {"860508",m_responseList.at(58)},
    {"860508",m_responseList.at(62)},
    {"860508",m_responseList.at(63)},
    {"860508",m_responseList.at(64)},
    {"860508",m_responseList.at(65)},

    {"860408",m_responseList.at(59)},
    {"860408",m_responseList.at(62)},
    {"860408",m_responseList.at(63)},
    {"860408",m_responseList.at(64)},
    {"860408",m_responseList.at(65)},

    {"86010201190101",m_responseList.at(60)},
    {"86010201190101",m_responseList.at(62)},
    {"86010201190101",m_responseList.at(63)},
    {"86010201190101",m_responseList.at(64)},
    {"86010201190101",m_responseList.at(65)},

    {"860502",m_responseList.at(61)},
    {"860502",m_responseList.at(62)},
    {"860502",m_responseList.at(63)},
    {"860502",m_responseList.at(64)},
    {"860502",m_responseList.at(65)},
    //86
    {"870105",m_responseList.at(66)},
    {"870105",m_responseList.at(68)},
    {"870105",m_responseList.at(69)},
    {"870105",m_responseList.at(70)},
    {"870105",m_responseList.at(71)},
    {"870105",m_responseList.at(72)},

    {"87020249F0",m_responseList.at(67)},
    {"87020249F0",m_responseList.at(68)},
    {"87020249F0",m_responseList.at(69)},
    {"87020249F0",m_responseList.at(70)},
    {"87020249F0",m_responseList.at(71)},
    {"87020249F0",m_responseList.at(72)},

    {"8703",m_responseList.at(73)},
    {"8703",m_responseList.at(68)},
    {"8703",m_responseList.at(69)},
    {"8703",m_responseList.at(70)},
    {"8703",m_responseList.at(71)},
    {"8703",m_responseList.at(72)},
    //22
    {"22f190",m_responseList.at(74)},
    {"22f190",m_responseList.at(75)},
    {"22f190",m_responseList.at(76)},
    {"22f190",m_responseList.at(77)},
    {"22f190",m_responseList.at(78)},
    {"22f190",m_responseList.at(79)},
    //23
    {"2324204813920002",m_responseList.at(80)},
    {"2324204813920002",m_responseList.at(83)},
    {"2324204813920002",m_responseList.at(84)},
    {"2324204813920002",m_responseList.at(85)},
    {"2324204813920002",m_responseList.at(86)},

    {"23232048130003",m_responseList.at(81)},
    {"23232048130003",m_responseList.at(83)},
    {"23232048130003",m_responseList.at(84)},
    {"23232048130003",m_responseList.at(85)},
    {"23232048130003",m_responseList.at(86)},

    {"2312481305",m_responseList.at(82)},
    {"2312481305",m_responseList.at(83)},
    {"2312481305",m_responseList.at(84)},
    {"2312481305",m_responseList.at(85)},
    {"2312481305",m_responseList.at(86)},

};
Ecu::Ecu()
{
    //cout<<"-----------------------Ecu"<<endl;
}

Ecu::~Ecu()
{
    //cout<<"-----------------------~Ecu()"<<endl;
}

EcuReturn Ecu::setTcpBind(const string &ip, const uint16_t &port)
{
    //cout<<"-----------------------setTcpBind"<<endl;
    if(ip.empty())
    {
        cerr<<"empty ip"<<endl;
        return EcuReturn::ECU_INVALID_ARGUMENT;
    }
    m_tcpSocket->bindToLocal(ip,port);
    return EcuReturn::ECU_SUCCECUS;
}

EcuReturn Ecu::setUdpBind(const string &ip, const uint16_t &port)
{
    //cout<<"-----------------------3"<<endl;
    if(ip.empty())
    {
        cerr<<"empty ip"<<endl;
        return EcuReturn::ECU_INVALID_ARGUMENT;
    }
    m_udpSocket->bind(ip,port);
    return EcuReturn::ECU_SUCCECUS;
}

EcuReturn Ecu::connectToHost(const string &ip, const uint16_t &port)
{
    //cout<<"-----------------------4"<<endl;
    if(ip.empty())
    {
        cout<<"empty ip"<<endl;
        return EcuReturn::ECU_INVALID_ARGUMENT;
    }
    m_hostAddress=ip;
    m_port=port;
    auto ret{m_tcpSocket->connectToServer(ip,port)};
    cout<<"connect to server:"<<ret<<endl;
    if(ret)
        return EcuReturn::ECU_SUCCECUS;
    else
        return EcuReturn::ECU_FAILED;
}

EcuReturn Ecu::setUdpHost(const string &ip, const uint16_t &port)
{
    //cout<<"-----------------------5"<<endl;
    auto ret{m_udpSocket->setHost(ip,port)};
    if(ret)
    {
        return EcuReturn::ECU_SUCCECUS;
    }
    else
    {
        return EcuReturn::ECU_FAILED;
    }
}

EcuReturn Ecu::disconnectFromHost()
{
    //cout<<"-----------------------6"<<endl;
    m_tcpSocket->disconnect();
    return EcuReturn::ECU_SUCCECUS;
}

EcuReturn Ecu::setLogicSourceAddress(const uint16_t &sa)
{
    //cout<<"-----------------------7"<<endl;
    m_logicSourceAddress=sa;
    return EcuReturn::ECU_SUCCECUS;
}

uint16_t Ecu::logicSourceAddress()
{
    //cout<<"-----------------------8"<<endl;
    return m_logicSourceAddress;
}

EcuReturn Ecu::setLogicTargetAddress(const uint16_t &ta)
{
    //cout<<"-----------------------9"<<endl;
    m_logicTargetAddress=ta;
    return EcuReturn::ECU_SUCCECUS;
}

uint16_t Ecu::logicTargetAddress()
{
    //cout<<"-----------------------10"<<endl;
    return m_logicTargetAddress;
}

EcuReturn Ecu::setFurtherAction(const uint8_t &fa)
{
    //cout<<"-----------------------11"<<endl;
    m_furtherAction=fa;
    return EcuReturn::ECU_SUCCECUS;
}

uint8_t Ecu::furtherAction()
{
    //cout<<"-----------------------12"<<endl;
    return m_furtherAction;
}

EcuReturn Ecu::setEid(const std::string &eid)
{
    //cout<<"-----------------------13"<<endl;
    m_eid=eid;
    return EcuReturn::ECU_SUCCECUS;
}

std::string Ecu::eid()
{
    //cout<<"-----------------------14"<<endl;
    return m_eid;
}

EcuReturn Ecu::setGid(const std::string &gid)
{
    //cout<<"-----------------------15"<<endl;
    m_gid=gid;
    return EcuReturn::ECU_SUCCECUS;
}

std::string Ecu::gid()
{
    //cout<<"-----------------------16"<<endl;
    return m_gid;
}

EcuReturn Ecu::setVin(const std::string &vin)
{
    //cout<<"-----------------------17"<<endl;
    m_vin=vin;
    return EcuReturn::ECU_SUCCECUS;
}

std::string Ecu::vin()
{
    //cout<<"-----------------------18"<<endl;
    return m_vin;
}

EcuReturn Ecu::setTcpRequestCallback(doipRequestCallBack requestCallBack)
{
    //cout<<"-----------------------19"<<endl;
    m_tcpSocket->setOnDataReceivedCallback(requestCallBack);
    return EcuReturn::ECU_SUCCECUS;
}

EcuReturn Ecu::setUdpRequestCallback(udpRequestCallBack requestCallBack)
{
    //cout<<"-----------------------20"<<endl;
    m_udpSocket->setDataReceivedCallback(requestCallBack);
    return EcuReturn::ECU_SUCCECUS;
}

EcuReturn Ecu::sendUdpRawData(const char *responseData, const int32_t dataLen)
{
    //cout<<"-----------------------21"<<endl;
    auto writeBytes{m_udpSocket->sendTo(responseData,dataLen)};
    if(writeBytes)
    {
        return EcuReturn::ECU_SUCCECUS;
    }
    else
    {
        cerr<<"Write udp data failed"<<endl;
        return EcuReturn::ECU_FAILED;
    }
}

std::string charToHexString(const char* data, size_t length)
{
    std::stringstream ss;
    ss << std::hex << std::setfill('0');

    for(size_t i = 0; i < length; ++i)
    {
        ss << std::setw(2) << static_cast<unsigned>(static_cast<unsigned char>(data[i]));
    }

    return ss.str();
}

bool Ecu::hasAutoResponse(const char *diagnosticData, const int64_t &dataLen)
{
    string diagnosticStr{charToHexString(diagnosticData,dataLen)};
    //std::cout<<"diagnosticStr:"<<diagnosticStr<<std::endl;
    auto count{m_mapping.count(diagnosticStr)};
    //std::cout<<"count:"<<count<<std::endl;
    if(count<=0)
        return false;
    else
        return true;
}

EcuReturn Ecu::getAutoResponse(const char *diagnosticData, const int64_t &diagnosticLen, char *responseData, int64_t *responseLen)
{
//    std::cout<<"diagnosticLen:"<<diagnosticLen<<std::endl;
//    std::cout<<"responseLen:"<<*responseLen<<std::endl;
    string diagnosticStr{charToHexString(diagnosticData,diagnosticLen)};
   //std::cout<<"diagnosticStr:"<<diagnosticStr<<std::endl;
    auto count{m_mapping.count(diagnosticStr)};
    //std::cout<<"count:"<<count<<std::endl;
    if(count<=0)
        return EcuReturn::ECU_FAILED;

    auto response(m_responseMapping.find(diagnosticStr));
    auto responseStr{response->second.first};
   // std::cout<<"responseStr:"<<responseStr<<std::endl;
    auto responseBytes{this->fromHex(responseStr)};

    auto bytesLen{responseBytes.size()};

   // std::cout<<"bytesLen:"<<bytesLen<<std::endl;
    //std::cout<<"responseBytes[0]:"<<(uint8_t)responseBytes[0]<<std::endl;
    //std::cout<<"responseBytes[1]:"<<(uint8_t)responseBytes[1]<<std::endl;
    if(*responseLen<=bytesLen)
    {
        std::cout<<"responseLen:"<<responseLen<<std::endl;
        std::cout<<"bytesLen:"<<bytesLen<<std::endl;
        return EcuReturn::ECU_OUT_OF_MEMORY;
    }
    memcpy(responseData,responseBytes.data(),bytesLen);
    *responseLen=bytesLen;
    return EcuReturn::ECU_SUCCECUS;
}

std::vector<uint8_t> Ecu::fromHex(const std::string &hexStr)
{
    std::vector<uint8_t> result;

    for (size_t i = 0; i < hexStr.size(); ++i)
    {
        // 跳过空格
        if (isspace(hexStr[i]))
            continue;

        // 确保还有下一个字符
        if (i + 1 >= hexStr.size())
            break;

        char high = hexStr[i];
        char low = hexStr[++i];

        // 转换为十六进制数值
        int h = isdigit(high) ? (high - '0') : (tolower(high) - 'a' + 10);
        int l = isdigit(low) ? (low - '0') : (tolower(low) - 'a' + 10);

        if (h < 0 || h > 15 || l < 0 || l > 15)
            continue; // 非法字符忽略

        uint8_t byte = static_cast<uint8_t>((h << 4) | l);
        result.push_back(byte);
    }

    return result;
}

EcuReturn Ecu::sendVehicleAnnounce()
{
    //cout<<"-----------------------22"<<endl;
    auto response{Ecu::fromHex("02fd000400000020")};
    response.insert(response.end(),m_vin.cbegin(),m_vin.cend());
    response.push_back((m_logicSourceAddress >> 8) & 0xFF);
    response.push_back(m_logicSourceAddress & 0xFF);
    auto &&tmp=Ecu::fromHex(m_eid);
    response.insert(response.end(),tmp.cbegin(),tmp.cend());
    tmp=Ecu::fromHex(m_gid);
    response.insert(response.end(),tmp.cbegin(),tmp.cend());
    response.push_back(m_furtherAction);
    auto tmpData{response.data()};
    auto bytesWrite{m_udpSocket->sendTo((char*)tmpData,response.size())};
    if(bytesWrite)
    {
        return EcuReturn::ECU_SUCCECUS;
    }
    else
    {
        return EcuReturn::ECU_FAILED;
    }
}

EcuReturn Ecu::sendTcpRawData(const char *rawData, const int32_t dataLen)
{
    //cout<<"-----------------------23"<<endl;
    if(m_tcpSocket->isConnected())
    {
        auto ret{m_tcpSocket->sendData(rawData,dataLen)};
        if(ret)
        {
            return EcuReturn::ECU_SUCCECUS;
        }
        else
        {
            return EcuReturn::ECU_FAILED;
        }
    }
    return EcuReturn::ECU_NETWORK_UNCONNECTED;
}

