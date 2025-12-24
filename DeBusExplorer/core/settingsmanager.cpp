#include "settingsmanager.h"

#include <QSettings>
const QString SomeIpGroup="SomeIpConfig";
/*!
    Gets the unique settings manager instance.
*/
SettingsManager *SettingsManager::instance()
{
   static SettingsManager self;
   return &self;
}

/*!
    Creates a settings manager. Should be done only once per application.
*/
SettingsManager::SettingsManager():settings(nullptr)
{

}

SettingsManager::~SettingsManager()
{
  if(settings)
      delete settings;
}

void SettingsManager::setSettings(QSettings *msettings)
{
    settings=msettings;
}

QSettings *SettingsManager::getSettings()
{
 return settings;
}

