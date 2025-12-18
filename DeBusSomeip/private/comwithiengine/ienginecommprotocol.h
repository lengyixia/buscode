
#ifndef IENGINECOMMPROTOCOL_H
#define IENGINECOMMPROTOCOL_H
#include "Debus_SomeIpDefine.h"
class IengineCommProtocol
{
public:
    IengineCommProtocol();
    static void packDataToEngine(const ByteArray& data, ByteArray& ret);
    const static ByteArray endOfFrame;
    const static ByteArray startOfFrame;
};

#endif // IENGINECOMMPROTOCOL_H
