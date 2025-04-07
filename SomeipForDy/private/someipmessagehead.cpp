#include "someipmessagehead.h"
#include "datastream.h"
#include "iostream"

SomeIpMessageHead::SomeIpMessageHead() {

}

ByteArray SomeIpMessageHead::makeSomeIpMsgData(const ByteArray &e2eData, const ByteArray &messageData) const
{
    ByteArray msg;
    msg.reserve(2048);
    auto arr=changeEndian(serviceId);
    msg.insert(msg.end(),arr.begin(),arr.end());
    arr=changeEndian(methodId);
    msg.insert(msg.end(),arr.begin(),arr.end());
    uint32_t len=someIpMsgLen+messageData.size()+e2eData.size();
    ByteArray arr2=changeEndian(len);
    msg.insert(msg.end(),arr2.begin(),arr2.end());
    arr2=changeEndian(sessInfo.clientId);
    msg.insert(msg.end(),arr2.begin(),arr2.end());
    arr2=changeEndian(sessInfo.sessionId);
    msg.insert(msg.end(),arr2.begin(),arr2.end());
    msg.emplace_back(protocolVersion);
    msg.emplace_back(interfaceVersion);
    msg.emplace_back((uint8_t)messageType);
    msg.emplace_back((uint8_t)returnCode);
    if(!e2eData.empty())
        msg.insert(msg.end(),e2eData.begin(),e2eData.end());

    msg.insert(msg.end(),messageData.begin(),messageData.end());
    return msg;
}

ByteArray SomeIpMessageHead::creatErrorMsg(uint8_t errorCode)
{
    ByteArray msg;
    msg.reserve(2048);
    auto arr=changeEndian(serviceId);
    msg.insert(msg.end(),arr.begin(),arr.end());
    arr=changeEndian(methodId);
    msg.insert(msg.end(),arr.begin(),arr.end());
    uint32_t len=someIpMsgLen;
    ByteArray arr2=changeEndian(len);
    msg.insert(msg.end(),arr2.begin(),arr2.end());
    arr2=changeEndian(sessInfo.clientId);
    msg.insert(msg.end(),arr2.begin(),arr2.end());
    arr2=changeEndian(sessInfo.sessionId);
    msg.insert(msg.end(),arr2.begin(),arr2.end());
    msg.emplace_back(REQUEST);
    msg.emplace_back(errorCode);
    return msg;
}

bool SomeIpMessageHead::makeSomeIpMessageFromRaw(ByteArray& raw, ByteArray &msgData)
{
    int rawLen=raw.size();
    if(rawLen<16)
        return false;
    DataStream stream(raw);
    stream>>serviceId;
    stream>>methodId;
    stream>>len;
    if(len>rawLen-8) //长度错误
    {
        return false;
    }
    stream>>sessInfo.clientId;
    stream>>sessInfo.sessionId;
    stream>>protocolVersion;
    stream>>interfaceVersion;
    char type;
    stream>>type;
    messageType=(SomeIpMsgType)type;
    stream>>returnCode;


    msgData.resize(len-8);
    stream>>msgData;
    return true;
}


ByteArray makeSomeIpMsgData(const SomeIpMessageHead &head, const ByteArray &e2e, const ByteArray &msgData)
{
    return head.makeSomeIpMsgData(e2e,msgData);
}

bool makeSomeIpMessageFromRaw(ByteArray &raw, SomeIpMessageHead &msg, ByteArray &e2e, ByteArray& msgData)
{
    return msg.makeSomeIpMessageFromRaw(raw,msgData);
}
