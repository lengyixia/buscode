#include "EthStatisticsWidget.h"
#include "ui_EthStatisticsWidget.h"
#include "wizbus_devsetting.h"
#include "wizbus_ethernet.h"
#include <QTreeWidget>
#include <QTreeWidgetItem>

EthStatisticsWidget::EthStatisticsWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::EthStatisticsWidget)
{
    ui->setupUi(this);
    onDeviceConnectionChanged();
}

EthStatisticsWidget::~EthStatisticsWidget()
{
    delete ui;
}



void EthStatisticsWidget::updateOneDeviceValue(const QString &deviceName)
{

}

void EthStatisticsWidget::createOneDeviceUi(const QString &deviceName)
{
    QTreeWidgetItem* deviceNameItem{new QTreeWidgetItem{QStringList{deviceName}}};
    ui->treeWidget->insertTopLevelItem(ui->treeWidget->topLevelItemCount(),deviceNameItem);
    auto cPortItem{new QTreeWidgetItem{deviceNameItem,QStringList{tr("CPort")}}};

   // auto txItem{new QTreeWidgetItem{cPortItem,QStringList{"TX"}}};
    EthStaticsticData staticData;
    auto ret{wbReadEthCPortStatistic(deviceName.toUtf8().data(),&staticData)};
    if(ret!=0)
        return;
    auto rxItem{new QTreeWidgetItem{cPortItem,QStringList{tr("RX")}}};
    auto totalPacketsItem{new QTreeWidgetItem{rxItem,QStringList{tr("Total Packets")}}};

    auto totalReceivePacketsItem{new QTreeWidgetItem{totalPacketsItem,QStringList{tr("Receive Total Packets")}}};
    totalReceivePacketsItem->setData(1,Qt::DisplayRole,staticData.Recieved.TotalRecvPackets.totalRecievePacket);

    auto arpPacketsItem{new QTreeWidgetItem{totalPacketsItem,QStringList{tr("ARP Packets")}}};
    arpPacketsItem->setData(1,Qt::DisplayRole,staticData.Recieved.TotalRecvPackets.totalArpPacket);

    auto arpPacketsReqForThisIp{new QTreeWidgetItem{totalPacketsItem,QStringList{tr("ARP packets requests for this IP")}}};
    arpPacketsReqForThisIp->setData(1,Qt::DisplayRole,staticData.Recieved.TotalRecvPackets.totalArpReqThisIp);

    auto arpPacketsReqForOtherIp{new QTreeWidgetItem{totalPacketsItem,QStringList{tr("Total Receive Packets")}}};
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
}

void EthStatisticsWidget::onDeviceConnectionChanged()
{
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
