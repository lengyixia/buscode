#include "diagnosticwindow.h"
#include "ui_diagnosticWindow.h"
#include "connobject.h"
#include "wizbus_basic_c++.h"
#include "wizbus_dolin.h"

#include <QClipboard>
/// @date: 2023.08.30 change by name
/// @brief:
///

extern int m_udsResult;
void DiagnosticWindow::traceTblContextCopy()
{
    QString clipboardString;
    QModelIndexList selectedIndexes = ui->udsTraceTblView->selectionModel()->selectedIndexes();

    if(selectedIndexes.isEmpty())
        return;

    for (int i = 0; i < selectedIndexes.count(); ++i) {
        QModelIndex current = selectedIndexes[i];
        QString displayText;

        if ((current.parent().isValid())&&(current.column() == 0))	// child item
            displayText.append("\t");

        displayText.append(current.data(Qt::DisplayRole).toString());

        // If there exists another column beyond this one.
        if (i + 1 < selectedIndexes.count()) {
            QModelIndex next = selectedIndexes[i+1];

            // If the column is on different row, the clipboard should take note.
            if ((next.parent() != current.parent()) || (next.row() != current.row())) {
                displayText.append("\n");
            }
            else {
                // Otherwise append a column separator.
                displayText.append("\t");
            }
        }
        clipboardString.append(displayText);
    }

    QApplication::clipboard()->setText(clipboardString);
}

void DiagnosticWindow::handleServiceAdded(int row)
{
    QModelIndex rootIndex = m_model->index(0, 0, QModelIndex());
    if (!rootIndex.isValid())
        return;
    QModelIndex index = m_model->index(row, 0, rootIndex);
    if (!index.isValid())
        return;

    UdsServiceObject *service = static_cast<UdsServiceObject *>(index.internalPointer());
    if (service == nullptr) {
        return ;
    }

    m_curService = service;

    fillServiceData(service);

    int idx = m_udsWidgetTable[service->getType()];
    ui->udsServiceSubWidget->setCurrentIndex(idx);


    ui->udsServiceManageTreeView->setCurrentIndex(index);
    ui->udsServiceManageTreeView->expandAll();
}

void DiagnosticWindow::handleNewDataInTraceTblView()
{
    QTimer::singleShot(10, [=](){
        ui->udsTraceTblView->scrollToBottom();
    });
}

void DiagnosticWindow::handleReadDTCInformationDTCBytesExtDataRecordChanged()
{
    if (ui->cmbDTCBytesHighExtDataRecord0x19 == nullptr)
    {
        return;
    }
    quint8 high = ui->cmbDTCBytesHighExtDataRecord0x19->currentIndex();
    quint8 middle = ui->cmbDTCBytesMediumExtDataRecord0x19->currentIndex();
    quint8 low = ui->cmbDTCBytesLowExtDataRecord0x19->currentIndex();

    QByteArray dtcBytes;
    dtcBytes.append(high);
    dtcBytes.append(middle);
    dtcBytes.append(low);

    UdsReadDTCInformation *service = static_cast<UdsReadDTCInformation *>(m_curService);
    if (service == nullptr) {
        return;
    }
    service->setDtcMaskRecord(dtcBytes);
}

void DiagnosticWindow::handleRequestIdEditingFinished()
{
    QLineEdit *le = static_cast<QLineEdit *>(sender());
    if (le == nullptr) {
        return;
    }
    bool ok = false;
    quint32 id = le->text().toUInt(&ok, 16);
    if (!ok) {
        return;
    }
    UdsServiceObject *service = getCurrentUdsService();
    if (nullptr != service) {
        service->setRequestID(id);
        service->setReqIdCustomized(true); //wj
        fillPteRawDataDisplay(service);
    }
}

void DiagnosticWindow::handleResponseIdEditingFinished()
{
    QLineEdit *le = static_cast<QLineEdit *>(sender());
    if (le == nullptr) {
        return;
    }
    bool ok = false;
    quint32 id = le->text().toUInt(&ok, 16);
    if (!ok) {
        return;
    }
    UdsServiceObject *service = getCurrentUdsService();
    if (nullptr != service) {
        service->setResponseID(id);
    }
}

void DiagnosticWindow::handleServiceNameChanged()
{
    QLineEdit *sender = static_cast<QLineEdit *>(QObject::sender());
    if (nullptr == sender) {
        return;
    }

    QString newName = sender->text();
    if (newName.isEmpty()) {
        return;
    }

    if (nullptr != m_curService) {
        m_curService->setServiceName(newName);
    }
    emit m_model->dataChanged(m_curModelIndex, m_curModelIndex);
}

void DiagnosticWindow::handleSuppressPosResChanged(bool checked)
{
    UdsServiceObject *service = getCurrentUdsService();
    if (nullptr == service)
        return;
    UdsSecurityAccess *securityAcess = static_cast<UdsSecurityAccess*>(service);
    service->setSuppressPosRspMsgIndicationBit(checked);
    fillServiceData(service);
}

void DiagnosticWindow::handleAllServicesSent()
{
    if (m_testerPresentSettings->isEnabled()) {
        m_testerPresentSettings->stopSend();
    }

    if (m_curService == nullptr) {
        return;
    }
    if (m_tplayerType == UDSTPType::UDSOverIP) {
        emit sigCloseDoiPConnection();
    }
    m_serviceListState = STOPPED;
    QString launch = tr("Launch");
    ui->udsServiceManageTreeView->setEnabled(true);
    /// @date: 2023.10.11 change by ly
    /// @brief:replace action by pushbutton
    ui->setting->setEnabled(true);
    ui->load->setEnabled(true);
//    cfgWindow->setEnabled(true);
//    loadCddWindow->setEnabled(true);
    switch (m_curService->getType()) {
        case ServiceGroup:
            ui->pbLaunchGroupServices->setText("Launch Group");
            break;
        case DiagSessionCtrl:
            ui->pbLaunchService0x10->setText(launch);
            break;
        case ECU_RESET:
            ui->pbLaunchService0x11->setText(launch);
            break;
        case SecurityAccess:
            ui->pbLaunchService0x27->setText(launch);
            break;
        case CommunicationCtrl:
            ui->pbLaunchService0x28->setText(launch);
            break;
        case TesterPresent:
            ui->pbLaunchService0x3E->setText(launch);
            break;
        case AccessTimeParam:
            ui->pbLaunchService0x83->setText(launch);
            break;
        case SecuredDataTransmission:
            ui->pbLaunchService0x84->setText(launch);
            break;
        case ControlDTCSetting:
            ui->pbLaunchService0x85->setText(launch);
            break;
        case ResponseOnEvent:
            ui->pbLaunchService0x86->setText(launch);
            break;
        case LinkCtrl:
            ui->pbLaunchService0x87->setText(launch);
            break;
        case ReadDataByID:
            ui->pbLaunchService0x22->setText(launch);
            break;
        case ReadMemByAddr:
            ui->pbLaunchService0x23->setText(launch);
            break;
        case ReadScaleDataByID:
            ui->pbLaunchService0x24->setText(launch);
            break;
        case ReadDataByPeriodicID:
            ui->pbLaunchService0x2A->setText(launch);
            break;
        case DynamicDefDataID:
            ui->pbLaunchService0x2C->setText(launch);
            break;
        case WriteDataByID:
            ui->pbLaunchService0x2E->setText(launch);
            break;
        case WriteMemByAddr:
            ui->pbLaunchService0x3D->setText(launch);
            break;
        case ClearDiagInfo:
            ui->pbLaunchService0x14->setText(launch);
            break;
        case ReadDTCInfo:
            ui->pbLaunchService0x19->setText(launch);
            break;
        case InOutCtrlByID:
            ui->pbLaunchService0x2F->setText(launch);
            break;
        case RoutineCtrl:
            ui->pbLaunchService0x31->setText(launch);
            break;
        case ReqDownload:
            ui->pbLaunchService0x34->setText(launch);
            break;
        case ReqUpload:
            ui->pbLaunchService0x35->setText(launch);
            break;
        case TransferData:
            ui->pbLaunchService0x36->setText(launch);
            break;
        case ReqTransferExit:
            ui->pbLaunchService0x37->setText(launch);
            break;
        case WriteDataByIDFuncBlock:
            ui->pbLaunchService0xFB->setText(launch);
            break;
        case SecurityAccessFunctionBlock:
            ui->pbLaunchService0xFC->setText(launch);
            break;
        case DownloadFunctionBlock:
            ui->pbLaunchService0xFD->setText(launch);
            break;
        case DelayService:
            ui->pbLaunchService0xFE->setText(launch);
            break;
        case CustomizedService:
            ui->pbLaunchService0xFF->setText(launch);
            break;
        default:
            break;
    }
}

void DiagnosticWindow::handleLaunchService()
{
    // 1. check connect state
    // 2. write back state
    // 3. model send service
    /// @date: 2023.08.30 change by ly
    /// @brief:获取端口连接的信号，通过connobject单例中通道是否绑定的结果判定是否连接
    ///        如果绑定端口只有一个（不为空，已连接），但是选择错误，则提示通过界面重新选择
//    if (m_tplayerType == UDSOverCan && !messageBoxInfoDevIsConnected()) {
//        return;
//    }

    if (!m_busname.isEmpty())
    {
        m_udsResult = wbSetDoCanRecvDataCallBackObj(m_busname.toLatin1().data(),std::bind(&DiagnosticWindow::updatedata,this,std::placeholders::_1,std::placeholders::_2));
        wbSetDoLinRecvDataCallBackObj(m_busname.toLatin1().data(),
                                      std::bind(&DiagnosticWindow::updateLINdata,this,
                                      std::placeholders::_1,std::placeholders::_2,std::placeholders::_3,std::placeholders::_4));
    }
    else
    {
        emit showdatalen();
        return;
    }

    QPushButton *pb = qobject_cast<QPushButton*>(QObject::sender());
    if (pb == nullptr) {
        return;
    }
    static QString initState = pb->text();
    if (pb->text() != "Stop") {
        initState = pb->text();
    }
    if (m_serviceListState == STOPPED) {
        m_serviceListState = RUNNING;
        pb->setText("Stop");
        m_udsTraceModel->clearData();
        //move to model start
        if (m_tplayerType == UDSTPType::UDSOverCan) {
            class ISO15765 *setting = qobject_cast<class ISO15765 *>(m_tplayer);
            if (setting != nullptr) {
                setting->setSettings(*m_isotpSettings);
            }
        }
        QByteArray rawData;
        m_curItem->itemData()->sendCmd(rawData);
        qDebug() << __LINE__ << rawData;
        //move to model end
        m_model->launchService(m_curItem);
        ui->udsServiceManageTreeView->setEnabled(false);
        /// @date: 2023.10.11 change by ly
        /// @brief:replace action by pushbutton
        ui->setting->setEnabled(false);
        ui->load->setEnabled(false);
//        cfgWindow->setEnabled(false);     //blocked
//        loadCddWindow->setEnabled(false);
        // move to model
        if (m_curService != nullptr && (m_curService->getType() == ServiceGroup) && m_testerPresentSettings->isEnabled()) {
            m_testerPresentSettings->startSend();
        }

    } else {
        m_serviceListState = STOPPED;
        pb->setText(initState);
        m_model->stopLaunchService();
        ui->udsServiceManageTreeView->setEnabled(true);
//        cfgWindow->setEnabled(true);    // blocked
//        loadCddWindow->setEnabled(true);
        if (m_curService != nullptr && (m_curService->getType() == ServiceGroup) && m_testerPresentSettings->isEnabled()) {
            m_testerPresentSettings->stopSend();
        }
    }
}

void DiagnosticWindow::handleReadDTCInformationSpecificBits(int index, bool checked)
{
    switch(index) {
    case 0:
        ui->cbDTCStatusMaskBit0->setChecked(checked);
        ui->cbDTCStatusMaskBit0_0x17_0x19->setChecked(checked);
        ui->cbDTCStatusMaskBit0_0x42_0x19->setChecked(checked);
        ui->cbDTCStatusMaskSeverityBit0->setChecked(checked);
        break;
    case 1:
        ui->cbDTCStatusMaskBit1->setChecked(checked);
        ui->cbDTCStatusMaskBit1_0x17_0x19->setChecked(checked);
        ui->cbDTCStatusMaskBit1_0x42_0x19->setChecked(checked);
        ui->cbDTCStatusMaskSeverityBit1->setChecked(checked);
        break;
    case 2:
        ui->cbDTCStatusMaskBit2->setChecked(checked);
        ui->cbDTCStatusMaskBit2_0x17_0x19->setChecked(checked);
        ui->cbDTCStatusMaskBit2_0x42_0x19->setChecked(checked);
        ui->cbDTCStatusMaskSeverityBit2->setChecked(checked);
        break;
    case 3:
        ui->cbDTCStatusMaskBit3->setChecked(checked);
        ui->cbDTCStatusMaskBit3_0x17_0x19->setChecked(checked);
        ui->cbDTCStatusMaskBit3_0x42_0x19->setChecked(checked);
        ui->cbDTCStatusMaskSeverityBit3->setChecked(checked);
        break;
    case 4:
        ui->cbDTCStatusMaskBit4->setChecked(checked);
        ui->cbDTCStatusMaskBit4_0x17_0x19->setChecked(checked);
        ui->cbDTCStatusMaskBit4_0x42_0x19->setChecked(checked);
        ui->cbDTCStatusMaskSeverityBit4->setChecked(checked);
        break;
    case 5:
        ui->cbDTCStatusMaskBit5->setChecked(checked);
        ui->cbDTCStatusMaskBit5_0x17_0x19->setChecked(checked);
        ui->cbDTCStatusMaskBit5_0x42_0x19->setChecked(checked);
        ui->cbDTCStatusMaskSeverityBit5->setChecked(checked);
        break;
    case 6:
        ui->cbDTCStatusMaskBit6->setChecked(checked);
        ui->cbDTCStatusMaskBit6_0x17_0x19->setChecked(checked);
        ui->cbDTCStatusMaskBit6_0x42_0x19->setChecked(checked);
        ui->cbDTCStatusMaskSeverityBit6->setChecked(checked);
        break;
    case 7:
        ui->cbDTCStatusMaskBit7->setChecked(checked);
        ui->cbDTCStatusMaskBit7_0x17_0x19->setChecked(checked);
        ui->cbDTCStatusMaskBit7_0x42_0x19->setChecked(checked);
        ui->cbDTCStatusMaskSeverityBit7->setChecked(checked);
        break;
    default:
        return;
    }
}

void DiagnosticWindow::handleReadDTCInformationMaskBits(int index, bool checked)
{
    handleReadDTCInformationSpecificBits(index, checked);
    quint8 mask = ui->cmbDTCStatusMask0x19->currentIndex();

    if (checked) {
        mask |= (1 << index);
    } else {
        mask &= ~(1 << index);
    }

    ui->cmbDTCStatusMask0x19->setCurrentIndex(mask);
    ui->cmbDTCStatusMaskSeverity0x19->setCurrentIndex(mask);
    ui->cmbDTCStatusMask0x17_0x19->setCurrentIndex(mask);
    ui->cmbDTCStatusMask0x42_0x19->setCurrentIndex(mask);
}

void DiagnosticWindow::handleDTCBytesChanged()
{
    quint8 high = ui->cmbDTCBytesHigh0x04_0x19->currentIndex();
    quint8 middle = ui->cmbDTCBytesMedium0x04_0x19->currentIndex();
    quint8 low = ui->cmbDTCBytesLow0x04_0x19->currentIndex();

    QByteArray dtcBytes;
    dtcBytes.append(high);
    dtcBytes.append(middle);
    dtcBytes.append(low);

    UdsReadDTCInformation *service = static_cast<UdsReadDTCInformation *>(m_curService);
    if (service == nullptr) {
        return;
    }
    service->setDtcMaskRecord(dtcBytes);
    fillPteRawDataDisplay(service);
}

void DiagnosticWindow::handleReadDTCInformationDTCBytesSnapShotRecordChanged()
{
    quint8 high = ui->cmbDTCBytesHigh0x04_0x19->currentIndex();
    quint8 middle = ui->cmbDTCBytesMedium0x04_0x19->currentIndex();
    quint8 low = ui->cmbDTCBytesLow0x04_0x19->currentIndex();

    QByteArray dtcBytes;
    dtcBytes.append(high);
    dtcBytes.append(middle);
    dtcBytes.append(low);

    UdsReadDTCInformation *service = static_cast<UdsReadDTCInformation *>(m_curService);
    if (service == nullptr) {
        return;
    }
    service->setDtcMaskRecord(dtcBytes);
}

void DiagnosticWindow::handleDTCSeverityMaskToggled(int index, bool checked)
{
    switch(index) {
    case 0:
        ui->cbDTCSeverityMaskBit0->setChecked(checked);
        ui->cbDTCSeverityMaskBit0_0x42->setChecked(checked);
        break;
    case 1:
        ui->cbDTCSeverityMaskBit1->setChecked(checked);
        ui->cbDTCSeverityMaskBit1_0x42->setChecked(checked);
        break;
    case 2:
        ui->cbDTCSeverityMaskBit2->setChecked(checked);
        ui->cbDTCSeverityMaskBit2_0x42->setChecked(checked);
        break;
    case 3:
        ui->cbDTCSeverityMaskBit3->setChecked(checked);
        ui->cbDTCSeverityMaskBit3_0x42->setChecked(checked);
        break;
    case 4:
        ui->cbDTCSeverityMaskBit4->setChecked(checked);
        ui->cbDTCSeverityMaskBit4_0x42->setChecked(checked);
        break;
    case 5:
        ui->cbDTCSeverityMaskBit5->setChecked(checked);
        ui->cbDTCSeverityMaskBit5_0x42->setChecked(checked);
        break;
    case 6:
        ui->cbDTCSeverityMaskBit6->setChecked(checked);
        ui->cbDTCSeverityMaskBit6_0x42->setChecked(checked);
        break;
    case 7:
        ui->cbDTCSeverityMaskBit7->setChecked(checked);
        ui->cbDTCSeverityMaskBit7_0x42->setChecked(checked);
        break;
    default:
        return;
    }

    quint8 mask = ui->cmbDTCSeverityMask0x19->currentIndex();
    if (checked) {
        mask |= (1 << index);
    } else {
        mask &= ~(1 << index);
    }

    ui->cmbDTCSeverityMask0x19->setCurrentIndex(mask);
    ui->cmbDTCSeverityMask0x42_0x19->setCurrentIndex(mask);

    //update mask
}

void DiagnosticWindow::handReadDataIdentifiersResponse(const UdsLogFormat &response)
{
    UdsReadDataByIdentifier *service = qobject_cast<UdsReadDataByIdentifier *>(response.service);
    if (nullptr == service) {
        return;
    }
    QList<DIDInfo> identifiers = service->getDataIdentifiers();
    QString strResponse = Utils::Base::formatByteArrayWithNoSpace(&response.data);
    QList<quint16> didList;
    QHash<quint16, int> didIndexTable;
    QHash<quint16, QString> didValue;

    for (auto item : identifiers) {
        QString itemStr = QString("%1").arg(item.did, 4, 16, QLatin1Char('0')).toUpper();
        int index = strResponse.indexOf(itemStr, 0, Qt::CaseInsensitive);
        if (index != -1) {
            didIndexTable.insert(item.did, index);
            didList.append(item.did);
        }
    }

    for (int i = 0; i < didList.size(); i++) {
        quint16 curDid = didList.at(i);
        quint16 nextDid;
        int len = -1;
        if ((i + 1) < didList.size()) {
            nextDid = didList.at(i + 1);
            len = didIndexTable[nextDid] - didIndexTable[curDid] - 4;
        }

        int pos = didIndexTable[curDid] + 4;
        QString value = strResponse.mid(pos, len);
        didValue.insert(curDid, value);
    }

    for (auto &item : identifiers) {
        item.value = didValue[item.did];
    }

    service->setDataIdentifiers(identifiers);
    fillServiceData(service);
}
