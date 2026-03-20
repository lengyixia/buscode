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
        auto channelInfo = channelInfos[i];
        auto protocol = channelInfo.protocol;
        switch (protocol) {
        case PROTOCOL_T::BusCAN:
            canPorts.push_back(channelInfo);
            break;
        case PROTOCOL_T::BusLIN:
            linPorts.push_back(channelInfo);
            break;
        case PROTOCOL_T::BusFLEXRAY:
            frPorts.push_back(channelInfo);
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
        for (const auto &canPort: canPorts)
        {
            if (canPort.index == index)
                return canPort.name;
        }
        break;
    }
    case SPXL_PROTOCOL_LIN:
    {
        for (const auto &linPort: linPorts)
        {
            if (linPort.index == index)
                return linPort.name;
        }
        break;
    }
    case SPXL_PROTOCOL_FR:
    {
        for (const auto &frPort: frPorts)
        {
            if (frPort.index == index)
                return frPort.name;
        }
        break;
    }
    }
    return "";
}

C_HANDLE Spxadaptor::getRecvHandle()
{
    return recvHandle;
}

int Spxadaptor::closePort()
{
    int ret = 0;
    for (const auto &canPort: canPorts)
    {
        ret = CloseChn(canPort.name);
        if (ret)
            return -1;
    }
    for (const auto &linPort: linPorts)
    {
        ret = CloseChn(linPort.name);
        if (ret)
            return -1;
    }
    for (const auto &frPort: frPorts)
    {
        ret = CloseChn(frPort.name);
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
        for (const auto &canPort: canPorts)
        {
            if (canPort.name == portName)
            {
                return canPort.index;
            }
        }
        break;
    }
    case SPXL_PROTOCOL_LIN:
    {
        for (const auto &linPort: linPorts)
        {
            if (linPort.name == portName)
            {
                return linPort.index;
            }
        }
        break;
    }
    case SPXL_PROTOCOL_FR:
    {
        for (const auto &frPort: frPorts)
        {
            if (frPort.name == portName)
            {
                return frPort.index;
            }
        }
        break;
    }
    default:
        break;
    }
    return -1;
}
