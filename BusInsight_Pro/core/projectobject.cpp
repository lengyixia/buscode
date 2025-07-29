#include "projectobject.h"
#include "appsingleton.h"


CanE2EParm ProjectObject::e2ePram = {0x1021,0xFFFF,0x0000};
QList<uint16_t> ProjectObject::CanNumList{2,4,6,8,10,12,24,48,96,192,384,576};
QList<uint16_t> ProjectObject::LinNumList{0,2,4,6,8,10,12,24,48,96,192};
QList<uint16_t> ProjectObject::FrNumList{0,1,2,4,6,12};
QList<uint16_t> ProjectObject::EthNumList{0,1,2,4,6,12,24,48};
ProjectObject::ProjectObject(QObject *parent)
    : QObject(parent)
{
}

//设置当前项目的路径
void ProjectObject::setProjectPath(const QString &path)
{
    m_projectPath = path;
}

//返回当前项目的路径
QString ProjectObject::getProjectPath()
{
    return m_projectPath;
}

//添加一个项目的历史路径
void ProjectObject::addHistoryPath(const QString &path)
{
    m_historyPath.removeOne(path);
    m_historyPath.push_front(path);
    //m_historyPath = m_historyPath.mid(0,5);
}

//移除某个项目的历史路径
void ProjectObject::removeHistoryPath(const QString &path)
{
    m_historyPath.removeOne(path);
}

//返回所有历史项目的路径
QStringList ProjectObject::getHistoryPath()
{
    return m_historyPath;
}

//设置项目的运行状态
void ProjectObject::setRunning(bool running)
{
    m_running = running;
    emit proStatusChange(running);
}

//返回项目的运行状态
bool ProjectObject::isRunning()
{
    return m_running;
}

//设置项目开始的时间
void ProjectObject::setTimeStart(qint64 time)
{
    timeStart = time;
}

//返回项目开始的时间
qint64 ProjectObject::getTimeStart()
{
    return timeStart;
}

//返回项目中所有的端口数量
int ProjectObject::getAllProjectChnNum()
{
    int num = 0;
    for(auto it = m_channelNumMap.begin();it!=m_channelNumMap.end();++it)
    {
        num += it.value();
    }
    return num;
}

//返回对应协议的当前数量
int ProjectObject::getChannelNum(Channel::ChannelType type)
{
    int key = static_cast<int>(type);
    if(m_channelNumMap.contains(key)) return m_channelNumMap[key];
    return 0;
}

//设置对应协议的最大接口数量
void ProjectObject::resetChannelNum(Channel::ChannelType type, int num)
{
    int key = static_cast<int>(type);
    if(m_channelNumMap[key] == num) return;

    switch (type)
    {
        case Channel::CanChannel:
        for(auto i:CanNumList)
        {
            if(num<=i)
            {
                num=i;
                break;
            }
        }
        m_channelNumMap[key] = num;
        emit canNumChange(num);

            break;
        case Channel::LinChannel:
        for(auto i:LinNumList)
        {
            if(num<=i)
            {
                num=i;
                break;
            }
        }
        m_channelNumMap[key] = num;
            emit linNumChange(num);
            break;
        case Channel::FxrChannel:
        for(auto i:FrNumList)
        {
            if(num<=i)
            {
                num=i;
                break;
            }
        }
        m_channelNumMap[key] = num;
            emit fxrNumChange(num);
            break;
        case Channel::EthChannel:
        for(auto i:EthNumList)
        {
            if(num<=i)
            {
                num=i;
                break;
            }
        }
        m_channelNumMap[key] = num;
        emit ethNumChange(num);
        default:
            break;
    }
}

QStringList ProjectObject::getPanelPicturePath()
{
    return m_imagePath;
}

void ProjectObject::addPanelPicturePath(const QString &path)
{
    m_imagePath.push_back(path);
}

BusDataFrameImpl::BusDataFrameImpl()
    : m_startTime(0)
{
    QObject::connect(&AppSingleton<ProjectObject>::instance(),&ProjectObject::proStatusChange,[this](bool running){
        if(running)
        {
            m_startTime = 0;
            m_lastTimeMap.clear();
        }
    });
}

qint64 BusDataFrameImpl::calAbsoluteTime(qint64 curTime)
{
    if(m_startTime == 0)
    {
        m_startTime = curTime;
        AppSingleton<ProjectObject>::instance().setTimeStart(m_startTime); //保存项目开始时间（jyq）
    }
    return curTime - m_startTime;
}

qint64 BusDataFrameImpl::calRelativeTime(const QString &key, qint64 absolutTime)
{
    int lastTime = m_lastTimeMap.contains(key) ? m_lastTimeMap[key] : 0;
    int ret = absolutTime - lastTime;
    m_lastTimeMap[key] = absolutTime;
    return ret;
}

BusDataFrameImpl impl;
