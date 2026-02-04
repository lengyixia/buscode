#include "projectsaver.h"
#include "mainwindow.h"
#include "ecudownloader.h"
#include "activeperiodicmessage.h"

#include <QDebug>

// vector<char> (16进制数据) 转 十六进制字符串(QString)
QString vectorCharHexToQString(const std::vector<char>& vec)
{
    QByteArray byteArr(vec.data(), static_cast<int>(vec.size()));
    return byteArr.toHex().toUpper();
}


ProjectSaver::ProjectSaver(MainWindow &mainWindow)
        : m_mainWindow(mainWindow)
{

}

void ProjectSaver::saveProject(const QString &savePath)
{
    QSettings settings(savePath, QSettings::IniFormat);
    settings.clear();
    saveVBFFiles(settings);
    saveUdsAndChannelParameter(settings);
    saveEcuParameter(settings);
    savePeriodicMessage(settings);
    saveFlushConfig(settings);
    settings.sync();
}

void ProjectSaver::saveVBFFiles(QSettings &settings)
{
    settings.beginGroup("VbfFileList");
    auto loadedVbfList = m_mainWindow.getFileToDownLoad();
    int index = 0;
    for (const auto &loadedVbf: loadedVbfList)
    {
        settings.beginGroup(QString("VbfFile%1").arg(index++));
        settings.setValue("VbfPath", loadedVbf.fileName);
        settings.beginGroup("ServiceBeforeDownload");
        auto bServiceList = loadedVbf.ServiceBeforeDownload;
        for (const auto &bService: bServiceList)
        {
            settings.beginGroup(bService.serviceName.data());
            settings.setValue("ServiceId", bService.serviceId);
            settings.setValue("reqdata", vectorCharHexToQString(bService.reqdata));
            settings.setValue("checkedRespData", vectorCharHexToQString(bService.checkedRespData));
            qDebug() << vectorCharHexToQString(bService.checkedRespData);
            settings.endGroup();
        }
        settings.endGroup();
        settings.beginGroup("ServiceAfterDownload");
        auto aServiceList = loadedVbf.ServiceAfterDownload;
        for (const auto &aService: aServiceList)
        {
            settings.beginGroup(aService.serviceName.data());
            settings.setValue("ServiceId", aService.serviceId);
            settings.setValue("reqdata", vectorCharHexToQString(aService.reqdata));
            settings.setValue("checkedRespData", vectorCharHexToQString(aService.checkedRespData));
            qDebug() << vectorCharHexToQString(aService.checkedRespData);
            settings.endGroup();
        }
        settings.endGroup();
        settings.endGroup();
    }
    settings.endGroup();
}

void ProjectSaver::saveUdsAndChannelParameter(QSettings &settings)
{
    auto& udsParameter = m_mainWindow.getDiagParamiter();
    settings.beginGroup("UDSTransferSetting");
    settings.setValue("RequestId", udsParameter.requestId);
    settings.setValue("ResponseId", udsParameter.responseId);
    settings.setValue("UseFramePadding", udsParameter.useTransmitPadding);
    settings.setValue("FramePadding", udsParameter.transmitFramePadding);
    settings.setValue("UseFlowControlPadding", udsParameter.useFlowControlPadding);
    settings.setValue("FlowControlPadding", udsParameter.flowControlPadding);
    settings.setValue("UseCanFd", udsParameter.useCanFd);
    settings.setValue("MaxDlc", udsParameter.maxCanFdDlc);
    settings.setValue("EnableBrs", udsParameter.enableBrs);

    settings.beginGroup("UnlockParamiter");
    settings.setValue("DllPath", udsParameter.unlockParamiter.calcKeyDllPath);
    settings.setValue("variantKey", udsParameter.unlockParamiter.calcKeyVariant);
    settings.setValue("calcKeyOption", udsParameter.unlockParamiter.calcKeyOption);
    settings.setValue("keyType",udsParameter.unlockParamiter.calkKeyFromDll);
    settings.setValue("unlockLevel",udsParameter.unlockParamiter.unlockLevel);
    settings.setValue("userKey",udsParameter.unlockParamiter.userKey);
    settings.endGroup();

    settings.beginGroup("RoutineId");
    settings.setValue("CheckProgrammingPreconditionsId",udsParameter.RoutineIdDef.CheckProgrammingPreconditionsId.id);
    settings.setValue("EraseFlashID",udsParameter.RoutineIdDef.eraseFlashId.id);
    settings.setValue("CalcCrcId",udsParameter.RoutineIdDef.checkCrcId.id);
    settings.setValue("activeSecBootloaderId",udsParameter.RoutineIdDef.activeSecBootloaderId.id);
    settings.setValue("CheckValidApplicationId",udsParameter.RoutineIdDef.CheckValidApplicationId.id);
    settings.endGroup();

    settings.endGroup();



    settings.beginGroup("ProgrameSetting");
    auto& proSet=m_mainWindow.getProgrameSettings();
    settings.setValue("LoggingPath", proSet.logDir);
    settings.endGroup();

    settings.beginGroup("ChannelSetting");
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

void ProjectSaver::savePeriodicMessage(QSettings &settings)
{
    settings.beginGroup("PeriodicMessage");
    auto &periodicMessage = MainWindow::getActivePeriodicMessage();
    for (int i = 0; i < periodicMessage.size(); i++)
    {
        settings.beginGroup(QString("Row%1").arg(i));
        settings.setValue("MessageId", periodicMessage[i].getMessageId());
        settings.setValue("Delay", periodicMessage[i].getMessageDelay());
        settings.setValue("Period", periodicMessage[i].getMessagePeriod());
        settings.setValue("FrameType", periodicMessage[i].getFrameType());
        settings.setValue("EnableBrs", periodicMessage[i].isEnableBrs());
        settings.setValue("FrameLength", periodicMessage[i].getDataLenght());
        settings.setValue("MessageData", QString::fromLatin1(periodicMessage[i].getData().toHex()));
        settings.endGroup();
    }
    settings.endGroup();
}

void ProjectSaver::saveFlushConfig(QSettings &settings)
{
    settings.beginGroup("FlushConfig");
    settings.beginGroup("ServiceBeforeDownload");
    auto serviceBeforeAndAfterFlush = MainWindow::getServiceBeforeAndAfterFlush();
    for (const auto &bService: serviceBeforeAndAfterFlush.ServiceBeforeDownload)
    {
        settings.beginGroup(bService.serviceName.data());
        settings.setValue("ServiceId", bService.serviceId);
        settings.setValue("reqdata", vectorCharHexToQString(bService.reqdata));
        settings.setValue("checkedRespData", vectorCharHexToQString(bService.checkedRespData));
        qDebug() << vectorCharHexToQString(bService.checkedRespData);
        settings.endGroup();
    }
    settings.endGroup();
    settings.beginGroup("ServiceAfterDownload");
    for (const auto &aService: serviceBeforeAndAfterFlush.ServiceAfterDownload)
    {
        settings.beginGroup(aService.serviceName.data());
        settings.setValue("ServiceId", aService.serviceId);
        settings.setValue("reqdata", vectorCharHexToQString(aService.reqdata));
        settings.setValue("checkedRespData", vectorCharHexToQString(aService.checkedRespData));
        qDebug() << vectorCharHexToQString(aService.checkedRespData);
        settings.endGroup();
    }
    settings.endGroup();
    settings.endGroup();
}
