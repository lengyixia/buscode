#include "EthStatisticsWidget.h"
#include "ui_EthStatisticsWidget.h"
#include "wizbus_devsetting.h"
#include "wizbus_ethernet.h"
#include "wizbus_basic.h"
#include "lasaLog.h"
#include "wizbus_error.h"
#include <QTreeWidget>
#include <QTreeWidgetItem>

QList<EthStatisticsWidget*> EthStatisticsWidget::m_ethStatisticsWidgetList;
EthStatisticsWidget::EthStatisticsWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::EthStatisticsWidget)
{
    ui->setupUi(this);
    onDeviceConnectionChanged("6666");
    m_ethStatisticsWidgetList.append(this);
    connect(this,&EthStatisticsWidget::sigDeviceConnectionChanged,this,&EthStatisticsWidget::onDeviceConnectionChanged);
    m_updateValueTimer.setInterval(1000);
    connect(&m_updateValueTimer,&QTimer::timeout,this,&EthStatisticsWidget::onUpdateValue);
    m_updateValueTimer.start();
    wbSetDevChangeCallBack(deviceChangeCallback);
    ui->treeWidget->header()->setSectionResizeMode(QHeaderView::Stretch);
}

EthStatisticsWidget::~EthStatisticsWidget()
{
    m_ethStatisticsWidgetList.removeAll(this);
    wbClearDevChangeCallBack();
    delete ui;
}

void EthStatisticsWidget::createOneDeviceUi(const QString &deviceName)
{
    auto ret{wbSetEthCPortStatisticEnable(deviceName.toUtf8().data(),false)};//默认不关闭统计功能
    QTreeWidgetItem* deviceNameItem{new QTreeWidgetItem{QStringList{deviceName}}};
    ui->treeWidget->insertTopLevelItem(ui->treeWidget->topLevelItemCount(),deviceNameItem);

    auto cPortItem{new QTreeWidgetItem{deviceNameItem,QStringList{tr("CPort")},(int)ItemType::CportType}};
    cPortItem->setData(0,Qt::UserRole,"CPort");
    cPortItem->setData(0,Qt::UserRole+1,deviceName);

    EthStaticsticData staticData;
    TIMESTAMP currentDateTime;
    ret=wbReadEthCPortStatistic(deviceName.toUtf8().data(),&staticData,&currentDateTime);
    auto &&valueItems{createPort(deviceName,cPortItem,staticData)};
    updateTime(valueItems,currentDateTime);
    if(ret!=0)
    {
        sawarn<<"wbReadEthCPortStatistic:"<<ret;
    }
    setItemsNull(valueItems);
//    const wb_uint16_t bufferLen{500};
//    wb_int8_t ethChannelNameBuffer[bufferLen];
//    ret=wbGetAvaliableEthChns(ethChannelNameBuffer,bufferLen);
    ChannelInfo infoArray[30];
    wb_uint16_t arrayLen{30};
    ret=wbGetChnsByDev(deviceName.toUtf8().data(),infoArray,&arrayLen);
    if(ret!=0)
    {
        sawarn<<"wbGetChnsByDev:"<<ret;
        return;
    }

    if(arrayLen==0)
    {
        sawarn<<"ethChannelNameList.isEmpty()";
        return;
    }

    auto vPortItem{new QTreeWidgetItem{deviceNameItem,QStringList{tr("VPort")}}};
    QString ethChannelName;
    for(int i{0};i!=arrayLen;++i)
    {
        ethChannelName=infoArray[i].name;
        sabug<<"ethChannelName:"<<ethChannelName;
        wbSetEthVPortStatisticEnable(ethChannelName.toUtf8().data(),false);
        wbEnableRecvByChn(ethChannelName.toUtf8().data(),true);
        auto ethChannelItem{new QTreeWidgetItem{vPortItem,QStringList{ethChannelName},(int)ItemType::VportType}};
        ethChannelItem->setData(0,Qt::UserRole,ethChannelName);
        EthStaticsticData staticData0;
        ret=wbReadEthVPortStatistic(ethChannelName.toUtf8().data(),&staticData0,&currentDateTime);
        sawarn<<"wbReadEthVPortStatistic:"<<ret;
        auto &&vPortvalueItems{createPort(deviceName,ethChannelItem,staticData0)};
        updateTime(vPortvalueItems,currentDateTime);
        if(ret!=0)
        {
            sawarn<<"wbReadEthVPortStatistic:"<<ret;
        }
        setItemsNull(vPortvalueItems);
    }
    ui->treeWidget->expandAll();
}

QList<QTreeWidgetItem*> EthStatisticsWidget::createPort(const QString &deviceName,
                                                        QTreeWidgetItem *portItem,
                                                        const EthStaticsticData &staticData)
{
    portItem->setFlags(portItem->flags() | Qt::ItemIsUserCheckable);
    portItem->setCheckState(0,Qt::Unchecked);

    QList<QTreeWidgetItem*> valueItems;
    valueItems.append(portItem);

    auto rxItem{new QTreeWidgetItem{portItem,QStringList{tr("RX")}}};
    rxItem->setData(1,Qt::DisplayRole,staticData.Recieved.totalRecievePacket);
    valueItems.append(rxItem);

    auto ArpPacketsItem{new QTreeWidgetItem{rxItem,QStringList{tr("Arp")}}};
    ArpPacketsItem->setData(1,Qt::DisplayRole,staticData.Recieved.ArpPackets.totalArpPacket);
    valueItems.append(ArpPacketsItem);

    auto arpPacketsReqForThisIp{new QTreeWidgetItem{ArpPacketsItem,QStringList{tr("ARP requests for me")}}};
    arpPacketsReqForThisIp->setData(1,Qt::DisplayRole,staticData.Recieved.ArpPackets.totalArpReqThisIp);
    valueItems.append(arpPacketsReqForThisIp);

    auto arpPacketsReqForOtherIp{new QTreeWidgetItem{ArpPacketsItem,QStringList{tr("ARP requests for other")}}};
    arpPacketsReqForOtherIp->setData(1,Qt::DisplayRole,staticData.Recieved.ArpPackets.totalArpReqOtherIp);
    valueItems.append(arpPacketsReqForOtherIp);

    auto arpReply{new QTreeWidgetItem{ArpPacketsItem,QStringList{tr("ARP reply")}}};
    arpReply->setData(1,Qt::DisplayRole,staticData.Recieved.ArpPackets.totalArpReply);
    valueItems.append(arpReply);

    auto ipv4Item{new QTreeWidgetItem{rxItem,QStringList{tr("IPV4")}}};
    ipv4Item->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv4Packets.totalIpv4Packet);
    valueItems.append(ipv4Item);

    auto Ipv4UnicastPacketItem{new QTreeWidgetItem{ipv4Item,QStringList{tr("Unicast Packets")}}};
    Ipv4UnicastPacketItem->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv4Packets.totalIpv4UnicastPacket);
    valueItems.append(Ipv4UnicastPacketItem);

    auto ipv4MulticastPacketItem{new QTreeWidgetItem{ipv4Item,QStringList{tr("Multicast Packets")}}};
    ipv4MulticastPacketItem->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv4Packets.totalIpv4MulticastPacket);
    valueItems.append(ipv4MulticastPacketItem);

    auto ipv4BroadcastPacketItem{new QTreeWidgetItem{ipv4Item,QStringList{tr("Broadcast Packets")}}};
    ipv4BroadcastPacketItem->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv4Packets.totalIpv4BroadcastPacket);
    valueItems.append(ipv4BroadcastPacketItem);

    auto ipv6Item{new QTreeWidgetItem{rxItem,QStringList{tr("IPV6")}}};
    ipv6Item->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalIpv6Packet);
    valueItems.append(ipv6Item);

    auto ipv6NeighborAdvertisementItem{new QTreeWidgetItem{ipv6Item,QStringList{tr("Neighbor Advertisement")}}};
    ipv6NeighborAdvertisementItem->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalNeighborAdvertisment);
    valueItems.append(ipv6NeighborAdvertisementItem);

    auto ipv6NeighborSolicitationItem{new QTreeWidgetItem{ipv6Item,QStringList{tr("Neighbor Solicitation")}}};
    ipv6NeighborSolicitationItem->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalNeighborSolisitation);
    valueItems.append(ipv6NeighborSolicitationItem);

    auto ipv6UnicastPacketItem{new QTreeWidgetItem{ipv6Item,QStringList{tr("Unicast Packets")}}};
    ipv6UnicastPacketItem->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalIpv6UnicastPacket);
    valueItems.append(ipv6UnicastPacketItem);

    auto ipv6MulticastPacketItem{new QTreeWidgetItem{ipv6Item,QStringList{tr("Multicast Packets")}}};
    ipv6MulticastPacketItem->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalIpv6MulticastPacket);
    valueItems.append(ipv6MulticastPacketItem);



    auto txItem{new QTreeWidgetItem{portItem,QStringList{"TX"}}};
    txItem->setData(1,Qt::DisplayRole,staticData.Sended.totalSendPacket);
    valueItems.append(txItem);

    auto arpPacketsItem0{new QTreeWidgetItem{txItem,QStringList{tr("ARP Packets")}}};
    arpPacketsItem0->setData(1,Qt::DisplayRole,staticData.Sended.ArpPackets.totalSendArpPacket);
    valueItems.append(arpPacketsItem0);

    auto arpPacketsReqForThisIp0{new QTreeWidgetItem{arpPacketsItem0,QStringList{tr("ARP Request")}}};
    arpPacketsReqForThisIp0->setData(1,Qt::DisplayRole,staticData.Sended.ArpPackets.totalSendArpReqPacket);
    valueItems.append(arpPacketsReqForThisIp0);

    auto arpReply0{new QTreeWidgetItem{arpPacketsItem0,QStringList{tr("ARP reply")}}};
    arpReply0->setData(1,Qt::DisplayRole,staticData.Sended.ArpPackets.totalSendArpReplyPacket);
    valueItems.append(arpReply0);

    auto ipv4Item0{new QTreeWidgetItem{txItem,QStringList{tr("IPV4")}}};
    ipv4Item0->setData(1,Qt::DisplayRole,staticData.Sended.Ipv4Packets.totalIpv4Packet);
    valueItems.append(ipv4Item0);

    auto Ipv4UnicastPacketItem0{new QTreeWidgetItem{ipv4Item0,QStringList{tr("Unicast Packets")}}};
    Ipv4UnicastPacketItem0->setData(1,Qt::DisplayRole,staticData.Sended.Ipv4Packets.totalIpv4UnicastPacket);
    valueItems.append(Ipv4UnicastPacketItem0);

    auto ipv4MulticastPacketItem0{new QTreeWidgetItem{ipv4Item0,QStringList{tr("Multicast Packets")}}};
    ipv4MulticastPacketItem0->setData(1,Qt::DisplayRole,staticData.Sended.Ipv4Packets.totalIpv4MulticastPacket);
    valueItems.append(ipv4MulticastPacketItem0);

    auto ipv4BroadcastPacketItem0{new QTreeWidgetItem{ipv4Item0,QStringList{tr("Broadcast Packets")}}};
    ipv4BroadcastPacketItem0->setData(1,Qt::DisplayRole,staticData.Sended.Ipv4Packets.totalIpv4BroadcastPacket);
    valueItems.append(ipv4BroadcastPacketItem0);

    auto ipv6Item0{new QTreeWidgetItem{txItem,QStringList{tr("IPV6")}}};
    ipv6Item0->setData(1,Qt::DisplayRole,staticData.Sended.Ipv6Packets.totalIpv6Packet);
    valueItems.append(ipv6Item0);

    auto ipv6NeighborAdvertisementItem0{new QTreeWidgetItem{ipv6Item0,QStringList{tr("Neighbor Advertisement")}}};
    ipv6NeighborAdvertisementItem0->setData(1,Qt::DisplayRole,staticData.Sended.Ipv6Packets.totalNeighborAdvertisment);
    valueItems.append(ipv6NeighborAdvertisementItem0);

    auto ipv6NeighborSolicitationItem0{new QTreeWidgetItem{ipv6Item0,QStringList{tr("Neighbor Solicitation")}}};
    ipv6NeighborSolicitationItem0->setData(1,Qt::DisplayRole,staticData.Sended.Ipv6Packets.totalNeighborSolisitation);
    valueItems.append(ipv6NeighborSolicitationItem0);

    auto ipv6UnicastPacketItem0{new QTreeWidgetItem{ipv6Item0,QStringList{tr("Unicast Packets")}}};
    ipv6UnicastPacketItem0->setData(1,Qt::DisplayRole,staticData.Sended.Ipv6Packets.totalIpv6UnicastPacket);
    valueItems.append(ipv6UnicastPacketItem0);

    auto ipv6MulticastPacketItem0{new QTreeWidgetItem{ipv6Item0,QStringList{tr("Multicast Packets")}}};
    ipv6MulticastPacketItem0->setData(1,Qt::DisplayRole,staticData.Sended.Ipv6Packets.totalIpv6MulticastPacket);
    valueItems.append(ipv6MulticastPacketItem0);

    auto otherItem{new QTreeWidgetItem{portItem,QStringList{tr("Other")}}};

    auto unknowProtocolPackets{new QTreeWidgetItem{otherItem,QStringList{tr("Unknow Protocol")}}};
    unknowProtocolPackets->setData(1,Qt::DisplayRole,staticData.Other.totalUnknownProtocolPacket);
    valueItems.append(unknowProtocolPackets);

    auto registerValueItem{new QTreeWidgetItem{otherItem,QStringList{tr("Register Value")}}};
    registerValueItem->setData(1,Qt::DisplayRole,staticData.Other.registerValue);
    valueItems.append(registerValueItem);

    auto registerCodeItem{new QTreeWidgetItem{otherItem,QStringList{tr("Register Code")}}};
    registerCodeItem->setData(1,Qt::DisplayRole,staticData.Other.registerCode);
    valueItems.append(registerCodeItem);

    auto ethErrorPacketItem{new QTreeWidgetItem{otherItem,QStringList{tr("Eth Error Packet")}}};
    ethErrorPacketItem->setData(1,Qt::DisplayRole,staticData.Other.ethErrorPacket);
    valueItems.append(ethErrorPacketItem);

    auto ethErrorCodeItem{new QTreeWidgetItem{otherItem,QStringList{tr("Eth Error Code")}}};
    ethErrorCodeItem->setData(1,Qt::DisplayRole,staticData.Other.ethErrorCode);
    valueItems.append(ethErrorCodeItem);

    auto arpErrorPacketItem{new QTreeWidgetItem{otherItem,QStringList{tr("ARP Error Packet")}}};
    arpErrorPacketItem->setData(1,Qt::DisplayRole,staticData.Other.arpErrorPacket);
    valueItems.append(arpErrorPacketItem);

    auto arpErrorCodeItem{new QTreeWidgetItem{otherItem,QStringList{tr("ARP Error Code")}}};
    arpErrorCodeItem->setData(1,Qt::DisplayRole,staticData.Other.arpErrorCode);
    valueItems.append(arpErrorCodeItem);

    auto ipv4ErrorPacketItem{new QTreeWidgetItem{otherItem,QStringList{tr("IPV4 Error Packet")}}};
    ipv4ErrorPacketItem->setData(1,Qt::DisplayRole,staticData.Other.ipv4ErrorPacket);
    valueItems.append(ipv4ErrorPacketItem);

    auto ipv4ErrorCodeItem{new QTreeWidgetItem{otherItem,QStringList{tr("IPV4 Error Code")}}};
    ipv4ErrorCodeItem->setData(1,Qt::DisplayRole,staticData.Other.ipv4ErrorCode);
    valueItems.append(ipv4ErrorCodeItem);

    auto ipv6ErrorPacketItem{new QTreeWidgetItem{otherItem,QStringList{tr("IPV6 Error Packet")}}};
    ipv6ErrorPacketItem->setData(1,Qt::DisplayRole,staticData.Other.ipv6ErrorPacket);
    valueItems.append(ipv6ErrorPacketItem);

    auto ipv6ErrorCodeItem{new QTreeWidgetItem{otherItem,QStringList{tr("IPV6 Error Code")}}};
    ipv6ErrorCodeItem->setData(1,Qt::DisplayRole,staticData.Other.ipv6ErrorCode);
    valueItems.append(ipv6ErrorCodeItem);

    m_deviceValuesMap.insert(deviceName+'.'+portItem->data(0,Qt::UserRole).toString(),valueItems);
    return valueItems;
}

void EthStatisticsWidget::updatePort(const QList<QTreeWidgetItem*> &values,const EthStaticsticData &staticData,const wizbus::TIMESTAMP &currentDateTime)
{
    values[1]->setData(1,Qt::DisplayRole,staticData.Recieved.totalRecievePacket);
    values[2]->setData(1,Qt::DisplayRole,staticData.Recieved.ArpPackets.totalArpPacket);
    values[3]->setData(1,Qt::DisplayRole,staticData.Recieved.ArpPackets.totalArpReqThisIp);
    values[4]->setData(1,Qt::DisplayRole,staticData.Recieved.ArpPackets.totalArpReqOtherIp);
    values[5]->setData(1,Qt::DisplayRole,staticData.Recieved.ArpPackets.totalArpReply);
    values[6]->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv4Packets.totalIpv4Packet);
    values[7]->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv4Packets.totalIpv4UnicastPacket);
    values[8]->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv4Packets.totalIpv4MulticastPacket);
    values[9]->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv4Packets.totalIpv4BroadcastPacket);
    values[10]->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalIpv6Packet);
    values[11]->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalNeighborAdvertisment);
    values[12]->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalNeighborSolisitation);
    values[13]->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalIpv6UnicastPacket);
    values[14]->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalIpv6MulticastPacket);
    values[15]->setData(1,Qt::DisplayRole,staticData.Sended.totalSendPacket);
    values[16]->setData(1,Qt::DisplayRole,staticData.Sended.ArpPackets.totalSendArpPacket);
    values[17]->setData(1,Qt::DisplayRole,staticData.Sended.ArpPackets.totalSendArpReqPacket);
    values[18]->setData(1,Qt::DisplayRole,staticData.Sended.ArpPackets.totalSendArpReplyPacket);
    values[19]->setData(1,Qt::DisplayRole,staticData.Sended.Ipv4Packets.totalIpv4Packet);
    values[20]->setData(1,Qt::DisplayRole,staticData.Sended.Ipv4Packets.totalIpv4UnicastPacket);
    values[21]->setData(1,Qt::DisplayRole,staticData.Sended.Ipv4Packets.totalIpv4MulticastPacket);
    values[22]->setData(1,Qt::DisplayRole,staticData.Sended.Ipv4Packets.totalIpv4BroadcastPacket);
    values[23]->setData(1,Qt::DisplayRole,staticData.Sended.Ipv6Packets.totalIpv6Packet);
    values[24]->setData(1,Qt::DisplayRole,staticData.Sended.Ipv6Packets.totalNeighborAdvertisment);
    values[25]->setData(1,Qt::DisplayRole,staticData.Sended.Ipv6Packets.totalNeighborSolisitation);
    values[26]->setData(1,Qt::DisplayRole,staticData.Sended.Ipv6Packets.totalIpv6UnicastPacket);
    values[27]->setData(1,Qt::DisplayRole,staticData.Sended.Ipv6Packets.totalIpv6MulticastPacket);
    values[28]->setData(1,Qt::DisplayRole,staticData.Other.totalUnknownProtocolPacket);
    values[29]->setData(1,Qt::DisplayRole,staticData.Other.registerValue);
    values[30]->setData(1,Qt::DisplayRole,staticData.Other.registerCode);
    values[31]->setData(1,Qt::DisplayRole,staticData.Other.ethErrorPacket);
    values[32]->setData(1,Qt::DisplayRole,staticData.Other.ethErrorCode);
    values[33]->setData(1,Qt::DisplayRole,staticData.Other.arpErrorPacket);
    values[34]->setData(1,Qt::DisplayRole,staticData.Other.arpErrorCode);
    values[35]->setData(1,Qt::DisplayRole,staticData.Other.ipv4ErrorPacket);
    values[36]->setData(1,Qt::DisplayRole,staticData.Other.ipv4ErrorCode);
    values[37]->setData(1,Qt::DisplayRole,staticData.Other.ipv6ErrorPacket);
    values[38]->setData(1,Qt::DisplayRole,staticData.Other.ipv6ErrorCode);
    updateTime(values,currentDateTime);

}

void EthStatisticsWidget::updateTime(const QList<QTreeWidgetItem *> &values, const TIMESTAMP &currentDateTime)
{
    auto &&dateTime{QDateTime::fromSecsSinceEpoch(currentDateTime.stamp.time_t)};
    auto timeStr{dateTime.toString("hh:mm:ss")};
    for(int i{values.length()-1};i>0;--i)
    {
        values[i]->setData(2,Qt::DisplayRole,timeStr);
    }
}

void EthStatisticsWidget::deviceChangeCallback(const char *deviceNames)
{
    QString deviceNamesStr{deviceNames};
    foreach(auto oneEthStatisticsWidget,m_ethStatisticsWidgetList)
    {
        emit oneEthStatisticsWidget->sigDeviceConnectionChanged(deviceNamesStr);
    }
}

void EthStatisticsWidget::setItemsNull(const QList<QTreeWidgetItem *> &valueItems)
{
    if(!valueItems.isEmpty())
    {
        for(int i{valueItems.size()-1};i>0;--i)
        {
            valueItems[i]->setData(1,Qt::DisplayRole,"-");
            valueItems[i]->setData(2,Qt::DisplayRole,"-");
        }
    }
}

void EthStatisticsWidget::onDeviceConnectionChanged(const QString &deviceNames)
{
    if(deviceNames==m_deviceNamesStr)
        return;
    ui->treeWidget->clear();
    m_deviceValuesMap.clear();
    m_gatewayNameList.clear();
    if(deviceNames.isEmpty())
    {
        m_deviceNamesStr=deviceNames;
        return;
    }
    m_deviceNamesStr=deviceNames;
    const wb_uint16_t bufferLen{500};
    wb_int8_t nameListBuffer[bufferLen]{0};
    auto ret{wbGetDevNames(nameListBuffer,bufferLen)};

    if(ret!=0)
    {
        sawarn<<"wbGetDevNames:"<<ret;
        return;
    }

    QString nameListStr{nameListBuffer};
    auto &&nameList{nameListStr.split(',',Qt::SkipEmptyParts)};
    if(nameList.isEmpty())
    {
        sawarn<<"nameList.isEmpty()";
        return;
    }
    wb_int8_t deviceType{90};
    foreach(auto deviceName,nameList)
    {
        ret=wbGetDevType(deviceName.toUtf8().data(),&deviceType);
        if(ret!=0)
        {
            sawarn<<"Get device type failed.Error code="<<ret;
            continue;
        }
        if(deviceType==1)//0=wizbus,1=网关
        {
            m_gatewayNameList.append(deviceName);
            createOneDeviceUi(deviceName);
        }
    }
}

void EthStatisticsWidget::onUpdateValue()
{
    EthStaticsticData staticData;
    TIMESTAMP currentDateTime;
    foreach(auto deviceName,m_gatewayNameList)
    {
        auto &&values{m_deviceValuesMap.value(deviceName+'.'+"CPort")};
        if(values.size()==39&&values[0]->checkState(0)==Qt::Checked)
        {
            auto ret{wbReadEthCPortStatistic(deviceName.toUtf8().data(),&staticData,&currentDateTime)};
            if(ret!=0)
            {
                sawarn<<"wbReadEthCPortStatistic:"<<ret;
                continue;
            }
            updatePort(values,staticData,currentDateTime);
        }
        else
        {
            setItemsNull(values);
        }

        const wb_uint16_t bufferLen{500};
        wb_int8_t ethChannelNameBuffer[bufferLen]{0};
        auto ret{wbGetAvaliableEthChns(ethChannelNameBuffer,bufferLen)};
        if(ret!=0)
        {
            sawarn<<"wbGetAvaliableEthChns:"<<ret;
            continue;
        }

        auto ethChannelNameList{QString{ethChannelNameBuffer}.split(',',Qt::SkipEmptyParts)};
        if(ethChannelNameList.isEmpty())
        {
            sawarn<<"ethChannelNameList.isEmpty()";
            continue;
        }
        foreach(auto &ethChannelName,ethChannelNameList)
        {
            auto &&values0{m_deviceValuesMap.value(deviceName+'.'+ethChannelName)};
            if(values0.size()==39&&values0[0]->checkState(0)==Qt::Checked)
            {
                auto ret{wbReadEthVPortStatistic(ethChannelName.toUtf8().data(),&staticData,&currentDateTime)};
                if(ret!=0)
                {
                    sawarn<<"wbReadEthVPortStatistic:"<<ret;
                    continue;
                }
                updatePort(values0,staticData,currentDateTime);
            }
            else
            {
                setItemsNull(values0);
            }
        }
    }
}

void EthStatisticsWidget::on_treeWidget_itemClicked(QTreeWidgetItem *item, int column)
{
    if(column!=0)
        return;
    if(item->type()==(int)ItemType::CportType)
    {
        auto ret{wbSetEthCPortStatisticEnable(item->data(0,Qt::UserRole+1).toString().toUtf8().data(),(wb_int8_t)item->checkState(0))};
        if(ret!=0)
        {
            sawarn<<"wbSetEthCPortStatisticEnable:"<<ret;
        }
        onUpdateValue();
    }
    else if(item->type()==(int)ItemType::VportType)
    {
        auto ret{wbSetEthVPortStatisticEnable(item->data(0,Qt::UserRole).toString().toUtf8().data(),(wb_int8_t)item->checkState(0))};
        if(ret!=0)
        {
            sawarn<<"wbSetEthVPortStatisticEnable:"<<ret;
        }
        onUpdateValue();
    }
}

