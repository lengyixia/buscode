#include "DiagnosticParser.h"

const QMap<QString,QString> DiagnosticParser::m_mapping
{
    {"1001","Diagnostic-->defaultSession"},
    {"1002","Diagnostic-->ProgrammingSession"},
    {"1003","Diagnostic-->extendedDiagnosticSession"},
    {"1004","Diagnostic-->safetySystemDiagnosticSession"},
    //11服务
    {"1101","Diagnostic-->hardReset"},
    {"1102","Diagnostic-->keyOffOnReset"},
    {"1103","Diagnostic-->softReset"},
    {"1104","Diagnostic-->enableRapidPowerShutDown"},
    {"1105","Diagnostic-->disableRapidPowerShutDown"},
    //27服务
    {"2701","Diagnostic-->requestSeed1"},
    {"2702","Diagnostic-->sendKey2"},
    {"2703","Diagnostic-->requestSeed2"},
    {"2704","Diagnostic-->sendKey2"},
    //28服务
    {"280001","Diagnostic-->enableRxAndTx,normalCommunicationMessages"},
    {"280101","Diagnostic-->enableRxAndDisableTx,normalCommunicationMessages"},
    {"280201","Diagnostic-->disableRxAndEnableTx,normalCommunicationMessages"},
    {"280301","Diagnostic-->disableRxAndTx,normalCommunicationMessages"},
    {"280401","Diagnostic-->enableRxAndDisableTxWithEnhancedAddressInformation,normalCommunicationMessages"},
    {"280501","Diagnostic-->enableRxAndTxWithEnhancedAddressInformation,normalCommunicationMessages"},

    {"280002","Diagnostic-->enableRxAndTx,networkManagementCommunicationMessages"},
    {"280102","Diagnostic-->enableRxAndDisableTx,networkManagementCommunicationMessages"},
    {"280202","Diagnostic-->disableRxAndEnableTx,networkManagementCommunicationMessages"},
    {"280302","Diagnostic-->disableRxAndTx,networkManagementCommunicationMessages"},
    {"280402","Diagnostic-->enableRxAndDisableTxWithEnhancedAddressInformation,networkManagementCommunicationMessages"},
    {"280502","Diagnostic-->enableRxAndTxWithEnhancedAddressInformation,networkManagementCommunicationMessages"},

    {"280003","Diagnostic-->enableRxAndTx,networkManagementCommunicationMessages and normalCommunicationMessages"},
    {"280103","Diagnostic-->enableRxAndDisableTx,networkManagementCommunicationMessages and normalCommunicationMessages"},
    {"280203","Diagnostic-->disableRxAndEnableTx,networkManagementCommunicationMessages and normalCommunicationMessages"},
    {"280303","Diagnostic-->disableRxAndTx,networkManagementCommunicationMessages and normalCommunicationMessages"},
    {"280403","Diagnostic-->enableRxAndDisableTxWithEnhancedAddressInformation,networkManagementCommunicationMessages and normalCommunicationMessages"},
    {"280503","Diagnostic-->enableRxAndTxWithEnhancedAddressInformation, networkManagementCommunicationMessages and normalCommunicationMessages"},
    //3e
    {"3e00","Diagnostic-->TesterPresent,suppressPosRspMsgIndicationBit=false"},
    {"3e80","Diagnostic-->TesterPresent,suppressPosRspMsgIndicationBit=true"},
    //83
    {"8301","Diagnostic-->readExtendedTimingParameterSet"},
    {"8302","Diagnostic-->setTimingParametersToDefaultValues"},
    {"8303","Diagnostic-->readCurrentlyActiveTimingParameters"},
    {"83040a","Diagnostic-->setTimingParametersToGivenValues,given time=10"},
    //84
    {"840000","Diagnostic-->SecuredDataTransmission,data=0000"},
    //85
    {"8501","Diagnostic-->ControlDTCSetting on"},
    {"8502","Diagnostic-->ControlDTCSetting off"},
    //86
    {"86010801190101","Diagnostic-->ResponseOnEvent-doNotStoreEvent,eventWindowTime=80s,eventTypeRecord=testFailed,[ReadDTCInformation,reportNumberOfDTCByStatusMask,testFailed]"},
    {"860508","Diagnostic-->startResponseOnEvent,eventWindowTime=80s"},
    {"860408","Diagnostic-->reportActivatedEvents"},
    {"86010201190101","Diagnostic-->ResponseOnEvent-doNotStoreEvent,eventWindowTime=infinite,eventTypeRecord=testFailed,[ReadDTCInformation,reportNumberOfDTCByStatusMask,testFailed]"},
    {"860502","Diagnostic-->startResponseOnEvent,infinite time"},
    //87
    {"870105","Diagnostic-->verifyModeTransitionWithFixedParameter,parameter=PC115200Baud"},
    {"87020249F0","Diagnostic-->verifyModeTransitionWithSpecificParameter,modeParameter=0x0249F0"},
    {"8783","Diagnostic-->transitionMode,suppressPosRspMsgIndicationBit=True"},
    {"8703","Diagnostic-->transitionMode,suppressPosRspMsgIndicationBit=False"},
    //22
    {"22f190","Diagnostic-->ReadDataByIdentifier,dataIdentifier=f190(VIN number)"},
    //23
    {"2324204813920002","Diagnostic-->ReadMemoryByAddress(32bit),memoryAddress=0x20481392,memorySize=2bytes)"},
    {"23232048130003","Diagnostic-->ReadMemoryByAddress(24bit),memoryAddress=0x204813,memorySize=3bytes)"},
    {"2312481305","Diagnostic-->ReadMemoryByAddress(16bit),memoryAddress=0x4813,memorySize=5bytes)"},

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
//    {"67013657","Diagnostic<--requestSeed1 positive response.Seed=3657"},
//    {"6702","Diagnostic<--requestSeed1 positive response.key=c9a9"},
//    {"67033657","Diagnostic<--requestSeed2 positive response.Seed=3657"},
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
    //response
    {"5001","Diagnostic<--defaultSession positive response."},
    {"5002","Diagnostic<--ProgrammingSession positive response."},
    {"5003","Diagnostic<--extendedDiagnosticSession positive response."},
    {"5004","Diagnostic<--safetySystemDiagnosticSession positive response."},
    {"7f0112","Diagnostic<--sub-functionNotSupported"},
    {"7f0113","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    {"7f0122","Diagnostic<--conditionsNotCorrect"},
    {"5101","Diagnostic<--hardReset positive response."},
    {"5102","Diagnostic<--keyOffOnReset positive response."},
    {"5103","Diagnostic<--softReset positive response."},
    {"51040a","Diagnostic<--enableRapidPowerShutDown positive response.powerDownTime=10s"},
    {"5105","Diagnostic<--disableRapidPowerShutDown positive response."},
    {"7f1112","Diagnostic<--sub-functionNotSupported"},
    {"7f1113","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    {"7f1122","Diagnostic<--conditionsNotCorrect"},
    {"7f1133","Diagnostic<--securityAccessDenied"},
    {"67013657","Diagnostic<--requestSeed1 positive response.Seed=3657"},
    {"6702","Diagnostic<--requestSeed1 positive response.key=c9a9"},
    {"67033657","Diagnostic<--requestSeed2 positive response.Seed=3657"},
    {"6704","Diagnostic<--requestSeed2 positive response.key=c9a9"},
    {"7f2712","Diagnostic<--sub-functionNotSupported"},
    {"7f2713","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    {"7f2722","Diagnostic<--conditionsNotCorrect"},
    {"7f2724","Diagnostic<--requestSequenceError"},
    {"7f2731","Diagnostic<--requestOutOfRange"},
    {"7f2735","Diagnostic<--invalidKey"},
    {"7f2736","Diagnostic<--exceededNumberOfAttempts"},
    {"7f2737","Diagnostic<--requiredTimeDelayNotExpired"},
    {"6800","Diagnostic<--enableRxAndTx positive response"},
    {"6801","Diagnostic<--enableRxAndDisableTx positive response"},
    {"6802","Diagnostic<--disableRxAndEnableTx positive response"},
    {"6803","Diagnostic<--disableRxAndTx positive response"},
    {"6804","Diagnostic<--enableRxAndDisableTxWithEnhancedAddressInformation positive response"},
    {"6805","Diagnostic<--enableRxAndTxWithEnhancedAddressInformation positive response"},
    {"7f2812","Diagnostic<--sub-functionNotSupported"},
    {"7f2813","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    {"7f2822","Diagnostic<--conditionsNotCorrect"},
    {"7f2831","Diagnostic<--requestOutOfRange"},
    {"7e00","Diagnostic<--TesterPresent positive response"},
    {"7f3e12","Diagnostic<--sub-functionNotSupported"},
    {"7f3e13","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    {"c3010a","Diagnostic<--readExtendedTimingParameterSet positive response,time=10"},
    {"c302","Diagnostic<--setTimingParametersToDefaultValues positive response"},
    {"c3030a","Diagnostic<--readCurrentlyActiveTimingParameters positive response,time=10"},
    {"c304","Diagnostic<--setTimingParametersToGivenValues positive response"},
    {"7f8312","Diagnostic<--sub-functionNotSupported"},
    {"7f8313","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    {"7f8322","Diagnostic<--conditionsNotCorrect"},
    {"7f8331","Diagnostic<--requestOutOfRange"},
    {"c4ffff","Diagnostic<--SecuredDataTransmission positive response,data=ffff"},
    {"7f8413","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    {"c501","Diagnostic<--ControlDTCSetting on  positive response"},
    {"c502","Diagnostic<--ControlDTCSetting off positive response"},
    {"7f8512","Diagnostic<--sub-functionNotSupported"},
    {"7f8513","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    {"7f8522","Diagnostic<--conditionsNotCorrect"},
    {"7f8531","Diagnostic<--requestOutOfRange"},
    {"C601000801190101","Diagnostic<--ResponseOnEvent positive response,numberOfIdentifiedEvents=0,eventWindowTime=80s,eventTypeRecord=testFailed,[ReadDTCInformation,reportNumberOfDTCByStatusMask,testFailed]"},
    {"C6010008","Diagnostic<--startResponseOnEvent positive response,numberOfIdentifiedEvents=0,eventWindowTime=80s"},
    {"C60401010801190101","Diagnostic<--reportActivatedEvents positive response,numberOfIdentifiedEvents=1"},
    {"C601000201190101","Diagnostic<--ResponseOnEvent positive response,numberOfIdentifiedEvents=0,eventWindowTime=infinite,eventTypeRecord=testFailed,[ReadDTCInformation,reportNumberOfDTCByStatusMask,testFailed]"},
    {"C6010002","Diagnostic<--startResponseOnEvent positive response,numberOfIdentifiedEvents=0,eventWindowTime=infinite"},
    {"7f8612","Diagnostic<--sub-functionNotSupported"},
    {"7f8613","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    {"7f8622","Diagnostic<--conditionsNotCorrect"},
    {"7f8631","Diagnostic<--requestOutOfRange"},
    {"C701","Diagnostic<--verifyModeTransitionWithFixedParameter  positive response"},
    {"C702","Diagnostic<--verifyModeTransitionWithSpecificParameter positive response"},
    {"7f8712","Diagnostic<--sub-functionNotSupported"},
    {"7f8713","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    {"7f8722","Diagnostic<--conditionsNotCorrect"},
    {"7f8724","Diagnostic<--requestSequenceError"},
    {"7f8731","Diagnostic<--requestOutOfRange"},
    {"C703","Diagnostic<--transitionMode  positive response"},
    {"62f19057304c3030303034334d42353431333236","Diagnostic<--ReadDataByIdentifier  positive response,VIN=W0L000043MB541326"},
    {"7f2213","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    {"7f2214","Diagnostic<--responseTooLong"},
    {"7f2222","Diagnostic<--conditionsNotCorrect"},
    {"7f2231","Diagnostic<--requestOutOfRange"},
    {"7f2233","Diagnostic<--securityAccessDenied"},
    {"63eedd","Diagnostic<--ReadMemoryByAddress(32bit)  positive response,data=eedd"},
    {"6300018c","Diagnostic<--ReadMemoryByAddress(24bit)  positive response,data=00018c"},
    {"63432a072a55","Diagnostic<--ReadMemoryByAddress(16bit)  positive response,data=432a072a55"},
    {"7f2313","Diagnostic<--incorrectMessageLengthOrInvalidFormat"},
    {"7f2322","Diagnostic<--conditionsNotCorrect"},
    {"7f2331","Diagnostic<--requestOutOfRange"},
    {"7f2333","Diagnostic<--securityAccessDenied"}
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
        data.m_parseResult.append(tr("Single frame,"));
        break;
    }
    case 0x10:
    {
        data.m_parseResult.append(tr("First frame,"));
        break;
    }
    case 0x20:
    {
        data.m_parseResult.append(tr("Consecutive frame,"));
        break;
    }
    case 0x30:
    {
        data.m_parseResult.append(tr("Flow control,"));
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
    auto &&udsData{data.m_rawData.mid(1)};
    QString udsDataStr{udsData.toHex()};
    auto &&result{m_mapping.value(udsDataStr)};
    if(!result.isEmpty())
    {
        data.m_parseResult.append(result);
        return true;
    }
    else
    {
        return false;
    }
}
