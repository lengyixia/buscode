#include "projectobject.h"

ProjectObject::ProjectObject(QObject *parent)
    : QObject(parent)
{
}

void ProjectObject::setProjectPath(const QString &path)
{
    m_projectPath = path;
}

QString ProjectObject::getProjectPath()
{
    return m_projectPath;
}

void ProjectObject::addHistoryPath(const QString &path)
{
    m_historyPath.removeOne(path);
    m_historyPath.push_front(path);
    m_historyPath = m_historyPath.mid(0,5);
}

void ProjectObject::removeHistoryPath(const QString &path)
{
    m_historyPath.removeOne(path);
}

QStringList ProjectObject::getHistoryPath()
{
    return m_historyPath;
}

void ProjectObject::setRunning(bool running)
{
    m_running = running;
    emit proStatusChange(running);
}

bool ProjectObject::isRunning()
{
    return m_running;
}

void ProjectObject::setTimeStart(qint64 time)
{
    timeStart = time;
}

qint64 ProjectObject::getTimeStart()
{
    return timeStart;
}

int ProjectObject::getAllProjectChnNum()
{
    int num = 0;
    for(auto it = m_channelNumMap.begin();it!=m_channelNumMap.end();++it)
    {
        num += it.value();
    }
    return num;
}

int ProjectObject::getChannelNum(Channel::ChannelType type)
{
    int key = static_cast<int>(type);
    if(m_channelNumMap.contains(key)) return m_channelNumMap[key];
    return 0;
}

void ProjectObject::resetChannelNum(Channel::ChannelType type, int num)
{
    int key = static_cast<int>(type);
    if(m_channelNumMap[key] == num) return;
    m_channelNumMap[key] = num;
    switch (type)
    {
        case Channel::CanChannel:
            Q_ASSERT(num%2==0 && 0<=num && num<=m_canMaxNum);
            emit canNumChange(num);
            break;
        case Channel::LinChannel:
            Q_ASSERT(num%2==0 && 0<=num && num<=m_linMaxNum);
            emit linNumChange(num);
            break;
        case Channel::FxrChannel:
            Q_ASSERT(0<=num && num<=m_fxrMaxNum);
            emit fxrNumChange(num);
            break;
        case Channel::EthChannel:
            Q_ASSERT(num==0);
            emit ethNumChange(num);
        default:
            break;
    }
}
