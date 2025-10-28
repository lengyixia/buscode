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
    auto ret{wbSetEthCPortStatisticEnable(deviceName.toUtf8().data(),false)};
    QTreeWidgetItem* deviceNameItem{new QTreeWidgetItem{QStringList{deviceName}}};
    ui->treeWidget->insertTopLevelItem(ui->treeWidget->topLevelItemCount(),deviceNameItem);

    auto cPortItem{new QTreeWidgetItem{deviceNameItem,QStringList{tr("CPort")},(int)ItemType::CportType}};
    cPortItem->setData(0,Qt::UserRole,"CPort");
    cPortItem->setData(0,Qt::UserRole+1,deviceName);

    EthStaticsticData staticData;
    TIMESTAMP currentDateTime;
    ret=wbReadEthCPortStatistic(deviceName.toUtf8().data(),&staticData,&currentDateTime);
    auto &&valueItems{createPort(deviceName,cPortItem,staticData,currentDateTime)};
    updateTime(valueItems,currentDateTime);
    if(ret!=0)
    {
        sawarn<<"wbReadEthCPortStatistic:"<<ret;
        setItemsNull(valueItems);
    }

    const wb_uint16_t bufferLen{500};
    wb_int8_t ethChannelNameBuffer[bufferLen];
    ret=wbGetAvaliableEthChns(ethChannelNameBuffer,bufferLen);
    if(ret!=0)
    {
        sawarn<<"wbGetAvaliableEthChns:"<<ret;
        return;
    }
    auto ethChannelNameList{QString{ethChannelNameBuffer}.split(',',Qt::SkipEmptyParts)};
    if(ethChannelNameList.isEmpty())
    {
        sawarn<<"ethChannelNameList.isEmpty()";
        return;
    }

    auto vPortItem{new QTreeWidgetItem{deviceNameItem,QStringList{tr("VPort")}}};
    foreach(auto &ethChannelName,ethChannelNameList)
    {
        wbSetEthVPortStatisticEnable(ethChannelName.toUtf8().data(),false);
        wbEnableRecvByChn(ethChannelName.toUtf8().data(),true);
        auto ethChannelItem{new QTreeWidgetItem{vPortItem,QStringList{ethChannelName},(int)ItemType::VportType}};
        ethChannelItem->setData(0,Qt::UserRole,ethChannelName);
        EthStaticsticData staticData0;
        ret=wbReadEthVPortStatistic(ethChannelName.toUtf8().data(),&staticData0,&currentDateTime);
        sawarn<<"wbReadEthVPortStatistic:"<<ret;
        auto &&vPortvalueItems{createPort(deviceName,ethChannelItem,staticData0,currentDateTime)};
        updateTime(vPortvalueItems,currentDateTime);
        if(ret!=0)
        {
            sawarn<<"wbReadEthVPortStatistic:"<<ret;
            setItemsNull(vPortvalueItems);
        }
    }
    ui->treeWidget->expandAll();
}

QList<QTreeWidgetItem*> EthStatisticsWidget::createPort(const QString &deviceName,
                                                        QTreeWidgetItem *portItem,
                                                        const EthStaticsticData &staticData,
                                                        const wizbus::TIMESTAMP &currentDateTime)
{
    portItem->setFlags(portItem->flags() | Qt::ItemIsUserCheckable);
    portItem->setCheckState(0,Qt::Unchecked);

    auto rxItem{new QTreeWidgetItem{portItem,QStringList{tr("RX")}}};
    auto totalPacketsItem{new QTreeWidgetItem{rxItem,QStringList{tr("Total Packets")}}};

    QList<QTreeWidgetItem*> valueItems;
    valueItems.append(portItem);
    auto totalReceivePacketsItem{new QTreeWidgetItem{totalPacketsItem,QStringList{tr("Receive Total Packets")}}};
    totalReceivePacketsItem->setData(1,Qt::DisplayRole,staticData.Recieved.TotalRecvPackets.totalRecievePacket);
    valueItems.append(totalReceivePacketsItem);

    auto arpPacketsItem{new QTreeWidgetItem{totalPacketsItem,QStringList{tr("ARP Packets")}}};
    arpPacketsItem->setData(1,Qt::DisplayRole,staticData.Recieved.TotalRecvPackets.totalArpPacket);
    valueItems.append(arpPacketsItem);

    auto arpPacketsReqForThisIp{new QTreeWidgetItem{totalPacketsItem,QStringList{tr("ARP packets requests for this IP")}}};
    arpPacketsReqForThisIp->setData(1,Qt::DisplayRole,staticData.Recieved.TotalRecvPackets.totalArpReqThisIp);
    valueItems.append(arpPacketsReqForThisIp);

    auto arpPacketsReqForOtherIp{new QTreeWidgetItem{totalPacketsItem,QStringList{tr("ARP packets requests for other IP")}}};
    arpPacketsReqForOtherIp->setData(1,Qt::DisplayRole,staticData.Recieved.TotalRecvPackets.totalArpReqOtherIp);
    valueItems.append(arpPacketsReqForOtherIp);

    auto arpReply{new QTreeWidgetItem{totalPacketsItem,QStringList{tr("Total Reply ARP")}}};
    arpReply->setData(1,Qt::DisplayRole,staticData.Recieved.TotalRecvPackets.totalArpReply);
    valueItems.append(arpReply);

    auto ipv4Item{new QTreeWidgetItem{rxItem,QStringList{tr("IPV4")}}};

    auto totalIpv4PacketsItem{new QTreeWidgetItem{ipv4Item,QStringList{tr("Total Packets")}}};
    totalIpv4PacketsItem->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv4Packets.totalIpv4Packet);
    valueItems.append(totalIpv4PacketsItem);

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

    auto totalIpv6PacketsItem{new QTreeWidgetItem{ipv6Item,QStringList{tr("Total Packets")}}};
    totalIpv6PacketsItem->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalIpv6Packet);
    valueItems.append(totalIpv6PacketsItem);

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

    auto unknowProtocolPackets{new QTreeWidgetItem{ipv6Item,QStringList{tr("Unknow Protocol Packets")}}};
    unknowProtocolPackets->setData(1,Qt::DisplayRole,staticData.Recieved.totalUnknownProtocolPacket);
    valueItems.append(unknowProtocolPackets);

    auto txItem{new QTreeWidgetItem{portItem,QStringList{"TX"}}};
    auto totalPacketsItem0{new QTreeWidgetItem{txItem,QStringList{tr("Total Packets")}}};

    auto totalReceivePacketsItem0{new QTreeWidgetItem{totalPacketsItem0,QStringList{tr("Send Total Packets")}}};
    totalReceivePacketsItem0->setData(1,Qt::DisplayRole,staticData.Sended.TotalSendPackets.totalSendPacket);
    valueItems.append(totalReceivePacketsItem0);

    auto arpPacketsItem0{new QTreeWidgetItem{totalPacketsItem0,QStringList{tr("ARP Packets")}}};
    arpPacketsItem0->setData(1,Qt::DisplayRole,staticData.Sended.TotalSendPackets.totalSendArpPacket);
    valueItems.append(arpPacketsItem0);

    auto arpPacketsReqForThisIp0{new QTreeWidgetItem{totalPacketsItem0,QStringList{tr("ARP Request Packets ")}}};
    arpPacketsReqForThisIp0->setData(1,Qt::DisplayRole,staticData.Sended.TotalSendPackets.totalSendArpReqPacket);
    valueItems.append(arpPacketsReqForThisIp0);

    auto arpReply0{new QTreeWidgetItem{totalPacketsItem0,QStringList{tr("Reply ARP")}}};
    arpReply0->setData(1,Qt::DisplayRole,staticData.Sended.TotalSendPackets.totalSendArpReplyPacket);
    valueItems.append(arpReply0);

    auto ipv4Item0{new QTreeWidgetItem{txItem,QStringList{tr("IPV4")}}};

    auto totalIpv4PacketsItem0{new QTreeWidgetItem{ipv4Item0,QStringList{tr("Total Packets")}}};
    totalIpv4PacketsItem0->setData(1,Qt::DisplayRole,staticData.Sended.Ipv4Packets.totalIpv4Packet);
    valueItems.append(totalIpv4PacketsItem0);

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

    auto totalIpv6PacketsItem0{new QTreeWidgetItem{ipv6Item0,QStringList{tr("Total Packets")}}};
    totalIpv6PacketsItem0->setData(1,Qt::DisplayRole,staticData.Sended.Ipv6Packets.totalIpv6Packet);
    valueItems.append(totalIpv6PacketsItem0);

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
    m_deviceValuesMap.insert(deviceName+'.'+portItem->data(0,Qt::UserRole).toString(),valueItems);
    return valueItems;
}

void EthStatisticsWidget::updatePort(const QList<QTreeWidgetItem*> &values,const EthStaticsticData &staticData,const wizbus::TIMESTAMP &currentDateTime)
{
    values[1]->setData(1,Qt::DisplayRole,staticData.Recieved.TotalRecvPackets.totalRecievePacket);
    values[2]->setData(1,Qt::DisplayRole,staticData.Recieved.TotalRecvPackets.totalArpPacket);
    values[3]->setData(1,Qt::DisplayRole,staticData.Recieved.TotalRecvPackets.totalArpReqThisIp);
    values[4]->setData(1,Qt::DisplayRole,staticData.Recieved.TotalRecvPackets.totalArpReqOtherIp);
    values[5]->setData(1,Qt::DisplayRole,staticData.Recieved.TotalRecvPackets.totalArpReply);
    values[6]->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv4Packets.totalIpv4Packet);
    values[7]->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv4Packets.totalIpv4UnicastPacket);
    values[8]->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv4Packets.totalIpv4MulticastPacket);
    values[9]->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv4Packets.totalIpv4BroadcastPacket);
    values[10]->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalIpv6Packet);
    values[11]->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalNeighborAdvertisment);
    values[12]->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalNeighborSolisitation);
    values[13]->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalIpv6UnicastPacket);
    values[14]->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalIpv6MulticastPacket);
    values[15]->setData(1,Qt::DisplayRole,staticData.Recieved.totalUnknownProtocolPacket);
    values[16]->setData(1,Qt::DisplayRole,staticData.Sended.TotalSendPackets.totalSendPacket);
    values[17]->setData(1,Qt::DisplayRole,staticData.Sended.TotalSendPackets.totalSendArpPacket);
    values[18]->setData(1,Qt::DisplayRole,staticData.Sended.TotalSendPackets.totalSendArpReqPacket);
    values[19]->setData(1,Qt::DisplayRole,staticData.Sended.TotalSendPackets.totalSendArpReplyPacket);
    values[20]->setData(1,Qt::DisplayRole,staticData.Sended.Ipv4Packets.totalIpv4Packet);
    values[21]->setData(1,Qt::DisplayRole,staticData.Sended.Ipv4Packets.totalIpv4UnicastPacket);
    values[22]->setData(1,Qt::DisplayRole,staticData.Sended.Ipv4Packets.totalIpv4MulticastPacket);
    values[23]->setData(1,Qt::DisplayRole,staticData.Sended.Ipv4Packets.totalIpv4BroadcastPacket);
    values[24]->setData(1,Qt::DisplayRole,staticData.Sended.Ipv6Packets.totalIpv6Packet);
    values[25]->setData(1,Qt::DisplayRole,staticData.Sended.Ipv6Packets.totalNeighborAdvertisment);
    values[26]->setData(1,Qt::DisplayRole,staticData.Sended.Ipv6Packets.totalNeighborSolisitation);
    values[27]->setData(1,Qt::DisplayRole,staticData.Sended.Ipv6Packets.totalIpv6UnicastPacket);
    values[28]->setData(1,Qt::DisplayRole,staticData.Sended.Ipv6Packets.totalIpv6MulticastPacket);
    updateTime(values,currentDateTime);

}

void EthStatisticsWidget::updateTime(const QList<QTreeWidgetItem *> &values, const TIMESTAMP &currentDateTime)
{
    auto &&dateTime{QDateTime::fromSecsSinceEpoch(currentDateTime.stamp.time_t)};
    auto timeStr{dateTime.toString("hh:mm:ss")};
    sabug<<"currentDateTime.stamp.time_t:"<<currentDateTime.stamp.time_t;
    sabug<<"currentDateTime.stamp.millisecond:"<<currentDateTime.stamp.millisecond;
    sabug<<"currentDateTime.stamp.microsecond:"<<currentDateTime.stamp.microsecond;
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
        if(values.size()==29&&values[0]->checkState(0)==Qt::Checked)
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
            if(values0.size()==29&&values0[0]->checkState(0)==Qt::Checked)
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

