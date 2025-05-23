#include "EcuSimulation.h"
#include "Ecu.h"
Ecu *g_ecuObj=nullptr;
EcuError ecuInit()
{
    if(nullptr==g_ecuObj)
    {
        g_ecuObj=new Ecu;
    }
    return EcuError::ECU_SUCCECUS;
}


EcuError setEcuIpAndPort(const char *ip, const uint32_t port)
{

}
