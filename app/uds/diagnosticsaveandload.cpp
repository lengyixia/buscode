#include "diagnosticwindow.h"
#include "ui_diagnosticWindow.h"
#include "udsservicefactory.h"
#include "diagnosticsettingdialog.h"
#include "ui_diagnosticsettingdialog.h"
#include "cdddata.h"
/// @date: 2023.08.30 change by name
/// @brief:
void DiagnosticWindow::feedbackConfig(int idx, int seqNumber)
{
//    m_sectionConfig.clearBlock();
    feedbackDoIPConfig();
    feedbackIsotpConfig();
    feedbackUdsConfig();
    feedbackGeneralSetting();
    feedbackCfgConfig();
    feedbackTesterPresentConfig();
}


void DiagnosticWindow::feedbackGeneralSetting()
{
    QString sectionName = QString("UDS_GeneralSetting");
//    IniNode &section = m_sectionConfig[sectionName];
//    section["CddFilePath"] = m_settingDialog->getCddFileName();
//    section["Interface"] = QString::number(m_settingDialog->getInterface());
}

void DiagnosticWindow::feedbackCfgConfig()
{
    QString sectionName = QString("UDS_CfgFilePath");
//    IniNode &section = m_sectionConfig[sectionName];
//    section["CfgFilePath"] = m_settingDialog->getCfgFileName();
}

void DiagnosticWindow::feedbackDoIPConfig()
{
    if (m_tplayerType == UDSOverIP) {
        QString sectionName = QString("UDS_DOIPSetting");
//        IniNode &section = m_sectionConfig[sectionName];
////        section["NetInterface"] = QString::number(m_doip->getInterfaceIndex());
//        section["SourceAddress"] =QString("0x") + QString::number(m_doip->getSourceAddress(), 16);
//        section["TargetAddress"] =QString("0x") + QString::number(m_doip->getTargetAddress(), 16);
    }
}

void DiagnosticWindow::initReadDIDService()
{
    m_readDIDModel->setHeaderData(0, Qt::Horizontal, tr("Index"));
    m_readDIDModel->setHeaderData(1, Qt::Horizontal, tr("ID"));
    m_readDIDModel->setHeaderData(2, Qt::Horizontal, tr("Value"));
    /// @date: 2023.10.10 change by ly
    /// @brief:can not find in ui
//    ui->tblViewDataIdentifierList0x22->setModel(m_readDIDModel);
    connect(m_readDIDModel, &QStandardItemModel::dataChanged, [&](const QModelIndex &topLeft, const QModelIndex &bottomRight, const QVector<int> &roles) {
        //m_readDIDModel->removeRow can't emit dataChanged signala
        Q_UNUSED(topLeft);
        Q_UNUSED(bottomRight);
        Q_UNUSED(roles);
        handleReadDataIdentifierModelDataChanged();
    });
}

void DiagnosticWindow::fillGeneralSetting(QString fileName, int interfaceIndex)
{
    m_settingDialog->fillGeneralSettings(fileName, interfaceIndex);
}

void  DiagnosticWindow::fillDoIPSettings()
{
    if (m_tplayerType == UDSOverIP) {
//        ui->leTxReqId->setText(QString("0x") + QString::number(m_doip->getTargetAddress(), 16));
//        ui->leRxId->setText(QString("0x") + QString::number(m_doip->getSourceAddress(), 16));
//        ui->cmbNetWorkInterfaces->setCurrentIndex(m_doip->getInterfaceIndex());
//        on_cmbNetWorkInterfaces_currentIndexChanged(m_doip->getInterfaceIndex());
    }
}

void DiagnosticWindow::feedbackIsotpConfig()
{
    if (m_tplayerType == UDSOverCan) {
        QString sectionName = QString("UDS_ISO15765");
//        IniNode &section = m_sectionConfig[sectionName];

//        //follow the class ISO15765Settings members in order prot_iso15765.h, or you will be lost.
//        //TX
//        section["rxFcId"] = QString("0x") + QString::number(m_isotpSettings->rxFcId, 16);
//        section["isTxExtIdIncluded"] = QString::number(m_isotpSettings->isTxExtIdIncluded, 10);
//        section["txExtId"] = QString("0x") + QString::number(m_isotpSettings->txExtId, 16);

//        section["isRxFcExtIdIncluded"] = QString::number(m_isotpSettings->isRxFcExtIdIncluded, 10);
//        section["rxFcExtId"] = QString("0x") + QString::number(m_isotpSettings->rxFcExtId, 16);

//        section["isTxFramePadding"] = QString::number(m_isotpSettings->isTxFramePadding, 10);
//        section["txFramingPaddingValue"] = QString::number(m_isotpSettings->txFramingPaddingValue, 16);

//        section["isOverwriteRxFcStMin"] = QString::number(m_isotpSettings->isOverwriteRxFcStMin, 10);
//        section["stMinValue"] = QString::number(m_isotpSettings->stMinValue, 16);

//        section["isTxOnlyIsotpMsgDisplayed"] = QString::number(m_isotpSettings->isTxOnlyIsotpMsgDisplayed, 10);

//        //RX
//        section["rxId"] = QString("0x") + QString::number(m_isotpSettings->rxId, 16);
//        section["rxIdMask"] = QString("0x") + QString::number(m_isotpSettings->rxIdMask, 16);
//        section["isRxExtIdIncluded"] = QString::number(m_isotpSettings->isRxExtIdIncluded, 10);

//        section["rxExtId"] = QString("0x") + QString::number(m_isotpSettings->rxExtId, 16);
//        section["rxExtIdMask"] = QString("0x") + QString::number(m_isotpSettings->rxExtIdMask, 16);

//        section["isRxOnlyIsotpMsgDisplayed"] = QString::number(m_isotpSettings->isRxOnlyIsotpMsgDisplayed, 10);

//        //TX FLW CTRL
//        section["txFcId"] = QString("0x") + QString::number(m_isotpSettings->txFcId, 16);

//        section["isTxFcExtIdIncluded"] = QString::number(m_isotpSettings->isTxFcExtIdIncluded, 10);
//        section["txFcExtId"] = QString("0x") + QString::number(m_isotpSettings->txFcExtId, 16);
//        section["isTxFcPadding"] = QString::number(m_isotpSettings->isTxFcPadding, 10);
//        section["txFcPaddingValue"] = QString::number(m_isotpSettings->txFcPaddingValue, 16);


//        section["txFcFsValue"] =QString::number( m_isotpSettings->txFcFsValue, 10);
//        section["txFcBlockSize"] = QString::number(m_isotpSettings->txFcBlockSize, 16);
//        section["txFcStMin"] = QString::number(m_isotpSettings->txFcStMin, 16);

//        section["txFcFsValue"] =QString::number( m_isotpSettings->txFcFsValue, 10);
//        section["txFcBlockSize"] = QString::number(m_isotpSettings->txFcBlockSize, 16);
//        section["txFcStMin"] = QString::number(m_isotpSettings->txFcStMin, 16);

    }
}

void DiagnosticWindow::feedbackUdsConfig()
{
    QList<ServiceTreeItem *> pGroupItemList = m_model->getGroupServiceList();
    QList<UdsServiceObject *> pServiceList;
    QString prefix = "UDS_";
    int serviceNum = 0; //in the ini file, the number of each group is not independent and needs to be recorded
    for (int i = 0; i < pGroupItemList.size()-1; i++) { //last group is '+ New Group',does not need to be processed
        //due to the addition of multiple groups of functionality, the previous additions need to be removed
        pServiceList.clear();
        QString sectionName = prefix + "GROUPS";
//        IniNode &section = m_sectionConfig[sectionName];
//        for(auto serviceItem : pGroupItemList[i]->childItems()) {
//            if(serviceItem->itemData()->getType() != ADD_NEW_SERVICE) {
//                pServiceList.append(dynamic_cast<UdsServiceObject *>(serviceItem->itemData()));
//            }
//        }
//        QString sectionGroupName;
//        sectionGroupName = prefix + QString("GROUP_%1").\
//                arg(i, 4, 10, QChar('0'));

//        IniNode &sectionGroup = section[sectionGroupName];
//        GroupServiceObject *groupService = dynamic_cast<GroupServiceObject *>(pGroupItemList[i]->itemData());
//        sectionGroup["GROUP_NAME"] = groupService->serviceName();
//        sectionGroup["INTERVALS"] = QString::number(groupService->serviceIntervals(), 10);
//        for (int j = 0; j < pServiceList.size(); j++) {
//            QString sectionServiceName;
//            sectionServiceName = prefix + QString("SERVICE_%1").\
//                    arg(serviceNum++, 4, 10, QChar('0'));
//            IniNode &sectionService = sectionGroup[sectionServiceName];
//            quint8 serviceId = static_cast<quint8>(pServiceList.at(j)->getType());
//            quint32 requestId = pServiceList.at(j)->getRequestID();
//            quint32 responseId = pServiceList.at(j)->getResponseID();
//            QByteArray rawData = pServiceList.at(j)->getRawData();

//            sectionService["SERVICE_ID"] = QString("0x") + QString::number(serviceId, 16);
//            sectionService["REQUEST_ID"] = QString("0x") + QString::number(requestId, 16);
//            sectionService["RESPONSE_ID"] = QString("0x") + QString::number(responseId, 16);
//            sectionService["RAWDATA"] = Utils::Base::formatByteArray(&rawData);
//            sectionService["SERVICE_NAME"] = pServiceList.at(j)->serviceName();
//            sectionService["ENABLED"] = QString::number(pServiceList.at(j)->isEnabled(), 10);
//            sectionService["PHYSCIAL_REQUEST"] = QString::number(pServiceList.at(j)->getPhyRequest(), 10);
//            sectionService["SUPPRESS_POSTIVE_RESPONSE"] = QString::number(pServiceList.at(j)->getSuppressPosRspMsgIndicationBit());
//        }
    }
}

void DiagnosticWindow::feedbackTesterPresentConfig()
{
    QString sectionName = QString("UDS_TESTERPRESENT");

//    IniNode &section = m_sectionConfig[sectionName];

//    section["REQUEST_ID"] = QString::number(m_testerPresentSettings->getRequestID(), 16);
//    section["RESPONSE_ID"] = QString::number(m_testerPresentSettings->getResponseID(), 16);
//    section["IS_ENABLED"] =  QString::number(m_testerPresentSettings->isEnabled(), 10);
//    section["PHYSCIAL_REQUEST"] = QString::number(m_testerPresentSettings->getPhyRequest(), 10);
//    section["INTERVAL"] =  QString::number(m_testerPresentSettings->getInterval(), 10);
//    section["SUBFUNCTION_INDEX"] = QString::number(m_testerPresentSettings->getSubFunction(), 10);
//    section["SUPPRESS_POSITIVE_RESPONSE"] = QString::number(m_testerPresentSettings->getSuppressPosRspMsgIndicationBit(), 10);
//    QByteArray rawData = m_testerPresentSettings->getRawData();
//    section["RAW_DATA"] = Utils::Base::formatByteArray(&rawData);
}

void DiagnosticWindow::fillConfig()
{
    QStringList attr;
//    m_sectionConfig.getChildName(attr);

//    for (int i = 0; i < attr.size(); i++) {
//        if (attr.at(i).contains("ISO15765")) {
//            bool ok;
//            IniNode &section = m_sectionConfig[attr[i]];
//            //TX
//            m_isotpSettings->rxFcId = section["rxFcId"].data().toUInt(&ok, 16);
//            m_isotpSettings->isTxExtIdIncluded = section["isTxExtIdIncluded"].data().toUInt(&ok, 10);
//            m_isotpSettings->txExtId = section["txExtId"].data().toUInt(&ok, 16);

//            m_isotpSettings->isRxFcExtIdIncluded = section["isRxFcExtIdIncluded"].data().toInt(&ok, 10);
//            m_isotpSettings->rxFcExtId = section["rxFcExtId"].data().toUInt(&ok, 16);

//            m_isotpSettings->isTxFramePadding = section["isTxFramePadding"].data().toInt(&ok, 10);
//            m_isotpSettings->txFramingPaddingValue = section["txFramingPaddingValue"].data().toInt(&ok, 16);

//            m_isotpSettings->isOverwriteRxFcStMin = section["isOverwriteRxFcStMin"].data().toInt(&ok, 10);
//            m_isotpSettings->stMinValue = section["stMinValue"].data().toInt(&ok, 16);

//            m_isotpSettings->isTxOnlyIsotpMsgDisplayed = section["isTxOnlyIsotpMsgDisplayed"].data().toInt(&ok, 10);

//            //RX
//            m_isotpSettings->rxId = section["rxId"].data().toUInt(&ok, 16);

//            m_isotpSettings->rxIdMask = section["rxIdMask"].data().toUInt(&ok, 16);
//            m_isotpSettings->isRxExtIdIncluded = section["isRxExtIdIncluded"].data().toInt(&ok, 10);

//            m_isotpSettings->rxExtId = section["rxExtId"].data().toInt(&ok, 16);
//            m_isotpSettings->rxExtIdMask = section["rxExtIdMask"].data().toInt(&ok, 16);
//            m_isotpSettings->isRxOnlyIsotpMsgDisplayed = section["isRxOnlyIsotpMsgDisplayed"].data().toInt(&ok, 10);

//            //TX FLW CTRL
//            m_isotpSettings->txFcId = section["txFcId"].data().toUInt(&ok, 16);

//            m_isotpSettings->isTxFcExtIdIncluded = section["isTxFcExtIdIncluded"].data().toInt(&ok, 10);
//            m_isotpSettings->txFcExtId = section["txFcExtId"].data().toInt(&ok, 16);
//            m_isotpSettings->isTxFcPadding = section["isTxFcPadding"].data().toInt(&ok, 10);
//            m_isotpSettings->txFcPaddingValue = section["txFcPaddingValue"].data().toInt(&ok, 10);

//            m_isotpSettings->txFcFsValue = section["txFcFsValue"].data().toInt(&ok, 10);

//            m_isotpSettings->txFcBlockSize = section["txFcBlockSize"].data().toInt(&ok, 16);
//            m_isotpSettings->txFcStMin = section["txFcStMin"].data().toInt(&ok, 16);

////          fillISO15765Settings();
//            m_settingDialog->updateISO15765WidgetSettings();
//            class ISO15765 *setting = qobject_cast<class ISO15765 *>(m_tplayer);
//            if (setting != nullptr) {
//                setting->setSettings(*m_isotpSettings);
//            }
//        } else if (attr.at(i).contains("DOIPSetting")) {
//            bool ok;
//            IniNode &section = m_sectionConfig[attr[i]];
//            //TX
//            m_doip->setSourceAddress(section["SourceAddress"].data().toUInt(&ok, 16));
//            m_doip->setTargetAddress(section["TargetAddress"].data().toUInt(&ok, 16));
////            m_doip->setInterfaceIndex(section["NetInterface"].data().toUInt(&ok, 16));
//            m_settingDialog->fillDoIPSettings();

//        } else if (attr.at(i).contains("TESTERPRESENT")) {
//            bool ok = false;
//            IniNode &section = m_sectionConfig[attr[i]];
//            quint32 reqestId = section["REQUEST_ID"].data().toUInt(&ok, 16);
//            quint32 responseId = section["RESPONSE_ID"].data().toUInt(&ok, 16);
//            bool isPhyRequest = section["PHYSCIAL_REQUEST"].data().toUInt(&ok, 10);
//            bool isEnabled = section["IS_ENABLED"].data().toUInt();
//            quint32 interval = section["INTERVAL"].data().toUInt(&ok, 10);
//            QString strData = section["RAW_DATA"].data();
//            quint8 subFunction = section["SUBFUNCTION_INDEX"].data().toUInt();
////            m_testerPresentSettings->setRequestID(reqestId);
////            m_testerPresentSettings->setResponseID(responseId);
//            bool o =true;
//            m_testerPresentSettings->setRequestID(qid.toUInt(&o,16));
//            m_testerPresentSettings->setResponseID(pid.toUInt(&o,16));
//            m_testerPresentSettings->setEnabled(isEnabled);
//            m_testerPresentSettings->setPhyRequest(isPhyRequest);
//            m_testerPresentSettings->setInterval(interval);
//            m_testerPresentSettings->setSubFunction(subFunction);
//            m_testerPresentSettings->setRawData(Utils::Base::hexString2ByteArray(strData));
//            m_settingDialog->fillTesterPresentSettingsWidget();
//        } else if (attr.at(i).contains("GROUPS")) {
//            IniNode &groupTitleSection = m_sectionConfig[attr.at(i)];
//            for (auto &groupSection : groupTitleSection.subSection()) {
//                IniNode &tempSection = *groupSection;
//                QString groupName = tempSection["GROUP_NAME"].data();
//                quint32 interval = tempSection["INTERVALS"].data().toUInt();
//                addNewServiceGroupItem(groupName, interval);
//                emit intervalChanged(interval);
//                for(auto servicesSection : groupSection->subSection()) {
//                    bool ok = false;
//                    if (servicesSection->name().contains("SERVICE")) {
//                        IniNode &section = *servicesSection;
//                        quint8 id = section["SERVICE_ID"].data().toUInt(&ok, 16);
//                        quint32 requestId = section["REQUEST_ID"].data().toUInt(&ok, 16);
//                        quint32 responseId = section["RESPONSE_ID"].data().toUInt(&ok, 16);
//                        QString rawData = section["RAWDATA"].data();

//                        QString name = section["SERVICE_NAME"].data();
//                        bool enabled = section["ENABLED"].data().toUInt(&ok, 10);
//                        bool phyRequest = section["PHYSCIAL_REQUEST"].data().toUInt(&ok, 10);
//                        bool suppressPostiveResponse = section["SUPPRESS_POSTIVE_RESPONSE"].data().toUInt(&ok, 10);
//                        QByteArray serviceRawData=rawData.toLatin1();


//                        ServiceData serviceData(id, serviceRawData, name, requestId, responseId, enabled, phyRequest, suppressPostiveResponse);
//                        addServiceToGroup(serviceData, m_curGroupItem->childCount() - 1);
//                    }
//                }
//            }
//        } else if (attr.at(i).contains("GeneralSetting")) {
//            IniNode &section = m_sectionConfig[attr[i]];
//            QString fileName = section["CddFilePath"].data();
//            int interfaceIndex = section["Interface"].data().toInt();
//            fillGeneralSetting(fileName, interfaceIndex);
//        } /*else if (attr.at(i).contains("Simulation1")) {
//           loadPreviousIsotpProject();  //tempory
//        }*/
//    }
    loadPreviousIsotpProject();  //tempory
    loadPreviousDoipProject();
//    if (m_doipOldConfigNode.count() != 0) {  // child is not empty
//        loadPreviousDoipProject(m_doipOldConfigNode);
//    }
    updateServiceInfo();
}

void DiagnosticWindow::loadPreviousIsotpProject()
{
//    IniNode &oldIsotpSection = m_pro->getConf("Simulations");
//    IniNode &section = oldIsotpSection["Simulation1"];  //Simulation1
//    QStringList childNames;
//    section.getChildName(childNames); // Simulation1's children
//    for (int i = 0; i < childNames.size(); i++) {
//        if (childNames[i].contains("UDS1_0000")) {
//            IniNode &group = section[childNames[i]];//UDS1_0000
//            QStringList serviceList;
//            addNewServiceGroupItem();
//            group.getChildName(serviceList);
//            for (int i = 0; i < serviceList.size(); i++) {
//                if (serviceList[i].contains("ISO15765")) {
//                    IniNode &isotp = group[serviceList[i]];
//                    bool ok;
//                    //TX
//                    m_isotpSettings->rxFcId = isotp["rxFcId"].data().toUInt(&ok, 16);
//                    m_isotpSettings->isTxExtIdIncluded = isotp["isTxExtIdIncluded"].data().toUInt(&ok, 10);
//                    m_isotpSettings->txExtId = isotp["txExtId"].data().toUInt(&ok, 16);

//                    m_isotpSettings->isRxFcExtIdIncluded = isotp["isRxFcExtIdIncluded"].data().toInt(&ok, 10);
//                    m_isotpSettings->rxFcExtId = isotp["rxFcExtId"].data().toUInt(&ok, 16);

//                    m_isotpSettings->isTxFramePadding = isotp["isTxFramePadding"].data().toInt(&ok, 10);
//                    m_isotpSettings->txFramingPaddingValue = isotp["txFramingPaddingValue"].data().toInt(&ok, 16);

//                    m_isotpSettings->isOverwriteRxFcStMin = isotp["isOverwriteRxFcStMin"].data().toInt(&ok, 10);
//                    m_isotpSettings->stMinValue = isotp["stMinValue"].data().toInt(&ok, 16);

//                    m_isotpSettings->isTxOnlyIsotpMsgDisplayed = isotp["isTxOnlyIsotpMsgDisplayed"].data().toInt(&ok, 10);

//                    //RX
//                    m_isotpSettings->rxId = isotp["rxId"].data().toUInt(&ok, 16);

//                    m_isotpSettings->rxIdMask = isotp["rxIdMask"].data().toUInt(&ok, 16);
//                    m_isotpSettings->isRxExtIdIncluded = isotp["isRxExtIdIncluded"].data().toInt(&ok, 10);

//                    m_isotpSettings->rxExtId = isotp["rxExtId"].data().toInt(&ok, 16);
//                    m_isotpSettings->rxExtIdMask = isotp["rxExtIdMask"].data().toInt(&ok, 16);
//                    m_isotpSettings->isRxOnlyIsotpMsgDisplayed = isotp["isRxOnlyIsotpMsgDisplayed"].data().toInt(&ok, 10);

//                    //TX FLW CTRL
//                    m_isotpSettings->txFcId = isotp["txFcId"].data().toUInt(&ok, 16);

//                    m_isotpSettings->isTxFcExtIdIncluded = isotp["isTxFcExtIdIncluded"].data().toInt(&ok, 10);
//                    m_isotpSettings->txFcExtId = isotp["txFcExtId"].data().toInt(&ok, 16);
//                    m_isotpSettings->isTxFcPadding = isotp["isTxFcPadding"].data().toInt(&ok, 10);
//                    m_isotpSettings->txFcPaddingValue = isotp["txFcPaddingValue"].data().toInt(&ok, 10);

//                    m_isotpSettings->txFcFsValue = isotp["txFcFsValue"].data().toInt(&ok, 10);

//                    m_isotpSettings->txFcBlockSize = isotp["txFcBlockSize"].data().toInt(&ok, 16);
//                    m_isotpSettings->txFcStMin = isotp["txFcStMin"].data().toInt(&ok, 16);

//                    m_settingDialog->updateISO15765WidgetSettings();
//                    class ISO15765 *setting = qobject_cast<class ISO15765 *>(m_tplayer);
//                    if (setting != nullptr) {
//                        setting->setSettings(*m_isotpSettings);
//                    }
//                } else if (serviceList[i].contains("SERVICES")) {
//                    bool ok = false;
//                    IniNode &section = group[serviceList[i]];
//                    quint8 id = section["SERVICE_ID"].data().toUInt(&ok, 16);
//                    quint32 requestId = section["REQUEST_ID"].data().toUInt(&ok, 16);
//                    quint32 responseId = section["RESPONSE_ID"].data().toUInt(&ok, 16);
//                    QString rawData = section["RAWDATA"].data();
//                    QString name = section["SERVICE_NAME"].data();
//                    bool enabled = section["ENABLED"].data().toUInt(&ok, 10);
//                    bool phyRequest = section["PHYSCIAL_REQUEST"].data().toUInt(&ok, 10);
//                    bool suppressPostiveResponse = section["SUPPRESS_POSTIVE_RESPONSE"].data().toUInt(&ok, 10);
//                    QByteArray serviceRawData;
//                    QStringList rawDataList = rawData.simplified().split(' ');
//                    for(int i = 1; i < rawDataList.size(); i++) {
//                        serviceRawData.append(rawDataList[i]);
//                    }
//                    ServiceData serviceData(id, serviceRawData, name, requestId, responseId, enabled, phyRequest, suppressPostiveResponse);
//                    addServiceToGroup(serviceData, m_curGroupItem->childCount() - 1);
//                } else if (serviceList[i].contains("TESTERPRESENT")) {
//                    bool ok = false;
//                    IniNode &section = group[serviceList[i]];
//                    quint32 reqestId = section["REQUEST_ID"].data().toUInt(&ok, 16);
//                    quint32 responseId = section["RESPONSE_ID"].data().toUInt(&ok, 16);
//                    bool isPhyRequest = section["PHYSCIAL_REQUEST"].data().toUInt(&ok, 10);
//                    bool isEnabled = section["IS_ENABLED"].data().toUInt();
//                    quint32 interval = section["INTERVAL"].data().toUInt(&ok, 10);
//                    QString strData = section["RAW_DATA"].data();
//                    quint8 subFunction = section["SUBFUNCTION_INDEX"].data().toUInt();
////                    m_testerPresentSettings->setRequestID(reqestId);
////                    m_testerPresentSettings->setResponseID(responseId);
//                    bool o =true;
//                    m_testerPresentSettings->setRequestID(qid.toUInt(&o,16));
//                    m_testerPresentSettings->setResponseID(pid.toUInt(&o,16));
//                    m_testerPresentSettings->setEnabled(isEnabled);
//                    m_testerPresentSettings->setPhyRequest(isPhyRequest);
//                    m_testerPresentSettings->setInterval(interval);
//                    m_testerPresentSettings->setSubFunction(subFunction);
//                    m_testerPresentSettings->setRawData(Utils::Base::hexString2ByteArray(strData));
//                    m_settingDialog->fillTesterPresentSettingsWidget();
//                }
//            }
//        }
//    }
}

void DiagnosticWindow::loadPreviousDoipProject()
{
//    IniNode &doipNode = m_pro->getConf("DiagnosticOverDoIP");
//    bool initTransportLayer = true;
//    QStringList attr;
//    doipNode.getChildName(attr);
//    if (doipNode.count() == 0)
//        return;
//    addNewServiceGroupItem();
//    for (int i = 0; i < attr.size() ; i++) {
//        if (attr[i].contains("DOIPSetting")) {
//            if (initTransportLayer) {
//                m_tplayer = m_doip;
//                m_udsClient->setTpLayer(m_tplayer);
//                initTransportLayer = false;
//            }
//            bool ok;
//            IniNode &settingSection = doipNode[attr[i]];
//            m_doip->setSourceAddress(settingSection["SourceAddress"].data().toUInt(&ok, 16));
//            m_doip->setTargetAddress(settingSection["TargetAddress"].data().toUInt(&ok, 16));
//            m_doip->setInterfaceIndex(settingSection["NetInterface"].data().toUInt(&ok, 16));
//            m_settingDialog->fillDoIPSettings();
//        } else if (attr[i].contains("SERVICES")) {
//            bool ok = false;
//            IniNode &section = doipNode[attr[i]];
//            quint8 id = section["SERVICE_ID"].data().toUInt(&ok, 16);
//            quint32 requestId = section["REQUEST_ID"].data().toUInt(&ok, 16);
//            quint32 responseId = section["RESPONSE_ID"].data().toUInt(&ok, 16);
//            QString rawData = section["RAWDATA"].data();
//            QString name = section["SERVICE_NAME"].data();
//            bool enabled = section["ENABLED"].data().toUInt(&ok, 10);
//            bool phyRequest = section["PHYSCIAL_REQUEST"].data().toUInt(&ok, 10);
//            bool suppressPostiveResponse = section["SUPPRESS_POSTIVE_RESPONSE"].data().toUInt(&ok, 10);
//            QByteArray serviceRawData;
//            QStringList rawDataList = rawData.simplified().split(' ');
//            for(int i = 1; i < rawDataList.size(); i++) {
//                serviceRawData.append(rawDataList[i]);
//            }
//            ServiceData serviceData(id, serviceRawData, name, requestId, responseId, enabled, phyRequest, suppressPostiveResponse);
//            addServiceToGroup(serviceData, m_curGroupItem->childCount() - 1);
//        }
//    }
}

void DiagnosticSettingDialog::fillTesterPresentSettingsWidget()
{
    ui->leReqId0x3E_Cyclic->setText("0x" + QString::number(m_testerPresentSettings->getRequestID(), 16));
    ui->leResponseId0x3E_Cyclic->setText("0x" + QString::number(m_testerPresentSettings->getResponseID(), 16));
    ui->gbTestPresentCyclic->setChecked(m_testerPresentSettings->isEnabled());
    ui->leTPRInterval->setText(QString::number(m_testerPresentSettings->getInterval(), 10));
    if (m_testerPresentSettings->getPhyRequest()) {
        ui->rbPhysicalRequest0x3E_Cyclic->setChecked(true);
    } else {
        ui->rbFunctionalRequest0x3E_Cyclic->setChecked(true);
    }
    ui->cmbSubFunction0x3E_Cyclic->setCurrentIndex(m_testerPresentSettings->getSubFunction());
    ui->ckSuppressPosRes0x3E_Cyclic->setChecked(m_testerPresentSettings->getSuppressPosRspMsgIndicationBit());
}

void DiagnosticSettingDialog::fillGeneralSettings(QString fileName, int interfaceIndex)
{
    ui->leCddPath->setText(fileName);
    ui->cmbInterface->setCurrentIndex(interfaceIndex);
    m_cddData->parseCddFile(fileName);
}

