#ifndef SETTINGSMANAGER_H
#define SETTINGSMANAGER_H

#include <QSettings>

class SettingsManagerPrivate;

class SettingsManager : public QObject
{
    Q_OBJECT
public:

    explicit SettingsManager();
    ~SettingsManager();

    static QString getConfigPath();
    static QString getLogDir(bool isCreate);
    static QString getConfigFilePath();

private:

};

#endif // SETTINGSMANAGER_H
