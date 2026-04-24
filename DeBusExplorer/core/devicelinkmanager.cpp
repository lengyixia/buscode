#include "devicelinkmanager.h"
#include "periodicmsgreceiver.h"
#include "databasemanager.h"

#include "Debus_Common.h"
#include "Debus_Common_CPP.h"
#include "Debus_FLEXRAY.h"
#include "Debus_CAN.h"
#include "Debus_LIN.h"

DeviceLinkManager::DeviceLinkManager(QObject *parent)
    : QObject(parent)
{
    connect(this,&DeviceLinkManager::sdkThreadToUiThread,this,&DeviceLinkManager::onSdkThreadToUiThread,Qt::QueuedConnection);

    //端口变化的回调
    SetChnsChangeCallBackOBj(std::bind(&DeviceLinkManager::chnsChangeCallback,this,std::placeholders::_1));
    //iEngine连接变化的回调
    SetCommStateChangeCallBackObj(std::bind(&DeviceLinkManager::connChangeCallback,this,std::placeholders::_1));
    //让skd读取检测一下硬件连接
    GetAvaliableChns(nullptr,0);
}

//返回iEngine能够检测到的所有的真实端口
QList<Channel> DeviceLinkManager::getValidChnList()
{
    QReadLocker locker(&m_rwMutex);
    return m_validChnList;
}

//返回iEngine能够检测到，但没有被绑定的真实端口
QList<Channel> DeviceLinkManager::getUnusedChnList()
{
    QReadLocker locker(&m_rwMutex);
    QList<Channel> ret;
    for(auto &chn : m_validChnList)
    {
        QString vChnName = m_devConnMap.key(chn.name,QString());
        if(vChnName.isEmpty())
        {
            ret.push_back(chn);
        }
    }
    return ret;
}

//返回iEngine能够检测到的所有的真实端口的数量
int DeviceLinkManager::getValidChnNum()
{
    QReadLocker locker(&m_rwMutex);
    return m_validChnList.size();
}

//将端口打开并添加到Handle中
bool DeviceLinkManager::bindChannel(const QString &vName, const QString &rName)
{
    {
        QWriteLocker locker(&m_rwMutex);
        if(m_devConnMap.contains(vName)) return false;
//        //打开端口并添加到handle中
//        auto nameLatin1 = rName.toLatin1();
//        auto nameCh = nameLatin1.data();
//        int ret = 0;

//        ret = OpenChn(nameCh,10);
//        if(ret != SUCCESS) return false;
//        ret =pMsgReciever->bindChnToRxHandle(nameCh);
//        if(ret != SUCCESS)
//        {
//            CloseChn(nameCh);
//            return false;
//        }

        m_devConnMap.insert(vName,rName);
    }
//    //特殊处理fxr接口
//    dealNewFxrBind(vName,rName);
//    emit bindChnChanged();
    return true;
}

bool DeviceLinkManager::openAllChannel()
{
    for (const auto &rName: m_devConnMap)
    {
        int ret = 0;

        ret = OpenChn(rName.toUtf8().data(), 10);
        if(ret != SUCCESS)
            return false;
        ret = pMsgReciever->bindChnToRxHandle(rName.toUtf8().data());
        if(ret != SUCCESS)
        {
            CloseChn(rName.toUtf8().data());
            return false;
        }
    }
    emit bindChnChanged();

    return true;
}

void DeviceLinkManager::unbindChannel(const QString &vName)
{
    {
        QWriteLocker locker(&m_rwMutex);
        unbindChannel_unlock(vName);
    }
    emit bindChnChanged();
}

void DeviceLinkManager::unbindAllChannel()
{
    {
        QWriteLocker locker(&m_rwMutex);
        for(auto it = m_devConnMap.begin();it!=m_devConnMap.end();++it)
        {
            unbindChannel_unlock(it.key());
        }
    }
    emit bindChnChanged();
}

//根据真实端口名称返回虚拟端口名称
QString DeviceLinkManager::getVirualName(const QString &rName)
{
    QReadLocker locker(&m_rwMutex);
    return m_devConnMap.key(rName,QString());
}

//根据虚拟端口名称返回真实端口名称
QString DeviceLinkManager::getRealName(const QString &vName)
{
    QReadLocker locker(&m_rwMutex);
    return m_devConnMap.value(vName,QString());
}

//返回所有已绑定的虚拟端口和真实端口的map
QMap<QString, QString> DeviceLinkManager::getDevConnMap()
{
    QReadLocker locker(&m_rwMutex);
    return m_devConnMap;
}

bool DeviceLinkManager::checkRealPortValid(ChannelType tp, const QString &name)
{
    if(name.isEmpty())
        return false;
  for(auto & chn:m_validChnList)
      if(chn.type==tp&&chn.name==name)
          return true;
  return false;
}

//根据skd（端口变化）回调，重新设置可用端口
void DeviceLinkManager::onSdkThreadToUiThread(const QString &chnNames)
{
    QList<Channel> chnList;
    if(!chnNames.isEmpty())
    {
        QStringList rNameList = chnNames.split(",");
        //排序
        std::sort(rNameList.begin(),rNameList.end(),[](const QString &lhs,const QString &rhs){
            if(lhs.size()<rhs.size()) return true;
            else if(lhs.size()>rhs.size()) return false;
            return lhs < rhs;
        });

        for(auto &rName : rNameList)
        {
            c_uint8_t protocol;
            GetProtocolByChnName(rName.toLatin1().data(),&protocol);
            chnList.push_back(Channel(ChannelType(protocol),rName));
        }
    }

    setValidChnList(chnList);
    emit realChnNumChanged();
}

//设置新的可用端口
void DeviceLinkManager::setValidChnList(const QList<Channel> &chnList)
{
    {
        QWriteLocker locker(&m_rwMutex);
        m_validChnList = chnList;
    }
    emit bindChnChanged();
}

//调用sdk解绑并从handle中移除一个端口
void DeviceLinkManager::unbindChannel_unlock(const QString &vName)
{
    if(!m_devConnMap.contains(vName)) return;
    QString rName = m_devConnMap[vName];

    //将端口从handle中移除并关闭
    auto nameLatin1 = rName.toLatin1();
    auto nameCh = nameLatin1.data();
    pMsgReciever->unbindChn(nameCh);
    CloseChn(nameCh);
    if (vName.contains("CAN"))
    {
        UnloadCanDbFile(nameCh);
    }
    else if (vName.contains("LIN"))
    {
        UnloadLinDbFile(nameCh);
    }
    else if (vName.contains("FlexRay"))
    {
        UnloadFrDbFile(nameCh);
    }

    m_devConnMap.remove(vName);

}

//用于处理iEngine端口变化的回调
void DeviceLinkManager::chnsChangeCallback(const char *nameList)
{
    emit onSdkThreadToUiThread(QString(nameList));
}

//用于处理iEngine关闭的回调
void DeviceLinkManager::connChangeCallback(bool enabled)
{
    if(enabled)
    {
        emit onSdkThreadToUiThread(QString());
    }
}

////处理flexray绑定的而外操作
////如果该虚拟端口加载了数据库，那么当它绑定时，需要把数据库指针给sdk
//void DeviceLinkManager::dealNewFxrBind(const QString &vChnName, const QString &rChnName)
//{
//    if(Channel::getTypeByStr(vChnName)!=FLEXRAY) return;
//    auto handle = AppSingleton<DataBaseManager>::instance().getFibexHandle(vChnName);
//    if(!handle) return;
//}
