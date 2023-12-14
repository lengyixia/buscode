#include "connobject.h"
#include <QDebug>
#include "wizbus_error.h"
#include "wizbus_basic.h"
#include "wizbus_basic_c++.h"
#include "canobject.h"
#include "linobject.h"
#include "projectobject.h"

static void *getHandleByVname(const QString &vname)
{
    if(vname.contains("CAN")) return AppSingleton<CanObject>::instance().m_recvHandle;
    else if(vname.contains("LIN")) return AppSingleton<LinObject>::instance().m_recvHandle;
    return nullptr;
}


ConnObject::ConnObject(QObject *parent)
    : QObject(parent)
{
    connect(this,&ConnObject::spxThreadToUiThread,this,&ConnObject::onSpxThreadToUiThread,Qt::QueuedConnection);

    //端口变化的回调
    wbSetChnsChangeCallBackOBj(std::bind(&ConnObject::chnsChangeCbHelp,this,std::placeholders::_1));
    //iEngine连接变化的回调
    wbSetCommStateChangeCallBackObj(std::bind(&ConnObject::connChangeCbHelp,this,std::placeholders::_1));
}

//bool ConnObject::bindChnName(const QString &vname, const QString &rname)
//{
//    if(m_rTovMap.contains(rname))
//    {
//        if(m_rTovMap[rname]==vname) return true;
//        return false;
//    }
//    unbindChnName(vname);

//    //打开端口，并添加到handle
//    auto btychnname = rname.toLatin1();
//    auto channelname = btychnname.data();
//    wbOpenChannel(channelname,10);
//    qDebug() << QString("%1.%2:").arg("wbAddChnToHandle").arg(channelname) << wbAddChnToHandle(AppSingleton<CanObject>::instance().m_recvHandle,channelname);

//    m_vTorMap.insert(vname,rname);
//    m_rTovMap.insert(rname,vname);
//    emit AppSingleton<ProjectObject>::instance().bindNewChannel(rname,vname);
//    if (!m_rTovMap.isEmpty())
//    {
//        m_devConnected = true;
//        emit devConnectStateChanged(m_devConnected);
//    }
//    return true;
//}

void ConnObject::unbindChnName(const QString &vname)
{
    if(!m_vTorMap.contains(vname)) return;
    QString rname = m_vTorMap[vname];

    //关闭端口，并移除handle
    auto btychnname = rname.toLatin1();
    auto channelname = btychnname.data();
    wbRemoveChnFromHandle(getHandleByVname(vname),channelname);
    wbCloseChannel(channelname);

    m_rTovMap.remove(rname);
    m_vTorMap.remove(vname);
    emit AppSingleton<ProjectObject>::instance().unbindNewChannel(rname,vname);
    if (m_rTovMap.isEmpty())
    {
        emit devConnectStateChanged(false);
    }
}

bool ConnObject::bindChannels(const QList<QPair<QString, QString> > &pairList)
{
    //清除之前的绑定
    for(auto it = m_rTovMap.cbegin();it!=m_rTovMap.cend();++it)
    {
        //关闭端口，并移除handle
        const QString vname = it.value();
        const QString rname = it.key();
        QByteArray btychnname = rname.toLatin1();
        char *channelname = btychnname.data();
        wbRemoveChnFromHandle(getHandleByVname(vname),channelname);
        wbCloseChannel(channelname);

        //通知其他窗口
        emit AppSingleton<ProjectObject>::instance().unbindNewChannel(rname,vname);
    }
    m_rTovMap.clear();
    m_vTorMap.clear();

    //绑定新的接口
    bool flag = true;
    for(int i =0;i<pairList.size();++i)
    {
        //打开端口，并添加到handle
        const QString vname = pairList[i].first;
        const QString rname = pairList[i].second;
        if(rname.isEmpty()) continue;
        if(m_rTovMap.contains(rname))
        {
            flag = false;
            continue;
        }
        QByteArray btychnname = rname.toLatin1();
        char *channelname = btychnname.data();
        int ret = 0;
        ret = wbOpenChannel(channelname,10);
        if(ret != WIZBUS_NO_ERROR)
        {
            flag = false;
            continue;
        }
        ret = wbAddChnToHandle(getHandleByVname(vname),channelname);
        if(ret != WIZBUS_NO_ERROR)
        {
            flag = false;
            wbCloseChannel(channelname);
            continue;
        }

        //保存并通知其他窗口
        m_vTorMap.insert(vname,rname);
        m_rTovMap.insert(rname,vname);
        emit AppSingleton<ProjectObject>::instance().bindNewChannel(rname,vname);
    }

    m_devConnected = !m_rTovMap.isEmpty();
    emit devConnectStateChanged(m_devConnected);
    return flag;
}

QString ConnObject::getVirualName(const QString &rname)
{
    if(!m_rTovMap.contains(rname)) return QString();
    return m_rTovMap[rname];
}

QString ConnObject::getRealName(const QString &vname)
{
    if(!m_vTorMap.contains(vname)) return QString();
    return m_vTorMap[vname];
}

QMap<QString, QString> ConnObject::getVToRMap()
{
    return m_vTorMap;
}

QMap<QString, QString> ConnObject::getRToVMap()
{
    return m_rTovMap;
}

int ConnObject::getUsedRealChnNum()
{
    return m_rTovMap.size();
}

void ConnObject::onSpxThreadToUiThread(QList<Channel> chnList)
{
    for(int i =0;i<chnList.size();++i)
        qDebug() << chnList.at(i).name;
    m_avilChnList = chnList;

    emit realChnNumChange();

    //创建接收数据的handle
    CanObject &canObj = AppSingleton<CanObject>::instance();
    if(!canObj.m_recvHandle)
    {
        int ret = wbCreatRecvHandle(&canObj.m_recvHandle,5000);
        qDebug() << "wbCreatRecvHandle(CAN):" << ret;
    }
    LinObject &linObj = AppSingleton<LinObject>::instance();
    if(!linObj.m_recvHandle)
    {
        int ret = wbCreatRecvHandle(&linObj.m_recvHandle,5000);
        qDebug() << "wbCreatRecvHandle(LIN):" << ret;
    }
}

void ConnObject::chnsChangeCbHelp(const char *nameList)
{
    QList<Channel> chnList;
    QStringList tmpList = QString(nameList).split(",");
    for(int i =0;i<tmpList.size();++i)
    {
        wb_uint8_t protocol;
        wbGetProtocolByChn(tmpList.at(i).toLatin1().data(),&protocol);
        if(protocol!=PROTOCOL::BusCAN && protocol!=PROTOCOL::BusLIN) continue;
        chnList.push_back(Channel(protocol==PROTOCOL::BusCAN?Channel::CanChannel:Channel::LinChannel,tmpList.at(i)));
    }
    emit spxThreadToUiThread(chnList);
}

void ConnObject::connChangeCbHelp(bool enabled)
{
    if(enabled) return;
    emit spxThreadToUiThread(QList<Channel>());
}

void ConnObject::curname(QString curname)
{
    cur_devname = curname;
}
