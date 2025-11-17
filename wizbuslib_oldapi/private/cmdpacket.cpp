#include "cmdpacket.h"
#include "iengine.h"
#include "log.h"
#include "utils.h"
#include "canpacket.h"

#include <memory>
#include <unordered_set>

using namespace sapa;

CmdPacket::CmdPacket()
{

}

#if 0
bool CmdPacket::buildCfgCmdPeriodicMessageGetAll(std::vector<uint8_t> &raw)
{
    uint8_t header = eCfgHdr;
    uint8_t id = eCfgCmdIdPeriodicMessage;
    uint8_t function = 0x70;

    raw.clear();
    raw.push_back(header);
    raw.push_back(id);
    raw.push_back(function);

    return true;
}

/*!
 * \brief CmdPacket::buildCfgCmdPeriodicMessageSet
 * \param raw
 * \param index
 * \param enable be careful that new entry is always enabled whatever 'enable' 0 or not
 * \param bus
 * \param isFD
 * \param period
 * \param data include protocol header and others(id+data)
 * \return
 */
bool CmdPacket::buildCfgCmdPeriodicMessageSet(std::vector<uint8_t> &raw,
                                              int index, uint8_t enable,
                                              uint8_t netid, uint8_t netInstance,
                                              bool isFD,
                                              uint16_t period,
                                              uint32_t msgId, const std::vector<uint8_t> &msgData)
{
    uint8_t header = eCfgHdr;
    uint8_t id = static_cast<uint8_t>(eCfgCmdIdPeriodicMessage + index);
    uint8_t function = enable?0:1;

    raw.clear();
    raw.push_back(header);
    raw.push_back(id);
    raw.push_back(function);
    raw.push_back((period>>8)&0xFF);
    raw.push_back(period&0xFF);

    std::vector<uint8_t> proData;
    Encoder enc;
    Network net(NetId(netid, netInstance));
    switch (net.getType()) {
        case Network::Type::eCAN: {
            CANMessage msg;
            msg.m_network = net;
            msg.m_data = msgData;
            msg.m_isCANFD = isFD;
            msg.m_arbid = msgId;
            std::shared_ptr<Message> mptr = std::make_shared<CANMessage>(msg);
            enc.encode(proData, mptr);
            break;
        }
        case Network::Type::eLIN: {
            LINMessage msg;
            msg.m_network = net;
            msg.m_data = msgData;
            msg.m_id = msgId;
            std::shared_ptr<Message> mptr = std::make_shared<LINMessage>(msg);
            enc.encode(proData, mptr);
            break;
        }
        default:
            break;
    }

    raw.insert(raw.end(), proData.begin(), proData.end());

    return true;
}


bool CmdPacket::buildCfgCmdPeriodicMessageEnable(std::vector<uint8_t> &raw, int index, uint8_t enable)
{
    uint8_t header = eCfgHdr;
    uint8_t id = static_cast<uint8_t>(eCfgCmdIdPeriodicMessage + index);
    uint8_t function = enable?0:1;

    raw.clear();
    raw.push_back(header);
    raw.push_back(id);
    raw.push_back(function);

    return true;
}

bool CmdPacket::buildCfgCmdPeriodicMessageDelete(std::vector<uint8_t> &raw, int index)
{
    uint8_t header = eCfgHdr;
    uint8_t id = static_cast<uint8_t>(eCfgCmdIdPeriodicMessage + index);
    uint8_t function = 0x10;

    raw.clear();
    raw.push_back(header);
    raw.push_back(id);
    raw.push_back(function);

    return true;
}

bool CmdPacket::buildCfgCmdPeriodicMessageDeleteAll(std::vector<uint8_t> &raw, bool isOnlyOff)
{
    uint8_t header = eCfgHdr;
    uint8_t id = static_cast<uint8_t>(eCfgCmdIdPeriodicMessage + 0);
    uint8_t function = isOnlyOff?0x20:0x30;

    raw.clear();
    raw.push_back(header);
    raw.push_back(id);
    raw.push_back(function);

    return true;
}

bool CmdPacket::buildCfgCmdGetSSBusProtocols(std::vector<uint8_t> &raw)
{
    auto header = Network::getCmdNetHeader();
    uint8_t id = eCfgCmdIdSelSerialBusProtocols;

    raw.clear();
    raw.insert(raw.end(), header.begin(), header.end());
    raw.push_back(id);

    return true;
}

bool CmdPacket::buildCfgCmdSetSSBusProtocols(std::vector<uint8_t> &raw, const std::vector<uint8_t> &pdata)
{
    auto header = Network::getCmdNetHeader();
    uint8_t id = eCfgCmdIdSelSerialBusProtocols;

    raw.clear();
    raw.insert(raw.end(), header.begin(), header.end());
    raw.push_back(id);

    std::unordered_set<uint8_t> pset;
    for (auto c : pdata) {
        pset.insert(c);
    }

    raw.insert(raw.end(), pset.begin(), pset.end());

    return true;
}

bool CmdPacket::buildCfgCmdGetSoftwareVersion(std::vector<uint8_t> &raw)
{
    auto header = Network::getCmdNetHeader();
    uint8_t id = eCfgCmdIdSoftwareVersion;

    raw.clear();
    raw.insert(raw.end(), header.begin(), header.end());
    raw.push_back(id);

    return true;
}

bool CmdPacket::buildCanCmdSetFrequency(std::vector<uint8_t> &raw, int instance, int64_t baudrate)
{
    std::vector<uint8_t> vec = CANPacket::getBaudRateDataByValue(baudrate);
    if (vec.empty()) {
        return false;
    }

    auto header = Network::getCmdNetHeader(PROTOCOL_CATEGORY_CAN, instance);
    uint8_t id = eCanCmdIdCanFrequency;

    raw.clear();
    raw.insert(raw.end(), header.begin(), header.end());
    raw.push_back(id);
    raw.insert(raw.end(), vec.begin(), vec.end());

    return true;
}

bool CmdPacket::buildCanCmdGetFrequency(std::vector<uint8_t> &raw, int instance)
{
    auto header = Network::getCmdNetHeader(PROTOCOL_CATEGORY_CAN, instance);
    uint8_t id = eCanCmdIdCanFrequency;

    raw.clear();
    raw.insert(raw.end(), header.begin(), header.end());
    raw.push_back(id);

    return true;
}

bool CmdPacket::buildCanCmdSetSWMode(std::vector<uint8_t> &raw, int instance, uint8_t mode)
{
    auto header = Network::getCmdNetHeader(PROTOCOL_CATEGORY_CAN, instance);
    uint8_t id = eCanCmdIdSingleWireCANMCtrl;

    raw.clear();
    raw.insert(raw.end(), header.begin(), header.end());
    raw.push_back(id);
    raw.push_back(mode);

    return true;
}

bool CmdPacket::buildCanCmdSetCanTransceiverCtrl(std::vector<uint8_t> &raw, int instance, uint8_t txvr, uint8_t mode)
{
    auto header = Network::getCmdNetHeader(PROTOCOL_CATEGORY_CAN, instance);
    char id = eCanCmdIdCanTransceiver;

    raw.clear();
    raw.insert(raw.end(), header.begin(), header.end());
    raw.push_back(id);
    switch (txvr) {
        case 0x00:
            raw.push_back(txvr);
            if (mode <= 1)
                raw.push_back(mode);
            break;
        case 0x01:
            raw.push_back(txvr);
            if ((mode == 1)||(mode == 3))
                raw.push_back(mode);
            break;
        case 0x02:
            raw.push_back(txvr);
            if (mode <= 3)
                raw.push_back(mode);
            break;
        default:
            break;
    }

    return true;
}

bool CmdPacket::buildCanCmdGetCanTransceiverCtrl(std::vector<uint8_t> &raw, int instance)
{
    auto header = Network::getCmdNetHeader(PROTOCOL_CATEGORY_CAN, instance);
    char id = eCanCmdIdCanTransceiver;

    raw.clear();
    raw.insert(raw.end(), header.begin(), header.end());
    raw.push_back(id);

    return true;
}

bool CmdPacket::buildCanCmdGetFdOptions(std::vector<uint8_t> &raw, int instance)
{
    auto header = Network::getCmdNetHeader(PROTOCOL_CATEGORY_CAN, instance);
    uint8_t id = eCanCmdIdCanFdOptions;

    raw.clear();
    raw.insert(raw.end(), header.begin(), header.end());
    raw.push_back(id);

    return true;
}

bool CmdPacket::buildCanCmdSetFdOptions(std::vector<uint8_t> &raw, int instance,
                                        uint8_t enable, uint8_t brs, uint8_t arbiRate, uint8_t dataRate)
{
    auto header = Network::getCmdNetHeader(PROTOCOL_CATEGORY_CAN, instance);
    uint8_t id = eCanCmdIdCanFdOptions;

    raw.clear();
    raw.insert(raw.end(), header.begin(), header.end());
    raw.push_back(id);
    raw.push_back(enable);
    raw.push_back(brs);
    raw.push_back(arbiRate);
    raw.push_back(dataRate);

    return true;
}

bool CmdPacket::buildFrCmdGetControllerStatus(std::vector<uint8_t> &raw)
{
    auto header = Network::getCmdNetHeader(PROTOCOL_CATEGORY_FR);
    uint8_t id = eFrCmdIdControllerStatus;

    raw.clear();
    raw.insert(raw.end(), header.begin(), header.end());
    raw.push_back(id);

    return true;
}

bool CmdPacket::parseCfgCmdGetBusProtocols(const std::vector<uint8_t> &data, std::vector<uint8_t> &protocols)
{
    if (data.empty())
        return false;

    protocols = data;

    return true;
}

/*!
 * \brief CmdPacket::parseCanCmdGetFrequency
 * \param data without header and command
 * \param baudrate
 * \return
 */
bool CmdPacket::parseCanCmdGetFrequency(const std::vector<uint8_t> &data, int64_t *baudrate)
{
    if (data.size() < 2)
        return false;

    std::vector<uint8_t> vec(data.begin(), data.begin()+2);
    *baudrate = CANPacket::getBaudRateValueByData(vec);

    return true;
}

bool CmdPacket::parseCanCmdGetCanTransceiver(const std::vector<uint8_t> &data, uint8_t *txvr, uint8_t *mode)
{
    if (data.size() < 2)
        return false;

    *txvr = data.at(0);
    *mode = data.at(1);

    return true;
}

bool CmdPacket::parseCanCmdGetFdOptions(const std::vector<uint8_t> &data, uint8_t *enable, uint8_t *brs, uint8_t *arbiRate, uint8_t *dataRate)
{
    if (data.size() < 4)
        return false;

    *enable = data.at(0);
    *brs = data.at(1);
    *arbiRate = data.at(2);
    *dataRate = data.at(3);

    return true;
}

bool CmdPacket::parseFrCmdGetControllerStatus(const std::vector<uint8_t> &data,
                                              uint8_t *codeStartNoise,
                                              uint8_t *chiHaltRequest,
                                              uint8_t *freeze,
                                              uint8_t *slotMode,
                                              uint8_t *wakeupStatus,
                                              uint8_t *errorMode,
                                              uint8_t *startUpState,
                                              uint8_t *state)
{
    if (data.size() < 8)
        return false;

    *codeStartNoise = data.at(0);
    *chiHaltRequest = data.at(1);
    *freeze = data.at(2);
    *slotMode = data.at(3);
    *wakeupStatus = data.at(4);
    *errorMode = data.at(5);
    *startUpState = data.at(6);
    *state = data.at(7);

    return true;
}

/*!
 * \brief CmdPacket::parseCfgCmdPeriodicMessage
 * \param data start from command id (0x7X)
 * \param index
 * \param enable
 * \param period
 * \param delay
 * \param header
 * \param msgData
 * \return
 */
bool CmdPacket::parseCfgCmdPeriodicMessage(const std::vector<uint8_t> &data,
                                           int *index, uint8_t *enable, uint16_t *period,
                                           uint16_t *delay, uint8_t *header,
                                           uint32_t *id, std::vector<uint8_t> &msgData)
{
    if (data.size() < 6)
        return false;

    *index = data.at(0) - 0x70;
    if ((*index < 0) || (*index > 0xF)) {
        return false;
    }
    *enable = data.at(1)?0:1;
    *period = static_cast<uint16_t>((data.at(2)&0xFF)<<8) + (data.at(3)&0xFF);
    *delay = 0;
    *header = data.at(4);

    std::vector<uint8_t> msgRaw = std::vector<uint8_t>(data.begin()+4, data.end());
    Decoder decoder;
    Message msg;
    msg.m_isCompleteCodeInc = false;
    std::shared_ptr<Message> msgptr = std::make_shared<Message>(msg);
    decoder.decode(msgptr, msgRaw);
    msgData = msgptr->m_data;
    Network &net = msgptr->m_network;
    switch (net.getType()) {
        case Network::Type::eCAN: {
            *id = std::static_pointer_cast<CANMessage>(msgptr)->m_arbid;
            break;
        }
        case Network::Type::eLIN: {
            *id = std::static_pointer_cast<LINMessage>(msgptr)->m_id;
            break;
        }
        default:
            break;
    }

    return true;
}
#endif
