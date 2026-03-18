#include "spxadaptor.h"
#include "Debus_Common.h"
#include "Debus_DeviceSetting.h"
#include "Debus_Common_CPP.h"
#include "Debus_CAN.h"
#include "Debus_LIN.h"
#include <QDebug>

Spxadaptor::Spxadaptor(const QString &devName): m_devName(devName)
{
    ChannelInfo channelInfos[32];
    c_uint16_t realNumber = 32;
    // 获取一个设备下的所有通道名称，并将通道绑定到Handle中
    c_int8_t channelBuff[4096];
    GetAvaliableChns(channelBuff, 4096);
    int ret = GetChnsOfDev(m_devName.toUtf8().data(), channelInfos, &realNumber);

    qDebug() << "realNumber" << realNumber;
    qDebug() << m_devName;
    qDebug() << "GetChnsOfDev" << ret;
    CreateRecvHandle(&recvHandle, 1024);
    for (int i = 0; i < realNumber; i++)
    {
        auto channelInfo = channelInfos[i];
        auto protocol = channelInfo.protocol;
        switch (protocol) {
        case PROTOCOL_T::BusCAN:
            canPorts.push_back(channelInfo.name);
            break;
        case PROTOCOL_T::BusLIN:
            linPorts.push_back(channelInfo.name);
            break;
        case PROTOCOL_T::BusFLEXRAY:
            frPorts.push_back(channelInfo.name);
            break;
        default:
            break;
        }
        BindChnToHandle(recvHandle, channelInfo.name);
    }
}

QString Spxadaptor::getPortName(char protocol, char index)
{
    switch (protocol) {
    case PROTOCOL_T::BusCAN:
        return canPorts.size() <= index? "": canPorts[index];
    case PROTOCOL_T::BusLIN:
        return linPorts.size() <= index? "": linPorts[index];
    case PROTOCOL_T::BusFLEXRAY:
        return frPorts.size() <= index? "": frPorts[index];
    }
    return "";
}

int Spxadaptor::openPort()
{
    int ret = 0;
    for (const auto &canPort: canPorts)
    {
        ret = OpenChn(canPort.toUtf8().data(), 4096);
        if (ret)
            return -1;
    }
    for (const auto &linPort: linPorts)
    {
        ret = OpenChn(linPort.toUtf8().data(), 4096);
        if (ret)
            return -1;
    }
    for (const auto &frPort: frPorts)
    {
        ret = OpenChn(frPort.toUtf8().data(), 4096);
        if (ret)
            return -1;
    }
    return 0;
}

int Spxadaptor::closePort()
{
    int ret = 0;
    for (const auto &canPort: canPorts)
    {
        ret = CloseChn(canPort.toUtf8().data());
        if (ret)
            return -1;
    }
    for (const auto &linPort: linPorts)
    {
        ret = CloseChn(linPort.toUtf8().data());
        if (ret)
            return -1;
    }
    for (const auto &frPort: frPorts)
    {
        ret = CloseChn(frPort.toUtf8().data());
        if (ret)
            return -1;
    }
    return 0;
}

int Spxadaptor::receiveMsg(PRxMsgVec &prxMsgVec, c_uint32_t *realNum, c_uint32_t maxWaitTime)
{
    int ret = RecvHandleMsgBlocked(recvHandle, prxMsgVec, realNum, maxWaitTime);
    if (ret)
        return -1;
    return 0;
}

int Spxadaptor::getNetInstance(int protocol, const QString &portName)
{
    switch (protocol) {
    case PROTOCOL_T::BusCAN:
        return canPorts.indexOf(portName);
    case PROTOCOL_T::BusLIN:
        return linPorts.indexOf(portName);
    case PROTOCOL_T::BusFLEXRAY:
        return frPorts.indexOf(portName);
    default:
        break;
    }
    return -1;
}

int Spxadaptor::recvMessageByChannel(const QString &channelName, PRxMsgVec &prxMsgVec, c_uint32_t *realNum, c_uint32_t maxWaitTime)
{
    int ret = ReadPortMsgBlocked(channelName.toUtf8().data(), prxMsgVec, realNum, maxWaitTime);
    if (ret)
        return -1;
    return 0;
}

int Spxadaptor::getChannelMessageCount(const QString &channelName, c_uint32_t *count)
{
    int ret = GetMsgNumInRecvQueue(channelName.toUtf8().data(), count);
    if (ret)
        return -1;
    return 0;
}

int Spxadaptor::getDeviceMessageCount(c_uint32_t *count)
{
    int ret = GetMsgNumInRecvQueueByHandle(recvHandle, count);
    if (ret)
        return -1;
    return 0;
}

int Spxadaptor::clearChannelMessage(const QString &channelName)
{
    int ret = ClearRecvQueue(channelName.toUtf8().data());
    if (ret)
        return 1;
    return 0;
}

int Spxadaptor::getPeriodicMessages(const QString &channelName, QList<c_uint8_t> &enableList, QList<c_uint16_t> &cycleList, QList<c_uint16_t> &delayList, QList<RxDataMessage> &periodicMessages)
{
    for (int i = 0; i < 16; i++)
    {
        RxDataMessage rxdataMessage;
        c_uint8_t enable = 0;
        c_uint16_t cycle = 0, delay = 0;
        int ret = GetCycleMsgInHw(channelName.toUtf8().data(), i, &enable, &cycle, &delay, &rxdataMessage);
        if (ret)
            return -1;
        enableList.push_back(enable);
        cycleList.push_back(cycle);
        delayList.push_back(delay);
        periodicMessages.push_back(rxdataMessage);
    }
    return 0;
}

int Spxadaptor::setPeriodicMessage(const QString &channelName, int index, c_uint16_t cycle, c_uint16_t delay, TxDataMessage &txMessage)
{
    int ret = SetCycleMsgInHw(channelName.toUtf8().data(), index, cycle, delay, &txMessage);
    if (ret)
        return -1;
    return 0;
}

int Spxadaptor::setPeriodicMessageEnable(const QString &channelName, int index, bool enable)
{
    int ret = EnableCycleMsgInHw(channelName.toUtf8().data(), index, enable);
    if (ret)
        return -1;
    return 0;
}

int Spxadaptor::deletePeriodicMessage(const QString &channelName, int index)
{
    int ret = DelCycleMsgInHw(channelName.toUtf8().data(), index);
    if (ret)
        return -1;
    return 0;
}

int Spxadaptor::deleteAllPeriodicMessage(const QString &channelName)
{
    for (int i = 0; i < 16; i++)
    {
        int ret = DelCycleMsgInHw(channelName.toUtf8().data(), i);
        if (ret)
            return -1;
    }
    return 0;
}

int Spxadaptor::setEnableDoCan(const QString &portName)
{
    int ret = EnableDoCanByChn(portName.toUtf8().data(), true);
    if (ret)
        return -1;
    return 0;
}

int Spxadaptor::setEnableDoCanFd(const QString &portName, uint8_t enable, uint8_t maxDlc)
{
    int ret = EnableDoCanCanfd(portName.toUtf8().data(), enable, maxDlc);
    if (ret)
        return -1;
    return 0;
}

int Spxadaptor::setDoCanId(const QString &portName, c_uint8_t txId, c_uint8_t rxId)
{
    int ret = SetDoCanIds(portName.toUtf8().data(), txId, rxId);
    if (ret)
        return -1;
    return 0;
}

int Spxadaptor::setFlowControlPadding(const QString &portName, c_uint8_t padding, bool enable)
{
    int ret = SetDoCanFlowControlPadding(portName.toUtf8().data(), padding, enable);
    if (ret)
        return -1;
    return 0;
}

int Spxadaptor::setFramePadding(const QString &portName, c_uint8_t padding, bool enable)
{
    int ret = SetDoCanReqPadding(portName.toUtf8().data(), padding, enable);
    if (ret)
        return -1;
    return 0;
}

int Spxadaptor::sendDoCanRequest(const QString &portName, c_uint8_t *request, c_uint32_t reqlen, c_uint8_t *response, c_uint32_t *resplen, c_uint32_t timeout)
{
    c_uint8_t option = 0x1;
    c_uint8_t nrc78 = 0;
    c_uint16_t realresplen = 0;
    int ret = SendDoCanDataWaitResp(portName.toUtf8().data(), request, reqlen, option, 3000, true, timeout, 10000, &nrc78, response, &realresplen);
    if (ret)
        return -1;
    *resplen = realresplen;
    return 0;
}

int Spxadaptor::setChannelEnable(const QString &portName)
{
    int ret = OpenChn(portName.toUtf8().data(), 4096);
    if (ret)
        return -1;
    return 0;
}

int Spxadaptor::setChannelDisable(const QString &portName)
{
    int ret = CloseChn(portName.toUtf8().data());
    if (ret)
        return -1;
    return 0;
}

int Spxadaptor::OpenBlfLogFile(const QString &filePath, HANDLE &file)
{
    int ret = CreatBlfLog(filePath.toUtf8().data(), &file);
    if (ret)
        return -1;
    return 0;
}

int Spxadaptor::sendCanFrame(const QString &portName, c_uint32_t id, c_uint8_t* data, c_uint8_t dataLen, c_uint8_t option)
{
    int ret = SendCanDataMsg(portName.toUtf8().data(), id, data, dataLen, option);
    if (ret)
        return -1;
    return 0;
}

int Spxadaptor::setLinChannelEnable(const QString &portName, bool enable)
{

}

int Spxadaptor::setLinVersion(const QString &portName, int version)
{

}

int Spxadaptor::linMasterSendHead(const QString &portName, c_uint8_t id)
{
    int ret = LinMasterSendHead(portName.toUtf8().data(), id);
    if (ret)
        return -1;
    return 0;
}

int Spxadaptor::linMasterSendData(const QString &portName, c_uint8_t id, c_uint8_t *data, c_uint8_t length)
{
    int ret = LinMasterSendHeadWithData(portName.toUtf8().data(), id, data, length, true);
    if (ret)
        return -1;
    return 0;
}

int Spxadaptor::setLinSlaveData(const QString &portName, c_uint8_t id, c_uint8_t *data, c_uint8_t length)
{
    int ret = SetLinSlaveData(portName.toUtf8().data(), id, data, length, true);
    if (ret)
        return -1;
    return 0;
}

int Spxadaptor::removeLinSlaveData(const QString &portName, c_uint8_t id)
{
    int ret = ClearLinSlaveData(portName.toUtf8().data(), id);
    if (ret)
        return -1;
    return 0;
}
