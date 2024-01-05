#ifndef SERVICEINFO_H
#define SERVICEINFO_H
#include <QString>
/// @date: 2023.08.30 change by name
/// @brief:
enum ServiceType {
    ServiceGroup,
    ServiceMenu,

    USER_JOBS,
    ADD_NEW_SERVICE,
    UDS_Seperator,

    DiagSessionCtrl = 0x10,
    ECU_RESET = 0x11,
    SecurityAccess = 0x27,
    CommunicationCtrl = 0x28,
    TesterPresent = 0x3E,
    AccessTimeParam = 0x83,
    SecuredDataTransmission = 0x84,
    ControlDTCSetting = 0x85,
    ResponseOnEvent = 0x86,
    LinkCtrl = 0x87,

    ReadDataByID = 0x22,
    ReadMemByAddr = 0x23,
    ReadScaleDataByID = 0x24,
    ReadDataByPeriodicID = 0x2A,
    DynamicDefDataID = 0x2C,
    WriteDataByID = 0x2E,
    WriteMemByAddr = 0x3D,
    ClearDiagInfo = 0x14,
    ReadDTCInfo = 0x19,
    InOutCtrlByID = 0x2F,

    RoutineCtrl = 0x31,
    ReqDownload = 0x34,
    ReqUpload = 0x35,
    TransferData = 0x36,
    ReqTransferExit = 0x37,

    WriteDataByIDFuncBlock = 0xFB,
    SecurityAccessFunctionBlock = 0xFC,
    DownloadFunctionBlock = 0xFD,

    DelayService    = 0xFE,
    CustomizedService = 0xFF,

    UDSTYPE_INVALID
};

extern const int UDS_SERVICE_NUM;
extern const QString Uds_Names[];
extern const ServiceType Uds_Type[];

#endif // SERVICEINFO_H
