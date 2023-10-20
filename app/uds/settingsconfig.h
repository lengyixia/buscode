#ifndef SETTINGSCONFIG_H
#define SETTINGSCONFIG_H
/// @date: 2023.08.30 change by name
/// @brief:
#include <QSettings>

class SettingsConfig
{
public:
    SettingsConfig(QString fileName);
    ~SettingsConfig();
    QVariant value(QString group, QString key);
    QStringList keysInGroup(const QString &group);
    void setValue(const QString &group, const QString &key, const QString &valut);
    void beginGroup(const QString &group);
    void endGroup();    
    QSettings *settings() const;
private:
    QSettings *m_settings = nullptr;
};

#endif // SETTINGSCONFIG_H
