#include "projectloader.h"
#include <QSettings>
#include <QFileInfo>
#include "mainwindow.h"

void ProjectLoader::loadProject(const QString proPath)
{
    QSettings settings(proPath);
    m_proPath = proPath;
}

void ProjectLoader::setProjectPath(const QString &proPath)
{
    m_proPath = proPath;
}

QString ProjectLoader::getProjectPath()
{
    return m_proPath;
}

void ProjectLoader::loadVBFFiles(QSettings &settings)
{
    settings.beginGroup("VBF FILE");
    QStringList vbfList = settings.value("LoadVBFs").toStringList();
    for (const auto &vbfFile: vbfList)
    {
        QString loadPath = vbfFile;
        if (!QFileInfo(vbfFile).exists())
        {
            loadPath = QString("%1/%2").arg(QFileInfo(m_proPath).path()).arg(QFileInfo(vbfFile).fileName());
        }
        m_mainWindow.loadVBFFile(loadPath);
    }
}

void ProjectLoader::loadUdsAndChannelParameter(QSettings &settings)
{
    settings.beginGroup("UDSANDCHANNELPARAMETER");
    uint32_t requestId = settings.value("RequestId").toUInt();
    uint32_t responseId = settings.value("ResponseId").toUInt();
    bool enableFpadding = settings.value("UseFpadding").toBool();
    uint8_t framePadding = settings.value("FramePadding").toUInt();
    bool enableFcPadding = settings.value("FCPadding").toUInt();
    uint8_t fcPadding = settings.value("FcPadding").toUInt();
    bool diagnoseByCanFd = settings.value("DiagnoseByCanFd").toBool();
    uint8_t canFdDlc = settings.value("CanFdDlc").toUInt();
    bool enableBrs = settings.value("EnableBrs").toBool();
    bool useChannelSettings = settings.value("UseChannelSettings").toBool();
    qulonglong abaudrate = settings.value("Abaudrate").toULongLong();
    float asamplingPoint = settings.value("ASamplePoint").toFloat();
    qulonglong bbaudrate = settings.value("Bbaudrate").toULongLong();
    float bsamplingPoint = settings.value("BSamplePoint").toFloat();
    DIAGNOSE_PARAMETER diagnoseParameter;
    diagnoseParameter.requestId = requestId;
    diagnoseParameter.responseId = responseId;
    diagnoseParameter.useTransmitPadding = enableFpadding;
    diagnoseParameter.transmitFramePadding = framePadding;
    diagnoseParameter.useFlowControlPadding = enableFcPadding;
    diagnoseParameter.flowControlPadding = fcPadding;
    diagnoseParameter.maxCanFdDlc = canFdDlc;
    diagnoseParameter.enableBrs = enableBrs;
    diagnoseParameter.useCanFd = diagnoseByCanFd;
    CHANNEL_PARAMETER channelParameter;
    channelParameter.aBaudrate = abaudrate;
    channelParameter.aSamplePoint = asamplingPoint;
    channelParameter.bBaudrate = bbaudrate;
    channelParameter.bSamplePoint = bsamplingPoint;
    m_mainWindow.setUseChannelSettings(useChannelSettings);
}
