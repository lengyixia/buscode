#include "projectsaver.h"
#include "mainwindow.h"
#include "ecudownloader.h"
#include "activeperiodicmessage.h"
#include "debusudsdownloaderlib.h"
#include "udschannelparametersettingdialog.h"
#include "udsdownloaderdefine.h"
#include <QDebug>
#include <vector>

typedef std::vector<char> ByteArray;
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
    auto handleList = m_mainWindow.getHandleList();
    int index = 0;
    for (const auto &handlePair: handleList)
    {
        settings.beginGroup(QString("ProgramFile%1").arg(index++));
        settings.setValue("Path", handlePair.first);
        DyUdsDownloadLib::DownloadFileInfo fileInfo;
        if (!::getPgmFileInfo(handlePair.second, &fileInfo))
        {
            settings.beginGroup("ServiceBeforeDownload");
            for (int i = 0; i < fileInfo.sizeBeforeFlush; i++)
            {
                auto userService = fileInfo.beforeFlush[i];
                settings.beginGroup(userService.serviceName.data());
                settings.setValue("ServiceId", userService.serviceId);
                settings.setValue("reqdata", vectorCharHexToQString(userService.reqdata));
                settings.setValue("checkedRespData", vectorCharHexToQString(userService.checkedRespData));
                settings.endGroup();
            }
            settings.endGroup();
            settings.beginGroup("ServiceAfterDownload");
            for (int i = 0; i < fileInfo.sizeAfterFlush; i++)
            {
                auto userService = fileInfo.afterFlush[i];
                settings.beginGroup(userService.serviceName.data());
                settings.setValue("ServiceId", userService.serviceId);
                settings.setValue("reqdata", vectorCharHexToQString(userService.reqdata));
                settings.setValue("checkedRespData", vectorCharHexToQString(userService.checkedRespData));
                settings.endGroup();
            }
            settings.endGroup();
        }
        else
        {
            return;
        }
        settings.endGroup();
    }
    settings.endGroup();
}

void ProjectSaver::saveUdsAndChannelParameter(QSettings &settings)
{
    DyUdsDownloadLib::DiagParamit diagParamit;
    if (::getTransParameter(&diagParamit))
    {
        return;
    }
    settings.beginGroup("UDSTransferSetting");
    settings.setValue("TransProtocol", UdsChannelParameterSettingDialog::getCurrentProtocol());
    settings.setValue("AutoTest", diagParamit.enableTesterPresent);
    settings.setValue("RequestId", diagParamit.transPara.docanPara.requestId);
    settings.setValue("ResponseId", diagParamit.transPara.docanPara.responseId);
    settings.setValue("UseFramePadding", diagParamit.transPara.docanPara.enableFPadding);
    settings.setValue("FramePadding", diagParamit.transPara.docanPara.framePadding);
    settings.setValue("UseFlowControlPadding", diagParamit.transPara.docanPara.enableFcPadding);
    settings.setValue("FlowControlPadding", diagParamit.transPara.docanPara.fcPadding);
    settings.setValue("UseCanFd", diagParamit.transPara.docanPara.diagnoseOnCanfd);
    settings.setValue("MaxDlc", diagParamit.transPara.docanPara.dlc);
    settings.setValue("EnableBrs", diagParamit.transPara.docanPara.enableBrs);
    settings.beginGroup("ChannelSetting");
    settings.setValue("UseChannelSettings", diagParamit.transPara.docanPara.useUserTransParamit);
    settings.setValue("ABaudRate", diagParamit.transPara.docanPara.userTransParamit.abitBaudrate);
    settings.setValue("ASamplePoint", diagParamit.transPara.docanPara.userTransParamit.abitSamplePoint);
    settings.setValue("BBaudRate", diagParamit.transPara.docanPara.userTransParamit.dbitBaudrate);
    settings.setValue("BSamplePoint", diagParamit.transPara.docanPara.userTransParamit.dbitSamplePoint);
    settings.endGroup();

    settings.setValue("InterfaceIpAddress", QString((char*)diagParamit.transPara.dopIpPara.interfaceIp));
    settings.setValue("SourceAddress", diagParamit.transPara.dopIpPara.sourceAddr);
    settings.setValue("TargetAddress", diagParamit.transPara.dopIpPara.targetAddr);
    settings.setValue("RoutingActiveType", diagParamit.transPara.dopIpPara.routineActiveType);
    settings.setValue("DisableRoutingActive", diagParamit.transPara.dopIpPara.disableroutineActive);
    settings.setValue("EcuDoipPort", diagParamit.transPara.dopIpPara.ecuDoipPort);
    settings.endGroup();

    settings.beginGroup("UnlockParamiter");
    settings.setValue("unlockLevel", diagParamit.unlockParameter.unlockLevel);
    settings.setValue("keyType", diagParamit.unlockParameter.calKeyFromDll);

    settings.setValue("DllPath", QString(diagParamit.unlockParameter.calcKeyDllPath));
    settings.setValue("variantKey", QString(diagParamit.unlockParameter.calcKeyVariant));

    settings.setValue("userKey", vectorCharHexToQString(vector<char>(diagParamit.unlockParameter.userKey, diagParamit.unlockParameter.userKey + diagParamit.unlockParameter.userKeyLength)));
    settings.setValue("calcKeyOption", QString(diagParamit.unlockParameter.calcKeyIOption));
    settings.endGroup();

    settings.beginGroup("RoutineId");
    settings.setValue("CheckProgrammingPreconditionsId", diagParamit.routingIdDef.CheckProgrammingPreconditionsId.id);
    settings.setValue("EraseFlashID", diagParamit.routingIdDef.eraseFlashId.id);
    settings.setValue("CalcCrcId", diagParamit.routingIdDef.checkCrcId.id);
    settings.setValue("activeSecBootloaderId", diagParamit.routingIdDef.activeSecBootloaderId.id);
    settings.setValue("CheckValidApplicationId", diagParamit.routingIdDef.CheckValidApplicationId.id);
    settings.endGroup();

    settings.beginGroup("ProgrameSetting");
    settings.setValue("LogDir", MainWindow::getProgrameSettings().logDir);
    settings.endGroup();

}

void ProjectSaver::saveEcuParameter(QSettings &settings)
{
    settings.beginGroup("EcuParameters");
    auto ecuList = m_mainWindow.findChildren<ECUDownloader*>();
    for (auto &ecuWidget: ecuList)
    {
        qDebug() << ecuWidget->objectName();
        QString title = ecuWidget->getDownloadTaskName();
        qDebug() << "title" << title;
        settings.beginGroup(title);
        settings.setValue("IsEnable", ecuWidget->isDownloadTaskEnable());
        QString chnName = ecuWidget->getWillUseChannelName();
        QString para;
        settings.setValue("Protocol", ecuWidget->getWillUseProtocol());
        settings.setValue("ChannelName", chnName);
        settings.endGroup();
    }
    settings.endGroup();
}

void ProjectSaver::savePeriodicMessage(QSettings &settings)
{
    settings.beginGroup("PeriodicMessage");
    settings.setValue("Enable", m_mainWindow.isEnableActiveMessage());
    auto &periodicMessage = MainWindow::getActivePeriodicMessageList();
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
    DyUdsDownloadLib::UserDefinedServiceInfo userServiceList[255];
    int realService = 0;
    if (::getServiceRunBeforeProgramming(userServiceList, 255, &realService))
    {
        settings.endGroup();
        return;
    }
    settings.beginGroup("ServiceBeforeDownload");
    for (int i = 0; i < realService; i++)
    {
        auto userService = userServiceList[i];
        settings.beginGroup(userService.name);
        settings.setValue("ServiceId", userService.serviceId);
        settings.setValue("reqdata", vectorCharHexToQString(ByteArray(userService.reqData,userService.reqData+userService.reqDataLen)));
        settings.setValue("checkedRespData", vectorCharHexToQString(ByteArray(userService.checkedRespData,userService.checkedRespData+userService.checkedRespDataLen)));
        settings.endGroup();
    }
    int session = 0, securityLevel = 0;
    if (!getServiceBeforeProgrammingRunSession( &session, &securityLevel))
    {
        settings.setValue("Session", session);
        settings.setValue("SecurityLevel", securityLevel);
    }

    settings.endGroup();

    if (::getServiceRunAfterProgramming(userServiceList, 255, &realService))
    {
        settings.endGroup();
        return;
    }
    settings.beginGroup("ServiceAfterDownload");
    for (int i = 0; i < realService; i++)
    {
        auto userService = userServiceList[i];
        settings.beginGroup(userService.name);
        settings.setValue("ServiceId", userService.serviceId);
        settings.setValue("reqdata", vectorCharHexToQString(ByteArray(userService.reqData,userService.reqData+userService.reqDataLen)));
        settings.setValue("checkedRespData", vectorCharHexToQString(ByteArray(userService.checkedRespData,userService.checkedRespData+userService.checkedRespDataLen)));
        settings.endGroup();
    }
    if (!getServiceAfterProgrammingRunSession(&session, &securityLevel))
    {
        settings.setValue("Session", session);
        settings.setValue("SecurityLevel", securityLevel);
    }
    settings.endGroup();

    settings.endGroup();
}
