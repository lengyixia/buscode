#include "someipmessagehead.h"
#include "datastream.h"
#include "iostream"
#include "someipmanager.h"

constexpr uint32_t someIpMsgLen=sizeof(uint16_t) //clinetId
                                  +sizeof(uint16_t)//sessionId
                                  +1/*SomeIp Version byte*/
                                  +1/*interface version byte*/
                                  +1/*message type*/
                                  +1/*return code*/;

//someip tp要求一帧<1400字节
constexpr uint32_t MaxSomeipTpInOneUdp=1392;
SomeIpMessageHead::SomeIpMessageHead() {

}

std::vector<ByteArray> SomeIpMessageHead::encodeSomeIpMsgData(ByteArray &messageData, bool isTcp)
{
    auto&& vec=encodeSubDataFromClientId(messageData,isTcp);
    std::vector<ByteArray> ret;
    for(auto& v:vec)
    {
        ByteArray msg;
        msg.reserve(2048);
        auto arr=changeEndian(serviceId);
        msg.insert(msg.end(),arr.begin(),arr.end());
        arr=changeEndian(methodId);
        msg.insert(msg.end(),arr.begin(),arr.end());
        uint32_t len=v.size();
        ByteArray arr2=changeEndian(len);
        msg.insert(msg.end(),arr2.begin(),arr2.end());
        msg.insert(msg.end(),v.begin(),v.end());
        ret.emplace_back(std::move(msg));
    }
    return ret;
}

ByteArray SomeIpMessageHead::makeSomeIpSdData(ByteArray &msgData)
{
    ByteArray msg;
    msg.reserve(2048);
    auto arr2=changeEndian(clientId);
    msg.insert(msg.end(),arr2.begin(),arr2.end());
    arr2=changeEndian(sessionId);
    msg.insert(msg.end(),arr2.begin(),arr2.end());
    msg.emplace_back(protocolVersion);
    msg.emplace_back(interfaceVersion);
    msg.emplace_back((uint8_t)messageType);
    msg.emplace_back((uint8_t)returnCode);
    msg.insert(msg.end(),msgData.begin(),msgData.end());

    ByteArray ret;
    ret.reserve(2048);
    auto arr=changeEndian(serviceId);
    ret.insert(ret.end(),arr.begin(),arr.end());
    arr=changeEndian(methodId);
    ret.insert(ret.end(),arr.begin(),arr.end());
    uint32_t len=msg.size();
    arr2=changeEndian(len);
    ret.insert(ret.end(),arr2.begin(),arr2.end());
    ret.insert(ret.end(),msg.begin(),msg.end());
    return ret;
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
    arr2=changeEndian(clientId);
    msg.insert(msg.end(),arr2.begin(),arr2.end());
    arr2=changeEndian(sessionId);
    msg.insert(msg.end(),arr2.begin(),arr2.end());
    msg.emplace_back(REQUEST);
    msg.emplace_back(errorCode);
    return msg;
}

bool SomeIpMessageHead::decodeSomeIpMessageFromRaw(ByteArray& raw, ByteArray &msgData)
{
    int rawLen=raw.size();
    if(rawLen<16)
        return false;
    DataStream stream(raw);
    stream>>serviceId;
    stream>>methodId;
    stream>>len;
    if(len>stream.leftSize()) //长度错误
    {
        return false;
    }
    stream>>clientId;
    stream>>sessionId;
    stream>>protocolVersion;
    stream>>interfaceVersion;
    char type;
    stream>>type;
    messageType=(SomeIpMsgType)type;
    stream>>returnCode;
    char SomeIpTpInfoLen=0;
    if(type&0x20)//someip tp
    {
        stream>>SomeIpTpInfo.someIpTpRaw;
        SomeIpTpInfoLen=4;
    }
    msgData.resize(len-8-SomeIpTpInfoLen);
    stream>>msgData;
    return true;
}

std::vector<ByteArray> SomeIpMessageHead::encodeSubDataFromClientId(ByteArray &msgData, bool isTcp)
{
    std::vector<ByteArray> ret;
    if(isTcp)
    {
        ByteArray msg;
        msg.reserve(2048);
        auto arr2=changeEndian(clientId);
        msg.insert(msg.end(),arr2.begin(),arr2.end());
        arr2=changeEndian(sessionId);
        msg.insert(msg.end(),arr2.begin(),arr2.end());
        msg.emplace_back(protocolVersion);
        msg.emplace_back(interfaceVersion);
        msg.emplace_back((uint8_t)messageType);
        msg.emplace_back((uint8_t)returnCode);
        msg.insert(msg.end(),msgData.begin(),msgData.end());
        ret.emplace_back(std::move(msg));
        return ret;
    }

    if(msgData.size()<=MaxSomeipTpInOneUdp)
    {
    ByteArray msg;
    msg.reserve(2048);
    auto arr2=changeEndian(clientId);
    msg.insert(msg.end(),arr2.begin(),arr2.end());
    arr2=changeEndian(sessionId);
    msg.insert(msg.end(),arr2.begin(),arr2.end());
    msg.emplace_back(protocolVersion);
    msg.emplace_back(interfaceVersion);
    msg.emplace_back((uint8_t)messageType);
    msg.emplace_back((uint8_t)returnCode);
    msg.insert(msg.end(),msgData.begin(),msgData.end());

    ret.emplace_back(std::move(msg));
    }
    else //根据someip tp 协议分包
    {
        uint32_t bytesTxd=0;
        while(!msgData.empty()){
            ByteArray msg;
            msg.reserve(2048);
            auto arr2=changeEndian(clientId);
            msg.insert(msg.end(),arr2.begin(),arr2.end());
            arr2=changeEndian(sessionId);
            msg.insert(msg.end(),arr2.begin(),arr2.end());
            msg.emplace_back(protocolVersion);
            msg.emplace_back(interfaceVersion);
            messageType=SomeIpMsgType((uint8_t)messageType|0x20);
            msg.emplace_back((uint8_t)messageType);
            msg.emplace_back((uint8_t)returnCode);
            if(msgData.size()>MaxSomeipTpInOneUdp)
            {
                ByteArray lmsg(msgData.begin(),msgData.begin()+MaxSomeipTpInOneUdp);
                msgData.erase(msgData.begin(),msgData.begin()+MaxSomeipTpInOneUdp);
                SomeIpTpInfo.someIpTpBit.bytesHasTx=bytesTxd/16;
                SomeIpTpInfo.someIpTpBit.moreSegFlag=1;
                SomeIpTpInfo.someIpTpBit.reserved=0;
                bytesTxd+=lmsg.size();
                arr2=changeEndian(SomeIpTpInfo.someIpTpRaw);
                msg.insert(msg.end(),arr2.begin(),arr2.end());
                msg.insert(msg.end(),lmsg.begin(),lmsg.end());
                ret.emplace_back(std::move(msg));
            }
            else
            {
                //最后一帧
                SomeIpTpInfo.someIpTpBit.bytesHasTx=bytesTxd/16;
                SomeIpTpInfo.someIpTpBit.moreSegFlag=0;
                SomeIpTpInfo.someIpTpBit.reserved=0;
                arr2=changeEndian(SomeIpTpInfo.someIpTpRaw);
                msg.insert(msg.end(),arr2.begin(),arr2.end());
                msg.insert(msg.end(),msgData.begin(),msgData.end());
                msgData.clear();
                ret.emplace_back(std::move(msg));
            }

        }
    }
    return ret;
}


std::vector<ByteArray> encodeSomeIpMsgData(SomeIpMessageHead &head, const ByteArray &msgData, bool isTcp)
{
    ByteArray data(msgData);
    return head.encodeSomeIpMsgData(data,isTcp);
}

bool decodeSomeIpMessageFromRaw(ByteArray &raw, SomeIpMessageHead &msg, ByteArray &e2e, ByteArray& msgData)
{
    return msg.decodeSomeIpMessageFromRaw(raw,msgData);
}
