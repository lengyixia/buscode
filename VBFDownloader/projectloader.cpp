#include "projectloader.h"
#include <QSettings>
#include <QFileInfo>

#include "mainwindow.h"
#include "ecudownloader.h"
#include "activeperiodicmessage.h"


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
        VBFFileInfoToDownLoad *pvbfInfoToDownload = nullptr;
        QString vbfPath = settings.value("VbfPath").toString();
        m_mainWindow.loadVBFFile(settings.value("VbfPath").toString());
        if (!m_mainWindow.getFileToDownLoadByName(vbfPath, pvbfInfoToDownload))
            return;
        settings.beginGroup("ServiceBeforeDownload");
        auto serviceList = settings.childGroups();
        for (const auto &serviceName: serviceList)
        {
            settings.beginGroup(serviceName);
            UserDefineService userDefineService;
            userDefineService.serviceName = serviceName.toStdString();
            userDefineService.serviceId = settings.value("ServiceId").toUInt();
            userDefineService.reqdata = qStringHexToVectorChar(settings.value("reqdata").toString());
            userDefineService.checkedRespData = qStringHexToVectorChar(settings.value("checkedRespData").toString());
            if (pvbfInfoToDownload)
            {
                pvbfInfoToDownload->ServiceBeforeDownload.append(userDefineService);
            }
            settings.endGroup();
        }
        settings.endGroup();
        settings.beginGroup("ServiceAfterDownload");
        serviceList = settings.childGroups();
        for (const auto &serviceName: serviceList)
        {
            settings.beginGroup(serviceName);
            UserDefineService userDefineService;
            userDefineService.serviceName = serviceName.toStdString();
            userDefineService.serviceId = settings.value("ServiceId").toUInt();
            userDefineService.reqdata = qStringHexToVectorChar(settings.value("reqdata").toString());
            userDefineService.checkedRespData = qStringHexToVectorChar(settings.value("checkedRespData").toString());
            if (pvbfInfoToDownload)
            {
                pvbfInfoToDownload->ServiceAfterDownload.append(userDefineService);
            }
            settings.endGroup();
        }
        settings.endGroup();
        settings.endGroup();
    }
    settings.endGroup();
}

void ProjectLoader::loadUdsAndChannelParameter(QSettings &settings)
{
    settings.beginGroup("UDSTransferSetting");
    auto &diagnoseParameter = m_mainWindow.getDiagParamiter();
    diagnoseParameter.requestId = settings.value("RequestId").toUInt();
    diagnoseParameter.responseId = settings.value("ResponseId").toUInt();
    diagnoseParameter.useTransmitPadding = settings.value("UseFramePadding").toBool();
    diagnoseParameter.transmitFramePadding = settings.value("FramePadding").toUInt();
    diagnoseParameter.useFlowControlPadding = settings.value("UseFlowControlPadding").toBool();
    diagnoseParameter.flowControlPadding = settings.value("FlowControlPadding").toUInt();
    diagnoseParameter.useCanFd = settings.value("UseCanFd").toBool();
    diagnoseParameter.maxCanFdDlc = settings.value("MaxDlc").toUInt();
    diagnoseParameter.enableBrs = settings.value("EnableBrs").toBool();
    settings.beginGroup("UnlockParamiter");
    diagnoseParameter.unlockParamiter.calkKeyFromDll = settings.value("keyType",true).toBool();
    diagnoseParameter.unlockParamiter.calcKeyDllPath = settings.value("DllPath").toString();
    diagnoseParameter.unlockParamiter.unlockLevel = settings.value("unlockLevel",1).toInt();
    diagnoseParameter.unlockParamiter.userKey = settings.value("userKey").toString();
    diagnoseParameter.unlockParamiter.calcKeyVariant = settings.value("variantKey").toString();
    diagnoseParameter.unlockParamiter.calcKeyOption = settings.value("calcKeyOption").toString();
    settings.endGroup();

    settings.beginGroup("RoutineId");
    diagnoseParameter.RoutineIdDef.eraseFlashId.id=settings.value("EraseFlashID",-1).toInt();
    diagnoseParameter.RoutineIdDef.checkCrcId.id=settings.value("CalcCrcId",-1).toInt();
    diagnoseParameter.RoutineIdDef.activeSecBootloaderId.id=settings.value("activeSecBootloaderId",-1).toInt();
    diagnoseParameter.RoutineIdDef.CheckProgrammingPreconditionsId.id=settings.value("CheckProgrammingPreconditionsId",-1).toInt();
    diagnoseParameter.RoutineIdDef.CheckValidApplicationId.id=settings.value("CheckValidApplicationId",-1).toInt();
    settings.endGroup();

    settings.endGroup();

    settings.beginGroup("ProgrameSetting");
    auto& proSet=m_mainWindow.getProgrameSettings();
    proSet.logDir = settings.value("LoggingPath").toString();
    settings.endGroup();

    settings.beginGroup("ChannelSetting");
    auto &channelParameter = m_mainWindow.getChnParamiter();
    channelParameter.enable = settings.value("UseChannelSettings").toBool();
    channelParameter.aBaudrate = settings.value("ABaudRate").toULongLong();
    channelParameter.aSamplePoint = settings.value("ASamplePoint").toFloat();
    channelParameter.bBaudrate = settings.value("BBaudRate").toULongLong();
    channelParameter.bSamplePoint = settings.value("BSamplePoint").toFloat();
    settings.endGroup();
}

void ProjectLoader::loadEcuParameter(QSettings &settings)
{
    settings.beginGroup("EcuParameters");
    auto ecuList = m_mainWindow.findChildren<ECUDownloader*>();
    int index = 0;
    for (auto &ecuWidget: ecuList)
    {
        settings.beginGroup(QString("Ecu%1").arg(index++));
        auto isEnable = settings.value("IsEnable").toBool();
        auto useChannel = settings.value("UseChannel").toString();
        ecuWidget->setEnable(isEnable);
        ecuWidget->setUsingChannel(useChannel);
        settings.endGroup();
    }
    settings.endGroup();
}

void ProjectLoader::loadPeriodicMessage(QSettings &settings)
{
    settings.beginGroup("PeriodicMessage");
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
    auto &serviceBeforeAndAfterFlush = MainWindow::getServiceBeforeAndAfterFlush();
    settings.beginGroup("FlushConfig");
    settings.beginGroup("ServiceBeforeDownload");
    auto childGroups = settings.childGroups();
    for (auto childGroup: childGroups)
    {
        settings.beginGroup(childGroup);
        UserDefineService service;
        service.serviceName = childGroup.toStdString();
        service.serviceId = settings.value("ServiceId").toUInt();
        service.reqdata = qStringHexToVectorChar(settings.value("reqdata").toString());
        service.checkedRespData = qStringHexToVectorChar(settings.value("checkedRespData").toString());
        serviceBeforeAndAfterFlush.ServiceBeforeDownload.append(service);
        settings.endGroup();
    }
    settings.endGroup();
    settings.beginGroup("ServiceAfterDownload");
    childGroups = settings.childGroups();
    for (auto childGroup: childGroups)
    {
        settings.beginGroup(childGroup);
        UserDefineService service;
        service.serviceName = childGroup.toStdString();
        service.serviceId = settings.value("ServiceId").toUInt();
        service.reqdata = qStringHexToVectorChar(settings.value("reqdata").toString());
        service.checkedRespData = qStringHexToVectorChar(settings.value("checkedRespData").toString());
        serviceBeforeAndAfterFlush.ServiceAfterDownload.append(service);
        settings.endGroup();
    }
    settings.endGroup();
    settings.endGroup();
}
