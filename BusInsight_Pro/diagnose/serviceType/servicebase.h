#ifndef SERVICEBASE_H
#define SERVICEBASE_H

#include "ServiceInfo.h"
//所有服务的基类
class ServiceBase
{
public:
    ServiceBase(ModelItem* info);

    virtual void runDiagnose()=0; //发送诊断数据

protected:
   ModelItem* item;

};

#endif // SERVICEBASE_H
