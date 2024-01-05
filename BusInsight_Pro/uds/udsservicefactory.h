#ifndef UDSSERVICEFACTORY_H
#define UDSSERVICEFACTORY_H
/// @date: 2023.08.30 change by name
/// @brief:
#include "udsserviceobject.h"
#include "udsclient.h"

class ServiceData;

class UDSServiceFactory
{
public:
    static UdsServiceObject* create(UDSClient *udsClient, ServiceType serviceType, ServiceData &serviceData);
    static UdsServiceObject* create(UDSClient *udsClient, ServiceType serviceType);
};

#endif // UDSSERVICEFACTORY_H
