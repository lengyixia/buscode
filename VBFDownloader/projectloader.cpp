#include "projectloader.h"
#include <QSettings>
#include <QFileInfo>
#include "mainwindow.h"

#include <QDebug>

ProjectLoader::ProjectLoader(MainWindow &mainWindow) :m_mainWindow(mainWindow)
{

}

void ProjectLoader::loadProject(const QString proPath)
{
    qDebug() << proPath;
    QSettings settings(proPath, QSettings::IniFormat);
    m_proPath = proPath;
//    loadVBFFiles(settings);
    loadUdsAndChannelParameter(settings);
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
        settings.endGroup();
    }
    settings.endGroup();
}

void ProjectLoader::loadUdsAndChannelParameter(QSettings &settings)
{
    settings.beginGroup("UDSANDCHANNELPARAMETER");
    auto &diagnoseParameter = m_mainWindow.getDiagParamiter();
    auto &channelParameter = m_mainWindow.getChnParamiter();
    qDebug() << settings.allKeys().size();
    qDebug() << settings.value("RequestId").toUInt();
    diagnoseParameter.requestId = settings.value("RequestId").toUInt();
    diagnoseParameter.responseId = settings.value("ResponseId").toUInt();
    diagnoseParameter.useTransmitPadding = settings.value("UseFramePadding").toBool();
    diagnoseParameter.transmitFramePadding = settings.value("FramePadding").toUInt();
    diagnoseParameter.useFlowControlPadding = settings.value("UseFlowControlPadding").toBool();
    diagnoseParameter.flowControlPadding = settings.value("FlowControlPadding").toUInt();
    diagnoseParameter.useCanFd = settings.value("UseCanFd").toBool();
    diagnoseParameter.maxCanFdDlc = settings.value("MaxDlc").toUInt();
    diagnoseParameter.enableBrs = settings.value("EnableBrs").toBool();
    diagnoseParameter.calcKeyDllPath = settings.value("DllPath").toString();
    diagnoseParameter.calcKeyVariant = settings.value("variantKey").toString();
    channelParameter.enable = settings.value("UseChannelSettings").toBool();
    channelParameter.aBaudrate = settings.value("ABaudRate").toULongLong();
    channelParameter.aSamplePoint = settings.value("ASamplePoint").toFloat();
    channelParameter.bBaudrate = settings.value("BBaudRate").toULongLong();
    channelParameter.bSamplePoint = settings.value("BSamplePoint").toFloat();
    settings.endGroup();
}
