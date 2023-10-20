#include "projectmanager.h"
#include <QDomDocument>
#include <QtXml>
#include "connobject.h"

using namespace WizbusPorject;
XNode *ProjectManager::creatNewNode(Protocol p, const QString &chn, NodeType t, const QString & nm, bool enable)
{
    XNode* node=nullptr;
    try{
    node =new XNode(chn,t,nm,enable);
    }
        catch(std::bad_alloc)
    {
    return nullptr;
    }

    m_ProtocolNodeMap[p]<<node;
    return node;
}

XNode *ProjectManager::creatNewNode(Protocol p)
{
    XNode* node=nullptr;
    try{
    node =new XNode();
    }
    catch(std::bad_alloc)
    {
    return nullptr;
    }

    m_ProtocolNodeMap[p]<<node;
    hasChange=true;
    return node;
}

void ProjectManager::removeNode(XNode *node)
{
    if(!node)
        return;
    for(auto& li:m_ProtocolNodeMap)
        li.removeOne(node);
    hasChange=true;
    delete node;
}

void ProjectManager::removeNode(Protocol p, const QString & chn, NodeType type, const QString & nm)
{
    auto& ref=m_ProtocolNodeMap[p];
    for(const auto& nd:ref)
        if(nd->isMe(chn,type,nm))
        {
            ref.removeOne(nd);
            delete nd;
            hasChange=true;
            return;
        }
}

const NodeList &ProjectManager::getAllNodes(Protocol p)
{
    return m_ProtocolNodeMap[p];
}

bool ProjectManager::getProjectChanged()
{
    return hasChange||getNodeChanged();
}

void ProjectManager::loadConfigFromFile(const QString &path)
{
    QDomDocument doc;
    // 指定读取的 xml 文件路径
    QFile file(path);
    // xml 文件以只读的方式打开
    if(!file.open(QIODevice::ReadOnly))
    {
        return;
    }

    if(!doc.setContent(&file))
    {
        file.close();
        return;
    }
    file.close();

    readDbConfig(Protocol_CAN,doc);
    readDbConfig(Protocol_LIN,doc);
    readDbConfig(Protocol_ETH,doc);

    readNodeConfig(Protocol_CAN,doc);
    readNodeConfig(Protocol_LIN,doc);
    readNodeConfig(Protocol_ETH,doc);

    emit projectReloaded();
}

void ProjectManager::saveConfgiToFile(const QString &path)
{
    QString mpath;
    if(path.endsWith(".xml"))
        mpath=path;
    else
        mpath=path+".xml";

    QFile file(mpath);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
    {
        return;
    }
    QTextStream out(&file);
    QDomDocument doc;
    // 文件头
    QDomProcessingInstruction instruction = doc.createProcessingInstruction("xml", "version = \'1.0\' encoding = \'UTF-8\'");
    doc.appendChild(instruction);
    QDomElement RootNode=doc.createElement("WizbusProject"); //根节点
    doc.appendChild(RootNode);

    QDomElement Nodes=doc.createElement("Nodes");
    RootNode.appendChild(Nodes);
    auto keyList=m_ProtocolNodeMap.keys();
    foreach(auto key,keyList)
    {
        auto name=ProtocolToString(key);
        auto Protocol=doc.createElement(name);
        Nodes.appendChild(Protocol);
        auto& ref=m_ProtocolNodeMap[key];
        auto size=ref.size();
        for(int i=0;i<size;i++)
            ref[i]->saveNodeInfo(doc,Protocol);
    }

    QDomElement db=doc.createElement("DataBases");
    RootNode.appendChild(db);

    QDomElement cdb=doc.createElement("Protocols");
    db.appendChild(cdb);

    keyList=portDbPath.keys();
    foreach(auto key,keyList)
    {
        auto name=ProtocolToString(key);
        auto Protocol=doc.createElement(name);
        cdb.appendChild(Protocol);

        auto& ref=portDbPath[key];
        auto ports=ref.keys();
        foreach(auto p,ports)
        {
            auto chnm=doc.createElement("ChnUseDataBase");
            chnm.setAttribute("ChannelName",p);
            chnm.setAttribute("Path",ref[p]);

            auto tnode=doc.createTextNode("");
            chnm.appendChild(tnode);

            Protocol.appendChild(chnm);
        }
    }

    //存储
    doc.save(out,2);
    file.close();
}

void ProjectManager::changDbPath(Protocol p, QString pn, QString pt)
{
    portDbPath[p].insert(pn,pt);
}

const PortDBPath &ProjectManager::getDbpathConfig(Protocol p)
{
    return portDbPath[p];
}

ProjectManager::ProjectManager(QObject *parent)
    : QObject{parent}
{

}

QString ProjectManager::ProtocolToString(Protocol p)
{
    switch(p)
    {
    case  Protocol_CAN:
        return "CAN";
    case Protocol_LIN:
        return "LIN";
    case Protocol_ETH:
        return "ETHERNET";
    default:
        return "";
    }
}

void ProjectManager::readNodeConfig(Protocol pt, const QDomDocument &dom)
{
    QDomElement domElement = dom.documentElement();
    auto name=ProtocolToString(pt);
    auto Nodes=domElement.firstChildElement("Nodes");
    auto protocol=Nodes.firstChildElement(name);
    auto proNods=protocol.childNodes();
    int size=proNods.size();
    for(int i=0;i<size;i++)
    {
        XNode* node=creatNewNode(pt);
        if(!node)
            return;
        node->loadNodeInfo(dom,proNods.at(i));
    }
}

void ProjectManager::readDbConfig(Protocol protocol, const QDomDocument &dom)
{
    QDomElement domElement = dom.documentElement();
    auto name=ProtocolToString(protocol);
    auto Dbs=domElement.firstChildElement("DataBases");
    auto ptos=Dbs.firstChildElement("Protocols");
    auto pto=ptos.firstChildElement(name);
    auto info=pto.firstChildElement("ChnUseDataBase");
    while(!info.isNull())
    {
        auto chn=info.attribute("ChannelName") ;
        auto path=info.attribute("Path");

        portDbPath[protocol].insert(chn,path);
        info=info.nextSiblingElement("ChnUseDataBase");
    }
}

bool ProjectManager::getNodeChanged()
{
    bool ret=false;
    for(auto& nd:m_ProtocolNodeMap)
    {
        for(auto& dd:nd)
        {
            ret|=dd->getMsgChanged();
            if(ret)
                return ret;
        }
    }
    return ret;
}

/// @date: 2023.10.16 change by ly
/// @brief:used for devconnect
void ProjectManager::connectSignalAboutChannel()
{
    ConnObject &connObj =  AppSingleton<ConnObject>::instance();


//    conobject.getRealName();
//    connect(&connObj,&ConnObject::updateChnList,m_projectConfigDialog,&ProjectConfigDialog::onUpdateChnList,Qt::QueuedConnection);
//    connect(&connObj,&ConnObject::updateChnStat,m_projectConfigDialog,&ProjectConfigDialog::onUpdateChnStat,Qt::QueuedConnection);
//    m_channelSelDialog = new ChannelSelDialog(mw);
//    m_connectDialog = new ConnectDialog(mw);
//    m_canStatisticsDialog = new StatisticsDialog(Channel::ChannelType,mw);
//    connect(&connObj,&ConnObject::updateChnList,m_channelSelDialog,&ChannelSelDialog::onUpdateChnList,Qt::QueuedConnection);
//    connect(&connObj,&ConnObject::updateChnStat,m_channelSelDialog,&ChannelSelDialog::onUpdateChnStat,Qt::QueuedConnection);

//    connect(&connObj,&ConnObject::updateChnList,this,&IProject::updateChnTypeConnState,Qt::QueuedConnection);

//    connect(&connObj,&ConnObject::updateChnList,m_canStatisticsDialog,&StatisticsDialog::onUpdateChnList,Qt::QueuedConnection);
//    connect(&connObj,&ConnObject::updateChnStat,m_canStatisticsDialog,&StatisticsDialog::onUpdateChnStat,Qt::QueuedConnection);

//    connect(&connObj,&ConnObject::updateChnList,this,&ProjectManager::getChannelList);
    /// @date: 2023.07.27 change by whm
    /// @brief:信号连接完成才能设置回调
//    m_connectDialog->setSpxCallBack();
}

void ProjectManager::getChannelList(const QList<Channel> &chnList)
{
    m_chnList = chnList;

}

bool ProjectManager::devIsConnected()
{
    ConnObject &conobject= AppSingleton<ConnObject>::instance();
    QString m_channel = conobject.getRealName("can-1");
    if (!m_channel.isEmpty())
    {
        return true;
    }
    else
    {
        return  false;
    }

}

//bool ProjectManager::isChn()
//{

//}

