#include "spxlib.h"
#include "Debus_Common.h"
#include "Debus_DeviceSetting.h"
#include "Debus_CAN.h"
#include "Debus_LIN.h"
#include "Debus_FLEXRAY.h"
#include "Debus_Common_CPP.h"
#include "spxadaptor.h"
#include <QString>
#include <QStringList>
#include <QDebug>
#include "spxlnetwork.h"
#include <thread>

QMap<QString,Spxadaptor*> AdaptorMap;
int spxl_get_libversion(char *version, size_t length)
{
    int ret = GetLibVersion(version, length);
    if (ret)
        return -1;
    return 0;
}

int spxl_init()
{
    int ret = DebusLibInit();
    if (ret)
        return -1;
    return 0;

}

int spxl_init_debug()
{
    return spxl_init();
}

int spxl_destroy()
{
    int ret = DebusLibExit();
    if (ret)
        return -1;
    return 0;
}

int spxl_disable_rx_polling_canmsg(const xl_device_t *device, xl_uint32_t rxmsg_id, xl_msg_t *rxmsg)
{
    return 0;
}

int spxl_get_can_baudrate(const xl_device_t *device, int instance, xl_int64_t *baudrate)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(SPXL_PROTOCOL_CAN, instance);
    int ret = GetCanBaudrate(portName.toUtf8().data(), (c_uint64_t*)baudrate);
    if (ret)
        return -1;
    return 0;
}

int spxl_set_can_baudrate(const xl_device_t *device, int instance, xl_int64_t baudrate)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(SPXL_PROTOCOL_CAN, instance);
    int ret = SetCanBaudrate(portName.toUtf8().data(), baudrate);
    if (ret)
        return -1;
    return 0;
}

int spxl_get_canfd_options(const xl_device_t *device, int instance, xl_uint8_t *enable, xl_uint8_t *brs, xl_int64_t *arbi_rate, xl_int64_t *data_rate)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(SPXL_PROTOCOL_CAN, instance);
    c_uint8_t fdEnable = 0, brsEnable = 0;
    auto&& arr=portName.toUtf8();
    int ret = GetCanfdOption(arr.data(), &fdEnable, &brsEnable);
    if (ret)
        return -1;
    c_uint64_t canBaudrate = 0, dataBaudrate = 0;
    ret = GetCanBaudrate(arr.data(), &canBaudrate);
    if (ret)
        return -1;
    ret = GetCanDataBaudrate(arr.data(), &dataBaudrate);
    if (ret)
        return -1;
    *enable = fdEnable;
    *brs = brsEnable;
    *arbi_rate = canBaudrate;
    *data_rate = dataBaudrate;
    return 0;
}

int spxl_set_canfd_options(const xl_device_t *device, int instance, xl_uint8_t enable, xl_uint8_t brs, xl_int64_t arbi_rate, xl_int64_t data_rate)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;

    QString portName = pAdaptor->getPortName(SPXL_PROTOCOL_CAN, instance);
    // 使能CAN FD
    auto&& arr=portName.toUtf8();
    int ret = SetCanfdOption(arr.data(), enable, brs);
    if (ret)
        return -1;

    ret = SetCanBaudrate(arr.data(), arbi_rate);
    if (ret)
        return -1;

    if (enable)
    {
        ret = SetCanDataBaudrate(arr.data(), data_rate);
        if (ret)
            return -1;
    }

    return 0;
}

int spxl_get_can_transceiver(const xl_device_t *device, int bus, xl_uint8_t *txvr, xl_uint8_t *mode)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(SPXL_PROTOCOL_CAN, bus);
    auto&& arr=portName.toUtf8();
    int ret = GetCanWorkMode(arr.data(), mode);
    if (ret)
        return -1;
    ret = GetCanTxQueueType(arr.data(), txvr);
    if (ret)
        return -1;
    return 0;
}

int spxl_enable_can(const xl_device_t *device, xl_uint8_t instance)
{
    Q_UNUSED(device);
    Q_UNUSED(instance);
    return 0;
}

int spxl_disable_can(const xl_device_t *device, xl_uint8_t instance)
{
    Q_UNUSED(device);
    Q_UNUSED(instance);
    return 0;
}

int spxl_find_alldevs(xl_device_t *devices, size_t *count)
{
    spxl_init();
    std::this_thread::sleep_for(std::chrono::seconds(1));
    char nameBuf[4096];
    int ret = GetDevNames(nameBuf, 4096);
    if (ret)
        return -1; // Wizbus4接口调用失败

    QString deviceNames(nameBuf);
    QStringList nameList = deviceNames.split(",");
    if ((size_t)nameList.size() > *count)
        return -1; // 用户分配空间不足

    int i = 0;
    for (const auto& deviceName: std::as_const(nameList))
    {
        devices[i].device = nullptr;
        memset(devices[i].serial, 0, 16);
        QByteArray byteArray = deviceName.toUtf8();
        memcpy(devices[i++].serial, byteArray.data(), byteArray.size());
    }
    *count = nameList.size();
    return 0;
}

int spxl_find_alldevs_ex(xl_device_t *devices, size_t *count, char *ip, xl_uint16_t port)
{
    Q_UNUSED(ip);
    Q_UNUSED(port);
    return spxl_find_alldevs(devices, count);
}

int spxl_flush_clients_by_device(const char *devname, char *ip, xl_uint16_t port)
{
    Q_UNUSED(devname);
    Q_UNUSED(ip);
    Q_UNUSED(port);
    return 0;
}

int spxl_open(xl_device_t *device)
{
    device->device = AdaptorMap.value(QString(device->serial),nullptr);
    if (!device->device)
    {
        const_cast<xl_device_t *>(device)->device = new Spxadaptor(device->serial);
        AdaptorMap.insert(QString(device->serial),device->device);
    }
    return 0;
}

int spxl_set_comm_version(const xl_device_t *device, xl_uint8_t version)
{
    Q_UNUSED(device);
    Q_UNUSED(version);
    return 0;
}

int spxl_close(const xl_device_t *device)
{
    auto&& ptr=AdaptorMap.value(QString(device->serial),nullptr);
    if(ptr)
    {
        delete ptr;
    }
    AdaptorMap.remove(QString(device->serial));
    const_cast<xl_device_t *>(device)->device=nullptr;

    return 0;
}

int spxl_transmit(const xl_device_t *device, const xl_msg_t *msg)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    switch (msg->netProtocol) {
    case SPXL_PROTOCOL_CAN:
    {
        const xl_msg_can *xmlMsgCan = reinterpret_cast<const xl_msg_can*>(msg);
        QString channelName = pAdaptor->getPortName(SPXL_PROTOCOL_CAN, msg->netInstance);
        c_uint8_t option = 0;
        int ret = SendCanDataMsg(channelName.toUtf8().data(), xmlMsgCan->arbid, xmlMsgCan->data, xmlMsgCan->length, option);
        if (ret)
            return -1;
        break;
    }
    case SPXL_PROTOCOL_CANFD:
    {
        const xl_msg_can *xmlMsgCan = reinterpret_cast<const xl_msg_can*>(msg);
        QString channelName = pAdaptor->getPortName(SPXL_PROTOCOL_CAN, msg->netInstance);
        c_uint8_t option = 0;
        option |= (0x1 << 7);
        option |= (0x1 << 6);
        int ret = SendCanDataMsg(channelName.toUtf8().data(), xmlMsgCan->arbid, xmlMsgCan->data, xmlMsgCan->length, option);
        if (ret)
            return -1;
        break;
    }
    case SPXL_PROTOCOL_LIN:
    {
        const xl_msg_lin *xlMsgLin = reinterpret_cast<const xl_msg_lin*>(msg);
        QString channelName = pAdaptor->getPortName(SPXL_PROTOCOL_LIN, msg->netInstance);
        int ret = LinMasterSendHeadWithData(channelName.toUtf8().data(), xlMsgLin->id, xlMsgLin->data, xlMsgLin->length, true);
        if (ret)
            return -1;
        break;
    }
    case SPXL_PROTOCOL_FR:
    {
        const xl_msg_fr_t *xlMsgfr = reinterpret_cast<const xl_msg_fr_t*>(msg);
        QString channelName = pAdaptor->getPortName(SPXL_PROTOCOL_FR, msg->netInstance);
        c_uint8_t option = 0;
        if (xlMsgfr->flags.B.is_frflag_startup)
        {
            option |= 0x1;
        }
        if (xlMsgfr->flags.B.is_frflag_sync)
        {
            option |= (0x1 << 1);
        }
        if (xlMsgfr->flags.B.is_frflag_nf)
        {
            option |= (0x1 << 2);
        }
        if (xlMsgfr->flags.B.is_frflag_pp)
        {
            option |= (0x1 << 3);
        }
        if (xlMsgfr->channel & 0x1) // Channel B
        {
            option |= (0x1 << 6);
        }
        if (xlMsgfr->channel & (0x1 << 1)) // Channel A
        {
            option |= (0x1 << 7);
        }
        int ret = 0;
        // timer trigger or event trigger
        if (xlMsgfr->txMode)
        {
            ret = SetFrTimeTriggerMsg(channelName.toUtf8().data(), option, xlMsgfr->slotId, xlMsgfr->offset, xlMsgfr->repetition, xlMsgfr->data, xlMsgfr->length);
            if (ret)
                return -1;
            ret = EnableFrTimeTriggerMsg(channelName.toUtf8().data(), xlMsgfr->slotId, xlMsgfr->offset, xlMsgfr->repetition, true);
            if (ret)
                return -1;
        }
        else
        {
            ret = SendFrMsg(channelName.toUtf8().data(), option, xlMsgfr->slotId, xlMsgfr->offset, xlMsgfr->repetition, xlMsgfr->data, xlMsgfr->length);
            if (ret)
                return -1;
        }
        break;
    }
    default:
        return -1;
    }
    return 0;
}

int spxl_transmit_one(const xl_device_t *device, xl_msg_t *msg, xl_uint8_t *data, size_t data_length)
{
    msg->data = data;
    msg->length = data_length;
    return spxl_transmit(device, msg);
}

int spxl_transmit_rx(const xl_device_t *device, xl_msg_t *txmsg, xl_uint8_t *data, xl_uint32_t rxmsg_id, xl_msg_t *rxmsg, xl_uint32_t timeout)
{
    return -1;
}

int spxl_receive(const xl_device_t *device, xl_msg_t *msgs, xl_uint32_t *count, xl_uint32_t timeout)
{
    static PRxMsgVec rxMessageList;
    rxMessageList.clear();
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    C_HANDLE recvHandle = pAdaptor->getRecvHandle();
    int ret = RecvHandleMsgBlocked(recvHandle, rxMessageList, count, timeout);
    if (ret && (ret != -9) && (ret != -5))
        return -1;
    for (int i = 0; i < *count; i++)
    {
        const auto &sourceRxMessage = rxMessageList[i];
        auto protocol = sourceRxMessage->protocol;
        switch (protocol) {
        case PROTOCOL_T::BusCAN:
        {
            auto &rxMessage = *((xl_msg_can_t*)&msgs[i]);
            rxMessage.tx = (sourceRxMessage->isTx & (0x1 << 6))? 1: 0;
            rxMessage.bus = pAdaptor->getNetInstance(SPXL_PROTOCOL_CAN, sourceRxMessage->chnName);
            rxMessage.arbid = sourceRxMessage->m_Id.canId;
            rxMessage.flags.B.is_can_fd = sourceRxMessage->option.CanOption.option & (0x1 << 7) ?1:0;
            rxMessage.netInstance = pAdaptor->getNetInstance(SPXL_PROTOCOL_CAN, sourceRxMessage->chnName);
            rxMessage.netProtocol = rxMessage.flags.B.is_can_fd? SPXL_PROTOCOL_CANFD: SPXL_PROTOCOL_CAN;
            rxMessage.timestamp = sourceRxMessage->m_timestamp.alltime;
            rxMessage.data = sourceRxMessage->data.normalLenData;
            rxMessage.length = sourceRxMessage->dataLeng;
            rxMessage.flags.B.complete_code = 0x10;
            break;
        }
        case PROTOCOL_T::BusLIN:
        {
            auto &rxMessage = *((xl_msg_lin_t*)&msgs[i]);
            rxMessage.id = sourceRxMessage->m_Id.linId.linId;
            rxMessage.tx = (sourceRxMessage->isTx & (0x1 << 6))? 1: 0;
            rxMessage.bus = pAdaptor->getNetInstance(SPXL_PROTOCOL_LIN, sourceRxMessage->chnName);
            rxMessage.data = sourceRxMessage->data.normalLenData;
            rxMessage.length = sourceRxMessage->dataLeng - 1;
            rxMessage.timestamp = sourceRxMessage->m_timestamp.alltime;
            rxMessage.netInstance = pAdaptor->getNetInstance(SPXL_PROTOCOL_LIN, sourceRxMessage->chnName);
            rxMessage.netProtocol = SPXL_PROTOCOL_LIN;
            rxMessage.flags.B.complete_code = 0x10;
            break;
        }
        case PROTOCOL_T::BusFLEXRAY:
        {
            auto &rxMessage = *((xl_msg_fr_t*)&msgs[i]);
            rxMessage.tx = (sourceRxMessage->isTx & (0x1 << 6))? 1: 0;
            rxMessage.bus = pAdaptor->getNetInstance(SPXL_PROTOCOL_FR, sourceRxMessage->chnName);
            rxMessage.data = sourceRxMessage->data.normalLenData;
            rxMessage.name = sourceRxMessage->frameName;
            if (sourceRxMessage->option.FrOption.frOption & 0x1)
            {
                rxMessage.flags.B.is_frflag_startup = 1;
            }
            if (sourceRxMessage->option.FrOption.frOption & (0x1 << 1))
            {
                rxMessage.flags.B.is_frflag_sync = 1;
            }
            if (sourceRxMessage->option.FrOption.frOption & (0x1 << 2))
            {
                rxMessage.flags.B.is_frflag_nf = 1;
            }
            if (sourceRxMessage->option.FrOption.frOption & (0x1 << 3))
            {
                rxMessage.flags.B.is_frflag_pp = 1;
            }
            rxMessage.index = 0;
            rxMessage.length = sourceRxMessage->dataLeng;
            rxMessage.offset = sourceRxMessage->m_Id.flexrayId.offset;
            rxMessage.slotId = sourceRxMessage->m_Id.flexrayId.slotId;
            rxMessage.repetition = sourceRxMessage->m_Id.flexrayId.repetition;
            if (sourceRxMessage->option.FrOption.frOption & (0x1 << 6))
            {
                rxMessage.channel |= 0x1;
            }
            if (sourceRxMessage->option.FrOption.frOption & (0x1 << 7))
            {
                rxMessage.channel |= (0x1 << 1);
            }
            rxMessage.timestamp = sourceRxMessage->m_timestamp.alltime;
            rxMessage.cycleCount = sourceRxMessage->option.FrOption.cycleCount;
            rxMessage.nameLength = string(rxMessage.name).size();
            rxMessage.netInstance = pAdaptor->getNetInstance(SPXL_PROTOCOL_FR, sourceRxMessage->chnName);
            rxMessage.netProtocol = SPXL_PROTOCOL_FR;
            rxMessage.flags.B.complete_code = 0x10;
        }
        break;
        default:
            return -1;
        }
    }
    return 0;
}

int spxl_set_recv_filter(const xl_device_t *device, NetId *chl, xl_filter_t *filter)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(chl->m_protocol, chl->m_instance);
    tagMessageFilter messageFilter;
    messageFilter.idFilterType = (IdFilterType)(filter->filterType + 1);
    messageFilter.idFilterMode = (IdFilterMode)filter->filterMode;

    MessageID idSegment[2];
    switch (chl->m_protocol) {
    case SPXL_PROTOCOL_CAN:
    case SPXL_PROTOCOL_CANFD:
    {
        idSegment[0].canId = filter->filterPara1;
        idSegment[1].canId = filter->filterPara2;
        break;
    }
    case SPXL_PROTOCOL_LIN:
    {
        idSegment[0].linId.linId = filter->filterPara1;
        idSegment[1].linId.linId = filter->filterPara2;
        break;
    }
    default:
        break;
    }

    messageFilter.idList = idSegment;
    messageFilter.idLeng = 2;
    if (chl->m_protocol == SPXL_PROTOCOL_CAN || chl->m_protocol==SPXL_PROTOCOL_CANFD)
    {
        messageFilter.protocol = FilterProtocol::CanAndCanfd;
    }
    int ret = SetRecvFilter(portName.toUtf8().data(), &messageFilter);
    if (ret)
        return -1;
    return 0;
}

int spxl_set_filter_enable(const xl_device_t *, NetId *, bool)
{
    return 0;
}

int spxl_change_chn_filter(const xl_device_t *device, NetId *chl, xl_uint8_t *type, xl_uint8_t *mode, xl_uint32_t *para1, xl_uint32_t *para2)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    tagMessageFilter messageFilter;
    QString portName = pAdaptor->getPortName(chl->m_protocol, chl->m_instance);
    int ret = GetRecvFilter(portName.toUtf8().data(), &messageFilter);
    if (ret)
        return -1;
    messageFilter.idFilterType = (IdFilterType)(*type + 1);
    messageFilter.idFilterMode = (IdFilterMode)(*mode);
    MessageID idSegment[2];
    switch (chl->m_protocol) {
    case SPXL_PROTOCOL_CAN:
    case SPXL_PROTOCOL_CANFD:
    {
        idSegment[0].canId = *para1;
        idSegment[1].canId = *para2;
        break;
    }
    case SPXL_PROTOCOL_LIN:
    {
        idSegment[0].linId.linId = *para1;
        idSegment[1].linId.linId = *para2;
        break;
    }
    case SPXL_PROTOCOL_FR:
    {
        idSegment[0].flexrayId.slotId = *para1;
        idSegment[1].flexrayId.slotId = *para2;
        break;
    }
    }
    messageFilter.idList = idSegment;
    messageFilter.idLeng = 2;
    ret = SetRecvFilter(portName.toUtf8().data(), &messageFilter);
    if (ret)
        return -1;
    return 0;
}

int spxl_set_recv_mode(const xl_device_t *, xl_uint8_t )
{
    return 0;
}

int spxl_clear_recv_filter(const xl_device_t *device, NetId *chl)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(chl->m_protocol, chl->m_instance);
    int ret = ClearRecvFilter(portName.toUtf8().data());
    if (ret)
        return -1;
    return 0;
}

int spxl_get_recv_num(const xl_device_t *device, xl_uint32_t *count)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    C_HANDLE handle = pAdaptor->getRecvHandle();
    int ret = GetMsgNumInRecvQueueByHandle(handle, count);
    if (ret)
        return -1;
    return 0;
}

int spxl_clear_channel_message(const xl_device_t *device, NetId *chl)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(chl->m_protocol, chl->m_instance);
    int ret = ClearRecvQueue(portName.toUtf8().data());
    if (ret)
        return -1;
    return 0;
}

int spxl_recv_by_chn(const xl_device_t *device, NetId *id, xl_msg_t *msgs, xl_uint32_t *count, xl_uint32_t timeout)
{
    static PRxMsgVec rxMessageList;
    rxMessageList.clear();
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    auto protocol = id->m_protocol;
    auto portNum = id->m_instance;
    QString portName = pAdaptor->getPortName(protocol, portNum);
    int ret = ReadPortMsgBlocked(portName.toUtf8().data(), rxMessageList, count, timeout);
    if (ret && ret != -9 && ret != -5)
        return -1;
    switch (protocol) {
    case SPXL_PROTOCOL_CAN:
    {
        int index = 0;
        for (int i = 0; i < *count; i++)
        {
            const auto &sourceMessage = rxMessageList[i];
            if ((sourceMessage->option.CanOption.option & (0x1 << 7)))
                continue;
            auto &rxMessage = *((xl_msg_can_t*)&msgs[index++]);
            rxMessage.tx = (sourceMessage->isTx & (0x1 << 6))? 1: 0;
            rxMessage.bus = pAdaptor->getNetInstance(SPXL_PROTOCOL_CAN, sourceMessage->chnName);
            rxMessage.data = sourceMessage->data.normalLenData;
            rxMessage.arbid = sourceMessage->m_Id.canId;

            rxMessage.flags.B.is_can_fd = (sourceMessage->option.CanOption.option & (0x1 << 7)) ?1: 0;
            rxMessage.length = sourceMessage->dataLeng;
            rxMessage.timestamp = sourceMessage->m_timestamp.alltime;
            rxMessage.netInstance = pAdaptor->getNetInstance(SPXL_PROTOCOL_CAN, sourceMessage->chnName);
            rxMessage.netProtocol = SPXL_PROTOCOL_CAN;
            rxMessage.flags.B.complete_code = 0x10;
        }
    }
    break;
    case SPXL_PROTOCOL_CANFD:
    {
        int index = 0;
        for (int i = 0; i < *count; i++)
        {
            const auto &sourceMessage = rxMessageList[i];
            if (!(sourceMessage->option.CanOption.option & (0x1 << 7)))
                continue;
            auto &rxMessage = *((xl_msg_can_t*)&msgs[index++]);
            rxMessage.tx = (sourceMessage->isTx & (0x1 << 6))? 1: 0;
            rxMessage.bus = pAdaptor->getNetInstance(SPXL_PROTOCOL_CAN, sourceMessage->chnName);
            rxMessage.data = sourceMessage->data.normalLenData;
            rxMessage.arbid = sourceMessage->m_Id.canId;

            rxMessage.flags.B.is_can_fd = (sourceMessage->option.CanOption.option & (0x1 << 7)) ?1: 0;
            rxMessage.length = sourceMessage->dataLeng;
            rxMessage.timestamp = sourceMessage->m_timestamp.alltime;
            rxMessage.netInstance = pAdaptor->getNetInstance(SPXL_PROTOCOL_CAN, sourceMessage->chnName);
            rxMessage.netProtocol = SPXL_PROTOCOL_CANFD;
            rxMessage.flags.B.complete_code = 0x10;
        }
    }
    break;
    case SPXL_PROTOCOL_LIN:
    {
        for (int i = 0; i < *count; i++)
        {
            const auto &sourceMessage = rxMessageList[i];
            auto &rxMessage = *((xl_msg_lin_t*)&msgs[i]);
            rxMessage.id = sourceMessage->m_Id.linId.linId;
            rxMessage.tx = (sourceMessage->isTx & (0x1 << 6))? 1: 0;
            rxMessage.bus = pAdaptor->getNetInstance(SPXL_PROTOCOL_LIN, sourceMessage->chnName);
            rxMessage.data = sourceMessage->data.normalLenData;
            rxMessage.length = sourceMessage->dataLeng;
            rxMessage.timestamp = sourceMessage->m_timestamp.alltime;
            rxMessage.netInstance = pAdaptor->getNetInstance(SPXL_PROTOCOL_LIN, sourceMessage->chnName);
            rxMessage.netProtocol = SPXL_PROTOCOL_LIN;
            rxMessage.flags.B.complete_code = 0x10;
        }
    }
    break;
    case SPXL_PROTOCOL_FR:
    {
        for (int i = 0; i < *count; i++)
        {
            const auto &sourceMessage = rxMessageList[i];
            auto &rxMessage = *((xl_msg_fr_t*)&msgs[i]);
            rxMessage.tx = (sourceMessage->isTx & (0x1 << 6))? 1: 0;
            rxMessage.bus = pAdaptor->getNetInstance(SPXL_PROTOCOL_FR, sourceMessage->chnName);
            rxMessage.data = sourceMessage->data.normalLenData;
            rxMessage.name = sourceMessage->frameName;
            if (sourceMessage->option.FrOption.frOption & 0x1)
            {
                rxMessage.flags.B.is_frflag_startup = 1;
            }
            if (sourceMessage->option.FrOption.frOption & (0x1 << 1))
            {
                rxMessage.flags.B.is_frflag_sync = 1;
            }
            if (sourceMessage->option.FrOption.frOption & (0x1 << 2))
            {
                rxMessage.flags.B.is_frflag_nf = 1;
            }
            if (sourceMessage->option.FrOption.frOption & (0x1 << 3))
            {
                rxMessage.flags.B.is_frflag_pp = 1;
            }
            rxMessage.index = 0;
            rxMessage.length = sourceMessage->dataLeng;
            rxMessage.offset = sourceMessage->m_Id.flexrayId.offset;
            rxMessage.slotId = sourceMessage->m_Id.flexrayId.slotId;
            rxMessage.repetition = sourceMessage->m_Id.flexrayId.repetition;
            if (sourceMessage->option.FrOption.frOption & (0x1 << 6))
            {
                rxMessage.channel |= 0x1;
            }
            if (sourceMessage->option.FrOption.frOption & (0x1 << 7))
            {
                rxMessage.channel |= (0x1 << 1);
            }
            rxMessage.timestamp = sourceMessage->m_timestamp.alltime;
            rxMessage.cycleCount = sourceMessage->option.FrOption.cycleCount;
            rxMessage.nameLength = string(rxMessage.name).size();
            rxMessage.netInstance = pAdaptor->getNetInstance(SPXL_PROTOCOL_FR, sourceMessage->chnName);
            rxMessage.netProtocol = SPXL_PROTOCOL_FR;
            rxMessage.flags.B.complete_code = 0x10;
        }
    }
    break;
    }
    return 0;
}

int spxl_get_channel_message_count(const xl_device_t *device, NetId *chl, xl_uint32_t *count)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(chl->m_protocol, chl->m_instance);
    int ret = GetMsgNumInRecvQueue(portName.toUtf8().data(), count);
    if (ret)
        return -1;
    return 0;
}

void spxl_enable_rx_polling(const xl_device_t *)
{
    return;
}

void spxl_disable_rx_polling(const xl_device_t *)
{
    return;
}

int spxl_flush_rx_polling(const xl_device_t *)
{
    return 0;
}

int spxl_set_fr_filter_to_rx_polling(const xl_device_t *, const bool , const char *)
{
    return 0;
}

int spxl_set_input_mode(const xl_device_t *, xl_uint8_t )
{
    return 0;
}

int spxl_set_recv_msgs(const xl_device_t *, xl_msg_t *)
{
    return 0;
}

int spxl_set_recv_signals(const xl_device_t *, xl_signal_t *)
{
    return 0;
}

int spxl_set_notification(const xl_device_t *, HANDLE )
{
    return 0;
}

int spxl_get_version(const xl_device_t *device, char *response, xl_uint32_t resplen)
{
    int ret = GetDevFirmware(device->serial, response, resplen);
    if (ret)
        return -1;
    return 0;
}

int spxl_get_periodic_messages(const xl_device_t *device, xl_pmsg_t *pmsgs, int *count)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    int index = 0;
    auto canPortList = pAdaptor->getCanPortList();
    for (const auto &canPortPair: canPortList)
    {
        auto canPort = canPortPair.first;
        auto index = canPortPair.second;
        for (int i = 0; i < 16; i++)
        {
            if (index >= *count)
                return 0;
            RxDataMessage rxdataMessage;
            c_uint8_t enable = 0;
            c_uint16_t cycle = 0, delay = 0;
            int ret = GetCycleMsgInHw(canPort.toUtf8().data(), i, &enable, &cycle, &delay, &rxdataMessage);
            if (ret)
            {
                *count = index;
                return -1;
            }
            auto &objRxMessage = pmsgs[index++];
            objRxMessage.id = rxdataMessage.m_Id.canId;
            memcpy(objRxMessage.data, rxdataMessage.data.normalLenData, rxdataMessage.dataLeng);
            objRxMessage.isFD = rxdataMessage.option.CanOption.option & (0x1 << 7);
            objRxMessage.delay = delay;
            objRxMessage.index = i;
            objRxMessage.enable = enable;
            objRxMessage.length = rxdataMessage.dataLeng;
            objRxMessage.period = cycle;
            objRxMessage.netInstance = index;
            objRxMessage.netProtocol = pmsgs[i].isFD? SPXL_PROTOCOL_CANFD: SPXL_PROTOCOL_CAN;
        }
    }
    auto linPortList = pAdaptor->getLinPortList();
    for (const auto &linPortPair: linPortList)
    {
        auto linPort = linPortPair.first;
        auto index = linPortPair.second;
        for (int i = 0; i < 16; i++)
        {
            if (index >= *count)
                return 0;
            RxDataMessage rxdataMessage;
            c_uint8_t enable = 0;
            c_uint16_t cycle = 0, delay = 0;
            int ret = GetCycleMsgInHw(linPort.toUtf8().data(), i, &enable, &cycle, &delay, &rxdataMessage);
            if (ret)
            {
                *count = index;
                return -1;
            }
            auto &objRxMessage = pmsgs[index++];
            objRxMessage.id = rxdataMessage.m_Id.linId.linId;
            memcpy(objRxMessage.data, rxdataMessage.data.normalLenData, rxdataMessage.dataLeng);
            objRxMessage.delay = delay;
            objRxMessage.index = i;
            objRxMessage.enable = enable;
            objRxMessage.length = rxdataMessage.dataLeng;
            objRxMessage.period = cycle;
            objRxMessage.netInstance = pAdaptor->getNetInstance(SPXL_PROTOCOL_LIN, rxdataMessage.chnName);
            objRxMessage.netProtocol = SPXL_PROTOCOL_LIN;
        }
    }

    *count = index;
    return 0;
}

int spxl_set_periodic_message(const xl_device_t *device, const xl_pmsg_t *pmsgs)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    static TxDataMessage txDataMessage;
    auto protocol = pmsgs->netProtocol;
    switch (protocol) {
    case SPXL_PROTOCOL_CAN:
    {
        txDataMessage.option.CanOption.option = 0;
        txDataMessage.m_Id.canId = pmsgs->id;
        txDataMessage.data = (c_uint8_t*)pmsgs->data;
        txDataMessage.dataLen = pmsgs->length;
        QString portName = pAdaptor->getPortName(pmsgs->netProtocol, pmsgs->netInstance);
        int ret = SetCycleMsgInHw(portName.toUtf8().data(), pmsgs->index, pmsgs->period, pmsgs->delay, &txDataMessage);
        if (ret)
            return -1;
        ret = EnableCycleMsgInHw(portName.toUtf8().data(), pmsgs->index, pmsgs->enable);
        if (ret)
            return -1;
        break;
    }
    case SPXL_PROTOCOL_CANFD:
    {
        txDataMessage.option.CanOption.option |= (0x1 << 6);
        txDataMessage.option.CanOption.option |= (0x1 << 7);
        txDataMessage.m_Id.canId = pmsgs->id;
        txDataMessage.data = (c_uint8_t*)pmsgs->data;
        txDataMessage.dataLen = pmsgs->length;
        QString portName = pAdaptor->getPortName(pmsgs->netProtocol, pmsgs->netInstance);
        int ret = SetCycleMsgInHw(portName.toUtf8().data(), pmsgs->index, pmsgs->period, pmsgs->delay, &txDataMessage);
        if (ret)
            return -1;
        ret = EnableCycleMsgInHw(portName.toUtf8().data(), pmsgs->index, pmsgs->enable);
        if (ret)
            return -1;
        break;
    }
    case SPXL_PROTOCOL_LIN:
    {
        txDataMessage.m_Id.linId.linId = pmsgs->id;
        txDataMessage.data = (c_uint8_t*)pmsgs->data;
        txDataMessage.option.LinOption.needAddChecksum = true;
        txDataMessage.dataLen = pmsgs->length;
        QString portName = pAdaptor->getPortName(pmsgs->netProtocol, pmsgs->netInstance);
        int ret = SetCycleMsgInHw(portName.toUtf8().data(), pmsgs->index, pmsgs->period, pmsgs->delay, &txDataMessage);
        if (ret)
            return -1;
        ret = EnableCycleMsgInHw(portName.toUtf8().data(), pmsgs->index, pmsgs->enable);
        if (ret)
            return -1;
        break;
    }
    default:
        break;
    }
    return 0;
}

int spxl_enable_periodic_message(const xl_device_t *device, int index, xl_uint8_t enable)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    auto canPortList = pAdaptor->getCanPortList();
    for (const auto &canPortPair: canPortList)
    {
        auto canPort = canPortPair.first;
        int ret = EnableCycleMsgInHw(canPort.toUtf8().data(), index, enable);
        if (ret)
            return -1;
    }
    auto linPortList = pAdaptor->getLinPortList();
    for (const auto &linPortPair: linPortList)
    {
        auto linPort = linPortPair.first;
        int ret = EnableCycleMsgInHw(linPort.toUtf8().data(), index, enable);
        if (ret)
            return -1;
    }
    return 0;
}

int spxl_delete_periodic_message(const xl_device_t *device, int index)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    auto canPortList = pAdaptor->getCanPortList();
    for (const auto &canPortPair: canPortList)
    {
        auto canPort = canPortPair.first;
        int ret = DelCycleMsgInHw(canPort.toUtf8().data(), index);
        if (ret)
            return -1;
    }
    auto linPortList = pAdaptor->getLinPortList();
    for (const auto &linPortPair: linPortList)
    {
        auto linPort = linPortPair.first;
        int ret = DelCycleMsgInHw(linPort.toUtf8().data(), index);
        if (ret)
            return -1;
    }
    return 0;
}

int spxl_delete_periodic_message_all(const xl_device_t *device)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    auto canPortList = pAdaptor->getCanPortList();
    for (const auto &canPortPair: canPortList)
    {
        auto canPort = canPortPair.first;
        for (int i = 0; i < 16; i++)
        {
            int ret = DelCycleMsgInHw(canPort.toUtf8().data(), i);
            if (ret)
                return -1;
        }
    }
    auto linPortList = pAdaptor->getLinPortList();
    for (const auto &linPortPair: linPortList)
    {
        auto linPort = linPortPair.first;
        for (int i = 0; i < 16; i++)
        {
            int ret = DelCycleMsgInHw(linPort.toUtf8().data(), i);
            if (ret)
                return -1;
        }
    }
    return 0;
}

int spxl_set_can_transceiver(const xl_device_t *device, int instance, xl_uint8_t txvr, xl_uint8_t mode)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(SPXL_PROTOCOL_CANFD, instance);
    int ret = SetCanWorkMode(portName.toUtf8().data(), mode);
    if (ret)
        return -1;
    ret = SetCanTxQueueType(portName.toUtf8().data(), txvr);
    if (ret)
        return -1;
    return 0;
}

int spxl_send_command(const xl_device_t *device, const char *cmd, int cmdlen)
{
    int ret = SendRawDataToDev(device->serial, (c_uint8_t*)cmd, cmdlen);
    if (ret)
        return -1;
    return 0;
}

int spxl_send_command_ex(const xl_device_t *device, const char *cmd, xl_uint32_t cmdlen, xl_uint8_t *response, xl_uint32_t *resplen)
{
    return SendCommandWaitResponse(device->serial, (const c_uint8_t*)cmd, cmdlen,response,resplen,1000);
}

int spxl_isotp_enable(const xl_device_t *device, uint8_t instance)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(SPXL_PROTOCOL_CANFD, instance);
    int ret = EnableDoCanByChn(portName.toUtf8().data(), true);
    if (ret)
        return -1;
    return 0;
}

int spxl_isotp_canfd_enable(const xl_device_t *device, uint8_t instance, uint8_t enable, uint8_t dlc)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(SPXL_PROTOCOL_CANFD, instance);
    int ret = EnableDoCanCanfd(portName.toUtf8().data(), enable, dlc);
    if (ret)
        return -1;
    return 0;
}

int spxl_isotp_configure(const xl_device_t *device, xl_uint8_t bus, xl_uint32_t txid, xl_uint32_t rxid, xl_uint32_t, xl_uint32_t)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(SPXL_PROTOCOL_CANFD, bus);
    int ret = SetDoCanIds(portName.toUtf8().data(), txid, rxid);
    if (ret)
        return -1;
    return 0;
}

int spxl_isotp_configure_ex(const xl_device_t *device, xl_uint8_t instance, xl_uint32_t txid, xl_uint8_t txxx, xl_uint8_t txyy, xl_uint32_t rxid, xl_uint8_t rxxx, xl_uint32_t rxidmask, xl_uint8_t rxxd, xl_uint8_t rxxdmask, xl_uint32_t txfcid, xl_uint8_t fcxx, xl_uint8_t fcyy, xl_uint8_t fczz, xl_uint8_t fcxd, xl_uint32_t rxfcid)
{
    return spxl_isotp_configure(device, instance, txid, rxid, 0, 0);
}

int spxl_isotp_set_padding(const xl_device_t *device, xl_uint8_t bus, xl_uint8_t subcmd, xl_uint8_t tx_frame_padding_value, xl_uint8_t tx_fc_padding_value)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    int ret = 0;
    QString portName = pAdaptor->getPortName(SPXL_PROTOCOL_CANFD, bus);
    if (subcmd == 1)
    {
        ret = SetDoCanFlowControlPadding(portName.toUtf8().data(), tx_fc_padding_value, false);
        if (ret)
            return -1;
        ret = SetDoCanReqPadding(portName.toUtf8().data(), tx_frame_padding_value, true);
        if (ret)
            return -1;
    }
    else if (subcmd == 2)
    {
        ret = SetDoCanFlowControlPadding(portName.toUtf8().data(), tx_fc_padding_value, true);
        if (ret)
            return -1;
        ret = SetDoCanReqPadding(portName.toUtf8().data(), tx_frame_padding_value, false);
        if (ret)
            return -1;
    }
    else if (subcmd == 3)
    {
        ret = SetDoCanFlowControlPadding(portName.toUtf8().data(), tx_fc_padding_value, true);
        if (ret)
            return -1;
        ret = SetDoCanReqPadding(portName.toUtf8().data(), tx_frame_padding_value, true);
        if (ret)
            return -1;
    }
    else if (subcmd == 4)
    {
        ret = SetDoCanFlowControlPadding(portName.toUtf8().data(), tx_fc_padding_value, false);
        if (ret)
            return -1;
        ret = SetDoCanReqPadding(portName.toUtf8().data(), tx_frame_padding_value, false);
        if (ret)
            return -1;
    }
    return 0;
}

int spxl_isotp_request(const xl_device_t *device, xl_uint8_t instance, xl_uint8_t *request, xl_uint32_t reqlen, xl_uint8_t *response, xl_uint32_t *resplen, xl_uint32_t timeout)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(SPXL_PROTOCOL_CANFD, instance);
    c_uint8_t option = 0x1, nrc78 = 0;
    c_uint16_t realResponseLen = *resplen;
    int ret = SendDoCanDataWaitResp(portName.toUtf8().data(), request, reqlen, option, 3000, true, timeout, 100000, &nrc78, response, &realResponseLen);
    if (ret)
        return -1;
    *resplen = realResponseLen;
    return 0;
}

int spxl_enable_protocol(const xl_device_t *, xl_uint8_t , xl_uint8_t )
{
    return 0;
}

int spxl_disable_protocol(const xl_device_t *, xl_uint8_t , xl_uint8_t )
{
    return 0;
}

int spxl_set_mp_msg_to_port_configio(const xl_device_t *, xl_uint8_t , xl_mpmsg_iocfg_t *)
{
    return 0;
}

int spxl_set_mp_msg_to_port_configsig(const xl_device_t *, xl_uint8_t , xl_mpmsg_sigcfg_t *)
{
    return 0;
}

int spxl_set_mp_msg_to_port_configmsg(const xl_device_t *, xl_uint8_t , xl_uint8_t , xl_uint8_t , xl_uint32_t )
{
    return 0;
}

int spxl_set_mp_port_to_msg_configio(const xl_device_t *, xl_uint8_t , uint8_t , xl_mpmsg_iocfg_t *)
{
    return 0;
}

int spxl_set_mp_port_to_msg_configsig(const xl_device_t *, xl_uint8_t , xl_mpmsg_sigcfg_t *)
{
    return 0;
}

int spxl_set_mp_port_to_msg_configmsg(const xl_device_t *, xl_uint8_t , xl_mpmsg_msgcfg *)
{
    return 0;
}

int spxl_set_mp_port_to_msg_configmatch(const xl_device_t *device, xl_uint8_t index, xl_uint8_t sigIndex, xl_uint8_t msgIndex, xl_uint8_t factor[], xl_uint8_t offset[])
{
    return 0;
}

int spxl_del_mp_msg_to_port_configio(const xl_device_t *device, xl_uint8_t index)
{
    return 0;
}

int spxl_del_mp_msg_to_port_configsig(const xl_device_t *device, xl_uint8_t index)
{
    return 0;
}

int spxl_del_mp_msg_to_port_configmsg(const xl_device_t *device, xl_uint8_t index)
{
    return 0;
}

int spxl_del_mp_port_to_msg_configio(const xl_device_t *device, xl_uint8_t index)
{
    return 0;
}

int spxl_del_mp_port_to_msg_configsig(const xl_device_t *device, xl_uint8_t index)
{
    return 0;
}

int spxl_del_mp_port_to_msg_configmsg(const xl_device_t *device, xl_uint8_t index)
{
    return 0;
}

int spxl_del_mp_port_to_msg_configmatch(const xl_device_t *device, xl_uint8_t index)
{
    return 0;
}

int spxl_open_blf_log_file(const char *file_path, HANDLE &file)
{
    int ret = CreatBlfLog(file_path, &file);
    if (ret)
        return -1;
    return 0;
}

int spxl_save_one_lin_frame(HANDLE file, xl_msg_t *msg)
{
    RxDataMessage rxdataMessage;
    xl_msg_lin_t *linMsg = reinterpret_cast<xl_msg_lin_t*>(msg);
    memcpy(rxdataMessage.data.normalLenData, msg->data, msg->length);
    rxdataMessage.isTx = linMsg->tx;
    rxdataMessage.m_Id.linId.linId = linMsg->id;
    rxdataMessage.option.LinOption.needAddChecksum = true;
    rxdataMessage.dataLeng = linMsg->length;
    rxdataMessage.protocol = PROTOCOL_T::BusLIN;
    rxdataMessage.m_timestamp.alltime = linMsg->timestamp;
    return WriteBlfLog(file, &rxdataMessage, linMsg->netInstance);
}

int spxl_save_one_fr_frame(HANDLE file, xl_msg_t *msg)
{
    auto frmsg=reinterpret_cast<xl_msg_fr_t*>(msg);
    MessageID id;
    id.flexrayId.slotId=frmsg->slotId;
    id.flexrayId.offset=frmsg->offset;
    id.flexrayId.repetition=frmsg->repetition;
    OPTION op;
    op.FrOption.frOption=frmsg->channel<<6;
    return WriteBlfLogEx(file,id.msgid,frmsg->data,frmsg->length,frmsg->timestamp,frmsg->tx,op.FrOption.frOption,BusFLEXRAY,0);
}

int spxl_close_blf_log_file(HANDLE file)
{
    int ret = CloseBlfLog(file);
    if (ret)
        return -1;
    return 0;
}

int spxl_enable_flexray(const xl_device_t *)
{
    return 0;
}

int spxl_disable_flexray(const xl_device_t *)
{
    return 0;
}

int spxl_send_fr_msg_command(const xl_device_t *device, xl_msg_fr_t *fr_msg)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(SPXL_PROTOCOL_FR, fr_msg->netInstance);
    c_uint8_t option = 0;
    if (fr_msg->flags.B.is_frflag_startup)
        option |= (0x1);
    if (fr_msg->flags.B.is_frflag_sync)
        option |= (0x1 << 1);
    if (fr_msg->flags.B.is_frflag_nf)
        option |= (0x1 << 2);
    if (fr_msg->flags.B.is_frflag_pp)
        option |= (0x1 << 3);
    if(fr_msg->channel&0x1) //channel B
    {
        option|=(0x1<<6);
    }
    if(fr_msg->channel&0x2) //channel A
    {
        option|=(0x1<<7);
    }
    int ret=0;
    if(fr_msg->txMode)
    {
        ret = SetFrTimeTriggerMsg(portName.toUtf8().data(), option, fr_msg->slotId, fr_msg->offset, fr_msg->repetition, fr_msg->data, fr_msg->length);
    }
        else
    {
        ret = SendFrMsg(portName.toUtf8().data(), option, fr_msg->slotId, fr_msg->offset, fr_msg->repetition, fr_msg->data, fr_msg->length);
    }
    if (ret)
        return -1;
    return 0;
}

int spxl_send_fr_msg_command_ext(const xl_device_t *device, xl_msg_fr_t *fr_msg, const FrCycleCountCtrl *cycleCountCtrl)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(fr_msg->netProtocol, fr_msg->netInstance);
    c_uint8_t option = 0;
    if (fr_msg->flags.B.is_frflag_startup)
        option |= (0x1);
    if (fr_msg->flags.B.is_frflag_sync)
        option |= (0x1 << 1);
    if (fr_msg->flags.B.is_frflag_nf)
        option |= (0x1 << 2);
    if (fr_msg->flags.B.is_frflag_pp)
        option |= (0x1 << 3);
    if(fr_msg->channel&0x1) //channel B
    {
        option|=(0x1<<6);
    }
    if(fr_msg->channel&0x2) //channel A
    {
        option|=(0x1<<7);
    }
    return SetFrTimeTriggerMsgUsrRollingCounter(portName.toUtf8().data(), option, fr_msg->slotId, fr_msg->offset, fr_msg->repetition, fr_msg->data, fr_msg->length,reinterpret_cast<const DeBusDevice::FrUserDefinedRollCounter*>(cycleCountCtrl));

}

int spxl_send_fr_msg_command_ex(const xl_device_t *device, xl_msg_fr_t *fr_msg, xl_uint8_t *data, xl_uint16_t dataLen)
{
    fr_msg->data = data;
    fr_msg->length = dataLen;
    return spxl_send_fr_msg_command(device, fr_msg);
}

int spxl_send_fr_msg_double_array(const xl_device_t *device, xl_msg_fr_t *fr_msg, xl_uint8_t *data, xl_uint8_t colunm, xl_uint8_t row)
{
    return -1;
}

int spxl_send_del_fr_msg_command(const xl_device_t *device, xl_msg_fr_t *fr_msg)
{
    Spxadaptor * pAdaptor = AdaptorMap.value(QString(device->serial),nullptr);
    if (!pAdaptor)
        return -1;
    QString portName = pAdaptor->getPortName(SPXL_PROTOCOL_FR, fr_msg->netInstance);
    int ret = DelFrTimeTriggerMsg(portName.toUtf8().data(), fr_msg->slotId, fr_msg->offset, fr_msg->repetition);
    if (ret)
        return -1;
    return 0;
}

int spxl_launch_iEngine(const char *iEnginePath)
{
    int ret = DebusLibInitExt(iEnginePath, true);
    if (ret)
        return -1;
    return 0;
}

int spxl_save_all_configurations(const xl_device *device)
{
    int ret = SaveUserConfig(device->serial);

    if (ret)
        return -1;
    return 0;
}

int spxl_restore_to_default(const xl_device *device)
{
    int ret = RestoreToDefault(device->serial);

    if (ret)
        return -1;
    return 0;
}

int spxl_save_one_can_frame(BLFHANDLE file, xl_msg_t *msg)
{
    RxDataMessage rxdataMessage;
    xl_msg_can_t *canmsg = reinterpret_cast<xl_msg_can_t*>(msg);
    if (!canmsg)
        return -1;
    if (canmsg->netProtocol != SPXL_PROTOCOL_CAN && canmsg->netProtocol != SPXL_PROTOCOL_CANFD)
        return -1;
    memcpy(rxdataMessage.data.normalLenData, msg->data, msg->length);
    rxdataMessage.isTx = canmsg->tx;
    rxdataMessage.m_Id.canId = canmsg->arbid;
    rxdataMessage.option.CanOption.option = 0;
    if (canmsg->netProtocol == SPXL_PROTOCOL_CANFD)
    {
        rxdataMessage.option.CanOption.option |= (0x1 << 7);
        rxdataMessage.option.CanOption.option |= (0x1 << 6);
    }
//    rxdataMessage.option.CanOption.frameType = canmsg->flags.B.is_can_extended
    rxdataMessage.dataLeng = canmsg->length;
    rxdataMessage.protocol = PROTOCOL_T::BusCAN;
    rxdataMessage.m_timestamp.alltime = canmsg->timestamp;
    return WriteBlfLog(file, &rxdataMessage, canmsg->netInstance);
}

int spxl_open_blf_log_file_ext(const char *file_path, BLFHANDLE *file)
{
    int ret = CreatBlfLog(file_path, file);
    if (ret)
        return -1;
    return 0;
}

int spxl_flush_blf_log_file(HANDLE file)
{
    int ret = FlushBlfLog(file);
    if (ret)
        return -1;
    return 0;
}
