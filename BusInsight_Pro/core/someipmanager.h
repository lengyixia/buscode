#ifndef SOMEIPMANAGER_H
#define SOMEIPMANAGER_H

#include <QObject>
#include "SomeIpDefine.h"
#include <QMap>
#include <QMutex>

typedef size_t WindowId;
class SomeIpManager : public QObject
{
    Q_OBJECT
public:
    static SomeIpManager* Instance(){
        if(self)
            return self;
        else{
            QMutexLocker lock(&mutex);
            self=new SomeIpManager();
            return self;
        }
    }

    //在程序的最后调用
    static void WillStopSomeIP();

    int addOfferService(WindowId Winid,const OfferServiceInfo* serviceInfo,
                         DataTransmitProtocol protocolType,
                         const char* SdIpAddr,
                         const EndPoint* GateWayMappedipAddr=nullptr);
    int rmOfferService(WindowId winid,ServiceId id);

    int addRequiredService(WindowId winid,const RequiredServiceInfo* info, const char *SdIpAddr,const EndPoint* ipAddr=nullptr);

    int rmRequiredService(WindowId Winid,ServiceId id);

    int readFieldValue(ServiceId serviceId,const char* fieldName,ElementValue* value);
    int setFielValue(ServiceId serviceId,const char* fieldName,const ElementValue* value);



signals:
    void sigRecvFieldValue(ServiceId serviceId,MethodId method,const QString& fieldName,const ElementValue* value);
private:
    static SomeIpManager* self;
    static QMutex mutex;
    explicit SomeIpManager(QObject *parent = nullptr);
    QMap<ServiceId,QList<WindowId>> OfferedServiceInfo;
    QMap<ServiceId,QList<WindowId>> RequiredServiceInfo;
    void recvSomeIpValueNotifier(ServiceId serviceId,MethodId method,const char* fieldName,const ElementValue* value);

};

#endif // SOMEIPMANAGER_H
