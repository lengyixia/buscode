#include "projectsaver.h"
#include "mainwindow.h"
#include "ecudownloader.h"

ProjectSaver::ProjectSaver(MainWindow &mainWindow)
        : m_mainWindow(mainWindow)
{

}

void ProjectSaver::saveProject(const QString &savePath)
{
    QSettings settings(savePath, QSettings::IniFormat);
    saveVBFFiles(settings);
    saveUdsAndChannelParameter(settings);
    saveEcuParameter(settings);
    settings.sync();
}

QString ProjectSaver::getProjectPath()
{
    return m_proPath;
}

void ProjectSaver::saveVBFFiles(QSettings &settings)
{
    settings.beginGroup("VBF FILE");
    auto loadedVbfList = m_mainWindow.getFileToDownLoad();
    for (const auto &loadedVbf: loadedVbfList)
    {
        settings.beginGroup(loadedVbf.fileName);
        settings.beginGroup("ServiceBeforeDownload");
        auto bServiceList = loadedVbf.ServiceBeforeDownload;
        for (const auto &bService: bServiceList)
        {
            settings.beginGroup(bService.serviceName.data());
            settings.setValue("Service Id", bService.serviceId);
            settings.setValue("reqdata", QByteArray(bService.reqdata.data(), bService.reqdata.size()).toHex());
            settings.setValue("checkedRespData", QByteArray(bService.checkedRespData.data(), bService.checkedRespData.size()));
            settings.endGroup();
        }
        settings.endGroup();
        settings.beginGroup("ServiceAfterDownload");
        auto aServiceList = loadedVbf.ServiceAfterDownload;
        for (const auto &aService: aServiceList)
        {
            settings.beginGroup(aService.serviceName.data());
            settings.setValue("Service Id", aService.serviceId);
            settings.setValue("reqdata", QByteArray(aService.reqdata.data(), aService.reqdata.size()).toHex());
            settings.setValue("checkedRespData", QByteArray(aService.checkedRespData.data(), aService.checkedRespData.size()));
            settings.endGroup();
        }
        settings.endGroup();
        settings.endGroup();
    }
    settings.endGroup();
}

void ProjectSaver::saveUdsAndChannelParameter(QSettings &settings)
{
    auto udsParameter = m_mainWindow.getDiagParamiter();
    settings.beginGroup("UDSANDCHANNELPARAMETER");
    settings.setValue("RequestId", udsParameter.requestId);
    settings.setValue("ResponseId", udsParameter.responseId);
    settings.setValue("UseFramePadding", udsParameter.useTransmitPadding);
    settings.setValue("FramePadding", udsParameter.transmitFramePadding);
    settings.setValue("UseFlowControlPadding", udsParameter.useFlowControlPadding);
    settings.setValue("FlowControlPadding", udsParameter.flowControlPadding);
    settings.setValue("UseCanFd", udsParameter.useCanFd);
    settings.setValue("MaxDlc", udsParameter.maxCanFdDlc);
    settings.setValue("EnableBrs", udsParameter.enableBrs);
    settings.setValue("DllPath", udsParameter.calcKeyDllPath);
    settings.setValue("variantKey", udsParameter.calcKeyVariant);
    auto channelParameter = m_mainWindow.getChnParamiter();
    settings.setValue("UseChannelSettings", channelParameter.enable);
    settings.setValue("ABaudRate", channelParameter.aBaudrate);
    settings.setValue("ASamplePoint", channelParameter.aSamplePoint);
    settings.setValue("BBaudRate", channelParameter.bBaudrate);
    settings.setValue("BSamplePoint", channelParameter.bSamplePoint);
    settings.endGroup();
}

void ProjectSaver::saveEcuParameter(QSettings &settings)
{
    settings.beginGroup("EcuParameters");
    auto ecuList = m_mainWindow.findChildren<ECUDownloader*>();
    int index = 0;
    for (auto &ecuWidget: ecuList)
    {
        settings.beginGroup(QString("Ecu%1").arg(index++));
        settings.setValue("IsEnable", ecuWidget->isEnable());
        settings.setValue("UseChannel", ecuWidget->getCanChnName());
        settings.endGroup();
    }
    settings.endGroup();
}
