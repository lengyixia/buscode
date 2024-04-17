
#include "devclient.h"
#include <QThread>
#include "canconnfactory.h"
#include "QsLog.h"
#include "userclientmanager.h"

DevClient::DevClient(QString _name, CANCon::Connect_Type _type,QObject* parent)
    : QObject(parent),m_DeviceName(_name),
    m_ConnectType(_type),dogTimer(nullptr)
{
    if(_type==CANCon::Connect_Type::NET_UDP||_type==CANCon::Connect_Type::NET_ALL)
        startWatchDog();
    //创建连接
    connection.reset(CANConnFactory::create(_type,_name,this));
    connect(connection.data(),&CANConnection::recievedFrameData,this,&DevClient::recDevData);
    connect(connection.data(),&CANConnection::CommError,this,&DevClient::dealDevCommError);
}

DevClient::DevClient(QString _name, CANCon::Connect_Type _type, const QString &address, int port, QObject *parent):
     QObject(parent),m_DeviceName(_name),m_ConnectType(_type),udpAddress(address),udpPort(port),dogTimer(nullptr)
{
    if(_type==CANCon::Connect_Type::NET_UDP||_type==CANCon::Connect_Type::NET_ALL)
        startWatchDog();
    //创建连接
    connection.reset(CANConnFactory::create(_type,_name,this,address,udpPort));
    connect(connection.data(),&CANConnection::recievedFrameData,this,&DevClient::recDevData);
    connect(connection.data(),&CANConnection::CommError,this,&DevClient::dealDevCommError);
}

DevClient::DevClient(libusb_device *dev, const QString &number, CANCon::Connect_Type ctype, QObject *parent)
    : QObject(parent),m_DeviceName(number),m_ConnectType(ctype)
{
    connection.reset(CANConnFactory::creat(number,dev,this));
    connect(connection.data(),&CANConnection::recievedFrameData,this,&DevClient::recDevData);
    connect(connection.data(),&CANConnection::CommError,this,&DevClient::dealDevCommError);
}

DevClient::~DevClient()
{

}

bool DevClient::setAlias(BusType protocol, int channel, const QString &alis)
{
    if(alis.isEmpty())
        return false;
    if(!ProtocolChannel_AliasList.contains(protocol))
        return false;
    if(ProtocolChannel_AliasList[protocol].size()<=channel)
        return false;

    QMutexLocker lock(&chanelMutex);
    ProtocolChannel_AliasList[protocol].replace(channel,alis);

    //写入下位机
    auto keys=ProtocolChannel_AliasList.keys();
    QString txstr("WIZBUS4:");
    for(auto& key:keys){
        QString str;
        switch (key) {
        case BUS_CAN:
            str="CAN";
            break;
        case BUS_LIN:
            str="LIN";
            break;
        case BUS_ETHERNET:
            str="ETHERNET";
            break;
        case BUS_FLEXRAY:
            str="FR";
            break;
        default:
            str="UNKNOWN";
            break;
        }
        str.append("=").append(ProtocolChannel_AliasList.value(key).join(",")).append(";");
        txstr.append(str);
    }

    PByteArr tearr;
    if(Q_LIKELY(USERMANAGER->tryGetPraw(tearr)))
       *tearr="\xAF\x80\xFC";
    else       
        tearr=std::make_shared<QByteArray>("\xAF\x80\xFC");
    tearr->append(txstr.toLatin1());
    connection->PackDataAndSendToDev(tearr,0);

    /// @date: 2024.03.20 change by mahg
    /// @brief:修改完别名必须发保存命令，让下位机保存别名参数，不然断电会消失
    PByteArr save;
    if(Q_LIKELY(USERMANAGER->tryGetPraw(save)))
       *save="\xAF\x80\xC0";
    else        
        save=std::make_shared<QByteArray>("\xAF\x80\xC0");
    connection->PackDataAndSendToDev(save,0);
    //--------------------------------------------

    emit channelInfoChange();
    return true;
}

void DevClient::startWatchDog()
{
    if(dogTimer)
        return;
    dogTimer=new QTimer(this);
    dogTimer->start(2000);
    connect(dogTimer,&QTimer::timeout,this,&DevClient::feedDogOverTime);
}

void DevClient::stopWatchDog()
{
    if(dogTimer)
    {
        dogTimer->stop();
        dogTimer->deleteLater();
        dogTimer=nullptr;
    }
}

void DevClient::feedDog()
{
    if(dogTimer)
    {
        dogTimer->start();
    }
}

void DevClient::updateValidPort(QStringList &mlist)
{
    ValidPortList.clear();
    if(!m_isEnable) //设为不可用时，没有ValidPort
        return;
    foreach(auto& list,ProtocolChannel_AliasList.values())
    {
        foreach(auto& str,list)
        {
            if(!mlist.contains(str))
            {
                ValidPortList<<str;
                mlist<<str;
            }
        }
    }
}

void DevClient::changeEnable()
{
    m_isEnable=!m_isEnable;
    connection->setEnable(m_isEnable);
    emit channelInfoChange();
    PByteArr tearr;
    if(Q_LIKELY(USERMANAGER->tryGetPraw(tearr)))
      *tearr="\xAF\x80\xA2";
    else        
        tearr=std::make_shared<QByteArray>("\xAF\x80\xA2");
    tearr->append(m_isEnable?0x0C:0x1F);
    connection->PackDataAndSendToDev(tearr,0);
}

std::pair<BusType, int> DevClient::getAliasInfo(const QString & alais)
{
    QMutexLocker lock(&chanelMutex);
    auto keys=ProtocolChannel_AliasList.keys();
    for(auto& key:keys)
    {
        if(ProtocolChannel_AliasList[key].contains(alais))
        {
            return std::make_pair(key,ProtocolChannel_AliasList[key].indexOf(alais));
        }
    }
    return std::make_pair(BusType::BUS_UNKNWON,-1);
}


void DevClient::disConnectWizbus()
{
    connection->close();
    QLOG_INFO()<<QString("[device %1] has been closed").arg(m_DeviceName);
}

int DevClient::connectToWizbus()
{
    bool ret= connection->open();
    return ret;
}

void DevClient::analysisCommandAnswer(QString& string, PByteArr &arr)
{
    for(int i=0;i<functionList.size();i++)
    {
        int ret=functionList[i](string,arr);
        if(ret==-1)
        {
            functionList.removeAt(i);
            i--;
            continue;
        }
        if(ret==1)
        {
          functionList.removeAt(i);
          break;
        }
    }
}

QString DevClient::getChannelNameByRec(const QByteArray &arr) const
{
    if(arr.size()<2)
        return "";
    char por=arr.at(0)&0xf;
    BusType type=BUS_UNKNWON;
    switch(por){
    case 0:
    case 1:
    case 2:
        type=BUS_CAN;
        break;
    case 3:
    case 6: //dolin
        type=BUS_LIN;
        break;
    case 4:
        type=BUS_ETHERNET;
        break;
    case 5:
        type=BUS_FLEXRAY;
        break;
    default:
        QLOG_ERROR()<<QString("[dev %1 error:]unrecognise protocol! data:%2").arg(m_DeviceName,QString(arr.toHex(',')));
        return "";
    }

    char ch=arr.at(1)&0x1f;
    if(ch>=ProtocolChannel_AliasList[type].size())
    {
        QLOG_ERROR()<<QString("[dev %1 error:]data channel out of channel num! data:%2").arg(m_DeviceName,QString(arr.toHex(',')));
        return "";
    }
    return  ProtocolChannel_AliasList[type][ch];
}

int DevClient::checkUnswerFunction(qintptr userId, QByteArray head, QDateTime settime,QString& name, PByteArr &rec)
{
    // QLOG_INFO()<<QString("[%1]rx cmd resp:%2").arg(m_DeviceName,rec->toHex(' '));
    if(settime.secsTo(QDateTime::currentDateTime())>=3)//消息超过3秒没回复
    {
        return -1;
    }
    if(!rec->startsWith(head))
    {
        return 0;
    }
    else
    {
        if(name.isEmpty()) //af 设定回复时没有设备名
        {
          PChMessage mes;
            if(Q_LIKELY(USERMANAGER->tryGetMsg(mes)))
          {
              mes->userid= userId;
              mes->name=m_DeviceName;
              mes->data=std::move(rec);
              mes->isPortData=0;
          }
          else
          {
                mes=std::make_shared<ChMessage>(userId,m_DeviceName,std::move(rec));
                mes->isPortData=0;
          }
          emit recievedChannelSetMessage(std::move(mes));
          return 1;
        }
        else
        {
            PChMessage mes;
            if(Q_LIKELY(USERMANAGER->tryGetMsg(mes))){

                mes->userid= userId;
                mes->name=std::move(name);
                mes->data=std::move(rec);
                mes->isPortData=true;
            }
            else
            {
                mes=std::make_shared<ChMessage>(userId,std::move(name),std::move(rec));
                mes->isPortData=true;
            }
            emit recievedChannelSetMessage(std::move(mes));
            return 1;
        }

    }
}


bool DevClient::ifMatchProtocolAlias(BusType type, const QString &name)
{
    return ProtocolChannel_AliasList[type].contains(name);
}

bool DevClient::ifIsMyDeviceName(const QString &name, CANCon::Connect_Type ctype)
{
    return m_DeviceName==name&&m_ConnectType==ctype;
}

bool DevClient::ifIsMyConnectName(const QString &name, CANCon::Connect_Type ctype)
{
    return connection->checkConnectName(name)&&m_ConnectType==ctype;
}

bool DevClient::ifHasPort(const QString &portname, BusType &proto, int &index)
{
    if(!m_isEnable)
        return false;
    //这里算法效率较低，可能需要优化
    auto keys=ProtocolChannel_AliasList.keys();
    for(auto& key:keys)
    {
        if(ProtocolChannel_AliasList[key].contains(portname))
        {
          proto=key;
          index=ProtocolChannel_AliasList[key].indexOf(portname);
          return true;
        }
    }
    return false;
}

bool DevClient::ifHasPort(const QString &portname)
{
    if(!m_isEnable)
        return false;
    auto values=ProtocolChannel_AliasList.values();
    for(auto& v:values)
    {
        if(v.contains(portname))
          return true;
    }
    return false;
}

void DevClient::synvcDeviceTime()
{
    connection->setDeviceTime();
}

void DevClient::setIsUpgrade(bool toValue)
{
    isUpgrading=toValue;
}

bool DevClient::getPortIsValid(const QString &portname)
{
    return ValidPortList.contains(portname);
}


void DevClient::stopWork()
{
    if(!is_Valid)
        return;
    is_Valid=false;
    disConnectWizbus();
    stopWatchDog();
    QLOG_INFO()<<QString("[Thread:%2,finish work:] device %1,will finish work,will removed").arg(m_DeviceName)
                       .arg(qlonglong(QThread::currentThreadId()));
    emit finishedWork();
}

void DevClient::sendUserDataToDev(qintptr userid, PByteArr arr)
{
    if(!m_isEnable)
        return;
    if(arr->size()<2)
        return;

    if(arr->at(1)&0x80) //下发的命令
    {
        QByteArray left=arr->left(3);
        QLOG_INFO()<<QString("[%1] rx user cmd:%2").arg(m_DeviceName,arr->toHex(' '));
        auto  func=std::bind(&DevClient::checkUnswerFunction,this,userid,left,
                              QDateTime::currentDateTime(),std::placeholders::_1,std::placeholders::_2);
        functionList.append(func);
    }
    connection->PackDataAndSendToDev(arr,0);
}

void DevClient::sendUpdateDataToDev(PByteArr upgradedata)
{
    connection->write(upgradedata);
}

int DevClient::startWork()
{
    int ret=  connectToWizbus();
    if(ret<0)
        return ret;
    is_Valid=true;
    connection->requestDeviceInfo();
    connection->startWriteThread();
    return ret;
}

void DevClient::pauseWork()
{
    disConnectWizbus();
}

void DevClient::recDevData(PBList list)
{
    feedDog();
    PLPChMessage msgList(new LPChMessage);
    for(auto& data:*list)
    {
        if(data->size()<4)
        {
          QLOG_ERROR()<<QString("recieve err message:%1").arg(QString(data->toHex(',')));
          continue;
        }
        uchar high=(data->at(0)>>4)&0xf;
        uchar low=data->at(0)&0xf;
        uchar byte1=data->at(1);
        bool iscommand=bool(byte1&0x80);
        uchar command=data->at(2);

        if(high==0xa) //v2版本协议
        {
          switch (low) {
          case 0xf: //global set
          {
              /// @date: 2024.02.23 change by mahg
              /// @brief:wizbus3升级到wizbus4的程序命令回复为  0xc0,给与为0x80
              (*data)[1]=(*data)[1]&0xbf;

              QByteArray arr=data->right(data->size()-3);
              if(iscommand&&command==0xfc) //获取系统能力集回复
              {   //下位机回复的信息最后10个字节是故障码和时间错，移除
                  if(arr.size()<10)
                      continue;
                  arr.remove(arr.size()-10,10);
                  analisisCapabilityData(arr);
                  continue;
              }
              if(iscommand&&command==0x92)
              {
                  if(arr.size()<10)
                      continue;
                  arr.remove(arr.size()-10,10);
                  wizbusVersion=QString(arr);
                  connection->getFiremVersionResult=true;
                  emit channelInfoChange();
                  continue;
              }
              if(iscommand&&command==0xa5)
              {
                  if(arr.size()<10)
                      continue;
                  arr.remove(arr.size()-10,10);
                  if(!arr.isEmpty()&&!connection->getDevnameResult)
                  {
                      m_DeviceName=QString(arr).toLatin1();
                      connection->getDevnameResult=true;
                      emit channelInfoChange();
                  }
                  /// @date: 2024.03.13 change by mahg
                  /// @brief:上位机可能发送  af80a5命令
                  QString dname="";
                  analysisCommandAnswer(dname,data);
                  //-------------------
                  continue;
              }
              if(iscommand&&command==0xa1) //下位机错误上报
              {
                  emit recvDeviceErrorCode(m_DeviceName,data);
                  continue;
              }
              QString dname="";
              analysisCommandAnswer(dname,data);
              continue;
          }
          case 0xe: //更新软件回复
              if(iscommand) //更新过程的应答
              {
                  analisisUpgradeRespData(data);
              }
              continue;
          default:
              QString portname=getChannelNameByRec(data->left(2));
              /// @date: 2024.01.23 change by mahg
              /// @brief: 只打开端口，不开始接收会导致端口的设定命令反馈数据不发给上位机，改为不需判断端口是否打开
              // if(!(getPortIsValid(portname)&&
              //       UserClientManager::instance()->getPortIsListen(portname)))
              //     continue;
              if(iscommand)
              {
                  /// @date: 2024.02.23 change by mahg
                  /// @brief:wizbus3升级到wizbus4的程序命令回复为  0xc0,给与为0x80
                  (*data)[1]=(*data)[1]&0xbf;

                  analysisCommandAnswer(portname,data);
              }
              else //数据
              {
                  if(!getPortIsValid(portname))
                      continue;
                  auto list=USERMANAGER->getPortListener(portname);
                  int size=list.size();
                  if(size==1) //只有一个设备收听该端口效率高
                  {
                      PChMessage msg;
                      if(Q_LIKELY(USERMANAGER->tryGetMsg(msg)))
                      {
                          msg->name=std::move(portname);
                          msg->data=std::move(data);
                          msg->isPortData=true;
                          msg->userid=list.at(0);
                      }
                      else
                      {
                          msg=std::make_shared<ChMessage>(list.at(0),std::move(portname),std::move(data));
                          msg->isPortData=true;
                      }
                      msgList->append(msg);
                  }
                  else if(size>1)
                  {
                  //多个用户收听该端口效率低,主要消耗在端口名和数据的拷贝
                      for(auto& user:list)
                      {
                          PByteArr arrdata;
                          if(Q_LIKELY(USERMANAGER->tryGetPraw(arrdata)))
                          {
                              *arrdata=*data;
                          }
                          else
                              arrdata=std::make_shared<QByteArray>(*data);

                          PChMessage msg;
                          if(Q_LIKELY(USERMANAGER->tryGetMsg(msg)))
                          {
                              msg->name=portname;
                              msg->data=arrdata;
                              msg->isPortData=true;
                              msg->userid=user;
                          }
                          else
                          {
                              msg=std::make_shared<ChMessage>(user,portname,arrdata);
                              msg->isPortData=true;
                          }
                          msgList->append(msg);
                      }
                  }

              }
          }
        }
        else  //v1版本协议--待完善
        {

        }
    }
    if(!msgList->isEmpty())
    {
      emit recievedChannelMessage(msgList);
#ifdef TEST_USB_PERFERMENCE
      qDebug()<<"all recv frames:"<<(allRecvFrames+=msgList->size());
#endif
    }
}

void DevClient::analisisCapabilityData(const QByteArray &data)
{
    QString channelStr(data);
    QLOG_INFO()<<QString("[Thread:%3] device %1,recv port info: %2").arg(m_DeviceName,channelStr)
                       .arg(qlonglong(QThread::currentThreadId()));
    if(!channelStr.startsWith("WIZBUS4:"))
        return;
    channelStr.remove("WIZBUS4:");
    auto list=channelStr.split(";",Qt::SkipEmptyParts);
    QMutexLocker lock(&chanelMutex);
    foreach(auto& li,list)
    {
        auto ch=li.split("=");
        if(ch.size()<2)
            continue;
        if(ch.at(0).compare("Can",Qt::CaseInsensitive)==0)
        {
            ProtocolChannel_AliasList[BusType::BUS_CAN]=ch.at(1).split(",",Qt::SkipEmptyParts);
        }
        else
            if(ch.at(0).compare("Lin",Qt::CaseInsensitive)==0)
            {
                ProtocolChannel_AliasList[BusType::BUS_LIN]=ch.at(1).split(",",Qt::SkipEmptyParts);
            }
            else
                if(ch.at(0).compare("Fr",Qt::CaseInsensitive)==0)
                {
                    ProtocolChannel_AliasList[BusType::BUS_FLEXRAY]=ch.at(1).split(",",Qt::SkipEmptyParts);
                }
            else
                 if(ch.at(0).compare("Ethernet",Qt::CaseInsensitive)==0)
            {
                ProtocolChannel_AliasList[BUS_ETHERNET]= ch.at(1).split(",",Qt::SkipEmptyParts);
            }
    }
    connection->getDevPortListResult=true;
    emit channelInfoChange();
}

void DevClient::analisisUpgradeRespData(const PByteArr& arr)
{
    if(arr->size()<3)
       return;
    UPGRADESTEP func((UPGRADESTEP)arr->at(2));

    switch (func) {
    case UPGRADESTEP::HANDSHAKE :
    case UPGRADESTEP::MD5CHECK :
    {
       quint8 code=arr->at(arr->size()-1);
       emit recieveUpdateUnswer(func,code);
    }
       break;
    case UPGRADESTEP::WRITEPROGRESS :
    {
       quint8 code=arr->at(5);
       emit recieveUpdateUnswer(func,code);
    }
      break;
    default:
      break;
    }
}

void DevClient::dealDevCommError(int errorcode,bool tx)
{
    if(tx)
        QLOG_ERROR()<<QString("Dev %1 Comm tx error,device type:%2,errorcode:%3").arg(m_DeviceName).arg(m_ConnectType).arg(errorcode);
    else
        QLOG_ERROR()<<QString("Dev %1 Comm rx error,device type:%2,errorcode:%3").arg(m_DeviceName).arg(m_ConnectType).arg(errorcode);
    /// @date: 2023.07.19 change by mahg
    /// @brief:当为IO故障时，此故障无法恢复，删除设备
    switch(m_ConnectType)
    {
      case CANCon::Connect_Type::XILINX_ZYNQ_USB:
          stopWork();
           break;

    default:;  //其他协议错误看情况处理

    }
    emit devCommError(errorcode,tx);
}


