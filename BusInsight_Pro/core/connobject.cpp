#include "connobject.h"
#include <QDebug>
#include "recvhandle.h"
#include "projectobject.h"
#include "databasemanager.h"

#include "wizbus_error.h"
#include "wizbus_basic.h"
#include "wizbus_basic_c++.h"
#include "wizbus_flexray.h"

ConnObject::ConnObject(QObject *parent)
    : QObject(parent)
{
    connect(this,&ConnObject::spxThreadToUiThread,this,&ConnObject::onSpxThreadToUiThread,Qt::QueuedConnection);

    //端口变化的回调
    wbSetChnsChangeCallBackOBj(std::bind(&ConnObject::chnsChangeCbHelp,this,std::placeholders::_1));
    //iEngine连接变化的回调
    wbSetCommStateChangeCallBackObj(std::bind(&ConnObject::connChangeCbHelp,this,std::placeholders::_1));

    wbGetAvaliableChns(nullptr,0);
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
    wbUnbindChnFromHandle(AppSingleton<RecvHandle>::instance().m_handle,channelname);
    wbCloseChn(channelname);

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
        wbUnbindChnFromHandle(AppSingleton<RecvHandle>::instance().m_handle,channelname);
        wbCloseChn(channelname);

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
        ret = wbOpenChn(channelname,10);
        if(ret != SUCCESS)
        {
            flag = false;
            continue;
        }
        ret = wbBindChnToHandle(AppSingleton<RecvHandle>::instance().m_handle,channelname);
        if(ret != SUCCESS)
        {
            flag = false;
            wbCloseChn(channelname);
            continue;
        }

        //特殊处理fxr接口
        dealNewFxrBind(vname,rname);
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
//    for(int i =0;i<chnList.size();++i)
//        qDebug() << chnList.at(i).name;
    m_avilChnList = chnList;
    emit realChnNumChange();
}

void ConnObject::chnsChangeCbHelp(const char *nameList)
{
    QList<Channel> chnList;
    QStringList tmpList = QString(nameList).split(",");
    //排序
    std::sort(tmpList.begin(),tmpList.end(),[](const QString &lhs,const QString &rhs){
        if(lhs.size()<rhs.size()) return true;
        else if(lhs.size()>rhs.size()) return false;
        return lhs < rhs;
    });

    for(int i =0;i<tmpList.size();++i)
    {
        wb_uint8_t protocol;
        wbGetProtocolByChnName(tmpList.at(i).toLatin1().data(),&protocol);
        if(protocol>BusETHERNET) continue;
        chnList.push_back(Channel(Channel::ChannelType(protocol),tmpList.at(i)));
    }
    emit spxThreadToUiThread(chnList);
}

void ConnObject::connChangeCbHelp(bool enabled)
{
    if(enabled) return;
    emit spxThreadToUiThread(QList<Channel>());
}

void ConnObject::dealNewFxrBind(const QString &vChnName, const QString &rChnName)
{
    if(Channel::getTypeByStr(vChnName)!=Channel::FxrChannel) return;
    auto handle = AppSingleton<DataBaseManager>::instance().getFibexHandle(vChnName);
    if(!handle) return;

    int ret = 0;
    ret = wbSetFibexHandle(rChnName.toLatin1().data(),handle);
    if(ret!=SUCCESS) qDebug() << __LINE__ << ret;
}

void ConnObject::curname(QString curname)
{
    cur_devname = curname;
}
