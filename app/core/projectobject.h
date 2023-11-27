#ifndef PROJECTOBJECT_H
#define PROJECTOBJECT_H

#include <QObject>
#include <QMap>
#include "appsingleton.h"
#include "channel.h"

/// @date: 2023.09.28 change by whm
/// @brief:该对象使用AppSingleton实现单例
/// 用于整个项目中传递一些信号
class ProjectObject : public QObject
{
    Q_OBJECT;
public:
    ProjectObject(QObject *parent = nullptr);

    void setRunning(bool running);
    bool getRunning();
    double getRelativeTime(quint64 time);

    int getChannelNum(Channel::ChannelType type);
    void resetChannelNum(Channel::ChannelType type,int num);

signals:
    void bindNewChannel(const QString &rname,const QString &vname);
    void unbindNewChannel(const QString &rname,const QString &vname);
    void canNumChange(int num);
    void linNumChange(int num);

    void runningChange(bool running);

    void signalSelect(const QString&,const QString&); //传递添加graphic信号

private:
    bool m_running = false;             //项目是否start
    quint64 m_startTime = 0;            //项目开始的(微秒)时间戳
    QMap<int,int> m_channelNumMap;      //保存每种类型chn的数量
};

#endif // PROJECTOBJECT_H
