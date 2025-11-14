
#ifndef IENGINECOMMPROTOCOL_H
#define IENGINECOMMPROTOCOL_H
#include "GlobalDefine.h"
#include "usermanager.h"
class IengineCommProtocol
{
public:
    IengineCommProtocol();
    static void packDataToEngine(const uByteArray& data, uByteArray& ret);
    static void unpackDataFromEngine(uByteArray& data,int begin,int end,std::vector<SMessage>& dest,uByteArray& left);
    const static uByteArray endOfFrame;
    const static uByteArray startOfFrame;
};

#endif // IENGINECOMMPROTOCOL_H
