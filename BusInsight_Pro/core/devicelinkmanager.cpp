#include "devicelinkmanager.h"

DeviceLinkManager::DeviceLinkManager(QObject *parent)
    : QObject(parent)
{
}

QList<Channel> DeviceLinkManager::getValidChnList()
{

}

void DeviceLinkManager::onSdkThreadToUiThread(QList<Channel> chnList)
{

}

void DeviceLinkManager::chnsChangeCallback(const char *nameList)
{

}

void DeviceLinkManager::connChangeCallback(bool enabled)
{

}

void DeviceLinkManager::dealNewFxrBind(const QString &vChnName, const QString &rChnName)
{

}
