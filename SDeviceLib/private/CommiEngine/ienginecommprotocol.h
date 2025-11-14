
#ifndef IENGINECOMMPROTOCOL_H
#define IENGINECOMMPROTOCOL_H
#include "GlobalDefine.h"
#include "usermanager.h"
class IengineCommProtocol
{
public:
    IengineCommProtocol();
    static void packDataToEngine(const wbByteArray& data, wbByteArray& ret);
    static void unpackDataFromEngine(wbByteArray& data,int begin,int end,std::vector<SMessage>& dest,wbByteArray& left);
    const static wbByteArray endOfFrame;
    const static wbByteArray startOfFrame;
};

#endif // IENGINECOMMPROTOCOL_H
