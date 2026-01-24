#include "projectsaver.h"
#include "mainwindow.h"

ProjectSaver::ProjectSaver(MainWindow &mainWindow)
        : m_mainWindow(mainWindow)
{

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

        }
        settings.endGroup();
        settings.endGroup();
    }
    settings.endGroup();
}
