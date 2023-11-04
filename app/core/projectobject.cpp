#include "projectobject.h"

ProjectObject::ProjectObject(QObject *parent)
    : QObject(parent)
{
}

void ProjectObject::setRunning(bool running)
{
    if(m_running == running) return;
    m_running = running;
    emit runningChange(m_running);
}

bool ProjectObject::getRunning()
{
    return m_running;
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
    m_channelNumMap[key] = num;

    switch (type)
    {
        case Channel::ChannelType::CanChannel:
            emit canNumChange(num);
            break;
        case Channel::ChannelType::LinChannel:
            emit linNumChange(num);
            break;
        default:
            break;
    }
}
