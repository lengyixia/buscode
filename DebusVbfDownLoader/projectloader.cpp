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

}

void ProjectLoader::loadUdsAndChannelParameter(QSettings &settings)
{

}

void ProjectLoader::loadEcuParameter(QSettings &settings)
{
}

void ProjectLoader::loadPeriodicMessage(QSettings &settings)
{
}

void ProjectLoader::loadFlushConfig(QSettings &settings)
{
}
