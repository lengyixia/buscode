#include "connobject.h"
#include <QDebug>
#include "wizbus_basic.h"
#include "wizbus_basic_c++.h"
#include "canobject.h"
#include "projectobject.h"

ConnObject::ConnObject(QObject *parent)
    : QObject(parent)
{
    connect(this,&ConnObject::spxThreadToUiThread,this,&ConnObject::onSpxThreadToUiThread,Qt::QueuedConnection);

    //端口变化的回调
    wbSetChnsChangeCallBackOBj(std::bind(&ConnObject::chnsChangeCbHelp,this,std::placeholders::_1));
    //iEngine连接变化的回调
    wbSetCommStateChangeCallBackObj(std::bind(&ConnObject::connChangeCbHelp,this,std::placeholders::_1));
}

bool ConnObject::bindChnName(const QString &vname, const QString &rname)
{
    if(m_rTovMap.contains(rname))
    {
        if(m_rTovMap[rname]==vname) return true;
        return false;
    }
    unbindChnName(vname);

    //打开端口，并添加到handle
    auto btychnname = rname.toLatin1();
    auto channelname = btychnname.data();
    wbOpenChannel(channelname,10);
    qDebug() << QString("%1.%2:").arg("wbAddChnToHandle").arg(channelname) << wbAddChnToHandle(AppSingleton<CanObject>::instance().m_recvHandle,channelname);

    m_vTorMap.insert(vname,rname);
    m_rTovMap.insert(rname,vname);
    emit AppSingleton<ProjectObject>::instance().bindNewChannel(rname,vname);
    if (!m_rTovMap.isEmpty())
    {
        m_devConnected = true;
        emit devConnectStateChanged(m_devConnected);
    }
    return true;
}

void ConnObject::unbindChnName(const QString &vname)
{
    QString rname = m_vTorMap[vname];

    //关闭端口，并移除handle
    auto btychnname = rname.toLatin1();
    auto channelname = btychnname.data();
    wbRemoveChnFromHandle(AppSingleton<CanObject>::instance().m_recvHandle,channelname);
    wbCloseChannel(channelname);

    m_rTovMap.remove(rname);
    m_vTorMap.remove(vname);
    emit AppSingleton<ProjectObject>::instance().unbindNewChannel(rname,vname);
    if (m_rTovMap.isEmpty())
    {
        m_devConnected = false;
        emit devConnectStateChanged(m_devConnected);
    }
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

void ConnObject::onSpxThreadToUiThread(QList<Channel> chnList)
{
    for(int i =0;i<chnList.size();++i)
        qDebug() << chnList.at(i).name;
    m_avilChnList = chnList;

    //创建接收数据的handle
    CanObject &obj = AppSingleton<CanObject>::instance();
    if(!obj.m_recvHandle)
    {
        int ret = wbCreatRecvHandle(&obj.m_recvHandle,2000);
        qDebug() << "wbCreatRecvHandle：" << ret;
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
        if(protocol!=PROTOCOL_TYPE::CAN && protocol!=PROTOCOL_TYPE::LIN) continue;
        chnList.push_back(Channel(protocol==PROTOCOL_TYPE::CAN?Channel::CanChannel:Channel::LinChannel,tmpList.at(i)));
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
