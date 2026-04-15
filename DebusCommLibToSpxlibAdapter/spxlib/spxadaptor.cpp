#include "spxadaptor.h"
#include "Debus_Common.h"
#include "Debus_DeviceSetting.h"
#include "Debus_Common_CPP.h"
#include "Debus_CAN.h"
#include "Debus_LIN.h"
#include <QDebug>
#include "spxlnetwork.h"

Spxadaptor::Spxadaptor(const QString &devName): m_devName(devName)
{
    ChannelInfo channelInfos[32];
    c_uint16_t realNumber = 32;
    // 获取一个设备下的所有通道名称，并将通道绑定到Handle中
    c_int8_t channelBuff[4096];
    GetAvaliableChns(channelBuff, 4096);
    qDebug() << "devName" << m_devName;
    GetChnsOfDev(m_devName.toUtf8().data(), channelInfos, &realNumber);

    CreateRecvHandle(&recvHandle, 1024);
    for (int i = 0; i < realNumber; i++)
    {
        auto& channelInfo = channelInfos[i];
        auto protocol = channelInfo.protocol;
        switch (protocol) {
        case PROTOCOL_T::BusCAN:
            canChns.insert(channelInfo.index,QString(channelInfo.name));
            CanChnIdex.insert(QString(channelInfo.name),channelInfo.index);
            break;
        case PROTOCOL_T::BusLIN:
            linChns.insert(channelInfo.index,QString(channelInfo.name));
            LinChnIdex.insert(QString(channelInfo.name),channelInfo.index);
            break;
        case PROTOCOL_T::BusFLEXRAY:
            frChns.insert(channelInfo.index,QString(channelInfo.name));
            frChnIdex.insert(QString(channelInfo.name),channelInfo.index);
            break;
        default:
            break;
        }
        BindChnToHandle(recvHandle, channelInfo.name);
        OpenChn(channelInfo.name, 4096);
        EnableRecvByChn(channelInfo.name, true);
    }
}

Spxadaptor::~Spxadaptor()
{
    closePort();
}

QString Spxadaptor::getPortName(char protocol, char index)
{
    switch (protocol) {
    case SPXL_PROTOCOL_CANFD:
    case SPXL_PROTOCOL_CAN:
    {
        return canChns.value(index);
        break;
    }
    case SPXL_PROTOCOL_LIN:
    {
        return linChns.value(index);
        break;
    }
    case SPXL_PROTOCOL_FR:
    {
        return frChns.value(index);
        break;
    }
    }
    return "";
}

QList<QPair<QString, int>> Spxadaptor::getCanPortList()
{
    QList<QPair<QString, int>> result;
    for (auto it = canChns.begin(); it != canChns.end(); it ++)
    {
        result.push_back({it.value(), it.key()});
    }
    return result;
}

QList<QPair<QString, int> > Spxadaptor::getLinPortList()
{
    QList<QPair<QString, int>> result;
    for (auto it = linChns.begin(); it != linChns.end(); it ++)
    {
        result.push_back({it.value(), it.key()});
    }
    return result;
}

QList<QPair<QString, int> > Spxadaptor::getFlexrayPortList()
{
    QList<QPair<QString, int>> result;
    for (auto it = frChns.begin(); it != frChns.end(); it ++)
    {
        result.push_back({it.value(), it.key()});
    }
    return result;
}

C_HANDLE Spxadaptor::getRecvHandle()
{
    return recvHandle;
}

int Spxadaptor::closePort()
{
    int ret = 0;
    for (const auto &canPort: std::as_const(canChns))
    {
        ret = CloseChn(canPort.toLatin1().data());
        if (ret)
            return -1;
    }
    for (const auto &canPort: std::as_const(linChns))
    {
        ret = CloseChn(canPort.toLatin1().data());
        if (ret)
            return -1;
    }
    for (const auto &canPort: std::as_const(frChns))
    {
        ret = CloseChn(canPort.toLatin1().data());
        if (ret)
            return -1;
    }
    return 0;
}

int Spxadaptor::getNetInstance(int protocol, const QString &portName)
{
    switch (protocol) {
    case SPXL_PROTOCOL_CANFD:
    case SPXL_PROTOCOL_CAN:
    {
        return CanChnIdex.value(portName);
        break;
    }
    case SPXL_PROTOCOL_LIN:
    {
        return LinChnIdex.value(portName);
        break;
    }
    case SPXL_PROTOCOL_FR:
    {
        return frChnIdex.value(portName);
        break;
    }
    default:
        break;
    }
    return -1;
}
