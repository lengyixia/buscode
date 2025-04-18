#include "someipdatamsg.h"
#include "datastream.h"
namespace DySomeIp{
SomeIpDataMsg::SomeIpDataMsg() {}

SomeIpDataMsg::SomeIpDataMsg(SomeIpMessageHead &head, const ByteArray &data):msgHead(head),msgData(data)
{

}

ByteArray SomeIpDataMsg::encodeDataMsg() const
{
    return msgHead.makeSomeIpMsgData(ByteArray(),msgData);
}

}


