#include "settingsconfig.h"
#include <QDebug>

/// @date: 2023.08.30 change by name
/// @brief:

SettingsConfig::SettingsConfig(QString fileName)
{
    m_settings = new QSettings(fileName, QSettings::IniFormat);
}

SettingsConfig::~SettingsConfig()
{
    delete m_settings;
}

QVariant SettingsConfig::value(QString group, QString key)
{
    m_settings->beginGroup(group);
    QVariant value = m_settings->value(key);
    m_settings->endGroup();
    return value;
}

QStringList SettingsConfig::keysInGroup(const QString &group)
{
    m_settings->beginGroup(group);
    QStringList sl = m_settings->allKeys();
    m_settings->endGroup();
    return sl;
}

void SettingsConfig::setValue(const QString &group, const QString &key, const QString &value)
{
    m_settings->beginGroup(group);
    qInfo() << __func__ << QVariant(value);
    m_settings->setValue(key, value);
    m_settings->endGroup();
}

void SettingsConfig::beginGroup(const QString &group)
{
    m_settings->beginGroup(group);
}

void SettingsConfig::endGroup()
{
    m_settings->endGroup();
}

QSettings *SettingsConfig::settings() const
{
    return m_settings;
}
