#include "projectloader.h"
#include <QSettings>
#include <QFileInfo>

#include "mainwindow.h"
#include "ecudownloader.h"
#include "activeperiodicmessage.h"
#include <QMessageBox>
#include "debusudsdownloaderlib.h"
#include <QDebug>
#include "udschannelparametersettingdialog.h"


// 十六进制字符串(QString) 转 vector<char> (16进制数据)
std::vector<char> qStringHexToVectorChar(const QString& hexStr)
{
    QByteArray byteArr = QByteArray::fromHex(hexStr.toUtf8());
    return std::vector<char>(byteArr.data(), byteArr.data() + byteArr.size());
}

ProjectLoader::ProjectLoader(MainWindow &mainWindow) :m_mainWindow(mainWindow)
{

}

void ProjectLoader::loadProject(const QString proPath)
{

    QSettings settings(proPath, QSettings::IniFormat);
    loadVBFFiles(settings);
    loadUdsAndChannelParameter(settings);
    loadEcuParameter(settings);
    loadPeriodicMessage(settings);
    loadFlushConfig(settings);
    m_proPath = proPath;
}

QString ProjectLoader::getLoadedProjectPath()
{
    return m_proPath;
}

void ProjectLoader::loadVBFFiles(QSettings &settings)
{
    settings.beginGroup("VbfFileList");
    auto fileList = settings.childGroups();
    for (const auto &vbfFile: fileList)
    {
        settings.beginGroup(vbfFile);
        QString filePath = settings.value("Path").toString();
        if (!m_mainWindow.loadVbfFile(filePath))
        {
            QMessageBox::warning(&m_mainWindow, ("Warning"), ("Load Program File Fail. ") + vbfFile);
            return;
        }
        DyUdsDownloadLib::ProgrammingFileHandle handle;
        if (!m_mainWindow.getVbfFileInfoByName(filePath, &handle))
        {
            settings.beginGroup("ServiceBeforeDownload");
            auto serviceList = settings.childGroups();
            for (const auto &serviceName: serviceList)
            {
                settings.beginGroup(serviceName);
                char serviceId = settings.value("ServiceId").toUInt();
                vector<char> reqdata = qStringHexToVectorChar(settings.value("reqdata").toString());
                vector<char> responseData = qStringHexToVectorChar(settings.value("checkedRespData").toString());
                if (::addServiceRunBeforeThisFile(handle, serviceName.toStdString().data(), serviceId, reqdata.data(), reqdata.size(), responseData.data(), responseData.size()))
                {
                    QMessageBox::warning(&m_mainWindow, ("Warning"), ("Add Service Before File Fail ") + serviceName);
                    return;
                }
                settings.endGroup();
            }
            settings.endGroup();
            settings.beginGroup("ServiceAfterDownload");
            serviceList = settings.childGroups();
            for (const auto &serviceName: serviceList)
            {
                settings.beginGroup(serviceName);
                char serviceId = settings.value("ServiceId").toUInt();
                vector<char> reqdata = qStringHexToVectorChar(settings.value("reqdata").toString());
                vector<char> responseData = qStringHexToVectorChar(settings.value("checkedRespData").toString());
                if (::addServiceRunAfterThisFile(handle, serviceName.toStdString().data(), serviceId, reqdata.data(), reqdata.size(), responseData.data(), responseData.size()))
                {
                    QMessageBox::warning(&m_mainWindow, ("Warning"), ("Add Service Before File Fail ") + serviceName);
                    return;
                }
                settings.endGroup();
            }
            settings.endGroup();
        }

        settings.endGroup();
    }
    settings.endGroup();
}

void ProjectLoader::loadUdsAndChannelParameter(QSettings &settings)
{
    DyUdsDownloadLib::DiagParamit diagPara;

    settings.beginGroup("UDSTransferSetting");
    UdsChannelParameterSettingDialog::setCurrentProtocol(DyUdsDownloadLib::TransProtocol(settings.value("TransProtocol").toUInt()));
    diagPara.enableTesterPresent = settings.value("AutoTest").toBool();
        QString interfaceIp = settings.value("InterfaceIpAddress").toString();
        memcpy(diagPara.transPara.dopIpPara.interfaceIp, interfaceIp.toStdString().data(), interfaceIp.size());
        diagPara.transPara.dopIpPara.sourceAddr = settings.value("SourceAddress").toUInt();
        diagPara.transPara.dopIpPara.targetAddr = settings.value("TargetAddress").toUInt();
        diagPara.transPara.dopIpPara.routineActiveType = settings.value("RoutingActiveType").toUInt();
        diagPara.transPara.dopIpPara.disableroutineActive = settings.value("DisableRoutingActive").toBool();
        diagPara.transPara.dopIpPara.ecuDoipPort = settings.value("EcuDoipPort").toUInt();

        diagPara.transPara.docanPara.requestId = settings.value("RequestId").toUInt();
        diagPara.transPara.docanPara.responseId = settings.value("ResponseId").toUInt();
        diagPara.transPara.docanPara.enableFPadding = settings.value("UseFramePadding").toBool();
        diagPara.transPara.docanPara.framePadding = settings.value("FramePadding").toUInt();
        diagPara.transPara.docanPara.enableFcPadding = settings.value("UseFlowControlPadding").toBool();
        diagPara.transPara.docanPara.fcPadding = settings.value("FlowControlPadding").toUInt();
        diagPara.transPara.docanPara.diagnoseOnCanfd = settings.value("UseCanFd").toBool();
        diagPara.transPara.docanPara.dlc = settings.value("MaxDlc").toUInt();
        diagPara.transPara.docanPara.enableBrs = settings.value("EnableBrs").toBool();
        settings.beginGroup("ChannelSetting");
        diagPara.transPara.docanPara.useUserTransParamit = settings.value("UseChannelSettings").toBool();
        diagPara.transPara.docanPara.userTransParamit.abitBaudrate = settings.value("ABaudRate").toULongLong();
        diagPara.transPara.docanPara.userTransParamit.abitSamplePoint = settings.value("ASamplePoint").toFloat();
        diagPara.transPara.docanPara.userTransParamit.dbitBaudrate = settings.value("BBaudRate").toULongLong();
        diagPara.transPara.docanPara.userTransParamit.dbitSamplePoint = settings.value("BSamplePoint").toFloat();
        settings.endGroup();
    settings.endGroup();
    settings.beginGroup("UnlockParamiter");
    diagPara.unlockParameter.calKeyFromDll = settings.value("keyType", true).toBool();
    diagPara.unlockParameter.unlockLevel = settings.value("unlockLevel").toUInt();
    string calcKeyDllPath;
    string calcKeyVariant;
    string optionVariant;
    vector<char> tmpuserKey;
        calcKeyDllPath = settings.value("DllPath").toString().toStdString();
        calcKeyVariant = settings.value("variantKey").toString().toStdString();

        QString userKey = settings.value("userKey").toString();
        tmpuserKey = qStringHexToVectorChar(userKey);
    optionVariant = settings.value("calcKeyOption").toString().toStdString();
    strcpy(diagPara.unlockParameter.calcKeyDllPath, calcKeyDllPath.data());
    strcpy(diagPara.unlockParameter.calcKeyVariant,calcKeyVariant.data());
    strcpy(diagPara.unlockParameter.calcKeyIOption,optionVariant.data());
    memcpy(diagPara.unlockParameter.userKey,tmpuserKey.data(),tmpuserKey.size());
    diagPara.unlockParameter.userKeyLength = tmpuserKey.size();
    settings.endGroup();
    settings.beginGroup("RoutineId");
    diagPara.routingIdDef.eraseFlashId.id = settings.value("EraseFlashID", -1).toInt();
    diagPara.routingIdDef.checkCrcId.id = settings.value("CalcCrcId", -1).toInt();
    diagPara.routingIdDef.activeSecBootloaderId.id = settings.value("activeSecBootloaderId", -1).toInt();
    diagPara.routingIdDef.CheckValidApplicationId.id = settings.value("CheckValidApplicationId", -1).toInt();
    diagPara.routingIdDef.CheckProgrammingPreconditionsId.id = settings.value("CheckProgrammingPreconditionsId", -1).toInt();
    settings.endGroup();

    ::setTransParamiter(&diagPara);
    settings.beginGroup("ProgrameSetting");
    ProgrammeSettings pSettings;
    pSettings.logDir = settings.value("LogDir").toString();
    MainWindow::setProgrameSettings(pSettings);
    settings.endGroup();
}

void ProjectLoader::loadEcuParameter(QSettings &settings)
{
    settings.beginGroup("EcuParameters");
    auto ecuList = m_mainWindow.findChildren<ECUDownloader*>();
    for (auto &ecuWidget: ecuList)
    {
        QString title = ecuWidget->getDownloadTaskName();
        settings.beginGroup(title);
        auto isEnable = settings.value("IsEnable").toBool();
        DyUdsDownloadLib::TransProtocol protocol = DyUdsDownloadLib::TransProtocol(settings.value("Protocol").toUInt());
        QString channelName = settings.value("ChannelName").toString();
        ecuWidget->setProtocl(protocol);
        ecuWidget->setDownloadTeskEnable(isEnable);
        ecuWidget->setWillUseChannelName(channelName);
        settings.endGroup();
    }
    settings.endGroup();
}

void ProjectLoader::loadPeriodicMessage(QSettings &settings)
{
    settings.beginGroup("PeriodicMessage");
    m_mainWindow.enableActiveMessage(settings.value("Enable").toBool());
    auto childGroups = settings.childGroups();
    QList<ActivePeriodicMessage> messageList;
    for (const auto &childGroup: childGroups)
    {
        ActivePeriodicMessage message;
        settings.beginGroup(childGroup);
        message.setMessageId(settings.value("MessageId").toInt());
        message.setMessageDelay(settings.value("Delay").toInt());
        message.setMessagePeriod(settings.value("Period").toInt());
        message.setFrameType(settings.value("FrameType").toInt());
        message.enableBrs(settings.value("EnableBrs").toBool());
        message.setDataLength(settings.value("FrameLength").toInt());
        message.setData(QByteArray::fromHex(settings.value("MessageData").toString().toLatin1()));
        settings.endGroup();
        messageList.append(message);
    }
    settings.endGroup();
    MainWindow::addPeriodicMessage(messageList);
}

void ProjectLoader::loadFlushConfig(QSettings &settings)
{
    DyUdsDownloadLib::UserDefinedServiceInfo userServiceList[255];
    int realLength = 0;
    if (::getServiceRunBeforeProgramming(userServiceList, 255, &realLength))
    {
        return;
    }
    settings.beginGroup("FlushConfig");
    settings.beginGroup("ServiceBeforeDownload");
    auto childGroups = settings.childGroups();
    for (auto& childGroup: childGroups)
    {
        settings.beginGroup(childGroup);
        vector<char> reqData = qStringHexToVectorChar(settings.value("reqdata").toString());
        vector<char> responseData = qStringHexToVectorChar(settings.value("checkedRespData").toString());
        ::addServiceRunBeforeProgramming(childGroup.toStdString().data(), settings.value("ServiceId").toUInt(), reqData.data(), reqData.size(), responseData.data(), responseData.size());
        settings.endGroup();
    }
    int session = settings.value("Session").toUInt();
    int securityLevel = settings.value("SecurityLevel").toUInt();
    setServiceBeforeProgrammingRunSession(session, securityLevel);
    settings.endGroup();

    settings.beginGroup("ServiceAfterDownload");
    childGroups = settings.childGroups();
    for (auto& childGroup: childGroups)
    {
        settings.beginGroup(childGroup);
        vector<char> reqData = qStringHexToVectorChar(settings.value("reqdata").toString());
        vector<char> responseData = qStringHexToVectorChar(settings.value("checkedRespData").toString());
        ::addServiceRunAfterProgramming(childGroup.toStdString().data(), settings.value("ServiceId").toUInt(), reqData.data(), reqData.size(), responseData.data(), responseData.size());
        settings.endGroup();
    }
    session = settings.value("Session").toUInt();
    securityLevel = settings.value("SecurityLevel").toUInt();
    setServiceAfterProgrammingRunSession(session, securityLevel);
    settings.endGroup();
    settings.endGroup();
}
