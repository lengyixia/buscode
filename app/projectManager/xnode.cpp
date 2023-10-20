#include "xnode.h"

/// @date: 2023.08.30 change by name
/// @brief:
using namespace WizbusPorject;

XNode::XNode(const QString & chn, NodeType t, const QString & n, bool enable)
    :ChannelName(chn),nodeType(t),nodeName(n),isEnable(enable)
{

}

XNode::XNode():ChannelName(""),nodeType(UnSpecified),nodeName(""),isEnable(false)
{

}

XNode::~XNode()
{
    qDeleteAll(m_msgList);
}

MsgBase *XNode::creatNewMsg()
{
    MsgBase* p=nullptr;
    try {
        switch(nodeType){
        case ECUNode:
        case ManuNode:
            p=new RawMsgInfo();
            break;
        case DocanNode:
            p=new DocanMsgInfo();
            break;
        case ReplayNode:
            p=new ReplayMsgInfo();
            break;
        case GraphicWindow:
        case DataWindow:
        case PanelNode:
            p=new DgSignalInfo();
            break;
        default:;

        }
    } catch (std::bad_alloc) {
      return nullptr;  //内存不足
    }
    nodeHasChanged=true;
    m_msgList<<p;
    return p;
}

void XNode::destroyMsg(int index)
{
    if(index>=m_msgList.size())
      return;
   nodeHasChanged=true;
   auto m= m_msgList.takeAt(index);
   delete m;
}

void XNode::destroyMsg(MsgBase * msg)
{
   m_msgList.removeOne(msg);
   nodeHasChanged=true;
   delete msg;
}

MsgBase *XNode::getMessage(int index)
{
   if(index>=m_msgList.size())
      return nullptr;
   return m_msgList[index];
}



bool XNode::isMe(const QString & chn, NodeType t, const QString & nm)
{
   return ChannelName==chn&&nodeType==t&&nodeName==nm;
}

bool XNode::getMsgChanged()
{
   bool ret=false;
   for(auto& m_msgList:m_msgList)
   {
      ret|=m_msgList->getMsgChanged();
      if(ret)
            return ret;
   }
   return ret;
}

void XNode::saveNodeInfo(QDomDocument &dom, QDomElement &parent)
{
   auto node=dom.createElement("DataNode");
   parent.appendChild(node);

   auto NodeInfo=dom.createElement("NodeInfo");
   NodeInfo.setAttribute("ChannelName",ChannelName);
   NodeInfo.setAttribute("NodeType",QString::number((int)nodeType));
   NodeInfo.setAttribute("NodeName",nodeName);
   NodeInfo.setAttribute("IsEnable",QString::number(isEnable));
   NodeInfo.setAttribute("ChannelName",ChannelName);

   node.appendChild(NodeInfo);

   auto msgs=dom.createElement("Messages");
   NodeInfo.appendChild(msgs);

   int size=m_msgList.size();
   for(int i=0;i<size;i++)
   {
      m_msgList[i]->saveMsgInfo(dom,msgs);
   }
}

void XNode::loadNodeInfo(const QDomDocument &dom, const QDomNode &parent)
{
   auto info=parent.firstChildElement("NodeInfo");
   ChannelName=info.attribute("ChannelName","");
   nodeType=(NodeType)info.attribute("NodeType","1").toInt();
   nodeName=info.attribute("NodeName","");
   isEnable=info.attribute("IsEnable","0").toInt();

   auto msgs=info.firstChildElement("Messages").childNodes();
   auto size=msgs.size();

   for(int i=0;i<size;i++)
   {
      auto msg=creatNewMsg();
      msg->loadMsgInfo(dom,msgs.at(i));
      m_msgList.append(msg);
   }
}

bool XNode::getNodeChangeState()
{
   return nodeHasChanged||getMsgChanged();
}

MsgBase::MsgBase()
{

}

RawMsgInfo::RawMsgInfo():MsgBase(),name(""),isEnable(false)
{

}

RawMsgInfo::RawMsgInfo(const QString & str, bool b):MsgBase(),name(str),isEnable(b)
{

}

void RawMsgInfo::saveMsgInfo(QDomDocument& dom,QDomElement& parent)
{
   auto node=dom.createElement("DataMsg");
   parent.appendChild(node);

   auto NodeInfo=dom.createElement("MsgInfo");
   NodeInfo.setAttribute("MsgName",name);

   NodeInfo.setAttribute("MsgID",QString::number(msgId.canid));
   NodeInfo.setAttribute("MsgType",QString::number(frameType));
   NodeInfo.setAttribute("MsgOption",QString::number(frameOption.option));
   NodeInfo.setAttribute("MsgDlc",QString::number(dlc));
   NodeInfo.setAttribute("MsgPeriod",QString::number(period));
   NodeInfo.setAttribute("MsgDelay",QString::number(delay));
   NodeInfo.setAttribute("MsgSendTime",QString::number(sendTimes));
   NodeInfo.setAttribute("MsgEnable",QString::number(isEnable));
   NodeInfo.setAttribute("MsgData",QString(rawData.toHex()));

   auto txtNode=dom.createTextNode("");
   NodeInfo.appendChild(txtNode);

   node.appendChild(NodeInfo);
}

void RawMsgInfo::loadMsgInfo(const QDomDocument &dom, const QDomNode &parent)
{
   auto info=parent.firstChildElement("MsgInfo");

   name=info.attribute("MsgName","");
   msgId.canid=info.attribute("MsgID",0).toInt();
   frameType=(FramType)info.attribute("MsgType",0).toInt();
   frameOption.option=info.attribute("MsgOption",0).toInt();
   dlc=info.attribute("MsgDlc","8").toInt();
   period=info.attribute("MsgPeriod",0).toInt();
   delay=info.attribute("MsgDelay",0).toInt();
   sendTimes=info.attribute("MsgSendTime","1").toInt();
   isEnable=info.attribute("MsgEnable","1").toInt();
   rawData=QByteArray::fromHex(info.attribute("MsgData").toLatin1());
}

bool RawMsgInfo::getMsgChanged()
{
    return name!=name_s||
           isEnable!=isEnable_s||
           msgId.canid!=msgId_s.canid||
           frameType!=frameType_s||
           frameOption.option!=frameOption_s.option||
           dlc!=dlc_s||
           period!=period_s||
           delay!=delay_s||
           sendTimes!=sendTimes_s||
           rawData!=rawData_s;
}

DocanMsgInfo::DocanMsgInfo():MsgBase()
{

}

DocanMsgInfo::~DocanMsgInfo()
{
    qDeleteAll(DgnGroupList);
}

tagDgnGroup *DocanMsgInfo::creatDgnGroup()
{
    try{
      auto group=new tagDgnGroup;
      DgnGroupList<<group;
      return group;
    }
    catch(std::bad_alloc)
    {
      return nullptr;
    }
}

bool DocanMsgInfo::destroyGroup(tagDgnGroup *group)
{
    delete group;
    return DgnGroupList.removeOne(group);
}

bool DocanMsgInfo::destroyGroup(int index)
{
    if(index>=DgnGroupList.size())
      return false;
    delete DgnGroupList.at(index);
    DgnGroupList.removeAt(index);
    return true;
}

bool DocanMsgInfo::checkGroupChanged()
{
    bool cha=false;
    for(auto& g:DgnGroupList)
    {
      cha|=g->configHasChanged();
      if(cha)
         return cha;
    }
    return cha;
}


void DocanMsgInfo::saveMsgInfo(QDomDocument &dom, QDomElement &parent)
{
   auto node=dom.createElement("DocanConfigration");
   parent.appendChild(node);

   auto NodeInfo=dom.createElement("Config");
   NodeInfo.setAttribute("ReqID",QString::number(isotpConfig.requestID.canid));
   NodeInfo.setAttribute("ResID",QString::number(isotpConfig.responseID.canid));
   NodeInfo.setAttribute("CanFDEnable",QString::number(isotpConfig.CanFDEnable));
   NodeInfo.setAttribute("CanFDDlc",QString::number(isotpConfig.CanFDDlc));
   NodeInfo.setAttribute("ReqExtId",QString::number(isotpConfig.reqExtId));
   NodeInfo.setAttribute("ReqExtIdEnable",QString::number(isotpConfig.reqExtIdEnable));
   NodeInfo.setAttribute("ResExtId",QString::number(isotpConfig.resExtId));
   NodeInfo.setAttribute("ResExtIdEnable",QString::number(isotpConfig.resExtIdEnable));
   NodeInfo.setAttribute("FcSTMin",QString::number(isotpConfig.FcSTMin));
   NodeInfo.setAttribute("FcBlockSize",QString::number(isotpConfig.FcBlockSize));
   NodeInfo.setAttribute("FcPadding",QString::number(isotpConfig.FcPadding));
   NodeInfo.setAttribute("FcPaddingEnable",QString::number(isotpConfig.FcPaddingEnable));
   NodeInfo.setAttribute("ReqPadding",QString::number(isotpConfig.reqPadding));
   NodeInfo.setAttribute("ReqPaddingEnable",QString::number(isotpConfig.reqPaddingEnable));


   node.appendChild(NodeInfo);

   auto tag1=dom.createElement("ServiceGroups");
   NodeInfo.appendChild(tag1);

    for(int i=0;i<DgnGroupList.size();i++)
    {
      auto ele1=dom.createElement("ServiceGroup");
      auto ginfo=dom.createElement("GroupInfo");

      ginfo.setAttribute("TaskName",DgnGroupList[i]->taskName);
      ginfo.setAttribute("DelayTime",QString::number(DgnGroupList[i]->delayTime));

      ele1.appendChild(ginfo);
      tag1.appendChild(ele1);

      auto services=dom.createElement("Services");
      ginfo.appendChild(services);

      auto list=DgnGroupList[i]->getServiceList();
      for(int j=0;j<list.size();j++)
      {
            auto service=dom.createElement("Service");
            auto serviceInfo=dom.createElement("ServiceInfo");
            serviceInfo.setAttribute("ServiceName",list[j]->serviceName);
            serviceInfo.setAttribute("RequestId",QString::number(list[j]->requestId.canid));
            serviceInfo.setAttribute("RequestData",QString(list[j]->requestData.toHex()));

            auto fsssf=dom.createTextNode("");
            serviceInfo.appendChild(fsssf);

            service.appendChild(serviceInfo);
            services.appendChild(service);

      }
    }
}

void DocanMsgInfo::loadMsgInfo(const QDomDocument &dom, const QDomNode &parent)
{
    auto info=parent.firstChildElement("Config");

    isotpConfig.requestID.canid=info.attribute("ReqID",0).toInt();
    isotpConfig.responseID.canid=info.attribute("ResID",0).toInt();
    isotpConfig.CanFDEnable=info.attribute("CanFDEnable",0).toInt();
    isotpConfig.CanFDDlc=info.attribute("CanFDDlc","8").toInt();
    isotpConfig.reqExtId=info.attribute("ReqExtId",0).toInt();
    isotpConfig.reqExtIdEnable=info.attribute("ReqExtIdEnable",0).toInt();
    isotpConfig.resExtId=info.attribute("ResExtId",0).toInt();
    isotpConfig.resExtIdEnable=info.attribute("ResExtIdEnable",0).toInt();
    isotpConfig.FcSTMin=info.attribute("FcSTMin",0).toInt();
    isotpConfig.FcBlockSize=info.attribute("FcBlockSize",0).toInt();
    isotpConfig.FcPadding=info.attribute("FcPadding",0).toInt();
    isotpConfig.FcPaddingEnable=info.attribute("FcPaddingEnable",0).toInt();
    isotpConfig.reqPadding=info.attribute("ReqPadding",0).toInt();
    isotpConfig.reqPaddingEnable=info.attribute("ReqPaddingEnable",0).toInt();

    auto cnodes=info.firstChildElement("ServiceGroups").childNodes();
    int size=cnodes.size();
    for(int i=0;i<size;i++)
    {
      tagDgnGroup* group=creatDgnGroup();
      auto ifo=cnodes.at(i).firstChildElement("GroupInfo");
      group->taskName=ifo.attribute("TaskName","");
      group->delayTime=ifo.attribute("DelayTime",0).toInt();

      auto serlist=cnodes.at(i).firstChildElement("Services").childNodes();
      int serviceNum=serlist.size();
      for(int j=0;j<serviceNum;j++)
      {
            tagDgnReq* dgn=group->creatService();
            auto ser=serlist.at(i).firstChildElement("ServiceInfo");
            dgn->serviceName=ser.attribute("ServiceName","");
            dgn->requestId.canid=ser.attribute("RequestId",0).toInt();
            dgn->requestData=QByteArray::fromHex(ser.attribute("RequestData").toLatin1());
      }

    }
}

bool DocanMsgInfo::getMsgChanged()
{
    return groupListChanged||checkGroupChanged();
}

tagDgnGroup::~tagDgnGroup()
{
    qDeleteAll(serviceList);
}

bool tagDgnGroup::configHasChanged()
{
    return bServiveChanged||checkServiceChange();
}

tagDgnReq *tagDgnGroup::creatService()
{
    try{
      auto service=new tagDgnReq;
      serviceList<<service;
      bServiveChanged=true;
      return service;
    }
    catch(std::bad_alloc)
    {
      return nullptr;
    }
}

bool tagDgnGroup::destroyService(tagDgnReq * req)
{
    delete req;
    bServiveChanged=true;
    return serviceList.removeOne(req);
}

bool tagDgnGroup::destroyService(int index)
{
    if(index>=serviceList.size())
      return false;
    delete serviceList.at(index);
    serviceList.removeAt(index);
    bServiveChanged=true;
    return true;
}

bool tagDgnGroup::checkServiceChange()
{
    bool cha=false;
    for(auto& s:serviceList)
    {
      cha|=s->configHasChanged();
      if(cha)
            return cha;
    }
    return cha;
}

ReplayMsgInfo::ReplayMsgInfo():MsgBase()
{

}


ReplayMsgInfo::~ReplayMsgInfo()
{

}

void ReplayMsgInfo::saveMsgInfo(QDomDocument &dom, QDomElement &parent)
{
   auto node=dom.createElement("ReplayConfigration");
   parent.appendChild(node);

   auto NodeInfo=dom.createElement("Config");
   NodeInfo.setAttribute("Logpath",replayConfig.logPath);
   NodeInfo.setAttribute("IsOnline",QString::number(replayConfig.isOnline));
   NodeInfo.setAttribute("ReplayTimes",QString::number(replayConfig.replayTimes));
   NodeInfo.setAttribute("ReplaySpeed",QString::number(replayConfig.replaySpeed));
   NodeInfo.setAttribute("Direction",QString::number(replayConfig.direction));
   NodeInfo.setAttribute("IsWhiteFilter",QString::number(replayConfig.isWhiteFilter));

   node.appendChild(NodeInfo);

   auto filterlists=dom.createElement("FilterIDList");
   NodeInfo.appendChild(filterlists);
  for(int i=0;i<replayConfig.filterIdList.size();i++)
  {
      auto filter=dom.createElement("Filter");
      filterlists.appendChild(filter);

      auto tag1=dom.createElement("MsgName");
      auto text1=dom.createTextNode(replayConfig.filterIdList[i].first);
      tag1.appendChild(text1);
      filter.appendChild(tag1);

      tag1=dom.createElement("MsgId");
      text1=dom.createTextNode(QString::number(replayConfig.filterIdList[i].second.canid));
      tag1.appendChild(text1);
      filter.appendChild(tag1);
  }
  auto indexMappings=dom.createElement("IndexMappingToChn");
  NodeInfo.appendChild(indexMappings);

  for(int i=0;i<replayConfig.IndexMappingToChn.size();i++)
  {
      auto idexmap=dom.createElement("IndexMap");
      indexMappings.appendChild(idexmap);

      auto tag1=dom.createElement("Index");
      auto text1=dom.createTextNode(QString::number(replayConfig.IndexMappingToChn[i].first));
      tag1.appendChild(text1);
      idexmap.appendChild(tag1);

      tag1=dom.createElement("Chname");
      text1=dom.createTextNode(replayConfig.IndexMappingToChn[i].second);
      tag1.appendChild(text1);
      idexmap.appendChild(tag1);

  }
}

void ReplayMsgInfo::loadMsgInfo(const QDomDocument &dom, const QDomNode &parent)
{
  auto cf=parent.firstChildElement("Config");
  replayConfig.logPath=cf.attribute("Logpath","");
  replayConfig.isOnline=cf.attribute("IsOnline",0).toInt();
  replayConfig.replayTimes=cf.attribute("ReplayTimes","1").toInt();
  replayConfig.replaySpeed=cf.attribute("ReplaySpeed","1").toInt();
  replayConfig.direction=cf.attribute("Direction",0).toInt();
  replayConfig.isWhiteFilter=cf.attribute("IsWhiteFilter",0).toInt();

  auto ele=cf.firstChildElement("FilterIDList").childNodes();
  int size=ele.size();
  for(int i=0;i<size;i++)
  {
      auto MsgName=ele.at(i).firstChildElement("MsgName").text();
      auto id=ele.at(i).firstChildElement("MsgId").text().toInt();
      MsgID ID;
      ID.canid=id;
      replayConfig.filterIdList<<qMakePair(MsgName,ID);
  }

  auto idxmap=cf.firstChildElement("IndexMappingToChn").childNodes();
  size=idxmap.size();
  for(int i=0;i<size;i++)
  {
      auto Index=idxmap.at(i).firstChildElement("Index").text().toInt();
      auto Chname=idxmap.at(i).firstChildElement("Chname").text();
      replayConfig.IndexMappingToChn<<qMakePair(Index,Chname);
  }

}

bool ReplayMsgInfo::getMsgChanged()
{
  return !(replayConfig_s==replayConfig);
}

void DgSignalInfo::saveMsgInfo(QDomDocument& dom, QDomElement &parent)
{
  auto node=dom.createElement("GrahConfigration");
  parent.appendChild(node);

  auto NodeInfo=dom.createElement("Config");
  NodeInfo.setAttribute("LineStyle",QString::number(singalInfoConfig.lineStyle));
  NodeInfo.setAttribute("DotStyle",QString::number(singalInfoConfig.dotStyle));

  auto Watched=dom.createElement("WatchedSignals");
  NodeInfo.appendChild(Watched);

  for(int i=0;i<singalInfoConfig.watchedSignal.size();i++)
  {
      auto Signal=dom.createElement("WatchedSignal");
      Watched.appendChild(Signal);

      auto tag1=dom.createElement("MsgID");
      auto text1=dom.createTextNode(QString::number(singalInfoConfig.watchedSignal[i].first.canid));
      tag1.appendChild(text1);
      Signal.appendChild(tag1);

      tag1=dom.createElement("SignalName");
      text1=dom.createTextNode(singalInfoConfig.watchedSignal[i].second);
      tag1.appendChild(text1);
      Signal.appendChild(tag1);
  }

}

void DgSignalInfo::loadMsgInfo(const QDomDocument &dom, const QDomNode &parent)
{
  auto cf=parent.firstChildElement("Config");
  singalInfoConfig.lineStyle=cf.attribute("LineStyle",0).toInt();
  singalInfoConfig.dotStyle=cf.attribute("DotStyle",0).toInt();

  auto list=cf.firstChildElement("WatchedSignals").childNodes();
  auto size=list.size();
  for(int i=0;i<size;i++)
  {
      auto name=list.at(i).firstChildElement("SignalName").text();
      auto id=list.at(i).firstChildElement("MsgID").text().toInt();
      MsgID ID;
      ID.canid=id;
      singalInfoConfig.watchedSignal<<qMakePair(ID,name);
  }
}

bool DgSignalInfo::getMsgChanged()
{
  return !(singalInfoConfig==singalInfoConfig_s);
}

bool tagDgnReq::configHasChanged()
{
  return serviceName!=serviceName_s||
         requestId.canid!=requestId_s.canid||
         requestData!=requestData;
}

bool tagReplayConfig::operator ==(const tagReplayConfig &anthor)
{
  return logPath!=anthor.logPath&&
         isOnline==anthor.isOnline&&
         replayTimes==anthor.replayTimes&&
         replaySpeed==anthor.replaySpeed&&
         direction==anthor.direction&&
         isWhiteFilter==anthor.isWhiteFilter&&
//         filterIdList==anthor.filterIdList&&
         IndexMappingToChn==anthor.IndexMappingToChn;
}

