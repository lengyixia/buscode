#ifndef SECURITYACCESS_H
#define SECURITYACCESS_H

#include "securityaccess_global.h"

extern "C" {
    SECURITYACCESSSHARED_EXPORT void calculateKeyBySeed(char *key, const char *seed);
}


#endif // SECURITYACCESS_H
