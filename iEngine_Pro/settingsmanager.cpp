#include "globalconstants.h"
#include "app_version.h"
#include "settingsmanager.h"

#include <QDir>
#include <QStandardPaths>
#include <QSettings>



/*!
    Creates a settings manager. Should be done only once per application.
*/
SettingsManager::SettingsManager()
{
}

SettingsManager::~SettingsManager()
{
}

QString SettingsManager::getConfigPath()
{
    QString configPath;

    configPath = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation);
#if defined(Q_OS_UNIX) && !defined(Q_OS_MAC)
    configPath += QLatin1String("/data");
#endif
    configPath += QLatin1Char('/')
            + QLatin1String(Core::Constants::APP_SETTINGSVARIANT_STR);

    return configPath;
}

QString SettingsManager::getLogDir(bool isCreate)
{
    QString logDir = getConfigPath() +
            QLatin1Char('/') + Constants::CONFIG_FILESUBDIR;
    if (isCreate) {
        QDir dir;
        dir.mkpath(logDir);
    }

    return logDir;
}

QString SettingsManager::getConfigFilePath()
{
    return getConfigPath()+QLatin1Char('/')+Constants::CONFIG_FILENAME;
}

