#ifndef A2BPORT_H
#define A2BPORT_H

#include "listensendport.h"

class A2Bport : public ListenSendPort
{
public:
    using ListenSendPort::ListenSendPort;
    ~A2Bport();
};

#endif // A2BPORT_H
