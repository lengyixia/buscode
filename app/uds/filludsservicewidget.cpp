#include "diagnosticwindow.h"
#include "ui_diagnosticwindow.h"

/// @date: 2023.08.30 change by name
/// @brief:

void DiagnosticWindow::fillPteRawDataDisplay(UdsServiceObject *service)
{
    if (nullptr == service) {
        return;
    }
    QByteArray rawData = service->getRawData();

//    QString requestId = QString::number(service->getRequestID(), 16).toUpper() + " ";
    QString requestId = qid+ " ";
    QString xdId = "";
    QString plainText = requestId + xdId + Utils::Base::formatByteArray(&rawData);

    switch (service->getType()) {
    case DiagSessionCtrl:
    {
        ui->pteRawDataDisplay0x10->setPlainText(plainText);
        break;
    }

    case ECU_RESET:
    {
        ui->pteRawDataDisplay0x11->setPlainText(plainText);
        break;
    }

    case SecurityAccess:
    {
        ui->pteRawDataDisplay0x27->setPlainText(plainText);
        break;
    }

    case CommunicationCtrl:
    {
        ui->pteRawDataDisplay0x28->setPlainText(plainText);
        break;
    }

    case TesterPresent:
    {
        ui->pteRawDataDisplay0x3E->setPlainText(plainText);

        break;
    }

    case AccessTimeParam:
    {
        ui->pteRawDataDisplay0x83->setPlainText(plainText);
        break;
    }

    case SecuredDataTransmission:
    {
        ui->pteRawDataDisplay0x84->setPlainText(plainText);
        break;
    }

    case ControlDTCSetting:
    {
        ui->pteRawDataDisplay0x85->setPlainText(plainText);
        break;
    }

    case ResponseOnEvent:
    {
        ui->pteRawDataDisplay0x86->setPlainText(plainText);
        break;

    }

    case LinkCtrl:
    {
        ui->pteRawDataDisplay0x87->setPlainText(plainText);
        break;
    }

    case ReadDataByID:
    {
        ui->pteRawDataDisplay0x22->setPlainText(plainText);
        break;
    }

    case ReadMemByAddr:
    {
        ui->pteRawDataDisplay0x23->setPlainText(plainText);
        break;
    }

    case ReadScaleDataByID:
    {
        ui->pteRawDataDisplay0x24->setPlainText(plainText);
        break;
    }

    case ReadDataByPeriodicID:
    {
        ui->pteRawDataDisplay0x2A->setPlainText(plainText);
        break;
    }

    case DynamicDefDataID:
    {
        ui->pteRawDataDisplay0x2C->setPlainText(plainText);
        break;
    }

    case WriteDataByID:
    {
        ui->pteRawDataDisplay0x2E->setPlainText(plainText);
        break;
    }

    case WriteMemByAddr:
    {
        ui->pteRawDataDisplay0x3D->setPlainText(plainText);
        break;
    }

    case ClearDiagInfo:
    {
        ui->pteRawDataDisplay0x14->setPlainText(plainText);
        break;
    }

    case ReadDTCInfo:
    {
        ui->pteRawDataDisplay0x19->setPlainText(plainText);
        break;
    }

    case InOutCtrlByID:
    {
        ui->pteRawDataDisplay0x2F->setPlainText(plainText);
        break;
    }

    case RoutineCtrl:
    {
        ui->pteRawDataDisplay0x31->setPlainText(plainText);
        break;
    }
    case ReqDownload:
    {
        ui->pteRawDataDisplay0x34->setPlainText(plainText);
        break;
    }

    case ReqUpload:
    {
        ui->pteRawDataDisplay0x35->setPlainText(plainText);
        break;
    }

    case TransferData:
    {
        ui->pteRawDataDisplay0x36->setPlainText(plainText);
        break;
    }


    case ReqTransferExit:
    {
        ui->pteRawDataDisplay0x37->setPlainText(plainText);
        break;
    }

    case DelayService:
    {
        break;
    }
    case CustomizedService:
    {
        ui->pteRawDataDisplay0xFF->setPlainText(plainText);
        break;
    }
    default:
        qDebug() << "default branch";
    }
}

void DiagnosticWindow::fillServiceData(ServiceObject *service1)
{
    //
    // Update service request id and response id with iso15765 settings if they
    // are invalid
    //
    if (service1 == nullptr) return;
    if (service1->getType() == ServiceGroup) {
        // cast to group service
        GroupServiceObject * group = static_cast<GroupServiceObject *>(service1);
        if (group == nullptr) {
            return;
        }
        // fill service name
        ui->leGroupServiceName->setText(group->serviceName());
        // fill delays between services
        ui->leGroupServicesDelay->setText(QString::number(group->serviceIntervals()));
        return;
    }

    UdsServiceObject *service = static_cast<UdsServiceObject *>(service1);
    switch (service->getType()) {
    case DiagSessionCtrl:
    {
        UdsDiagSessionCtrl *dscService = static_cast<UdsDiagSessionCtrl*>(service);
        if (nullptr == dscService) {
            return;
        }
        fillCommonWidgets(service);
        quint8 sessionType = dscService->getSessionType();
        bool isSuppressed = dscService->getSuppressPosRspMsgIndicationBit();
        if (sessionType < 1) {
            return;
        }
        ui->cmbDiagSession0x10->setCurrentIndex(sessionType - 1);
        ui->ckSuppressPosRes0x10->setChecked(isSuppressed);

        break;
    }

    case ECU_RESET:
    {
        //get the data and upload to the interface
        UdsEcuReset *ecuReset = static_cast<UdsEcuReset*>(service);
        if (nullptr == ecuReset) {
            return;
        }
        fillCommonWidgets(service);
        quint8 resetType = ecuReset->getResetType();
        bool isSuppressed = ecuReset->getSuppressPosRspMsgIndicationBit();

        ui->cmbResetType0x11->setCurrentIndex(resetType);
        ui->ckSuppressPosRes0x11->setChecked(isSuppressed);
        break;
    }

    case SecurityAccess:
    {
        UdsSecurityAccess *securityAcess = static_cast<UdsSecurityAccess*>(service);
        if (nullptr == securityAcess) {
            return;
        }
        fillCommonWidgets(service);

        ui->ckSuppressPosRes0x27->setChecked(securityAcess->getSuppressPosRspMsgIndicationBit());

        quint8 accessType = securityAcess->getAccessType();
        ui->cmbAccessType0x27->setCurrentIndex(accessType);
        ui->leSeedAndKey0x27->clear();

        if (accessType == 0) {
            break;
        }

        if (accessType % 2 == 0) {
            //key
            ui->spSizeOfKeyAndSeed0x27->setValue(securityAcess->getKeySize());
            QByteArray key = securityAcess->getKeyData();
            ui->leSeedAndKey0x27->setText(Utils::Base::formatByteArray(&key));
        } else {
            //seed
            ui->spSizeOfKeyAndSeed0x27->setValue(securityAcess->getSeedSize());
            QByteArray seed = securityAcess->getDataRecord();
            ui->leSeedAndKey0x27->setText(Utils::Base::formatByteArray(&seed));
        }

        break;
    }

    case CommunicationCtrl:
    {
        UdsCommunicationCtrl *udsComCtrl = static_cast<UdsCommunicationCtrl*>(service);
        if (nullptr == udsComCtrl) {
            return;
        }

        fillCommonWidgets(service);

        quint8 controlType = udsComCtrl->getControlType();
        quint8 commType = udsComCtrl->getCommunicationType();

        ui->cmbControlType0x28->setCurrentIndex(controlType);
        ui->ckSuppressPosRes0x28->setChecked(udsComCtrl->getSuppressPosRspMsgIndicationBit());

        ui->cbNormalComm0x28->setChecked(commType & 0x01);
        ui->cbNetworkManagement0x28->setChecked(commType & (0x01 << 1));

        commType &= 0xF0;
        commType = commType >> 4;
        if (commType == 0) {
            ui->rbAllNetworks0x28->setChecked(true);
        } else if(commType >= 1 && commType <= 0xE){
            ui->rbSpecificNetwork0x28->setChecked(true);
            ui->cbSpecificNetwork0x28->setEnabled(true);
            ui->cbSpecificNetwork0x28->setCurrentIndex(commType);
        } else if(commType == 0xF) {
            ui->rbThisNetwork0x28->setChecked(true);
        }
        break;
    }

    case TesterPresent:
    {
        UdsTesterPresent *udsTesterPresent = static_cast<UdsTesterPresent*>(service);
        if (nullptr == udsTesterPresent) {
            return;
        }
        fillCommonWidgets(service);
        bool isSuppressed = udsTesterPresent->getSuppressPosRspMsgIndicationBit();
        quint8 subFunction = udsTesterPresent->getSubFunction();
        ui->cmbSubFunction0x3E->setCurrentIndex(subFunction);
        ui->ckSuppressPosRes0x3E->setChecked(isSuppressed);
        break;
    }

    case AccessTimeParam:
    {
        UdsAccessTimingParameter *udsAccessTimingParameter = static_cast<UdsAccessTimingParameter *>(service);
        if (nullptr == udsAccessTimingParameter) {
            return;
        }
        fillCommonWidgets(service);
        QByteArray requestBytes = udsAccessTimingParameter->requestBytes();

        ui->pteRawData0x83->clear();
        if (requestBytes.isEmpty()) {
            return;
        }

        ui->pteRawData0x83->setPlainText(Utils::Base::formatByteArray(&requestBytes));
        break;
    }

    case SecuredDataTransmission:
    {
        UdsSecuredDataTransmission *udsSecuredDataTransmission = static_cast<UdsSecuredDataTransmission *>(service);
        if (udsSecuredDataTransmission == nullptr) {
            return;
        }
        fillCommonWidgets(service);

        QByteArray requestBytes = udsSecuredDataTransmission->requestBytes();

        ui->pteRawData0x84->clear();
        if (requestBytes.isEmpty()) {
            return;
        }
        ui->pteRawData0x84->setPlainText(Utils::Base::formatByteArray(&requestBytes));
        break;
    }

    case ControlDTCSetting:
    {
        UdsControlDTCSetting *udsCtrlDtc = static_cast<UdsControlDTCSetting *>(service);
        if (udsCtrlDtc == nullptr) {
            return;
        }
        fillCommonWidgets(service);
        bool suppress = udsCtrlDtc->getSuppressPosRspMsgIndicationBit();
        ui->ckSuppressPosRes0x85->setChecked(suppress);

        quint8 subFunction = udsCtrlDtc->subFunction();
        ui->cmbDTCSettingType0x85->setCurrentIndex(subFunction);
        break;
    }

    case ResponseOnEvent:
    {
        UdsResponseOnEvent *udsResponseOnEvent = static_cast<UdsResponseOnEvent *>(service);
        if (udsResponseOnEvent == nullptr) {
            return;
        }
        fillCommonWidgets(service);
        QByteArray requestBytes = udsResponseOnEvent->requestBytes();
        ui->pteRawData0x86->clear();
        if (requestBytes.isEmpty()) {
            return;
        }
        ui->pteRawData0x86->setPlainText(Utils::Base::formatByteArray(&requestBytes));
        break;
    }

    case LinkCtrl:
    {
        UdsLinkControl *udsLinkControl = static_cast<UdsLinkControl *>(service);
        if (udsLinkControl == nullptr) {
            return;
        }
        fillCommonWidgets(service);
        QByteArray requestBytes = udsLinkControl->requestBytes();

        ui->pteRawData0x87->clear();
        if (requestBytes.isEmpty()) {
            return;
        }

        ui->pteRawData0x87->setPlainText(Utils::Base::formatByteArray(&requestBytes));
        break;
    }

    case ReadDataByID:
    {
        UdsReadDataByIdentifier * readDataByIDService = static_cast<UdsReadDataByIdentifier *>(service);
        if (nullptr == readDataByIDService) {
            return;
        }
        fillCommonWidgets(service);
        QList<DIDInfo> list = readDataByIDService->getDataIdentifiers();

        m_readDIDModel->removeRows(0, m_readDIDModel->rowCount());

        updateReadDIDModelData(list);

        updateReadDIDTableblViewIndex();
        break;
    }

    case ReadMemByAddr:
    {
        UdsReadMemoryByAddress *readMemService = static_cast<UdsReadMemoryByAddress *>(service);
        if (nullptr == readMemService) {
            return;
        }
        fillCommonWidgets(service);
        quint8 memAddrLength = readMemService->getMemoryAddressLength();
        quint8 memSizeLen = readMemService->getMemorySizeLen();
        QByteArray memStartAddr = readMemService->getMemoryAddress();
        QByteArray memSize = readMemService->getMemorySize();


        //clear all input widget
        //ui->cmbMemoryAddrLength0x23->setCurrentIndex(0);
        //ui->cmbMemorySizeLength0x23->setCurrentIndex(0);
        ui->cmbStartMemoryAddress0x23->clear();
        ui->leMemorySize0x23->clear();


        //fill the widgets
        if (memSizeLen < 1 || memAddrLength < 1) {
            return;
        }
        ui->cmbMemoryAddrLength0x23->setCurrentIndex(memAddrLength - 1);
        ui->cmbMemorySizeLength0x23->setCurrentIndex(memSizeLen - 1);
        ui->cmbStartMemoryAddress0x23->setCurrentText(Utils::Base::formatByteArray(&memStartAddr));
        QString strMemSize = Utils::Base::formatByteArray(&memSize);
        ui->leMemorySize0x23->setText(strMemSize);
        break;
    }

    case ReadScaleDataByID:
    {
        UdsReadScalingDataByIdentifier *udsReadScalingDataByIdentifier = static_cast<UdsReadScalingDataByIdentifier *>(service);
        if (udsReadScalingDataByIdentifier == nullptr) {
            return;
        }
        fillCommonWidgets(service);

        QByteArray baDid = udsReadScalingDataByIdentifier->getDataIdentifier();
        QString strDid = Utils::Base::formatByteArray(&baDid);
        ui->leDataIdentifier0x24->setText(strDid);
        break;
    }

    case ReadDataByPeriodicID:
    {
        UdsReadDataByPeriodicIdentifier *udsReadDataByPeriodicIdentifier = static_cast<UdsReadDataByPeriodicIdentifier *>(service);
        if (udsReadDataByPeriodicIdentifier == nullptr) {
            return;
        }
        fillCommonWidgets(service);

        //sub function
        quint8  reportType = udsReadDataByPeriodicIdentifier->getTransmissionMode();
        if (reportType < 1 || reportType > 4) {
            return;
        }
        ui->cmbTransmissionMode0x2A->setCurrentIndex(reportType - 1);
        //byte data
        QByteArray baDid = udsReadDataByPeriodicIdentifier->getPeriodicDataIdentifiers();
        ui->tblPeriodicIdentifier0x2A->blockSignals(true);
        ui->tblPeriodicIdentifier0x2A->clearContents();
        ui->tblPeriodicIdentifier0x2A->setRowCount(baDid.size());
        for (int i = 0; i < baDid.size(); i++) {
            QTableWidgetItem *item = new QTableWidgetItem;
            quint8 id = baDid.at(i);
            item->setText(QString::number(id, 16).toUpper());
            item->setTextAlignment(Qt::AlignCenter);
            ui->tblPeriodicIdentifier0x2A->setItem(i, 1, item);
        }
        updatePeriodicIdentifierTableWidgetIndexColumn();
        ui->tblPeriodicIdentifier0x2A->blockSignals(false);
        break;
    }

    case DynamicDefDataID:
    {
        UdsDynamicallyDefineDataIdentifier *udsDynamicallyDefineDataIdentifier = static_cast<UdsDynamicallyDefineDataIdentifier *>(service);
        if (nullptr == udsDynamicallyDefineDataIdentifier) {
            return;
        }
        fillCommonWidgets(service);

        //1. define by
        quint8 index = static_cast<quint8>(udsDynamicallyDefineDataIdentifier->definitionType());
        if (index != 0) {
            index --;
        }
        ui->cmbDefineByIdentifier0x2C->setCurrentIndex(index);
        //2. DID number upper and lower

        quint16 dataIdentifier = udsDynamicallyDefineDataIdentifier->dynamicallyDefinedDataIdentifier();
        quint8 upper = (dataIdentifier >> 8) & 0xFF;
        quint8 lower = dataIdentifier & 0xFF;
        if (upper == 0xF2) {
            ui->cmbDidNumberUpper0x2C->setCurrentIndex(0);
        } else if (upper == 0xF3) {
            ui->cmbDidNumberUpper0x2C->setCurrentIndex(1);
        }

        ui->cmbDidNumberLower0x2C->setCurrentIndex(lower);
        //3. Data records
        QByteArray dataRecords = udsDynamicallyDefineDataIdentifier->dataRecords();
        ui->pteDataRecords0x2C->blockSignals(true);
        if (dataRecords.isEmpty()) {
            ui->pteDataRecords0x2C->clear();
        } else {
            QString strDataRecord = Utils::Base::formatByteArray(&dataRecords);
            ui->pteDataRecords0x2C->setPlainText(strDataRecord);
        }
        ui->pteDataRecords0x2C->blockSignals(false);
        break;
    }

    case WriteDataByID:
    {
        UdsWriteDataByIdentifier *udsWriteDataByIdentifier = static_cast<UdsWriteDataByIdentifier *>(service);
        if (udsWriteDataByIdentifier == nullptr) {
            return;
        }
        fillCommonWidgets(service);

        quint16 did = udsWriteDataByIdentifier->dataIdentifier();
        QByteArray dataRecord = udsWriteDataByIdentifier->dataRecord();
        ui->leDataIdentifier0x2E->setText(QString::number(did, 16));
        QString strDataRecord = Utils::Base::formatByteArray(&dataRecord);
        ui->leDataRecord0x2E->setText(strDataRecord);
        break;
    }

    case WriteMemByAddr:
    {
        UdsWriteMemoryByAddress *udsWriteMemoryByAddress = static_cast<UdsWriteMemoryByAddress *>(service);
        if (udsWriteMemoryByAddress == nullptr) {
            return;
        }
        fillCommonWidgets(service);
        QByteArray requestBytes = udsWriteMemoryByAddress->requestBytes();
        ui->pteRawData0x3D->clear();
        if (requestBytes.isEmpty()) {
            return;
        }

        ui->pteRawData0x3D->setPlainText(Utils::Base::formatByteArray(&requestBytes));
        break;
    }

    case ClearDiagInfo:
    {
        UdsClearDiagnosticInformation *udsClearDiagnosticInformation = static_cast<UdsClearDiagnosticInformation *>(service);
        if (udsClearDiagnosticInformation == nullptr) {
            return;
        }
        fillCommonWidgets(service);

        ui->cmbPreDefinedClearType0x14->blockSignals(true);
        ui->leCustomDTCGroup0x14->blockSignals(true);
        //ui->rbCustomDTCGroup0x14->blockSignals(true);
        //ui->rbPreDefinedClear0x14->blockSignals(true);

        ui->leCustomDTCGroup0x14->clear();
        ui->cmbPreDefinedClearType0x14->setCurrentIndex(0);


        QByteArray grouptOfDtc = udsClearDiagnosticInformation->groupOfDTC();
        if (isPreDefinedGrouptOfDtc(grouptOfDtc)) {
            ui->rbPreDefinedClear0x14->setChecked(true);
            if (quint8(grouptOfDtc.at(0)) == 0xff) {
                ui->cmbPreDefinedClearType0x14->setCurrentIndex(1);
            } else {
                ui->cmbPreDefinedClearType0x14->setCurrentIndex(0);
            }
        } else {
            QString strGroupOfDtc = Utils::Base::formatByteArray(&grouptOfDtc);
            ui->rbCustomDTCGroup0x14->setChecked(true);
            ui->leCustomDTCGroup0x14->setText(strGroupOfDtc);
        }
        ui->cmbPreDefinedClearType0x14->blockSignals(false);
        ui->leCustomDTCGroup0x14->blockSignals(false);
        break;
    }

    case ReadDTCInfo:
    {
        UdsReadDTCInformation *udsReadDTCInformation = static_cast<UdsReadDTCInformation *>(service);
        if (nullptr == udsReadDTCInformation) {
            return;
        }
        fillCommonWidgets(service);

        bool suppress = udsReadDTCInformation->getSuppressPosRspMsgIndicationBit();
        ui->ckSuppressPosRes0x19->setChecked(suppress);

        UdsReadDTCInformation::SUB_FUNCTION_TYPE subFunction = udsReadDTCInformation->subFunction();
        quint8 indexOfSubFunction = static_cast<quint8>(subFunction);
        ui->cmbSubFunction0x19->blockSignals(true);
        ui->cmbSubFunction0x19->setCurrentIndex(indexOfSubFunction);
        ui->cmbSubFunction0x19->blockSignals(false);
        int stkWidgetIndex = 0;
        switch (subFunction) {
        case UdsReadDTCInformation::reportDTCReserved:
        case UdsReadDTCInformation::reportFirstTestFailedDTC:
        case UdsReadDTCInformation::reportSupportedDTC:
        case UdsReadDTCInformation::reportFirstConfirmedDTC:
        case UdsReadDTCInformation::reportMostRecentTestFailedDTC:
        case UdsReadDTCInformation::reportMostRecentConfirmedDTC:
        case UdsReadDTCInformation::reportDTCFaultDetectionCounter:
        case UdsReadDTCInformation::reportDTCWithPermanentStatus:
        {
            stkWidgetIndex = 0;
            break;
        }
        case UdsReadDTCInformation::reportNumberOfDTCByStatusMask:
        case UdsReadDTCInformation::reportDTCByStatusMask:
        case UdsReadDTCInformation::reportMirrorMemoryDTCByStatusMask:
        case UdsReadDTCInformation::reportNumberOfMirrorMemoryDTCByStatusMask:
        case UdsReadDTCInformation::reportEmissionsOBDDTCByStatusMask:
        case UdsReadDTCInformation::reportNumberOfEmissionsOBDDTCByStatusMask:
        {
            stkWidgetIndex = 17;
            quint8 dtcStatusMask = udsReadDTCInformation->dtcStatusMask();
            ui->cmbDTCStatusMask0x19->setCurrentIndex(dtcStatusMask);
            break;
        }
        case UdsReadDTCInformation::reportDTCStoredDataByRecordNumber:
        {
            stkWidgetIndex = 4;
            quint8 storedDataRecordNumber = udsReadDTCInformation->storedDataRecordNumber();
            ui->cmbDTCStoredDataRecordNumber0x19->setCurrentIndex(storedDataRecordNumber);
            break;
        }
        case UdsReadDTCInformation::reportDTCExtDataRecordByDTCNumber:
        case UdsReadDTCInformation::reportMirrorMemoryDTCExtDataRecordByDTCNumber:
        {
            stkWidgetIndex = 16;
            QByteArray dtcBytes = udsReadDTCInformation->dtcMaskRecord();
            if (dtcBytes.size() < 3) {
                return;
            }
            quint8 high = dtcBytes.at(0);
            quint8 medium = dtcBytes.at(1);
            quint8 low = dtcBytes.at(2);
            ui->cmbDTCBytesHighExtDataRecord0x19->setCurrentIndex(high);
            ui->cmbDTCBytesMediumExtDataRecord0x19->setCurrentIndex(medium);
            ui->cmbDTCBytesLowExtDataRecord0x19->setCurrentIndex(low);
            quint8 extDataRecord = udsReadDTCInformation->extDataRecord();
            ui->cmbDTCExtendedDataRecord0x19->setCurrentIndex(extDataRecord);
            break;
        }
        case UdsReadDTCInformation::reportDTCBySeverityMaskRecord:
        case UdsReadDTCInformation::reportNumberOfDTCBySeverityMaskRecord:
        {
            stkWidgetIndex = 8;
            quint8 severityMask = udsReadDTCInformation->dtcSeverityMask();
            quint8 dtcStatusMask = udsReadDTCInformation->dtcStatusMask();

            ui->cmbDTCSeverityMask0x19->setCurrentIndex(severityMask);
            ui->cmbDTCStatusMaskSeverity0x19->setCurrentIndex(dtcStatusMask);
            break;
        }
        case UdsReadDTCInformation::reportDTCSnapshotIdentification:
            stkWidgetIndex = 0;
            break;
        case UdsReadDTCInformation::reportDTCSnapshotRecordByDTCNumber:
        {
            stkWidgetIndex = 3;
            QByteArray dtcBytes = udsReadDTCInformation->dtcMaskRecord();
            if (dtcBytes.size() < 3) {
                return;
            }
            quint8 high = dtcBytes.at(0);
            quint8 medium = dtcBytes.at(1);
            quint8 low = dtcBytes.at(2);
            ui->cmbDTCBytesHigh0x04_0x19->blockSignals(true);
            ui->cmbDTCBytesMedium0x04_0x19->blockSignals(true);
            ui->cmbDTCBytesLow0x04_0x19->blockSignals(true);
            ui->cmbDTCSnapShotRecord0x19->blockSignals(true);

            ui->cmbDTCBytesHigh0x04_0x19->setCurrentIndex(high);
            ui->cmbDTCBytesMedium0x04_0x19->setCurrentIndex(medium);
            ui->cmbDTCBytesLow0x04_0x19->setCurrentIndex(low);
            quint8 snapShotRecordNumber = udsReadDTCInformation->snapshotRecordNumber();
            ui->cmbDTCSnapShotRecord0x19->setCurrentIndex(snapShotRecordNumber);

            ui->cmbDTCBytesHigh0x04_0x19->blockSignals(false);
            ui->cmbDTCBytesMedium0x04_0x19->blockSignals(false);
            ui->cmbDTCBytesLow0x04_0x19->blockSignals(false);
            ui->cmbDTCSnapShotRecord0x19->blockSignals(false);
            break;
        }
        case UdsReadDTCInformation::reportSeverityInformationOfDTC:
        {
            stkWidgetIndex = 9;
            QByteArray dtcBytes = udsReadDTCInformation->dtcMaskRecord();
            if (dtcBytes.size() != 3) {
                return;
            }
            quint8 high = dtcBytes.at(0);
            quint8 medium = dtcBytes.at(1);
            quint8 low = dtcBytes.at(2);

            ui->cmbDTCBytesHighSeverity0x19->setCurrentIndex(high);
            ui->cmbDTCBytesMediumSeverity0x19->setCurrentIndex(medium);
            ui->cmbDTCBytesLowSeverity0x19->setCurrentIndex(low);
            break;
        }
        case UdsReadDTCInformation::reportDTCExtDataRecordByRecordNumber:
        {
            stkWidgetIndex = 2;
            quint8 extDataRecord = udsReadDTCInformation->extDataRecord();
            ui->cmbDTCExtendedDataRecord0x02_0x19->setCurrentIndex(extDataRecord);
            break;
        }
        case UdsReadDTCInformation::reportUserDefMemoryDTCSnapshotRecordByDTCNumber:
        {
            stkWidgetIndex = 6;
            QByteArray dtcBytes = udsReadDTCInformation->dtcMaskRecord();
            if (dtcBytes.size() != 3) {
                return;
            }
            quint8 high = dtcBytes.at(0);
            quint8 medium = dtcBytes.at(1);
            quint8 low = dtcBytes.at(2);

            ui->cmbDTCBytesHigh0x18_0x19->setCurrentIndex(high);
            ui->cmbDTCBytesMedium0x18_0x19->setCurrentIndex(medium);
            ui->cmbDTCBytesLow0x18_0x19->setCurrentIndex(low);

            quint8 snapShotRecord = udsReadDTCInformation->snapshotRecordNumber();
            ui->cmbDTCSnapShotRecord0x18_0x19->setCurrentIndex(snapShotRecord);

            quint8 memSelection = udsReadDTCInformation->memSelection();
            ui->cmbMemorySelection0x18_0x19->setCurrentIndex(memSelection);

            break;
        }
        case UdsReadDTCInformation::reportUserDefMemoryDTCExtDataRecordByDTCNumber:
        {
            stkWidgetIndex = 7;
            QByteArray dtcBytes = udsReadDTCInformation->dtcMaskRecord();
            if (dtcBytes.size() != 3) {
                return;
            }
            quint8 high = dtcBytes.at(0);
            quint8 medium = dtcBytes.at(1);
            quint8 low = dtcBytes.at(2);

            ui->cmbDTCBytesHigh0x19_0x19->setCurrentIndex(high);
            ui->cmbDTCBytesMedium0x19_0x19->setCurrentIndex(medium);
            ui->cmbDTCBytesLow0x19_0x19->setCurrentIndex(low);

            quint8 extDataRecordNumber = udsReadDTCInformation->extDataRecord();
            ui->cmbDTCExtendedDataRecord0x19_0x19->setCurrentIndex(extDataRecordNumber);

            quint8 memSelection = udsReadDTCInformation->memSelection();
            ui->cmbMemorySelection0x19_0x19->setCurrentIndex(memSelection);
            break;
        }
        case UdsReadDTCInformation::reportWWHOBDDTCByMaskRecord:
        {
            stkWidgetIndex = 10;
            quint8 functionalGroupIdentifier = udsReadDTCInformation->functionalGroupIdentifier();
            ui->cmbFunctionalGroupIdentifier0x42_0x19->setCurrentIndex(functionalGroupIdentifier);

            //severityMask
            quint8 severityMask = udsReadDTCInformation->dtcSeverityMask();
            ui->cmbDTCSeverityMask0x42_0x19->setCurrentIndex(severityMask);

            //statusMask
            quint8 statusMask = udsReadDTCInformation->dtcStatusMask();
            ui->cmbDTCStatusMask0x42_0x19->setCurrentIndex(statusMask);
            break;
        }
        case UdsReadDTCInformation::reportWWHOBDDTCWithPermanentStatus:
        {
            stkWidgetIndex = 11;
            quint8 functionalGroupIdentifier = udsReadDTCInformation->functionalGroupIdentifier();
            ui->cmbFunctionalGroupIdentifier0x55_0x19->setCurrentIndex(functionalGroupIdentifier);
            break;
        }
        case UdsReadDTCInformation::reportUserDefMemoryDTCByStatusMask:
        {
            stkWidgetIndex = 5;

            quint8 dtcStatusMask = udsReadDTCInformation->dtcStatusMask();
            ui->cmbDTCStatusMask0x17_0x19->setCurrentIndex(dtcStatusMask);

            quint8 memSelection = udsReadDTCInformation->memSelection();
            ui->cmbMemorySelection0x17_0x19->setCurrentIndex(memSelection);
            break;
        }
        default:
            stkWidgetIndex = 0;
        }
        ui->stkWidgetReadDTC->setCurrentIndex(stkWidgetIndex);
        break;
    }

    case InOutCtrlByID:
    {
        UdsInputOutputControlByIdentifier *udsInputOutputControlByIdentifier = static_cast<UdsInputOutputControlByIdentifier *>(service);
        if (udsInputOutputControlByIdentifier == nullptr) {
            return;
        }
        fillCommonWidgets(service);

        ui->pteControlState0x2F->blockSignals(true);
        ui->pteControlEnableMask0x2F->blockSignals(true);
        ui->ckControlMaskBits0x2F->blockSignals(true);
        ui->cmbIoControlParameter0x2F->blockSignals(true);

        ui->pteControlState0x2F->setVisible(false);
        ui->labelIoControlParameter0x2F->setVisible(false);
        ui->cmbIoControlParameter0x2F->setVisible(false);
        ui->labelControlEnableMask0x2F->setVisible(false);
        ui->pteControlEnableMask0x2F->setVisible(false);
        ui->ckControlMaskBits0x2F->setChecked(false);



        quint16 dataIdentifier = udsInputOutputControlByIdentifier->dataIdentifier();
        ui->leDataIdentifier0x2F->setText(QString::number(dataIdentifier, 16));

        bool ioControlParameter = udsInputOutputControlByIdentifier->ioControlParameter();
        ui->ckDataIdentifier0x2F->setChecked(ioControlParameter);
        on_ckDataIdentifier0x2F_toggled(ioControlParameter);

        if (ioControlParameter) {
            quint8 controlOptionRecord = udsInputOutputControlByIdentifier->controlOptionRecord();
            ui->cmbIoControlParameter0x2F->setCurrentIndex(controlOptionRecord);
            ui->pteControlState0x2F->setVisible(controlOptionRecord == 3);

            if (controlOptionRecord == 3) {
                QByteArray controlState = udsInputOutputControlByIdentifier->controlState();
                ui->pteControlState0x2F->setPlainText(Utils::Base::formatByteArray(&controlState));
            } else {
                ui->pteControlState0x2F->clear();
            }

            bool isAddControlMask = udsInputOutputControlByIdentifier->addControlMask();
            ui->ckControlMaskBits0x2F->setChecked(isAddControlMask);
            ui->labelControlEnableMask0x2F->setVisible(isAddControlMask);
            ui->pteControlEnableMask0x2F->setVisible(isAddControlMask);
            ui->pteControlEnableMask0x2F->clear();

            if (isAddControlMask) {
                QByteArray controlEnableMask = udsInputOutputControlByIdentifier->controlEnableMask();
                ui->pteControlEnableMask0x2F->setPlainText(Utils::Base::formatByteArray(&controlEnableMask));
            }
        }
        ui->pteControlState0x2F->blockSignals(false);
        ui->pteControlEnableMask0x2F->blockSignals(false);
        ui->ckControlMaskBits0x2F->blockSignals(false);
        ui->cmbIoControlParameter0x2F->blockSignals(false);
        break;
    }

    case RoutineCtrl:
    {
        UdsRoutineControl *udsRoutineControl = static_cast<UdsRoutineControl *>(service);
        if (udsRoutineControl == nullptr) {
            return;
        }
        fillCommonWidgets(service);

        bool isSuppressed = udsRoutineControl->getSuppressPosRspMsgIndicationBit();
        ui->ckSuppressPosRes0x31->setChecked(isSuppressed);

        quint8 subFunction = udsRoutineControl->subFunction();
        ui->cmbRoutineControlType0x31->setCurrentIndex(subFunction);

        quint16 routineIdentifier = udsRoutineControl->routineIdentifier();
        ui->leRoutineIdentifier0x31->setText("0x" + QString::number(routineIdentifier, 16).toUpper());

        QByteArray routineOption = udsRoutineControl->routineControlOptionRecord();
        ui->pteRawData0x31->blockSignals(true);
        if (!routineOption.isEmpty()) {
            ui->pteRawData0x31->setPlainText(Utils::Base::formatByteArray(&routineOption));
        } else {
            ui->pteRawData0x31->clear();
        }
        ui->pteRawData0x31->blockSignals(false);
        break;
    }
    case ReqDownload:
    {
        UdsRequestDownload *udsRequestDownload = static_cast<UdsRequestDownload *>(service);
        if (udsRequestDownload == nullptr) {
            return;
        }
        fillCommonWidgets(service);
        QByteArray requestBytes = udsRequestDownload->requestBytes();

        //ui->pteRawData0x34->blockSignals(true);
        ui->pteRawData0x34->clear();
        if (requestBytes.isEmpty()) {
            return;
        }

        ui->pteRawData0x34->setPlainText(Utils::Base::formatByteArray(&requestBytes));
        //ui->pteRawData0x34->blockSignals(false);
        break;
    }

    case ReqUpload:
    {
        UdsRequestUpload *udsRequestUpload = static_cast<UdsRequestUpload *>(service);
        if (udsRequestUpload == nullptr) {
            return;
        }
        fillCommonWidgets(service);

        QByteArray requestBytes = udsRequestUpload->requestBytes();
        //ui->pteRawData0x35->blockSignals(true);
        ui->pteRawData0x35->clear();
        if (requestBytes.isEmpty()) {
            return;
        }

        ui->pteRawData0x35->setPlainText(Utils::Base::formatByteArray(&requestBytes));
        //ui->pteRawData0x35->blockSignals(false);
        break;
    }

    case TransferData:
    {
        UdsTransferData *udsTransferData = static_cast<UdsTransferData *>(service);
        if (udsTransferData == nullptr) {
            return;
        }
        fillCommonWidgets(service);

        QByteArray requestBytes = udsTransferData->requestBytes();

        //ui->pteRawData0x36->blockSignals(true);
        ui->pteRawData0x36->clear();
        if (requestBytes.isEmpty()) {
            return;
        }

        ui->pteRawData0x36->setPlainText(Utils::Base::formatByteArray(&requestBytes));
        //ui->pteRawData0x36->blockSignals(false);
        break;
    }


    case ReqTransferExit:
    {
        UdsReqTransferExit *udsReqTransferExit = static_cast<UdsReqTransferExit *>(service);
        if (udsReqTransferExit == nullptr) {
            return;
        }
        fillCommonWidgets(service);

        QByteArray requestBytes = udsReqTransferExit->requestBytes();
        //ui->pteRawData0x37->blockSignals(true);
        ui->pteRawData0x37->clear();
        if (requestBytes.isEmpty()) {
            return;
        }

        ui->pteRawData0x37->setPlainText(Utils::Base::formatByteArray(&requestBytes));
        //ui->pteRawData0x37->blockSignals(false);
        break;
    }

    case DelayService:
    {
        UdsDelayService *delayService = static_cast<UdsDelayService *>(service);
        if (nullptr == delayService) {
            return;
        }
        ui->leDelay0xFE->setText(QString::number(delayService->delayMs()));
        fillCommonWidgets(service);
        break;
    }
    case CustomizedService:
    {
        UdsCustomizedService *customerService = static_cast<UdsCustomizedService *>(service);
        if (nullptr == customerService) {
            return;
        }
        fillCommonWidgets(service);
        const QByteArray &rawData = customerService->getRawData();
        qInfo()<<"rawdata"<<rawData;

//        ui->pteRawData0xFF->setPlainText(rawData.toHex(' ').constData());


        ui->ckSuppressPosRes0xFF->setChecked(customerService->getSuppressPosRspMsgIndicationBit());
        break;
    }
    case WriteDataByIDFuncBlock:
    {
        UdsWriteDIDsFunctionBlock *serviceFuncBlock = static_cast<UdsWriteDIDsFunctionBlock *>(service);
        if (nullptr == serviceFuncBlock) {
            return;
        }
        fillCommonWidgets(service);
        updateWriteDataByIdentifiersFuncBlockTableView();
        break;
    }

    case SecurityAccessFunctionBlock:
    {
        UdsSecurityAccessFuncBlock *serviceFuncBlock = dynamic_cast<UdsSecurityAccessFuncBlock *>(service);
        if (nullptr == serviceFuncBlock) {
            return;
        }

        fillCommonWidgets(service);

        //seed type
        //key type
        //script
        /*              index
         * reqSeed 1  --- 0
         * reqSeed 3  --- 1
         * reqSeed 5  --- 2
         * reqSeed 7  --- 3
         */
        quint8 accessType = (serviceFuncBlock->reqSeedType() - 1) / 2;
        if (accessType >= 0 && accessType <= 0x7E) {
            ui->cmbAccessTypeReqSeed0xFC->setCurrentIndex(accessType);
            ui->cmbAccessTypeSendKey0xFC->setCurrentIndex(accessType);
        }

        QByteArray dataRecord = serviceFuncBlock->dataRecord();
        ui->leDataRecord0xFC->setText(Utils::Base::formatByteArray(&dataRecord));

        bool isManual = serviceFuncBlock->isManual();
        quint8 isManuaIndex = isManual ? 0 : 1;
        ui->cmbLoadKeyBy0xFC->setCurrentIndex(isManuaIndex);
        ui->stkWidget0xFC->setCurrentIndex(isManuaIndex);

        QByteArray key = serviceFuncBlock->key();
        ui->leKey0xFC->setText(Utils::Base::formatByteArray(&key));

        QString scriptName = serviceFuncBlock->scriptFileName();
        ui->leScriptFileName0xFC->setText(scriptName);
        int ret = serviceFuncBlock->setScriptFileName(scriptName);
//        setSecurityAccessScriptLoadStatus(ret);

        ui->ckSuppressPosRes0xFC->setChecked(service->getSuppressPosRspMsgIndicationBit());

        break;
    }
    case DownloadFunctionBlock:
    {
        UdsDownloadFuncBlock *serviceFuncBlock = dynamic_cast<UdsDownloadFuncBlock *>(service);
        if (nullptr == serviceFuncBlock) {
            return;
        }

        fillCommonWidgets(service);

        quint8 dataFormatIdentifier = serviceFuncBlock->dataFormatIdentifier();
        quint8 addressAndLengthFormatIdentifier = serviceFuncBlock->addressAndLengthFormatIdentifier();
        ui->cmbDataFormatIdentifier0xFD->setCurrentIndex(dataFormatIdentifier);
        ui->cmbAddressAndLengthFormatIdentifier0xFD->setCurrentIndex(addressAndLengthFormatIdentifier);

        QByteArray address = serviceFuncBlock->memoryAddress();
        QByteArray addressSize = serviceFuncBlock->memorySize();

        qDebug() << "address:" << address.toHex(' ');
        quint8 tmp = 0;
        if (address.isEmpty()) {
            address.append(tmp);
        }
        if (addressSize.isEmpty()) {
            addressSize.append(tmp);
        }
        ui->leMemoryAddress0xFD->setText("0x" + Utils::Base::formatByteArrayWithNoSpace(&address));
        ui->leMemorySize0xFD->setText("0x" + Utils::Base::formatByteArrayWithNoSpace(&addressSize));

        QString fileName = serviceFuncBlock->fileName();
        ui->leBinFileFullName0xFD->setText(fileName);
        break;
    }
    default:
        qDebug() << "default branch fillServiceData";
    }
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::fillCommonWidgets(UdsServiceObject *service)
{
    if (service == nullptr) {
        return;
    }
//    QString requestId = QString("0x%1").arg(service->getRequestID(), 0, 16);
//    QString responseId = QString("0x%1").arg(service->getResponseID(), 0, 16);
//    QString requestId = QString("0x%1").arg(requestid, 0, 16);
//    QString responseId = QString("0x%1").arg(responseid, 0, 16);
    QString requestId = QString("0x%1").arg(qid, 0, 16);
    QString responseId = QString("0x%1").arg(pid, 0, 16);
    QString serviceName = service->serviceName();
    bool phyRequest = service->getPhyRequest();

    switch (service->getType()) {
        case DiagSessionCtrl:
        {
            ui->leReqId0x10->setText(requestId);
            emit ui->leReqId0x10->editingFinished();
            ui->leResponseId0x10->setText(responseId);
            emit  ui->leResponseId0x10->editingFinished();
            ui->leServiceName0x10->setText(serviceName);
            if (phyRequest) {
                ui->rbPhysicalRequest0x10->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x10->setChecked(!phyRequest);
            }
            break;
        }

        case ECU_RESET:
        {
            //get the data and upload to the interface
            ui->leServiceName0x11->setText(serviceName);
            ui->leReqId0x11->setText(requestId);
            emit ui->leReqId0x11->editingFinished();
            ui->leResponseId0x11->setText(responseId);
            emit ui->leResponseId0x11->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x11->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x11->setChecked(!phyRequest);
            }

            break;
        }

        case SecurityAccess:
        {
            ui->leServiceName0x27->setText(serviceName);
            ui->leReqId0x27->setText(requestId);
            emit ui->leReqId0x27->editingFinished();
            ui->leResponseId0x27->setText(responseId);
            emit ui->leResponseId0x27->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x27->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x27->setChecked(!phyRequest);
            }
            break;
        }

        case CommunicationCtrl:
        {
            ui->leServiceName0x28->setText(serviceName);

            ui->leReqId0x28->setText(requestId);
            emit ui->leReqId0x28->editingFinished();
            ui->leResponseId0x28->setText(responseId);
            emit ui->leResponseId0x28->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x28->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x28->setChecked(!phyRequest);
            }
            break;
        }

        case TesterPresent:
        {
            ui->leServiceName0x3E->setText(serviceName);

            ui->leReqId0x3E->setText(requestId);
            emit ui->leReqId0x3E->editingFinished();
            ui->leResponseId0x3E->setText(responseId);
            emit ui->leResponseId0x3E->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x3E->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x3E->setChecked(!phyRequest);
            }
            break;
        }

        case AccessTimeParam:
        {
            ui->leServiceName0x83->setText(serviceName);

            ui->leReqId0x83->setText(requestId);
            emit ui->leReqId0x83->editingFinished();
            ui->leResponseId0x83->setText(responseId);
            emit ui->leResponseId0x83->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x83->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x83->setChecked(!phyRequest);
            }
            break;
        }

        case SecuredDataTransmission:
        {
            ui->leServiceName0x84->setText(serviceName);

            ui->leReqId0x84->setText(requestId);
            emit ui->leReqId0x84->editingFinished();
            ui->leResponseId0x84->setText(responseId);
            emit ui->leResponseId0x84->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x84->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x84->setChecked(!phyRequest);
            }
            break;
        }

        case ControlDTCSetting:
        {
            ui->leServiceName0x85->setText(serviceName);

            ui->leReqId0x85->setText(requestId);
            emit ui->leReqId0x85->editingFinished();
            ui->leResponseId0x85->setText(responseId);
            emit ui->leResponseId0x85->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x85->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x85->setChecked(!phyRequest);
            }

            break;
        }

        case ResponseOnEvent:
        {
            ui->leServiceName0x86->setText(serviceName);

            ui->leReqId0x86->setText(requestId);
            emit ui->leReqId0x86->editingFinished();
            ui->leResponseId0x86->setText(responseId);
            emit ui->leResponseId0x86->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x86->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x86->setChecked(!phyRequest);
            }
            break;

        }

        case LinkCtrl:
        {
            ui->leServiceName0x87->setText(serviceName);

            ui->leReqId0x87->setText(requestId);
            emit ui->leReqId0x87->editingFinished();
            ui->leResponseId0x87->setText(responseId);
            emit ui->leResponseId0x87->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x87->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x87->setChecked(!phyRequest);
            }
            break;
        }

        case ReadDataByID:
        {
            ui->leServiceName0x22->setText(serviceName);
            ui->leReqId0x22->setText(requestId);
            emit ui->leReqId0x22->editingFinished();
            ui->leResponseId0x22->setText(responseId);
            emit ui->leResponseId0x22->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x22->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x22->setChecked(!phyRequest);
            }

            break;
        }

        case ReadMemByAddr:
        {
            ui->leServiceName0x23->setText(serviceName);

            ui->leReqId0x23->setText(requestId);
            emit ui->leReqId0x23->editingFinished();
            ui->leResponseId0x23->setText(responseId);
            emit ui->leResponseId0x23->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x23->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x23->setChecked(!phyRequest);
            }
            break;
        }

        case ReadScaleDataByID:
        {
            ui->leServiceName0x24->setText(serviceName);

            ui->leReqId0x24->setText(requestId);
            emit ui->leReqId0x24->editingFinished();
            ui->leResponseId0x24->setText(responseId);
            emit ui->leResponseId0x24->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x24->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x24->setChecked(!phyRequest);
            }
            break;
        }

        case ReadDataByPeriodicID:
        {
            ui->leServiceName0x2A->setText(serviceName);

            ui->leReqId0x2A->setText(requestId);
            emit ui->leReqId0x2A->editingFinished();
            ui->leResponseId0x2A->setText(responseId);
            emit ui->leResponseId0x2A->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x2A->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x2A->setChecked(!phyRequest);
            }
            break;
        }

        case DynamicDefDataID:
        {
            ui->leServiceName0x2C->setText(serviceName);

            ui->leReqId0x2C->setText(requestId);
            emit ui->leReqId0x2C->editingFinished();
            ui->leResponseId0x2C->setText(responseId);
            emit ui->leResponseId0x2C->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x2C->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x2C->setChecked(!phyRequest);
            }
            break;
        }

        case WriteDataByID:
        {
            ui->leServiceName0x2E->setText(serviceName);

            ui->leReqId0x2E->setText(requestId);
            emit ui->leReqId0x2E->editingFinished();
            ui->leResponseId0x2E->setText(responseId);
            emit ui->leResponseId0x2E->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x2E->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x2E->setChecked(!phyRequest);
            }
            break;
        }

        case WriteMemByAddr:
        {
            ui->leServiceName0x3D->setText(serviceName);

            ui->leReqId0x3D->setText(requestId);
            emit ui->leReqId0x3D->editingFinished();
            ui->leResponseId0x3D->setText(responseId);
            emit ui->leResponseId0x3D->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x3D->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x3D->setChecked(!phyRequest);
            }
            break;
        }

        case ClearDiagInfo:
        {
            ui->leServiceName0x14->setText(serviceName);

            ui->leReqId0x14->setText(requestId);
            emit ui->leReqId0x14->editingFinished();
            ui->leResponseId0x14->setText(responseId);
            emit ui->leResponseId0x14->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x14->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x14->setChecked(!phyRequest);
            }
            break;
        }

        case ReadDTCInfo:
        {
            ui->leServiceName0x19->setText(serviceName);
            ui->leReqId0x19->setText(requestId);
            emit ui->leReqId0x19->editingFinished();
            ui->leResponseId0x19->setText(responseId);
            emit ui->leResponseId0x19->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x19->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x19->setChecked(!phyRequest);
            }
            break;
        }

        case InOutCtrlByID:
        {
            ui->leServiceName0x2F->setText(serviceName);
            ui->leReqId0x2F->setText(requestId);
            emit ui->leReqId0x2F->editingFinished();
            ui->leResponseId0x2F->setText(responseId);
            emit ui->leResponseId0x2F->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x2F->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x2F->setChecked(!phyRequest);
            }
            break;
        }

        case RoutineCtrl:
        {
            ui->leServiceName0x31->setText(serviceName);
            ui->leReqId0x31->setText(requestId);
            emit ui->leReqId0x31->editingFinished();
            ui->leResponseId0x31->setText(responseId);
            emit ui->leResponseId0x31->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x31->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x31->setChecked(!phyRequest);
            }
            break;
        }
        case ReqDownload:
        {
            ui->leServiceName0x34->setText(serviceName);

            ui->leReqId0x34->setText(requestId);
            emit ui->leReqId0x34->editingFinished();
            ui->leResponseId0x34->setText(responseId);
            emit ui->leResponseId0x34->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x34->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x34->setChecked(!phyRequest);
            }
            break;
        }

        case ReqUpload:
        {
            ui->leServiceName0x35->setText(serviceName);

            ui->leReqId0x35->setText(requestId);
            emit ui->leReqId0x35->editingFinished();
            ui->leResponseId0x35->setText(responseId);
            emit ui->leResponseId0x35->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x35->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x35->setChecked(!phyRequest);
            }
            break;
        }

        case TransferData:
        {
            ui->leServiceName0x36->setText(serviceName);

            ui->leReqId0x36->setText(requestId);
            emit ui->leReqId0x36->editingFinished();
            ui->leResponseId0x36->setText(responseId);
            emit ui->leResponseId0x36->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x36->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x36->setChecked(!phyRequest);
            }
            break;
        }


        case ReqTransferExit:
        {
            ui->leServiceName0x37->setText(serviceName);

            ui->leReqId0x37->setText(requestId);
            emit ui->leReqId0x37->editingFinished();
            ui->leResponseId0x37->setText(responseId);
            emit ui->leResponseId0x37->editingFinished();
            if (phyRequest) {
                ui->rbPhysicalRequest0x37->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0x37->setChecked(!phyRequest);
            }
            break;
        }

        case DelayService:
        {
            ui->leServiceName0xFE->setText(serviceName);
            break;
        }
        case CustomizedService:
        {
            ui->leReqId0xFF->setText(requestId);
            emit ui->leReqId0xFF->editingFinished();
            ui->leResponseId0xFF->setText(responseId);
            emit ui->leResponseId0xFF->editingFinished();
            ui->leServiceName0xFF->setText(serviceName);
            if (phyRequest) {
                ui->rbPhysicalRequest0xFF->setChecked(phyRequest);
            } else {
                ui->rbFunctionalRequest0xFF->setChecked(!phyRequest);
            }
            break;
        }
        case WriteDataByIDFuncBlock:
        {
            ui->leReqId0xFB->setText(requestId);
            ui->leResponseId0xFB->setText(responseId);
            ui->leServiceName0xFB->setText(serviceName);
            break;
        }

        case SecurityAccessFunctionBlock:
        {
            ui->leReqId0xFC->setText(requestId);
            ui->leResponseId0xFC->setText(responseId);
            ui->leServiceName0xFC->setText(serviceName);
            break;
        }
        case DownloadFunctionBlock:
        {
            ui->leReqId0xFD->setText(requestId);
            ui->leResponseId0xFD->setText(responseId);
            ui->leServiceName0xFD->setText(serviceName);
            break;
        }
        default:
            qDebug() << "default branch fillServiceData";
    }

}
