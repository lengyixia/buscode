#ifndef PROJECTOBJECT_H
#define PROJECTOBJECT_H

#include <QObject>
#include <QMap>
#include "appsingleton.h"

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

signals:
    void bindNewChannel(const QString &rname,const QString &vname);
    void unbindNewChannel(const QString &rname,const QString &vname);
    void canNumChange(int num);
    void linNumChange(int num);

    void runningChange(bool running);

private:
    bool m_running = false;             //项目是否start
};

#endif // PROJECTOBJECT_H
