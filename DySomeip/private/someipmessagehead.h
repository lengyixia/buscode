#ifndef SOMEIPMESSAGEHEAD_H
#define SOMEIPMESSAGEHEAD_H
#include "SomeIpDefine.h"
#include <memory>

class SomeIpMessageHead;
typedef std::shared_ptr<SomeIpMessageHead> PSomeIpMsgHead;
//负责组装
#define SOMEIP_VERSION 1
class SomeIpMessageHead
{
public:
    SomeIpMessageHead();
    ByteArray makeSomeIpMsgData(const ByteArray&e2e,const ByteArray& msgData)const;
    ByteArray creatErrorMsg(uint8_t errorCode);

    bool makeSomeIpMessageFromRaw(ByteArray& raw,ByteArray& msgData);
    ServiceId serviceId;
    MethodId  methodId;
    uint32_t len;
    uint16_t clientId;
    uint16_t sessionId;
    uint8_t protocolVersion=SOMEIP_VERSION; //固定为1
    uint8_t interfaceVersion=1;
    SomeIpMsgType messageType;
    uint8_t returnCode=E_OK;
private:

};

ByteArray makeSomeIpMsgData(const SomeIpMessageHead& head, const ByteArray&e2e,const ByteArray& msgData);
bool makeSomeIpMessageFromRaw(ByteArray& raw, SomeIpMessageHead& msg, ByteArray& e2e,ByteArray &msgData);
#endif // SOMEIPMESSAGEHEAD_H
