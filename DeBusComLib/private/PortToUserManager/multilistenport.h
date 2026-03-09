#ifndef MULTILISTENPORT_H
#define MULTILISTENPORT_H

#include "portbasic.h"

class MultiListenPort : public PortBasic
{
public:
    MultiListenPort(c_uint16_t maxBuffer);
    ~MultiListenPort();
    void clearRxBuffer()override;
    void addListenPort(const std::string& str)override;
    void removeListenPort(const std::string& str)override;
    bool ifMessageMatchFilter(const SPData& data)override;
    bool ifPortListened(const std::string& str)override;
    RecvResult recvDataMessage(const SPData& data,const std::string& portName);
private:
    std::vector<std::string> portListenList;
};


#endif // MULTILISTENPORT_H
