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
    if(m_running == running) return;
    m_running = running;
    if(m_running == false) m_startTime = 0;
}

bool ProjectObject::getRunning()
{
    return m_running;
}

double ProjectObject::getRelativeTime(quint64 time)
{
    if(m_startTime == 0)
    {
        m_startTime = time;
        return 0;
    }
    return static_cast<double>(time - m_startTime) / 1000000000;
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
            emit canNumChange(num);
            break;
        case Channel::LinChannel:
            emit linNumChange(num);
            break;
        case Channel::FxrChannel:
            emit fxrNumChange(num);
            break;
        case Channel::EthChannel:
            emit ethNumChange(num);
        default:
            break;
    }
}
