#include "canconnmanager.h"
#include "canconnection.h"
#include "QsLog.h"
#include "settingsmanager.h"
#include "globalconstants.h"
#include <QUdpSocket>
#include <QNetworkInterface>
#include <QTimer>
#include <QtEndian>
#include "GlobalDefine.h"
#include <QTimer>
#include <QTimerEvent>
#include <QThread>
#include <staclient.h>
#include <QFile>
#include <QCoreApplication>
#include <QTextStream>
#include <QNetworkDatagram>
#include <userclientmanager.h>
#include "QsLog.h"
#include "ftusbbackend.h"
#ifdef _WIN32
#include <windows.h>
#include <mmsystem.h>
#endif

CANConnManager* devCommManager{nullptr};

CANConnManager::CANConnManager(QObject *parent)
    : QObject(parent),m_UdpDetectDeviceIpSocket(new QUdpSocket(this)),
    m_UdpDetectTimer(new QTimer(this))
{
#ifdef _WIN32
    timeBeginPeriod(1); //设置系统时钟精度达到1ms，不设置一般为15ms
#endif
    QSettings settings(SettingsManager::getConfigFilePath(),QSettings::IniFormat);
    int port = settings.value(QStringLiteral("clientPort"), Constants::CONFIG_CLIENTPORT).toInt();
    if (port != 0) {
        m_UdpDetectPort = port;
    }
    m_UdpDetectDeviceIpSocket->bind(m_UdpDetectDeviceIpPort);
    connect(m_UdpDetectDeviceIpSocket, &QUdpSocket::readyRead,this,&CANConnManager::recvUdpDetectData);

    m_UdpDetectTimer->setInterval(500);
    connect(m_UdpDetectTimer, &QTimer::timeout,this,&CANConnManager::sendUdpDetectCommand);

    //libusb初始化
    int ret=libusb_init(&context);
    qInfo()<<"Xilinx USB Init ret:"<<ret;

    //每2分钟检查一次申请的队列
    thowAwayMsg.resize(deleteSize);
    checkMsgFullTimer=new QTimer(this);
    checkMsgFullTimer->callOnTimeout(this,[&]()
                                     {
                                         if(devSendToUserMsgMaked.size_approx()>maxMsgExisteSize)
                                         {
                                             int size_t=devSendToUserMsgMaked.try_dequeue_bulk(thowAwayMsg.begin(),deleteSize);
                                             for(int i=0;i<size_t;i++)
                                             {
                                                 delete thowAwayMsg[i];
                                             }
                                         }
                                     });
    checkMsgFullTimer->start(2000);
}


QPDevClient CANConnManager::getClientByDeviceKey(const ConnectKey &key)
{
    return m_AllDevMap.value(key.getConnectKeyStr(),nullptr);
}

void CANConnManager::CloseAllDev()
{
    for(auto& dev:m_AllDevList)
    {
        QMetaObject::invokeMethod(dev,"stopWork",Qt::BlockingQueuedConnection);
    }
}

void CANConnManager::refreshAvailableInterfaces(QList<QNetworkAddressEntry>& m_interface)
{
    QList<QNetworkInterface> allInterfaces = QNetworkInterface::allInterfaces();
    for(auto& interface : allInterfaces) {
        if ((interface.flags() & QNetworkInterface::IsUp) \
            && (interface.flags() & QNetworkInterface::IsRunning)) {

            QList<QNetworkAddressEntry> entries = interface.addressEntries();
            //There are two ip s in one entry, one is ipv4, the other one is ipv6
            for (auto& entry : entries) {
                if (!entry.broadcast().isNull()) {
                    m_interface.append(std::move(entry));
                }
            }
        }
    }
}

void CANConnManager::procRXChar(QByteArray &buffer, QList<QByteArray> &ret)
{
    int startindex=buffer.indexOf(startOfFrame);
    int headleng=startOfFrame.size()+DATALENGSIZE+OPERATIONSIZE;
    while(startindex!=-1)
    {
        if((startindex+headleng)>buffer.size())//长度过短
            break;
        quint16 leng=*((quint16*)(buffer.data()+startindex+HEADSIZE+OPERATIONSIZE));
        qToBigEndian(leng,&leng);
        if(leng>MAX_DATA_LENG) //长度值不可能这么大
        {
            buffer.remove(0,headleng);
            startindex=buffer.indexOf(startOfFrame);
            continue;
        }
        if(startindex+headleng+leng+endOfFrame.size()>buffer.size())//长度过短
            break;
        quint16 willDataLeng=startindex+headleng+leng+endOfFrame.size();
        QByteArray arr=buffer.left(willDataLeng);
        if(arr.endsWith(endOfFrame))//数据正确
        {
            arr.remove(0,startindex+startOfFrame.size());
            arr.remove(arr.size()-endOfFrame.size(),endOfFrame.size());
            buffer.remove(0,willDataLeng);
            startindex=buffer.indexOf(startOfFrame);
            uchar byte0=arr.at(0);
            uchar byte1=arr.at(1);
            arr.remove(0,4);
            if((byte0>>5)&0x1) //分片包
            {
                if((byte0>>4)&0x1) //还有后续包
                {
                    if(leng==arr.size())//长度没错
                    {
                        if(byte1==nextSeperateNumber)//序号没错
                        {
                            seperateLongData.append(arr);
                            nextSeperateNumber++;
                        }
                    }
                }
                else {
                    if(leng==arr.size())
                    {
                        if(nextSeperateNumber==byte1)
                        {
                            seperateLongData.append(arr);

                            ret.append(seperateLongData);
                        }
                    }
                    seperateLongData.clear();
                    nextSeperateNumber=0;
                }
                continue;
            }
            ret.append(arr);
        }
        else //数据不正确，移除到head字段后继续重新找头部
        {
            buffer.remove(0,headleng+startindex);
            startindex=buffer.indexOf(startOfFrame);
            continue;
        }
    }
}

void CANConnManager::getAllPorts(QStringList & list)
{
    for(auto& cl:m_AllDevList)
    {
        auto protoMap= cl->getProtocolAliasList();
        foreach (auto& value, protoMap) {
            list.append(value);
        }
    }
}

void CANConnManager::addXinlixUsb(libusb_device *dev, const QString &serNum)
{
    auto && key=ConnectKey(serNum,CANCon::Connect_Type::XILINX_ZYNQ_USB);
    auto ptr=getClientByDeviceKey(key); //已经存在该设备
    if(ptr)
        {
            QLOG_ERROR()<<QString("[Device: %1] already been open！ ").arg(serNum);
            return;
        }
    QLOG_INFO()<<QString("[new Xinlix device:] device %1 is added ").arg(serNum);
    manageDev(key,dev);
}

void CANConnManager::removeFinishedDev()
{
    QObject* sender=QObject::sender();
    auto cl=qobject_cast<DevClient*>(sender);
    if(!cl)
        return;
    auto key=cl->getConnectKey();
    cl->deleteLater();
    /// @date: 2024.07.15 change by mahg
    /// @brief:随着QList改为QMap，同步修改

    m_AllDevList.removeOne(cl);
    {
        std::unique_lock<std::shared_mutex> lock(devMapMutex);
        m_AllDevMap.remove(key.getConnectKeyStr());
    }
    QLOG_INFO()<<QString("Device %1 been remove from devmanager！").arg(key.getConnectKeyStr());
    setDeviceEnable(key.getConnectName(),CANCon::Connect_Type::XILINX_ZYNQ_USB,true);
    //重新检测一次libusb
    if(key.getConnectType()==CANCon::Connect_Type::XILINX_ZYNQ_USB)
        detectXinlixUsb();
    refreshDev(true,false);
    allValidPort.clear();
    for(auto& ct:m_AllDevList)
        ct->updateValidPort(allValidPort);
}

void CANConnManager::manageDev(const ConnectKey &deviceKey, QString wizverson)
{
#ifdef __linux__
    //linux 下面一个设备会发现2个端口，B无用
    if(!deviceKey.getConnectName().endsWith("A"))
        return;
#endif
    if(m_AllDevMap.value(deviceKey.getConnectKeyStr(),nullptr))
        return;
    DevClient* newClinet=new DevClient(deviceKey,TagDeviceType::Wizbus);
    if(newClinet->startWork()<0)
    {
        QLOG_ERROR()<<QString("[Open dev error:]open FTDI %1 usb fail!").arg(deviceKey.getConnectName());
        newClinet->deleteLater();
        return;
    }
    QThread* thread=new QThread();
    newClinet->moveToThread(thread);
    connect(newClinet,&DevClient::finishedWork,this,&CANConnManager::removeFinishedDev);
    connect(newClinet,&DevClient::finishedWork,thread,&QThread::quit);
    connect(thread,&QThread::finished,thread,&QThread::deleteLater);

    newClinet->setWizbusVersion(wizverson);
    {
        /// @date: 2024.07.15 change by mahg
        /// @brief:随着QList改为Qmap，同步修改
        m_AllDevList.append(newClinet);
        std::unique_lock<std::shared_mutex> lock(devMapMutex);
        m_AllDevMap.insert(deviceKey.getConnectKeyStr(),newClinet);
    }
    connect(newClinet,&DevClient::feedDogOverTime,this,&CANConnManager::deviceDogOverTime);

    //要在获取下位机能力列表之后发送此信号
    connect(newClinet,&DevClient::channelInfoChange,this,[=](bool b1,bool b2){
        refreshDev(b1,b2);
        allValidPort.clear();
        for(auto& cl:m_AllDevList)
            cl->updateValidPort(allValidPort);
    });
    thread->start();
}

void CANConnManager::manageDev(const ConnectKey &key, const QString& address, int port, QString wizverson)
{
    auto dev=m_AllDevMap.value(key.getConnectKeyStr(),nullptr);
    if(dev)
    {
        /// @date: 2026.01.08 change by mahg
        /// @brief:改为原子变量，减少信号槽占用，防止设备或消息过多，导致信号槽阻塞
        dev->feedDog();
        return;
    }
    /// @date: 2024.08.07 change by mahg
    /// @brief:当以太网连接的时候，监测和他同名的USB连接，禁用掉USB连接
    setDeviceEnable(key.getConnectName(),CANCon::Connect_Type::XILINX_ZYNQ_USB,false);
    TagDeviceType tp=key.getConnectName().contains("WBE",Qt::CaseInsensitive)?TagDeviceType::EthGateWay:TagDeviceType::Wizbus;
    DevClient* newClinet=new DevClient(key,address,port,tp);
    if(newClinet->startWork()<0){
        QLOG_ERROR()<<QString("[Open dev error:]open UDP %1 socket fail!").arg(key.getConnectName());
        newClinet->deleteLater();
        return;
    }
    newClinet->setWizbusVersion(wizverson);
    QThread* thread=new QThread();
    connect(newClinet,&DevClient::finishedWork,this,&CANConnManager::removeFinishedDev);
    connect(newClinet,&DevClient::finishedWork,thread,&QThread::quit);
    connect(thread,&QThread::finished,thread,&QThread::deleteLater);
    newClinet->moveToThread(thread);
    thread->start();
    {
        /// @date: 2024.07.15 change by mahg
        /// @brief:随着QList改为Qmap，同步修改
        m_AllDevList.append(newClinet);
        std::unique_lock<std::shared_mutex> lock(devMapMutex);
        m_AllDevMap.insert(key.getConnectKeyStr(),newClinet);
        QLOG_INFO()<<QString("[new UDP Device] udp device %1 is added").arg(key.getConnectName());
    }
    connect(newClinet,&DevClient::feedDogOverTime,this,&CANConnManager::deviceDogOverTime);
    connect(newClinet,&DevClient::channelInfoChange,this,[=](bool b1,bool b2){
        refreshDev(b1,b2);
        allValidPort.clear();
        for(auto& cl:m_AllDevList)
            cl->updateValidPort(allValidPort);
    });
}

void CANConnManager::manageDev(const ConnectKey& key, libusb_device *dev)
{
    DevClient* newClinet=new DevClient(key,dev,TagDeviceType::Wizbus,nullptr);
    if(newClinet->startWork()<0){
        QLOG_ERROR()<<QString("[Open dev error:]open xinlix usb %1 fail!").arg(key.getConnectName());
        newClinet->deleteLater();
        return;
    }
    QThread* thread=new QThread();
    newClinet->moveToThread(thread);
    connect(newClinet,&DevClient::finishedWork,this,&CANConnManager::removeFinishedDev);
    connect(newClinet,&DevClient::finishedWork,thread,&QThread::quit);
    connect(thread,&QThread::finished,thread,&QThread::deleteLater);
    {
        m_AllDevList.append(newClinet);
        std::unique_lock<std::shared_mutex> lock(devMapMutex);
        m_AllDevMap.insert(key.getConnectKeyStr(),newClinet);
    }
    auto udpclient=getClientByDeviceKey({key.getConnectName(),CANCon::Connect_Type::NET_UDP});
    if(!udpclient.isNull())
       newClinet->setEnable(false);
    connect(newClinet,&DevClient::feedDogOverTime,this,&CANConnManager::deviceDogOverTime);
    connect(newClinet,&DevClient::recvDeviceErrorCode,this,&CANConnManager::recvErrCode);
    connect(newClinet,&DevClient::channelInfoChange,this,[=](bool b1,bool b2){
        refreshDev(b1,b2);
        allValidPort.clear();
        for(auto& cl:m_AllDevList)
            cl->updateValidPort(allValidPort);
    });
//    thread->start(QThread::HighPriority);
    thread->start();
}

void CANConnManager::sendUdpDetectCommand()
{    
    QByteArray arr;
    arr.append(0xaf);
    arr.append(0x80);
    arr.append(0xa5);
    Wizbus4CommProtocol::packDataToDev(arr,0,false,false,0);
    auto NetworkInterfaceList=QNetworkInterface::allInterfaces();
    for(auto& interface:NetworkInterfaceList)
    {
        if(interface.type()!=QNetworkInterface::Ethernet||!interface.isValid()||!(interface.flags()&QNetworkInterface::IsUp))
        {
            continue;
        }
        // qDebug() << "========================";
        // qDebug() << "网卡名称：" << interface.name(); // 系统网卡名称
        // qDebug() << "网卡友好名称：" << interface.humanReadableName(); // 可读名称（如“WLAN”“以太网”）
        // qDebug() << "网卡硬件地址：" << interface.hardwareAddress(); // MAC地址
        // qDebug() << "网卡标志：" << interface.flags(); // 网卡状态（是否启用、是否回环等）
        auto entries=interface.addressEntries();
        for(auto& entry:entries)
        {
            if(entry.ip().protocol()!=QAbstractSocket::IPv4Protocol)
                continue;
            // qDebug()<<"entry ip:"<<entry.ip().toString();
            // qDebug()<<"mask:"<<entry.netmask().toString();
            // qDebug()<<"broad cast:"<<entry.broadcast().toString();
            QString name=interface.name()+entry.ip().toString();
            auto udp=m_UdpDetectSocketMap.value(name,nullptr);
            if(!udp)
            {
                udp=new QUdpSocket(this);
                udp->bind(entry.ip(),0);
                m_UdpDetectSocketMap.insert(name,udp);
                connect(udp, &QUdpSocket::readyRead,this,&CANConnManager::recvUdpDetectData);
            }
            QHostAddress hostAddr = entry.broadcast();
            qint64 ret= udp->writeDatagram(arr, hostAddr, m_UdpDetectPort);
            if(ret<0)//写失败
            {
                QLOG_ERROR()<<QString("Send %3 to address fail:%1,byte:%2")
                .arg(hostAddr.toString()).arg(ret).arg(QString(arr.toHex(' ')));
                m_UdpDetectSocketMap.remove(name);
                udp->deleteLater();
            }
        }
    }
}

void CANConnManager::recvUdpDetectData()
{
    auto m_UdpDetectSocket=qobject_cast<QUdpSocket*>(sender());
    while (m_UdpDetectSocket->hasPendingDatagrams()) {
        QNetworkDatagram datagram = m_UdpDetectSocket->receiveDatagram();
        if (datagram.data().size() < 2) {
            continue;
        }
        QHostAddress addres=datagram.senderAddress();
        QString addr=addres.toString();
        int index=addr.lastIndexOf(":");
        addr.remove(0,index+1);
        /// @date: 2024.12.30 change by mahg
        /// @brief:当主机和下位机配置为 169.254网段时，接受到的地址 后面会有 %9 字样，给删除
        /// 如 169.254.19.254%9,
        /// 根据debug 查询，当 QHostAddress 的 scopeId 不为空时，会有这个标志
        index=addr.lastIndexOf("%");
        if(index>0)
            addr.resize(index);
        //-------------------------
        int port=datagram.senderPort();
        QList<QByteArray>arrList;
        QByteArray arr(datagram.data());
        procRXChar(arr,arrList);
        QByteArray head("\xaf\x80\xa5");//车辆发现的回复
        QByteArray notifyhead("\xaf\x80\xcd");//不在同一个网段时，下位机发送的端口和ip通知标志
        for(auto& by:arrList )
        {
            if(by.startsWith(head))
            {
                QString devname(by.mid(3,by.size()-10-3));
                manageDev(ConnectKey(devname,CANCon::Connect_Type::NET_UDP),addr,port);
            }

            if(by.startsWith(notifyhead))
            {
                QByteArray raw(by.mid(3,by.size()-10-3));
                DeviceIpAddrInfo info;
                for(auto i=0;i<4;i++)
                {
                    if(!info.ip.isEmpty())
                        info.ip.append(".");

                    info.ip.append(QString::number((quint8)raw.at(i)));
                }
                raw.remove(0,4);
                for(auto i=0;i<4;i++)
                {
                    if(!info.mask.isEmpty())
                        info.mask.append(".");
                    info.mask.append(QString::number((quint8)raw.at(i)));
                }
                raw.remove(0,4);
                if(!deviceIpInfo.contains(QString(raw))||(deviceIpInfo.value(QString(raw))!=info))
                {
                    deviceIpInfo.insert(QString(raw),info);
                    emit devIpDetected();
                }
            }
        }
    }
}

void CANConnManager::deviceDogOverTime()
{
    auto sender=QObject::sender();
    auto client=qobject_cast<DevClient*>(sender);
    QLOG_TRACE()<<"feed dog over time,"<<"remove udp dev:"<<client->getConnectKey().getConnectName();
    QMetaObject::invokeMethod(client,"stopWork",Qt::QueuedConnection);
}

void CANConnManager::refreshDev(bool portChanged, bool isBootLoader)
{
    PDeviceChannelInfo devinfo(new QList<DeviceChannelInfo>());
    QStringList allChannelNames;
    for(auto& client:m_AllDevList)
    {
        if(!client->getIsEnable())
            continue;
        auto& protoMap= client->getProtocolAliasList();
        DeviceChannelInfo info(client->getConnectKey());
        info.deviceName=client->getDeviceName();
        QString modeStr=client->getDeviceModelStr();
        if(modeStr.isEmpty())
        {
            info.wizbusVersion=client->getWizbusVersion();
        }
        else
        {
            info.wizbusVersion=QString("%1(%2)").arg(client->getWizbusVersion(),client->getDeviceModelStr());
        }
        info.devType=client->getDevType();
        for (auto iter=protoMap.begin();iter!=protoMap.end();iter++) {
            //不管CAN/LIN/FLEXRAY 所有别名都不可以重复
            info.protocolChannels.insert(iter.key(),DeviceChannelInfo::ChnlList());
            for(auto& sf:iter.value())
            {
                info.protocolChannels[iter.key()].append(qMakePair(sf,!allChannelNames.contains(sf)));
                allChannelNames.append(sf);
            }
        }
        devinfo->append(info);
    }
    emit protocolPortChanged(devinfo);
    emit devicePortChange(portChanged,isBootLoader);
}

void CANConnManager::recvErrCode(const QString &name, const PDeviceMsg &code)
{
        QString errstr=QString("[Device Error],DeviceName:%1,ErrorCode data:%2").arg(name,
                                                                    QString(code->data.toHex(' ')));
        QLOG_ERROR()<<errstr;
}

CANConnManager::~CANConnManager()
{
    DeviceMsg* willmsg;
    while(devSendToUserMsgMaked.try_dequeue(willmsg))
        delete willmsg;
    libusb_exit(context);
    qDebug()<<"end dev manager!";
}

int CANConnManager::getDevcieUdpPort() const
{
    return m_UdpDetectPort;
}

QList<QPair<QString, DeviceIpAddrInfo> > CANConnManager::getDevIpInfoList() const
{
    QList<QPair<QString, DeviceIpAddrInfo>> list;
    for(auto iter=deviceIpInfo.begin();iter!=deviceIpInfo.end();iter++)
    {
        list.append(qMakePair(iter.key(),iter.value()));
    }
    return list;
}


void CANConnManager::changeAliasName(const QString &keyNameStr,  BusType ptype, quint16 channel, const QString &toAlias)
{
    QStringList list;
    getAllPorts(list);
    if(list.contains(toAlias))
    {
        emit errorChangeAliasToExsitNanme(toAlias);
        return;
    }

    auto dev=m_AllDevMap.value(keyNameStr,nullptr);
    if(dev)
    {
        QMetaObject::invokeMethod(dev,"setAlias",Q_ARG(BusType,ptype)
                                  ,Q_ARG(int,channel)
                                  ,Q_ARG(QString,toAlias));
    }
}

void CANConnManager::stopManager()
{
    checkMsgFullTimer->stop();
    delete checkMsgFullTimer;
    checkMsgFullTimer=nullptr;

    willFinish=true;
    qDebug()<<"start close dev";
    CloseAllDev();
    qDebug()<<"end close dev";

}

void CANConnManager::UserSendMessageToDev(quint64 userid,UserSendDataMap& list)
{
    std::shared_lock<std::shared_mutex> lock(devMapMutex);
    for(auto& keyValue:list)
    {
     auto dev=m_AllDevMap.value(keyValue.first,nullptr);
     if(dev)
        dev->sendUserDataToDev(userid,keyValue.second);
    }
}

PDeviceMsg CANConnManager::GetDevMsgMaked()
{
    PDeviceMsg msg;
    DeviceMsg* willmsg;
    if(devSendToUserMsgMaked.try_dequeue(willmsg))
    {
        //自定义删除器,不释放内存，放入队列，留着下次使用
        msg = std::shared_ptr<DeviceMsg>(willmsg,
                                         [this](DeviceMsg* used){
                                             devSendToUserMsgMaked.enqueue(used);
                                         });
    }
    else
    {
        msg=std::shared_ptr<DeviceMsg>(new DeviceMsg,[this](DeviceMsg* used){
            devSendToUserMsgMaked.enqueue(used);
        });
    }
    return msg;
}

void CANConnManager::setDeviceSendMode(const QString &devName, char mode)
{
    auto dev=m_AllDevMap.value(devName,nullptr);
    if(dev)
        dev->setSendToDevMode(mode);
}

void CANConnManager::getAllAvailblePorts(QByteArray &arr)
{
    QStringList PortList;
    int nums=0;
    QByteArray btarr;
    for(auto& cl:m_AllDevList)
    {
        //禁用
        if(!cl->getIsEnable())
            continue;
        auto protoMap= cl->getProtocolAliasList();
        if(protoMap.isEmpty())
            continue;

        auto allkeys=protoMap.keys();
        QByteArray channels;
        for (int i=0;i<allkeys.size();i++)
        {
            QStringList protoc;
            auto& llst=protoMap[allkeys[i]];
            for(int i=0;i<llst.size();i++)
            {
                auto pt=llst.at(i);
                if(!PortList.contains(pt))
                    {
                     auto str=pt+"@"+QString::number(i); //端口名称和index
                     protoc<<str;
                     PortList<<pt;
                    }
            }


            /// @date: 2026.03.16 change by mang
            /// @brief:改用查表，省的在添加协议时修改此处代码
            // switch (allkeys[i]) {
            // case BusType::BUS_CAN:
            //     channels.append("can=");
            //     channels.append(protoc.join(",").toLatin1());
            //     channels.append(';');
            //     break;
            // case BusType::BUS_LIN:
            //     channels.append("lin=");
            //     channels.append(protoc.join(",").toLatin1());
            //     channels.append(';');
            //     break;
            // case BusType::BUS_FLEXRAY:
            //     channels.append("flexray=");
            //     channels.append(protoc.join(",").toLatin1());
            //     channels.append(';');
            //     break;
            // case BusType::BUS_ETHERNET:
            //     channels.append("ethernet=");
            //     channels.append(protoc.join(",").toLatin1());
            //     channels.append(';');
            //     break;
            // case BusType::BUS_IOCONTROLLER:
            //     channels.append("iocontroller=");
            //     channels.append(protoc.join(",").toLatin1());
            //     channels.append(';');
            //     break;
            // default:
            //     break;
            // }
            //----改为
            const auto& identifier=busIdentifier[allkeys[i]];
            channels.append(identifier.sdkUsedName).append("=");
            channels.append(protoc.join(",").toLatin1());
            channels.append(';');
            //-------

        }

        if(nums&&!channels.isEmpty())
        {
            btarr.append("**!!##**");  //不同设备之间分隔符
        }
        if(!channels.isEmpty())
        {
            btarr.append(cl->getDeviceName().toLatin1());
            btarr.append("=");
            btarr.append(cl->getConnectKey().getConnectKeyStr().toLatin1());//设备Key
            btarr.append(':');
            btarr.append(channels);
            nums++;
        }
    }
    arr.swap(btarr);
    return;
}

void CANConnManager::getAllDevice(QByteArray &arr)
{
    QByteArray ret;
   for(auto& cl:m_AllDevList)
    {
        if(!cl->getIsEnable()||cl->getDeviceName()=="BootLoader")
            continue;
        if(!ret.isEmpty())
            ret.append("**!!##**");
        ret.append(cl->getDeviceName().toLatin1());
        ret.append("$#$");
        ret.append(cl->getConnectKey().getConnectName().toLatin1());
        ret.append(",");
        ret.append(QString::number(cl->getConnectKey().getConnectType()).toLatin1());
        ret.append(",");
        ret.append(cl->getWizbusVersion().toLatin1());
        int func=cl->getDeviceFunction();
        ret.append(',');
        ret.append(QString::number(func).toLatin1());
        ret.append(",");
        ret.append(QString::number(cl->getDevType()).toLatin1());
    }
   arr.swap(ret);
}

void CANConnManager::setUpdateDialogPointer(const QString &devName, CANCon::Connect_Type type, QPointer<UpdateDevDialog> p)
{
    auto dev=m_AllDevMap.value(ConnectKey::makeConnectKeyStr(devName,type),nullptr);
    if(dev)
    {
        p->setDevClient(QPointer<DevClient>(dev));

        connect(dev,&DevClient::recieveUpdateUnswer,p,&UpdateDevDialog::dealDevUnswer,Qt::UniqueConnection);
        connect(dev,&DevClient::devCommError,p,&UpdateDevDialog::devCommError,Qt::UniqueConnection);
    }
}

QString CANConnManager::getDevNameByPortName(const QString &portname)
{
    for(auto& cl:m_AllDevList)
    {
        if(cl->ifHasPort(portname))
        {
            return cl->getDeviceName();
        }
    }
    return "";
}

bool CANConnManager::getIsDevEnable(const QString &devName, CANCon::Connect_Type cyt)
{
    auto cl=getClientByDeviceKey({devName,cyt});
    if(cl.isNull())
        return false;
    else return cl->getIsEnable();
}

void CANConnManager::setDeviceEnable(const QString &devName, CANCon::Connect_Type ct, bool b)
{
    auto cl=getClientByDeviceKey({devName,ct});
    if(cl.isNull())
        return;
    cl->setEnable(b);
}

void CANConnManager::startDetectUdp()
{
    m_UdpDetectTimer->start();
}

void CANConnManager::stopDetectUdp()
{
    m_UdpDetectTimer->stop();
    // m_UdpDetectSocket->close();
    for(auto& udp:m_UdpDetectSocketMap)
    {
        udp->close();
    }
    qDeleteAll(m_UdpDetectSocketMap);
    m_UdpDetectSocketMap.clear();

    m_UdpDetectDeviceIpSocket->close();
    m_UdpDetectDeviceIpSocket->deleteLater();
}

//检测FT公司USB设备
void CANConnManager::detectFtlUsb()
{
    //从检测到设备插拔到可以获取设备信息，需要增加个延迟
    QTimer::singleShot(300,this,&CANConnManager::updateFtDevices);
}

void CANConnManager::detectXinlixUsb()
{
    if(willFinish)
        return;
    qDebug()<<"start detect xinlinx!";
    QTimer::singleShot(500,this,[&](){
        libusb_device **list;
        auto nums=libusb_get_device_list(nullptr,&list);
        qDebug()<<"xinlix num:"<<nums;
        for(int i=0;i<nums;i++)
        {
            struct libusb_device *dev = list[i];
            struct libusb_device_descriptor dev_desc;
            libusb_get_device_descriptor(dev, &dev_desc);

            int id_vendor =  dev_desc.idVendor;
            int id_product = dev_desc.idProduct;
            qDebug()<<"usb vender:"<<id_vendor<<id_product;
            if(g_isWizbus4_Usb(id_vendor,id_product))
            {

                libusb_device_handle * handle=nullptr;
                int openret=libusb_open(dev,&handle);

                if(openret!=LIBUSB_SUCCESS)//已经打开了
                {
                    qDebug()<<"open fail:"<<openret;
                    continue;
                }
                uchar str[128]={0};
                //此函数正数代表读取多少字节，负数代表错误
                int ret=libusb_get_string_descriptor_ascii(handle,dev_desc.iProduct,str,128);//获取该设备在windows设备管理器中的名字
                if(ret<LIBUSB_SUCCESS)
                {
                 libusb_close(handle);
                 QLOG_ERROR()<<QString("get device descriptor iProduct error:%1").arg(ret);
                 continue;
                }
                QString name((char*)str);
                if(!name.startsWith("WINUSB"))//不是我们设备
                {
                    libusb_close(handle);
                    continue;
                }

                memset(str,0,sizeof(str));
                ret=libusb_get_string_descriptor_ascii(handle,dev_desc.iSerialNumber,str,128);
                if(ret<LIBUSB_SUCCESS)
                {
                    libusb_close(handle);
                    QLOG_ERROR()<<QString("get device descriptor iSerialNumber error:%1").arg(ret);
                    continue;
                }
                libusb_close(handle);

                QString seriesNum((char*)str);
                if(seriesNum.isEmpty())
                    continue;
                addXinlixUsb(dev,seriesNum);
            }
        }
        libusb_free_device_list(list,true);
    });
}


void CANConnManager::updateFtDevices()
{
    qDebug()<<"start detect FTDI Usb!";
    QStringList devlist;
    devlist=FTUSBBackend::getDeviceList(false);
    for(auto& dev:m_AllDevList)
    {
        if(dev->getConnectKey().getConnectType()!=CANCon::Connect_Type::FTDI_USB)
            continue;
        if(!devlist.contains(dev->getConnectKey().getConnectName())) //有设备消失了
        {
            QLOG_DEBUG() << "a FT usb dev been removed:"<<dev->getConnectKey().getConnectName();
            QMetaObject::invokeMethod(dev,"stopWork",Qt::QueuedConnection);
        }
    }

    for(auto& str:devlist) //检测有无新增设备
    {
        manageDev({str,CANCon::Connect_Type::FTDI_USB});
    }
}

void CANConnManager::setUdpDetectPort(int port)
{
    m_UdpDetectPort=port;
}

void CANConnManager::syncAllDevTime()
{
    foreach (auto dev, m_AllDevList) {
        dev->synvcDeviceTime();
    }
}


