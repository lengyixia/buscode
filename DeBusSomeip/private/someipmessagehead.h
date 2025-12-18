#ifndef SOMEIPMESSAGEHEAD_H
#define SOMEIPMESSAGEHEAD_H
#include "Debus_SomeIpDefine.h"
#include <memory>

class SomeIpMessageHead;
typedef std::shared_ptr<SomeIpMessageHead> PSomeIpMsgHead;
//负责组装
#define SOMEIP_VERSION 1
class SomeIpMessageHead
{
public:
    SomeIpMessageHead();
    //如果有E2E，msgData中包含E2E
    std::vector<ByteArray> encodeSomeIpMsgData(ByteArray &msgData,bool isTcp);
    ByteArray makeSomeIpSdData(ByteArray &msgData);
    ByteArray creatErrorMsg(uint8_t errorCode);

    bool decodeSomeIpMessageFromRaw(ByteArray& raw,ByteArray& msgData);


    ServiceId serviceId;
    MethodId  methodId;
    uint32_t len;
    uint16_t clientId;
    uint16_t sessionId;
    uint8_t protocolVersion=SOMEIP_VERSION; //固定为1
    uint8_t interfaceVersion=1;
    SomeIpMsgType messageType;
    uint8_t returnCode=E_OK;
    union{
        struct {
            uint32_t moreSegFlag:1;//是否还有更多报文
            uint32_t reserved:3;
            uint32_t bytesHasTx:28; //已经发送的字节数，单位（16Bytes）
        }someIpTpBit;//分片包信息
        uint32_t someIpTpRaw;
    }SomeIpTpInfo;

private:
    //生成从clinet ID开始的字段的数据
    std::vector<ByteArray> encodeSubDataFromClientId( ByteArray& msgData,bool isTcp);
};

std::vector<ByteArray> encodeSomeIpMsgData(SomeIpMessageHead &head, const ByteArray &msgData,bool isTcp);
bool decodeSomeIpMessageFromRaw(ByteArray& raw, SomeIpMessageHead& msg, ByteArray& e2e,ByteArray &msgData);
#endif // SOMEIPMESSAGEHEAD_H
