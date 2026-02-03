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

}

void ProjectSaver::saveUdsAndChannelParameter(QSettings &settings)
{

}

void ProjectSaver::saveEcuParameter(QSettings &settings)
{
}

void ProjectSaver::savePeriodicMessage(QSettings &settings)
{
}

void ProjectSaver::saveFlushConfig(QSettings &settings)
{

}
