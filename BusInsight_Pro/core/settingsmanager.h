#ifndef SETTINGSMANAGER_H
#define SETTINGSMANAGER_H

#include <QSettings>

extern const QString SomeIpGroup;

class SettingsManager : public QObject
{
    Q_OBJECT
public:
    static SettingsManager *instance();
    ~SettingsManager();

    void setSettings(QSettings *settings);
    QSettings *getSettings();

private:
     explicit SettingsManager();
    QSettings* settings;

};

#endif // SETTINGSMANAGER_H
