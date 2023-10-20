#include "serviceinfo.h"
#include <QString>

/// @date: 2023.08.30 change by name
/// @brief:

const ServiceType Uds_Type[] = {
    DiagSessionCtrl,
    ECU_RESET,
    SecurityAccess,
    CommunicationCtrl,
    TesterPresent,
    AccessTimeParam,
    SecuredDataTransmission,
    ControlDTCSetting,
    ResponseOnEvent,
    LinkCtrl,
    UDS_Seperator,

    ReadDataByID,
    ReadMemByAddr,
    ReadScaleDataByID,
    ReadDataByPeriodicID,
    DynamicDefDataID,
    WriteDataByID,
    WriteMemByAddr,
    UDS_Seperator,

    ClearDiagInfo,
    ReadDTCInfo,
    UDS_Seperator,

    InOutCtrlByID,
    UDS_Seperator,

    RoutineCtrl,
    UDS_Seperator,

    ReqDownload,
    ReqUpload,
    TransferData,
    ReqTransferExit,
    UDS_Seperator,

    WriteDataByIDFuncBlock,
    SecurityAccessFunctionBlock,
    DownloadFunctionBlock,
    UDS_Seperator,

    DelayService,
    UDS_Seperator,

    CustomizedService
};
const int UDS_SERVICE_NUM = sizeof(Uds_Type)/sizeof(Uds_Type[0]);

const QString Uds_Names[] =
{
    "$10 - Diagnostic Session Control",
    "$11 - ECU Reset",
    "$27 - Security Access",
    "$28 - Communication Control",
    "$3E - Tester Present",
    "$83 - Access Timing Parameter",
    "$84 - Secured Data Transmission",
    "$85 - Control DTC Setting",
    "$86 - Response On Event",
    "$87 - Link Control",
    "",
    "$22 - Read Data By Identifier",
    "$23 - Read Memory By Address",
    "$24 - Read Scaling Data By Identifier",
    "$2A - Read Data By Periodic Identifier",
    "$2C - Dynamically Define Data Identifier",
    "$2E - Write Data By Identifier",
    "$3D - Write Memory By Address",
    "",
    "$14 - Clear Diagnostic Information",
    "$19 - Read DTC Information",
    "",
    "$2F - Input/Output Control By Identifier",
    "",
    "$31 - Routine Control",
    "",
    "$34 - Request Download",
    "$35 - Request Upload",
    "$36 - Transfer Data",
    "$37 - Request Transfer Exit",
    "",
    "@FB - Write Data By Identifier Function Block",
    "@FC - Security Access Function Block",
    "@FD - Download Function Block",
    "",
    "@FE - Delay",
    "",
    "@FF - Customized Service"
};
