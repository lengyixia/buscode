#include "spxlib.h"
#include "Debus_Common.h"
#include "Debus_DeviceSetting.h"
#include "Debus_CAN.h"
#include "Debus_LIN.h"
#include "Debus_FLEXRAY.h"
#include "Debus_Common_CPP.h"
#include <QString>
#include <QStringList>
#include <QDebug>
#include "spxlnetwork.h"
#include <thread>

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
    int ret = GetCanBaudrate(device->serial, (c_uint64_t*)baudrate);
    if (ret)
        return -1;
    return 0;
}

int spxl_set_can_baudrate(const xl_device_t *device, int instance, xl_int64_t baudrate)
{
    int ret = SetCanBaudrate(device->serial, baudrate);
    if (ret)
        return -1;
    return 0;
}

int spxl_get_canfd_options(const xl_device_t *device, int instance, xl_uint8_t *enable, xl_uint8_t *brs, xl_int64_t *arbi_rate, xl_int64_t *data_rate)
{
    c_uint8_t fdEnable = 0, brsEnable = 0;
    int ret = GetCanfdOption(device->serial, &fdEnable, &brsEnable);
    if (ret)
        return -1;
    c_uint64_t canBaudrate = 0, dataBaudrate = 0;
    ret = GetCanBaudrate(device->serial, &canBaudrate);
    if (ret)
        return -1;
    ret = GetCanDataBaudrate(device->serial, &dataBaudrate);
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
    int ret = SetCanfdOption(device->serial, enable, brs);
    if (ret)
        return -1;

    ret = SetCanBaudrate(device->serial, arbi_rate);
    if (ret)
        return -1;

    if (enable)
    {
        ret = SetCanDataBaudrate(device->serial, data_rate);
        if (ret)
            return -1;
    }

    return 0;
}

int spxl_get_can_transceiver(const xl_device_t *device, int bus, xl_uint8_t *txvr, xl_uint8_t *mode)
{
    int ret = GetCanWorkMode(device->serial, mode);
    if (ret)
        return -1;
    ret = GetCanTxQueueType(device->serial, txvr);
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
    c_int8_t canChannels[2048];
    int ret = GetCanChns(canChannels, 2048);
    if (ret)
        return -1;

    QStringList canList = QString(canChannels).split(",");
    if (canList.size() > *count)
        return -1;
    int i = 0;
    for (const auto &canChannel: canList)
    {
        QByteArray byteArray = canChannel.toUtf8();
        memcpy(devices[i++].serial, byteArray.data(), byteArray.size());
        devices[i].device = nullptr;
    }
    *count = canList.size();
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
    int ret = OpenChn(device->serial, 4096);
    if (ret)
        return -1;
    ret = EnableRecvByChn(device->serial, true);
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
    int ret = CloseChn(device->serial);
    if (ret)
        return -1;
    return 0;
}

int spxl_transmit(const xl_device_t *device, const xl_msg_t *msg)
{
    switch (msg->netProtocol) {
    case SPXL_PROTOCOL_CAN:
    {
        const xl_msg_can *xmlMsgCan = reinterpret_cast<const xl_msg_can*>(msg);
        c_uint8_t option = 0;
        return SendCanDataMsg(device->serial, xmlMsgCan->arbid, xmlMsgCan->data, xmlMsgCan->length, option);
        break;
    }
    case SPXL_PROTOCOL_CANFD:
    {
        const xl_msg_can *xmlMsgCan = reinterpret_cast<const xl_msg_can*>(msg);
        c_uint8_t option = 0;
        option |= (0x1 << 7);
        option |= (0x1 << 6);
        return SendCanDataMsg(device->serial, xmlMsgCan->arbid, xmlMsgCan->data, xmlMsgCan->length, option);
        break;
    }
    case SPXL_PROTOCOL_LIN:
    {
        const xl_msg_lin *xlMsgLin = reinterpret_cast<const xl_msg_lin*>(msg);
        return LinMasterSendHeadWithData(device->serial, xlMsgLin->id, xlMsgLin->data, xlMsgLin->length, true);
        break;
    }
    case SPXL_PROTOCOL_FR:
    {
        const xl_msg_fr_t *xlMsgfr = reinterpret_cast<const xl_msg_fr_t*>(msg);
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
            ret = SetFrTimeTriggerMsg(device->serial, option, xlMsgfr->slotId, xlMsgfr->offset, xlMsgfr->repetition, xlMsgfr->data, xlMsgfr->length);
            if (ret)
                return -2;
            ret = EnableFrTimeTriggerMsg(device->serial, xlMsgfr->slotId, xlMsgfr->offset, xlMsgfr->repetition, true);
        }
        else
        {
            ret = SendFrMsg(device->serial, option, xlMsgfr->slotId, xlMsgfr->offset, xlMsgfr->repetition, xlMsgfr->data, xlMsgfr->length);
        }
        if (ret)
            return -3;
        break;
    }
    default:
        return -4;
    }
    return 5;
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
    int ret = ReadPortMsg(device->serial, rxMessageList, count, timeout);
    if (ret && (ret != -9))
        return -1;
    for (int i = 0; i < *count; i++)
    {
        const auto &sourceRxMessage = rxMessageList[i];
        auto protocol = sourceRxMessage->protocol;
        switch (protocol) {
        case PROTOCOL_T::BusCAN:
        {
            auto &rxMessage = *((xl_msg_can_t*)&msgs[i]);
            rxMessage.flags.ST[0] = 0x8;
            rxMessage.tx = sourceRxMessage->isTx & (0x1 << 6)? 1: 0;
            rxMessage.arbid = sourceRxMessage->m_Id.canId;
            rxMessage.flags.B.is_can_fd = sourceRxMessage->option.CanOption.option & (0x1 << 7) ?1:0;
            rxMessage.netProtocol = rxMessage.flags.B.is_can_fd? SPXL_PROTOCOL_CANFD: SPXL_PROTOCOL_CAN;
            rxMessage.timestamp = sourceRxMessage->m_timestamp.alltime;
            rxMessage.data = sourceRxMessage->data.normalLenData;
            rxMessage.length = sourceRxMessage->dataLeng;
            break;
        }
        case PROTOCOL_T::BusLIN:
        {
            auto &rxMessage = *((xl_msg_lin_t*)&msgs[i]);
            rxMessage.flags.ST[0] = 0x8;
            rxMessage.id = sourceRxMessage->m_Id.linId.linId;
            rxMessage.tx = sourceRxMessage->isTx & (0x1 << 6)? 1: 0;
            rxMessage.data = sourceRxMessage->data.normalLenData;
            rxMessage.length = sourceRxMessage->dataLeng - 1;
            rxMessage.timestamp = sourceRxMessage->m_timestamp.alltime;
            rxMessage.netProtocol = SPXL_PROTOCOL_LIN;
            break;
        }
        case PROTOCOL_T::BusFLEXRAY:
        {
            auto &rxMessage = *((xl_msg_fr_t*)&msgs[i]);
            rxMessage.flags.ST[0] = 0x8;
            rxMessage.tx = sourceRxMessage->isTx & (0x1 << 6)? 1: 0;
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
            rxMessage.netProtocol = SPXL_PROTOCOL_FR;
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
    int ret = SetRecvFilter(device->serial, &messageFilter);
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
    tagMessageFilter messageFilter;
    int ret = GetRecvFilter(device->serial, &messageFilter);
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
    ret = SetRecvFilter(device->serial, &messageFilter);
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
    int ret = ClearRecvFilter(device->serial);
    if (ret)
        return -1;
    return 0;
}

int spxl_get_recv_num(const xl_device_t *device, xl_uint32_t *count)
{
    int ret = GetMsgNumInRecvQueue(device->serial, count);
    if (ret)
        return -1;
    return 0;
}

int spxl_clear_channel_message(const xl_device_t *device, NetId *chl)
{
    int ret = ClearRecvQueue(device->serial);
    if (ret)
        return -1;
    return 0;
}

int spxl_recv_by_chn(const xl_device_t *device, NetId *id, xl_msg_t *msgs, xl_uint32_t *count, xl_uint32_t timeout)
{
    return spxl_receive(device, msgs, count, timeout);
}

int spxl_get_channel_message_count(const xl_device_t *device, NetId *chl, xl_uint32_t *count)
{
    return spxl_get_recv_num(device, count);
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
    c_int8_t deviceNames[255];
    int ret = GetDeviceNameByChn(device->serial, deviceNames, 255);
    if (ret)
        return -1;
    ret = GetDevFirmware(deviceNames, response, resplen);
    if (ret)
        return -1;
    return 0;
}

int spxl_get_periodic_messages(const xl_device_t *device, xl_pmsg_t *pmsgs, int *count, xl_uint8_t protocol, xl_uint8_t instance)
{
    int index = 0;
    for (int i = 0; i < 16; i++)
    {
        RxDataMessage rxdataMessage;
        c_uint8_t enable = 0;
        c_uint16_t cycle = 0, delay = 0;
        int ret = GetCycleMsgInHw(device->serial, i, &enable, &cycle, &delay, &rxdataMessage);
        if (ret)
        {
            *count = index;
            return -1;
        }
        auto &objRxMessage = pmsgs[index++];
        switch (rxdataMessage.protocol) {
        case BUSPROTOCOL::BusCAN:
        {

            objRxMessage.id = rxdataMessage.m_Id.canId;
            memcpy(objRxMessage.data, rxdataMessage.data.normalLenData, rxdataMessage.dataLeng);
            objRxMessage.isFD = rxdataMessage.option.CanOption.option & (0x1 << 7);
            objRxMessage.delay = delay;
            objRxMessage.index = i;
            objRxMessage.enable = enable;
            objRxMessage.length = rxdataMessage.dataLeng;
            objRxMessage.period = cycle;
            objRxMessage.netProtocol = pmsgs[i].isFD? SPXL_PROTOCOL_CANFD: SPXL_PROTOCOL_CAN;
            break;
        }
        case BUSPROTOCOL::BusLIN:
        {
            objRxMessage.id = rxdataMessage.m_Id.linId.linId;
            memcpy(objRxMessage.data, rxdataMessage.data.normalLenData, rxdataMessage.dataLeng);
            objRxMessage.delay = delay;
            objRxMessage.index = i;
            objRxMessage.enable = enable;
            objRxMessage.length = rxdataMessage.dataLeng;
            objRxMessage.period = cycle;
            objRxMessage.netProtocol = SPXL_PROTOCOL_LIN;
            break;
        }
        default:
            break;
        }
    }
    *count = 16;
    return 0;
}

int spxl_set_periodic_message(const xl_device_t *device, const xl_pmsg_t *pmsgs)
{
    static TxDataMessage txDataMessage;
    auto protocol = pmsgs->netProtocol;
    switch (protocol) {
    case SPXL_PROTOCOL_CAN:
    {
        txDataMessage.option.CanOption.option = 0;
        txDataMessage.m_Id.canId = pmsgs->id;
        txDataMessage.data = (c_uint8_t*)pmsgs->data;
        txDataMessage.dataLen = pmsgs->length;
        int ret = SetCycleMsgInHw(device->serial, pmsgs->index, pmsgs->period, pmsgs->delay, &txDataMessage);
        if (ret)
            return -1;
        ret = EnableCycleMsgInHw(device->serial, pmsgs->index, pmsgs->enable);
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
        int ret = SetCycleMsgInHw(device->serial, pmsgs->index, pmsgs->period, pmsgs->delay, &txDataMessage);
        if (ret)
            return -1;
        ret = EnableCycleMsgInHw(device->serial, pmsgs->index, pmsgs->enable);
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
        int ret = SetCycleMsgInHw(device->serial, pmsgs->index, pmsgs->period, pmsgs->delay, &txDataMessage);
        if (ret)
            return -1;
        ret = EnableCycleMsgInHw(device->serial, pmsgs->index, pmsgs->enable);
        if (ret)
            return -1;
        break;
    }
    default:
        break;
    }
    return 0;
}

int spxl_enable_periodic_message(const xl_device_t *device, int index, xl_uint8_t enable, xl_uint8_t protocol, xl_uint8_t instance)
{
    int ret = EnableCycleMsgInHw(device->serial, index, enable);
    if (ret)
        return -1;
    return 0;
}

int spxl_delete_periodic_message(const xl_device_t *device, int index, xl_uint8_t protocol, xl_uint8_t instance)
{
    int ret = DelCycleMsgInHw(device->serial, index);
    if (ret)
        return -1;
    return 0;
}

int spxl_delete_periodic_message_all(const xl_device_t *device, xl_uint8_t protocol, xl_uint8_t instance)
{
    for (int i = 0; i < 16; i++)
    {
        int ret = DelCycleMsgInHw(device->serial, i);
        if (ret)
            return -1;
    }
    return 0;
}

int spxl_set_can_transceiver(const xl_device_t *device, int instance, xl_uint8_t txvr, xl_uint8_t mode)
{
    int ret = SetCanWorkMode(device->serial, mode);
    if (ret)
        return -1;
    ret = SetCanTxQueueType(device->serial, txvr);
    if (ret)
        return -1;
    return 0;
}

int spxl_send_command(const xl_device_t *device, const char *cmd, int cmdlen)
{
    c_int8_t deviceNames[255];
    int ret = GetDeviceNameByChn(device->serial, deviceNames, 255);
    if (ret)
        return -1;
    ret = SendRawDataToDev(deviceNames, (c_uint8_t*)cmd, cmdlen);
    if (ret)
        return -1;
    return 0;
}

int spxl_send_command_ex(const xl_device_t *device, const char *cmd, xl_uint32_t cmdlen, xl_uint8_t *response, xl_uint32_t *resplen)
{
    c_int8_t deviceNames[255];
    int ret = GetDeviceNameByChn(device->serial, deviceNames, 255);
    if (ret)
        return -1;
    ret = SendCommandWaitResponse(deviceNames, (const c_uint8_t*)cmd, cmdlen,response,resplen,1000);
    if (ret)
        return -1;
    return 0;
}

int spxl_isotp_enable(const xl_device_t *device, uint8_t instance)
{
    int ret = EnableDoCanByChn(device->serial, true);
    if (ret)
        return -1;
    return 0;
}

int spxl_isotp_canfd_enable(const xl_device_t *device, uint8_t instance, uint8_t enable, uint8_t dlc)
{
    int ret = EnableDoCanCanfd(device->serial, enable, dlc);
    if (ret)
        return -1;
    return 0;
}

int spxl_isotp_configure(const xl_device_t *device, xl_uint8_t bus, xl_uint32_t txid, xl_uint32_t rxid, xl_uint32_t, xl_uint32_t)
{
    int ret = SetDoCanIds(device->serial, txid, rxid);
    if (ret)
        return -1;
    return 0;
}

int spxl_isotp_configure_ex(const xl_device_t *device, xl_uint8_t instance, xl_uint32_t txid, xl_uint8_t txxx, xl_uint8_t txyy, xl_uint32_t rxid, xl_uint8_t rxxx, xl_uint32_t rxidmask, xl_uint8_t rxxd, xl_uint8_t rxxdmask, xl_uint32_t txfcid, xl_uint8_t fcxx, xl_uint8_t fcyy, xl_uint8_t fczz, xl_uint8_t fcxd, xl_uint32_t rxfcid)
{
    return -1;
}

int spxl_isotp_set_padding(const xl_device_t *device, xl_uint8_t bus, xl_uint8_t subcmd, xl_uint8_t tx_frame_padding_value, xl_uint8_t tx_fc_padding_value)
{
    int ret = 0;
    if (subcmd == 1)
    {
        ret = SetDoCanFlowControlPadding(device->serial, tx_fc_padding_value, false);
        if (ret)
            return -1;
        ret = SetDoCanReqPadding(device->serial, tx_frame_padding_value, true);
        if (ret)
            return -1;
    }
    else if (subcmd == 2)
    {
        ret = SetDoCanFlowControlPadding(device->serial, tx_fc_padding_value, true);
        if (ret)
            return -1;
        ret = SetDoCanReqPadding(device->serial, tx_frame_padding_value, false);
        if (ret)
            return -1;
    }
    else if (subcmd == 3)
    {
        ret = SetDoCanFlowControlPadding(device->serial, tx_fc_padding_value, true);
        if (ret)
            return -1;
        ret = SetDoCanReqPadding(device->serial, tx_frame_padding_value, true);
        if (ret)
            return -1;
    }
    else if (subcmd == 4)
    {
        ret = SetDoCanFlowControlPadding(device->serial, tx_fc_padding_value, false);
        if (ret)
            return -1;
        ret = SetDoCanReqPadding(device->serial, tx_frame_padding_value, false);
        if (ret)
            return -1;
    }
    return 0;
}

int spxl_isotp_request(const xl_device_t *device, xl_uint8_t instance, xl_uint8_t *request, xl_uint32_t reqlen, xl_uint8_t *response, xl_uint32_t *resplen, xl_uint32_t timeout)
{
    c_uint8_t option = 0x1, nrc78 = 0;
    c_uint16_t realResponseLen = *resplen;
    int ret = SendDoCanDataWaitResp(device->serial, request, reqlen, option, 3000, true, timeout, 100000, &nrc78, response, &realResponseLen);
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
        ret = SetFrTimeTriggerMsg(device->serial, option, fr_msg->slotId, fr_msg->offset, fr_msg->repetition, fr_msg->data, fr_msg->length);
    }
        else
    {
        ret = SendFrMsg(device->serial, option, fr_msg->slotId, fr_msg->offset, fr_msg->repetition, fr_msg->data, fr_msg->length);
    }
    if (ret)
        return -1;
    return 0;
}

int spxl_send_fr_msg_command_ext(const xl_device_t *device, xl_msg_fr_t *fr_msg, const FrCycleCountCtrl *cycleCountCtrl)
{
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
    return SetFrTimeTriggerMsgUsrRollingCounter(device->serial, option, fr_msg->slotId, fr_msg->offset, fr_msg->repetition, fr_msg->data, fr_msg->length,reinterpret_cast<const DeBusDevice::FrUserDefinedRollCounter*>(cycleCountCtrl));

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
    int ret = DelFrTimeTriggerMsg(device->serial, fr_msg->slotId, fr_msg->offset, fr_msg->repetition);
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
    c_int8_t deviceNames[255];
    int ret = GetDeviceNameByChn(device->serial, deviceNames, 255);
    if (ret)
        return -1;
    ret = SaveUserConfig(deviceNames);

    if (ret)
        return -1;
    return 0;
}

int spxl_restore_to_default(const xl_device *device)
{
    c_int8_t deviceNames[255];
    int ret = GetDeviceNameByChn(device->serial, deviceNames, 255);
    if (ret)
        return -1;
    ret = RestoreToDefault(deviceNames);

    if (ret)
        return -1;
    return 0;
}

int spxl_find_all_lin_devs(xl_device_t *devices, size_t *count)
{
    spxl_init();
    std::this_thread::sleep_for(std::chrono::seconds(1));
    c_int8_t linChannels[2048];
    int ret = GetLinChns(linChannels, 2048);
    if (ret)
        return -1;

    QStringList linList = QString(linChannels).split(",");
    if (linList.size() > *count)
        return -1;
    int i = 0;
    for (const auto &linChannel: linList)
    {
        QByteArray byteArray = linChannel.toUtf8();
        memcpy(devices[i++].serial, byteArray.data(), byteArray.size());
        devices[i].device = nullptr;
    }
    *count = linList.size();
    return 0;
}
