#include "projectloader.h"
#include <QSettings>
#include <QFileInfo>
#include "mainwindow.h"

ProjectLoader::ProjectLoader(MainWindow &mainWindow) :m_mainWindow(mainWindow)
{

}

void ProjectLoader::loadProject(const QString proPath)
{
    QSettings settings(proPath);
    m_proPath = proPath;
}

void ProjectLoader::loadVBFFiles(QSettings &settings)
{
    settings.beginGroup("VBF FILE");
    auto fileList = settings.childGroups();
    for (const auto &vbfFile: fileList)
    {
        m_mainWindow.loadVBFFile(vbfFile);
        VBFFileInfoToDownLoad *pvbfInfoToDownload = nullptr;

        if (!m_mainWindow.getFileToDownLoadByName(vbfFile, pvbfInfoToDownload))
            return;
        settings.beginGroup(vbfFile);
        settings.beginGroup("ServiceBeforeDownload");
        auto serviceList = settings.childGroups();
        for (const auto &serviceName: serviceList)
        {
            UserDefineService userDefineService;
            userDefineService.serviceName = serviceName.toStdString();
            userDefineService.serviceId = settings.value("Service Id").toUInt();
            QByteArray reqByteArray = settings.value("reqdata").toByteArray();
            userDefineService.reqdata = vector<char>(reqByteArray.begin(), reqByteArray.end());
            QByteArray responseArray = settings.value("checkedRespData").toByteArray();
            userDefineService.checkedRespData = vector<char>(responseArray.begin(), responseArray.end());
            if (pvbfInfoToDownload)
            {
                pvbfInfoToDownload->ServiceBeforeDownload.append(userDefineService);
            }
        }
        settings.endGroup();
        settings.beginGroup("ServiceAfterDownload");
        serviceList = settings.childGroups();
        for (const auto &serviceName: serviceList)
        {
            UserDefineService userDefineService;
            userDefineService.serviceName = serviceName.toStdString();
            userDefineService.serviceId = settings.value("Service Id").toUInt();
            QByteArray reqByteArray = settings.value("reqdata").toByteArray();
            userDefineService.reqdata = vector<char>(reqByteArray.begin(), reqByteArray.end());
            QByteArray responseArray = settings.value("checkedRespData").toByteArray();
            userDefineService.checkedRespData = vector<char>(responseArray.begin(), responseArray.end());
            if (pvbfInfoToDownload)
            {
                pvbfInfoToDownload->ServiceAfterDownload.append(userDefineService);
            }
        }
        settings.endGroup();
    }
    settings.endGroup();
}

void ProjectLoader::loadUdsAndChannelParameter(QSettings &settings)
{
    settings.beginGroup("UDSANDCHANNELPARAMETER");
    DIAGNOSE_PARAMETER diagnoseParameter;
    diagnoseParameter.requestId = settings.value("RequestId").toUInt();
    diagnoseParameter.responseId = settings.value("ResponseId").toUInt();
    diagnoseParameter.useTransmitPadding = settings.value("useTransmitPadding").toBool();
    diagnoseParameter.transmitFramePadding = settings.value("FramePadding").toUInt();
    diagnoseParameter.useFlowControlPadding = settings.value("UseFlowControlPadding").toBool();
    diagnoseParameter.flowControlPadding = settings.value("FlowControlPadding").toUInt();
    diagnoseParameter.useCanFd = settings.value("UseCanFd").toBool();
    diagnoseParameter.maxCanFdDlc = settings.value("MaxDlc").toUInt();
    diagnoseParameter.enableBrs = settings.value("EnableBrs").toUInt();
    diagnoseParameter.calcKeyDllPath = settings.value("DllPath").toString();
    diagnoseParameter.calcKeyVariant = settings.value("variantKey").toString();
    diagnoseParameter.calcKeyVariant = settings.value("variantKey").toString();
    CHANNEL_PARAMETER channelParameter;
    channelParameter.enable = settings.value("UseChannelSettings").toBool();
    channelParameter.aBaudrate = settings.value("ABaudRate").toBool();
    channelParameter.aSamplePoint = settings.value("ASamplePoint").toBool();
    channelParameter.bBaudrate = settings.value("BBaudRate").toBool();
    channelParameter.bSamplePoint = settings.value("BSamplePoint").toBool();
    settings.setValue("ABaudRate", channelParameter.aBaudrate);
    settings.setValue("ASamplePoint", channelParameter.aSamplePoint);
    settings.setValue("BBaudRate", channelParameter.bBaudrate);
    settings.setValue("BSamplePoint", channelParameter.bSamplePoint);
}
