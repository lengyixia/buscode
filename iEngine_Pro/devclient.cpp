
#include "devclient.h"
#include <QThread>
#include "canconnfactory.h"
#include "QsLog.h"
#include "userclientmanager.h"

#include <QCryptographicHash>

DevClient::DevClient(const ConnectKey &key, QObject* parent)
    : QObject(parent),m_DeviceName(key.getConnectName()),
    dogTimer(nullptr),is_Valid(false),appState(App)
{
    if(key.getConnectType()==CANCon::Connect_Type::NET_UDP||key.getConnectType()==CANCon::Connect_Type::NET_ALL)
        startWatchDog();
    //创建连接
    connection.reset(CANConnFactory::create(key,this));
    connect(connection.data(),&CANConnection::recievedFrameData,this,&DevClient::recDevData);
    connect(connection.data(),&CANConnection::CommError,this,&DevClient::dealDevCommError);
}

DevClient::DevClient(const ConnectKey &key, const QString &address, int port, QObject *parent):
     QObject(parent),m_DeviceName(key.getConnectName()),udpAddress(address),udpPort(port),dogTimer(nullptr),
     is_Valid(false)
{
    if(key.getConnectName()!="BootLoader")
        appState=App;
    else
        appState=BootLoader;
    if(key.getConnectType()==CANCon::Connect_Type::NET_UDP||key.getConnectType()==CANCon::Connect_Type::NET_ALL)
        startWatchDog();
    //创建连接
    connection.reset(CANConnFactory::create(key,this,address,udpPort));
    connect(connection.data(),&CANConnection::recievedFrameData,this,&DevClient::recDevData);
    connect(connection.data(),&CANConnection::CommError,this,&DevClient::dealDevCommError);
}

DevClient::DevClient(const ConnectKey& key, libusb_device *dev, QObject *parent)
    : QObject(parent),m_DeviceName(key.getConnectName()),is_Valid(false)
{
    if(key.getConnectName()!="BootLoader")
        appState=App;
    else
        appState=BootLoader;
    connection.reset(CANConnFactory::creat(key,dev,this));
    connect(connection.data(),&CANConnection::recievedFrameData,this,&DevClient::recDevData);
    connect(connection.data(),&CANConnection::CommError,this,&DevClient::dealDevCommError);
}

DevClient::~DevClient()
{

}

QString DevClient::getDeviceModelStr() const
{
    QByteArray func((char*)&devFunction,4);
    if(func=="\x30\x30\x30\x30")
        return "AT";
    if(func=="\x30\x30\x30\x31")
        return "Pro";
    if(func=="\x30\x30\x30\x32")
        return "CL";
    return devType==EthGateWay?"":"AT";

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
            str="ETH";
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

    QByteArray tearr("\xAF\x80\xFC");
    tearr.append(txstr.toLatin1());
    connection->enquequeDataToSend(tearr);

    QByteArray save("\xAF\x80\xC0");
    connection->enquequeDataToSend(save);
    //--------------------------------------------

    emit channelInfoChange(true,false);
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

void DevClient::setEnable(bool b)
{
    m_isEnable=b;
    connection->setEnable(m_isEnable);
}

void DevClient::setHighSpeedEnable(bool enable)
{
   if(enable)
       highSpeedEnableNum++;
   else
       highSpeedEnableNum--;
   qDebug()<<"highSpeedEnableNum:"<<highSpeedEnableNum;
   QMetaObject::invokeMethod(connection.data(),"setHighSpeedEnable",Q_ARG(bool,highSpeedEnableNum!=0));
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
    QLOG_DEBUG()<<QString("Device[%1] has been closed").arg(m_DeviceName);
}

int DevClient::connectToWizbus()
{
    int ret= connection->open();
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

int DevClient::decryptyFunciton(const QByteArray &arr)
{
    if(arr.size()<12)
        return 0;
    QString name{"DYAUTO"};
    QByteArray entry(name.toLatin1());
    QByteArray function(arr.mid(4,2));
    function.append(arr.mid(10,2));
    entry.append(m_DeviceName.toLatin1());
    entry.append(function);
    entry.append(arr.left(4));
    QString devNm(m_DeviceName);
    std::reverse(devNm.begin(),devNm.end());
    entry.append(devNm.toLatin1());
    entry.append(name.toLatin1());
    QCryptographicHash hash(QCryptographicHash::Md5);
    hash.addData(entry);
    QByteArray md5=hash.result();
    if(md5.mid(6,4)==arr.mid(6,4))
    {
      return  *reinterpret_cast<int*>(function.data());
    }
    return 0;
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
              mes->data=std::move(*rec);
              mes->isPortData=0;
          }
          else
          {
                mes=std::make_shared<ChMessage>(userId,m_DeviceName,std::move(*rec));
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
                mes->data=std::move(*rec);
                mes->isPortData=true;
            }
            else
            {
                mes=std::make_shared<ChMessage>(userId,std::move(name),std::move(*rec));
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

bool DevClient::ifIsMe(const ConnectKey& key)
{
    return key==connection->getConnectKey();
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
    QLOG_DEBUG()<<QString("[Thread:%2,finish work:] device %1,will finish work,will removed").arg(m_DeviceName)
                       .arg(qlonglong(QThread::currentThreadId()));
    emit finishedWork();
}

void DevClient::sendUserDataToDev(qintptr userid, QByteArray& data)
{
    if(!m_isEnable) //设备被禁用
        return;
    if(data.size()<2)
        return;
    QLOG_DEBUG()<<QString("USER[%1] tx[%2] data:%3").arg(userid).arg(m_DeviceName,data.toHex(' '));
    if(data.at(1)&0x80) //下发的命令
    {
        QByteArray left=data.left(3);
        auto  func=std::bind(&DevClient::checkUnswerFunction,this,userid,left,
                              QDateTime::currentDateTime(),std::placeholders::_1,std::placeholders::_2);
        functionList.append(func);
    }
    connection->enquequeDataToSend(data);
}

void DevClient::sendUpdateDataToDev(const PByteArr &data)
{
    connection->write(*data);
    /// @date: 2025.04.12 change by mahg
    /// @brief:在使用UDP升级期间，可能会许久收不到下位机回复，所以此时不检测状态
    feedDog();
}

int DevClient::startWork()
{
    int ret=  connectToWizbus();
    if(ret<0)
        return ret;
    is_Valid=true;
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
              if(iscommand&&(command==0x92||command==0x91))
              {
                  if(arr.size()<10)
                      continue;
                  arr.remove(arr.size()-10,10);
                  wizbusVersion=QString(arr);
                  getFiremVersionResult=true;
                  emit channelInfoChange(false,appState==BootLoader);
                  continue;
              }
              if(iscommand&&command==0xb8){
                  if(arr.size()<10)
                      continue;
                  arr.remove(arr.size()-10,10);
                  devFunction=decryptyFunciton(arr);
                  getDevFunctionResult=true;
                  //上位机可能发送  AF 80 B8命令
                  QString dname="";
                  analysisCommandAnswer(dname,data);
                  //-------------------
                  continue;
              }
              if(iscommand&&command==0xa5)
              {
                  if(arr.size()<10)
                      continue;
                  arr.remove(arr.size()-10,10);
                  if(!arr.isEmpty()&&!getDevnameResult)
                  {
                      m_DeviceName=QString(arr).toLatin1();
                      getDevnameResult=true;
                  }
                  /// @date: 2024.03.13 change by mahg
                  /// @brief:上位机可能发送  af80a5命令
                  QString dname="";
                  analysisCommandAnswer(dname,data);
                  //-------------------
                  continue;
              }
              //下位机上报的DI端口采集信息
              if(iscommand&&command==0xab)
              {
                 emit recvDIPortData(m_DeviceName,data);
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
                          msg->data=std::move(*data);
                          msg->isPortData=true;
                          msg->userid=list.at(0);
                      }
                      else
                      {
                          msg=std::make_shared<ChMessage>(list.at(0),std::move(portname),std::move(*data));
                          msg->isPortData=true;
                      }
                      msgList->append(msg);
                  }
                  else if(size>1)
                  {
                  //多个用户收听该端口效率低,主要消耗在端口名和数据的拷贝
                      for(auto& user:list)
                      {
                          PChMessage msg;
                          if(Q_LIKELY(USERMANAGER->tryGetMsg(msg)))
                          {
                              msg->name=portname;
                              msg->data=*data;
                              msg->isPortData=true;
                              msg->userid=user;
                          }
                          else
                          {
                              msg=std::make_shared<ChMessage>(user,portname,*data);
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
            devType=Wizbus;
        }
        else
            if(ch.at(0).compare("Lin",Qt::CaseInsensitive)==0)
            {
                ProtocolChannel_AliasList[BusType::BUS_LIN]=ch.at(1).split(",",Qt::SkipEmptyParts);
                devType=Wizbus;
            }
            else
                if(ch.at(0).compare("Fr",Qt::CaseInsensitive)==0)
                {
                    ProtocolChannel_AliasList[BusType::BUS_FLEXRAY]=ch.at(1).split(",",Qt::SkipEmptyParts);
                    devType=Wizbus;
                }
            else
                 if(ch.at(0).compare("Eth",Qt::CaseInsensitive)==0)
            {
                ProtocolChannel_AliasList[BUS_ETHERNET]= ch.at(1).split(",",Qt::SkipEmptyParts);
                devType=EthGateWay;
            }
    }
    getDevPortListResult=true;
    /// @date: 2024.05.31 change by name
    /// @brief:
    emit channelInfoChange(true,false);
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
    auto tp=connection->getConnectKey().getConnectType();
    if(tx)
        QLOG_ERROR()<<QString("Dev %1 Comm tx error,device type:%2,errorcode:%3").arg(m_DeviceName).arg(tp).arg(errorcode);
    else
        QLOG_ERROR()<<QString("Dev %1 Comm rx error,device type:%2,errorcode:%3").arg(m_DeviceName).arg(tp).arg(errorcode);
    /// @date: 2023.07.19 change by mahg
    /// @brief:当为IO故障时，此故障无法恢复，删除设备
    switch(tp)
    {
      case CANCon::Connect_Type::XILINX_ZYNQ_USB:
          stopWork();
           break;

    default:;  //其他协议错误看情况处理

    }

    //发送给upgrade页面使用
    emit devCommError(errorcode,tx);
}


