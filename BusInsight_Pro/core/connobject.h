#ifndef CONNOBJECT_H
#define CONNOBJECT_H

#include <QObject>
#include "appsingleton.h"
#include "channel.h"
#include <QMap>

/// @date: 2023.10.09 change by whm
/// @brief:该对象使用AppSingleton实现单例
/// 用于设备连接的通知
class ConnObject : public QObject
{
    Q_OBJECT
public:
    ConnObject(QObject *parent = nullptr);

    QList<Channel> getAvilChnList() {return m_avilChnList;}
    //bool bindChnName(const QString &vname,const QString &rname);
    void unbindChnName(const QString &vname);
    bool bindChannels(const QList<QPair<QString,QString>> &pairList);
    QString getVirualName(const QString &rname);
    QString getRealName(const QString &vname);
    QMap<QString,QString> getVToRMap();
    QMap<QString,QString> getRToVMap();
    int getUsedRealChnNum();

    bool m_devConnected = false;
    QString cur_devname;

signals:
    void realChnNumChange();
    //用于从libspx的线程中取得数据
    void spxThreadToUiThread(QList<Channel> chnList);
    void devConnectStateChanged(bool isConnected);

public slots:
    void curname(QString curname);

private slots:
    void onSpxThreadToUiThread(QList<Channel> chnList);

private:
    //发送spxThreadTouiThread信号给ui线程
    void chnsChangeCbHelp(const char *nameList);
    void connChangeCbHelp(bool enabled);
    //如果连接了flexry端口，需要告诉其数据库
    void dealNewFxrBind(const QString &vChnName,const QString &rChnName);

    QList<Channel> m_avilChnList;
    QMap<QString,QString> m_vTorMap;//<虚拟，真实>
    QMap<QString,QString> m_rTovMap;//<真实，虚拟>
};

#endif // CONNOBJECT_H
