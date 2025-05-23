#pragma once
#include "ReturnDefine.h"
#include "EcuSimulation_global.h"

#ifdef __cplusplus
extern "C" {
#endif
EcuError ECUSIMULATION_EXPORT ecuInit();
EcuError ECUSIMULATION_EXPORT setEcuIpAndPort(const char *ip,const uint32_t port);

#ifdef __cplusplus
}
#endif
