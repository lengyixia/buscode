#ifndef DEVICELINKMANAGER_H
#define DEVICELINKMANAGER_H

#include "appsingleton.h"
#include "channel.h"

#include <QObject>
#include <QMap>
#include <QReadWriteLock>

class DeviceLinkManager : public QObject
{
    Q_OBJECT
public:
    explicit DeviceLinkManager(QObject *parent = nullptr);

    void init() {}
    QList<Channel> getValidChnList();
    //bool bindChannels(const QString )

signals:
    void realChnNumChanged();
    //从sdk线程带出参数
    void sdkThreadToUiThread(QList<Channel> chnList);

private slots:
    void onSdkThreadToUiThread(QList<Channel> chnList);

private:
    //sdk的回调函数
    void chnsChangeCallback(const char *nameList);
    void connChangeCallback(bool enabled);
    //如果连接了flexry端口，需要把数据库指针传给skd
    void dealNewFxrBind(const QString &vChnName,const QString &rChnName);

    QReadWriteLock m_rwMutex;
    QList<Channel> m_validChnList;
    QMap<QString,QString> m_devConnMap; //<虚拟，真实>
};

#endif // DEVICELINKMANAGER_H
