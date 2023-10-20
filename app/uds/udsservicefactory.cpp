#include "udsservicefactory.h"
#include <QDebug>
#include <cdddata.h>

/// @date: 2023.08.30 change by name
/// @brief:

UdsServiceObject *UDSServiceFactory::create(UDSClient *udsClient, ServiceType serviceType)
{
    UdsServiceObject *service = nullptr;
    switch (serviceType) {
        case DiagSessionCtrl:
            service = new UdsDiagSessionCtrl(udsClient);
            break;
        case ECU_RESET:
            service = new UdsEcuReset(udsClient);
            break;
        case SecurityAccess:
            service = new UdsSecurityAccess(udsClient);
            break;
        case CommunicationCtrl:
            service = new UdsCommunicationCtrl(udsClient);
            break;
        case TesterPresent:
            service = new UdsTesterPresent(udsClient);
            break;
        case AccessTimeParam:
            service = new UdsAccessTimingParameter(udsClient);
            break;
        case SecuredDataTransmission:
            service = new UdsSecuredDataTransmission(udsClient);
            break;
        case ControlDTCSetting:
            service = new UdsControlDTCSetting(udsClient);
            break;
        case ResponseOnEvent:
            service = new UdsResponseOnEvent(udsClient);
            break;
        case LinkCtrl:
            service = new UdsLinkControl(udsClient);
            break;
        case ReadDataByID:
            service = new UdsReadDataByIdentifier(udsClient);
            break;
        case ReadMemByAddr:
            service = new UdsReadMemoryByAddress(udsClient);
            break;
        case ReadScaleDataByID:
            service = new UdsReadScalingDataByIdentifier(udsClient);
            break;
        case ReadDataByPeriodicID:
            service = new UdsReadDataByPeriodicIdentifier(udsClient);
            break;
        case DynamicDefDataID:
            service = new UdsDynamicallyDefineDataIdentifier(udsClient);
            break;
        case WriteDataByID:
            service = new UdsWriteDataByIdentifier(udsClient);
            break;
        case WriteMemByAddr:
            service = new UdsWriteMemoryByAddress(udsClient);
            break;
        case ClearDiagInfo:
            service = new UdsClearDiagnosticInformation(udsClient);
            break;
        case ReadDTCInfo:
            service = new UdsReadDTCInformation(udsClient);
            break;
        case InOutCtrlByID:
            service = new UdsInputOutputControlByIdentifier(udsClient);
            break;
        case RoutineCtrl:
            service = new UdsRoutineControl(udsClient);
            break;
        case ReqDownload:
            service = new UdsRequestDownload(udsClient);
            break;
        case ReqUpload:
            service = new UdsRequestUpload(udsClient);
            break;
        case TransferData:
            service = new UdsTransferData(udsClient);
            break;
        case ReqTransferExit:
            service = new UdsReqTransferExit(udsClient);
            break;
        case WriteDataByIDFuncBlock:
            service = new UdsWriteDIDsFunctionBlock(udsClient);
            break;
        case SecurityAccessFunctionBlock:
            service = new UdsSecurityAccessFuncBlock(udsClient);
            break;
        case DownloadFunctionBlock:
            service = new UdsDownloadFuncBlock(udsClient);
            break;
        case DelayService:
            service = new UdsDelayService(udsClient);
            break;
        case CustomizedService:
            service = new UdsCustomizedService(udsClient);
            break;
        default:
            break;
    }
    return service;

}

