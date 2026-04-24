#ifndef DEVICELINKMANAGER_H
#define DEVICELINKMANAGER_H

#include "appsingleton.h"
#include "channel.h"

#include <QObject>
#include <QMap>
#include <QReadWriteLock>

/// @date: 2024.04.03 change by whm
/// @brief:将原本的ConnObject类改为此类
/// 该类为线程安全的类，可以在多个线程中访问
/// 最好在mainwindow中调用AppSingleton<DeviceLinkManager>::instance().init(),确保在ui线程中创建
class DeviceLinkManager : public QObject
{
    Q_OBJECT
public:
    explicit DeviceLinkManager(QObject *parent = nullptr);

    void init() {}
    QList<Channel> getValidChnList();
    QList<Channel> getUnusedChnList();
    int getValidChnNum();
    bool bindChannel(const QString &vName,const QString &rName);
    bool openAllChannel();
    void unbindChannel(const QString &vName);
    void unbindAllChannel();
    QString getVirualName(const QString &rName);
    QString getRealName(const QString &vName);
    QMap<QString,QString> getDevConnMap();
    bool checkRealPortValid(ChannelType tp,const QString& name);

signals:
    void realChnNumChanged();
    void bindChnChanged();
    //从sdk线程带出参数
    void sdkThreadToUiThread(const QString &chnNames);
    void channelUnloadDataBase(const QMap<QString, MappingPara>& para);

private slots:
    void onSdkThreadToUiThread(const QString &chnNames);

private:
    void setValidChnList(const QList<Channel> &chnList);
    void unbindChannel_unlock(const QString &vName);
    //sdk的回调函数
    void chnsChangeCallback(const char *nameList);
    void connChangeCallback(bool enabled);
//    //如果连接了flexry端口，需要把数据库指针传给skd
//    void dealNewFxrBind(const QString &vChnName,const QString &rChnName);

    QReadWriteLock m_rwMutex;
    QList<Channel> m_validChnList;
    QMap<QString,QString> m_devConnMap; //<虚拟，真实>
};

#endif // DEVICELINKMANAGER_H
