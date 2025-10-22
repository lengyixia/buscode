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
    wbSetDevChangeCallBack(deviceChangeCallback);
    onDeviceConnectionChanged();
    m_ethStatisticsWidgetList.append(this);
    connect(this,&EthStatisticsWidget::sigDeviceConnectionChanged,this,&EthStatisticsWidget::onDeviceConnectionChanged);
    m_updateValueTimer.setInterval(1000);
    connect(&m_updateValueTimer,&QTimer::timeout,this,&EthStatisticsWidget::onUpdateValue);
    m_updateValueTimer.start();
}

EthStatisticsWidget::~EthStatisticsWidget()
{
    m_ethStatisticsWidgetList.removeAll(this);
    wbClearDevChangeCallBack();
    delete ui;
}

void EthStatisticsWidget::updateOneDeviceValue(const QString &deviceName)
{

}

void EthStatisticsWidget::createOneDeviceUi(const QString &deviceName)
{
    auto ret{wbSetEthCPortStatisticEnable(deviceName.toUtf8().data(),true)};
    sabug<<"wbSetEthCPortStatisticEnable:"<<ret;
    QTreeWidgetItem* deviceNameItem{new QTreeWidgetItem{QStringList{deviceName}}};
    ui->treeWidget->insertTopLevelItem(ui->treeWidget->topLevelItemCount(),deviceNameItem);
    auto cPortItem{new QTreeWidgetItem{deviceNameItem,QStringList{tr("CPort")}}};
    EthStaticsticData staticData;
    ret=wbReadEthCPortStatistic(deviceName.toUtf8().data(),&staticData);
    sabug<<"wbReadEthCPortStatistic:"<<ret;
    if(ret!=0)
    {

        return;
    }
    createPort(cPortItem,staticData);

    auto vPortItem{new QTreeWidgetItem{deviceNameItem,QStringList{tr("VPort")}}};

    const wb_uint16_t bufferLen{500};
    wb_int8_t ethChannelNameBuffer[bufferLen]{0};
    ret=wbGetAvaliableEthChns(ethChannelNameBuffer,bufferLen);
    sabug<<"wbGetAvaliableEthChns:"<<ret;
    auto ethChannelNameList{QString{ethChannelNameBuffer}.split(',',Qt::SkipEmptyParts)};
    if(ethChannelNameList.isEmpty())
    {
        sabug<<"ethChannelNameList.isEmpty()";
        return;
    }
    foreach(auto &ethChannelName,ethChannelNameList)
    {
        wbSetEthVPortStatisticEnable(ethChannelName.toUtf8().data(),true);
        auto ethChannelItem{new QTreeWidgetItem{vPortItem,QStringList{ethChannelName}}};
        EthStaticsticData staticData0;
        ret=wbReadEthVPortStatistic(ethChannelName.toUtf8().data(),&staticData0);
        sabug<<"wbReadEthVPortStatistic:"<<ret;

        if(ret!=0)
            return;
        createPort(ethChannelItem,staticData0);
    }
    ui->treeWidget->expandAll();
}

void EthStatisticsWidget::createPort(QTreeWidgetItem *portItem,const EthStaticsticData &staticData)
{
    portItem->setFlags(portItem->flags() | Qt::ItemIsUserCheckable);
    portItem->setCheckState(0,Qt::Unchecked);


    auto rxItem{new QTreeWidgetItem{portItem,QStringList{tr("RX")}}};
    auto totalPacketsItem{new QTreeWidgetItem{rxItem,QStringList{tr("Total Packets")}}};

    auto totalReceivePacketsItem{new QTreeWidgetItem{totalPacketsItem,QStringList{tr("Receive Total Packets")}}};
    totalReceivePacketsItem->setData(1,Qt::DisplayRole,staticData.Recieved.TotalRecvPackets.totalRecievePacket);

    auto arpPacketsItem{new QTreeWidgetItem{totalPacketsItem,QStringList{tr("ARP Packets")}}};
    arpPacketsItem->setData(1,Qt::DisplayRole,staticData.Recieved.TotalRecvPackets.totalArpPacket);

    auto arpPacketsReqForThisIp{new QTreeWidgetItem{totalPacketsItem,QStringList{tr("ARP packets requests for this IP")}}};
    arpPacketsReqForThisIp->setData(1,Qt::DisplayRole,staticData.Recieved.TotalRecvPackets.totalArpReqThisIp);

    auto arpPacketsReqForOtherIp{new QTreeWidgetItem{totalPacketsItem,QStringList{tr("ARP packets requests for other IP")}}};
    arpPacketsReqForOtherIp->setData(1,Qt::DisplayRole,staticData.Recieved.TotalRecvPackets.totalArpReqOtherIp);

    auto arpReply{new QTreeWidgetItem{totalPacketsItem,QStringList{tr("Total Reply ARP")}}};
    arpReply->setData(1,Qt::DisplayRole,staticData.Recieved.TotalRecvPackets.totalArpReply);

    auto ipv4Item{new QTreeWidgetItem{rxItem,QStringList{tr("IPV4")}}};

    auto totalIpv4PacketsItem{new QTreeWidgetItem{ipv4Item,QStringList{tr("Total Packets")}}};
    totalIpv4PacketsItem->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv4Packets.totalIpv4Packet);

    auto Ipv4UnicastPacketItem{new QTreeWidgetItem{ipv4Item,QStringList{tr("Unicast Packets")}}};
    Ipv4UnicastPacketItem->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv4Packets.totalIpv4UnicastPacket);

    auto ipv4MulticastPacketItem{new QTreeWidgetItem{ipv4Item,QStringList{tr("Multicast Packets")}}};
    ipv4MulticastPacketItem->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv4Packets.totalIpv4MulticastPacket);

    auto ipv4BroadcastPacketItem{new QTreeWidgetItem{ipv4Item,QStringList{tr("Broadcast Packets")}}};
    ipv4BroadcastPacketItem->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv4Packets.totalIpv4BroadcastPacket);

    auto ipv6Item{new QTreeWidgetItem{rxItem,QStringList{tr("IPV6")}}};

    auto totalIpv6PacketsItem{new QTreeWidgetItem{ipv6Item,QStringList{tr("Total Packets")}}};
    totalIpv6PacketsItem->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalIpv6Packet);

    auto ipv6NeighborAdvertisementItem{new QTreeWidgetItem{ipv6Item,QStringList{tr("Neighbor Advertisement")}}};
    ipv6NeighborAdvertisementItem->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalNeighborAdvertisment);

    auto ipv6NeighborSolicitationItem{new QTreeWidgetItem{ipv6Item,QStringList{tr("Neighbor Solicitation")}}};
    ipv6NeighborSolicitationItem->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalNeighborSolisitation);

    auto ipv6UnicastPacketItem{new QTreeWidgetItem{ipv6Item,QStringList{tr("Unicast Packets")}}};
    ipv6UnicastPacketItem->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalIpv6UnicastPacket);

    auto ipv6MulticastPacketItem{new QTreeWidgetItem{ipv6Item,QStringList{tr("Multicast Packets")}}};
    ipv6MulticastPacketItem->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalIpv6MulticastPacket);

    auto txItem{new QTreeWidgetItem{portItem,QStringList{"TX"}}};
    auto totalPacketsItem0{new QTreeWidgetItem{txItem,QStringList{tr("Total Packets")}}};

    auto totalReceivePacketsItem0{new QTreeWidgetItem{totalPacketsItem0,QStringList{tr("Send Total Packets")}}};
    totalReceivePacketsItem0->setData(1,Qt::DisplayRole,staticData.Recieved.TotalRecvPackets.totalRecievePacket);

    auto arpPacketsItem0{new QTreeWidgetItem{totalPacketsItem0,QStringList{tr("ARP Packets")}}};
    arpPacketsItem0->setData(1,Qt::DisplayRole,staticData.Recieved.TotalRecvPackets.totalArpPacket);

    auto arpPacketsReqForThisIp0{new QTreeWidgetItem{totalPacketsItem0,QStringList{tr("ARP Request Packets ")}}};
    arpPacketsReqForThisIp0->setData(1,Qt::DisplayRole,staticData.Recieved.TotalRecvPackets.totalArpReqThisIp);

    auto arpReply0{new QTreeWidgetItem{totalPacketsItem0,QStringList{tr("Reply ARP")}}};
    arpReply0->setData(1,Qt::DisplayRole,staticData.Recieved.TotalRecvPackets.totalArpReply);

    auto ipv4Item0{new QTreeWidgetItem{txItem,QStringList{tr("IPV4")}}};

    auto totalIpv4PacketsItem0{new QTreeWidgetItem{ipv4Item0,QStringList{tr("Total Packets")}}};
    totalIpv4PacketsItem0->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv4Packets.totalIpv4Packet);

    auto Ipv4UnicastPacketItem0{new QTreeWidgetItem{ipv4Item0,QStringList{tr("Unicast Packets")}}};
    Ipv4UnicastPacketItem0->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv4Packets.totalIpv4UnicastPacket);

    auto ipv4MulticastPacketItem0{new QTreeWidgetItem{ipv4Item0,QStringList{tr("Multicast Packets")}}};
    ipv4MulticastPacketItem0->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv4Packets.totalIpv4MulticastPacket);

    auto ipv4BroadcastPacketItem0{new QTreeWidgetItem{ipv4Item0,QStringList{tr("Broadcast Packets")}}};
    ipv4BroadcastPacketItem0->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv4Packets.totalIpv4BroadcastPacket);

    auto ipv6Item0{new QTreeWidgetItem{txItem,QStringList{tr("IPV6")}}};

    auto totalIpv6PacketsItem0{new QTreeWidgetItem{ipv6Item0,QStringList{tr("Total Packets")}}};
    totalIpv6PacketsItem0->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalIpv6Packet);

    auto ipv6NeighborAdvertisementItem0{new QTreeWidgetItem{ipv6Item0,QStringList{tr("Neighbor Advertisement")}}};
    ipv6NeighborAdvertisementItem0->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalNeighborAdvertisment);

    auto ipv6NeighborSolicitationItem0{new QTreeWidgetItem{ipv6Item0,QStringList{tr("Neighbor Solicitation")}}};
    ipv6NeighborSolicitationItem0->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalNeighborSolisitation);

    auto ipv6UnicastPacketItem0{new QTreeWidgetItem{ipv6Item0,QStringList{tr("Unicast Packets")}}};
    ipv6UnicastPacketItem0->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalIpv6UnicastPacket);

    auto ipv6MulticastPacketItem0{new QTreeWidgetItem{ipv6Item0,QStringList{tr("Multicast Packets")}}};
    ipv6MulticastPacketItem0->setData(1,Qt::DisplayRole,staticData.Recieved.Ipv6Packets.totalIpv6MulticastPacket);
}

void EthStatisticsWidget::createVports(QTreeWidgetItem *vPortItem)
{

}

void EthStatisticsWidget::deviceChangeCallback(const char *deviceNames)
{
    Q_UNUSED(deviceNames);
    foreach(auto oneEthStatisticsWidget,m_ethStatisticsWidgetList)
    {
        emit oneEthStatisticsWidget->sigDeviceConnectionChanged();
    }
}

void EthStatisticsWidget::onDeviceConnectionChanged()
{
    for(int i{0};i!=ui->treeWidget->topLevelItemCount();++i)
    {
        ui->treeWidget->takeTopLevelItem(i);
    }
    const wb_uint16_t bufferLen{500};
    wb_int8_t nameListBuffer[bufferLen]{0};
    auto ret{wbGetDevNames(nameListBuffer,bufferLen)};
    if(ret==0)
    {
        QString nameListStr{nameListBuffer};
        auto &&nameList{nameListStr.split(',',Qt::SkipEmptyParts)};
        if(nameList.isEmpty())
            return;
        wb_int8_t deviceType{0};
        m_gatewayNameList.clear();
        foreach(auto deviceName,nameList)
        {
            ret=wbGetDevType(deviceName.toUtf8().data(),&deviceType);
            if(ret!=0)
                continue;
            if(deviceType==1)//0=wizbus,1=网关
            {
                m_gatewayNameList.append(deviceName);
                createOneDeviceUi(deviceName);
            }
        }
    }
}

void EthStatisticsWidget::onUpdateValue()
{
    foreach(auto gatewayName,m_gatewayNameList)
    {

    }
}
