#ifndef SOMEIPMANAGER_H
#define SOMEIPMANAGER_H

#include <QObject>
#include "SDevSomeIpDefine.h"
#include <QMap>
#include <QMutex>
#include <vector>
#include <memory>
#include "ethernetarxmlparse.h"
#include "ethernetarxmlfile.h"
#include "SDev_ETHERNET.h".


typedef std::vector<char> RawDataType;
class EthRawData;
class SomeIpRawData;

enum InstanceRole
{
    UnKnown,Server, Client
};

enum EventGroupMode
{
    AllGroup, SingleGroup
};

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
    void someIpInit();
    bool WillStartSomeIP();
    static void WillStopSomeIP();

    int addOfferService(WindowId Winid,const OfferServiceInfo* serviceInfo,
                         DataTransmitProtocol protocolType,
                         const char* SdIpAddr,uint16_t port,
                         const EndPoint* GateWayMappedipAddr=nullptr);
    int rmOfferService(WindowId winid,ServiceId id);
    int addRequiredService(WindowId winid,const RequiredServiceInfo* info, const char *SdIpAddr,uint16_t port,const EndPoint* ipAddr=nullptr);
    int rmRequiredService(WindowId Winid,ServiceId id);
    int readFieldValue(ServiceId serviceId,const char* fieldName,FieldValue* value);
    int setFielValue(ServiceId serviceId,const char* fieldName,const FieldValue* value);
    bool makeRawData(RawDataType &rawData, std::shared_ptr<Cpp> cpp);
    bool configInstance(WindowId Winid, const QString &fileName, std::shared_ptr<RequiredServiceInstaceInfo> requiredInfo, InstanceRole role, EventGroupMode mode = EventGroupMode::AllGroup, EventGroupId id = 0);
    bool configInstance(WindowId Winid, const QString &fileName, std::shared_ptr<ProvidedServiceInstaceInfo> provideInfo, InstanceRole role, EventGroupMode mode = EventGroupMode::AllGroup, EventGroupId id = 0);
    bool configInstanceToServer(WindowId Winid,const QString fileName,const QString instanceName);
    bool configInstanceToClient(WindowId Winid,const QString fileName,const QString instanceName,EventGroupMode mode=EventGroupMode::AllGroup,EventGroupId id=0);
    bool switchInstanceToServer(WindowId Winid, const QString &fileName,const QString instanceName);
    bool switchInstanceTClient(WindowId Winid, const QString &fileName,const QString instanceName,EventGroupMode mode=EventGroupMode::AllGroup, EventGroupId id=0);
    InstanceRole getInstanceRole(const QString &fileName,const QString &instanceName);
    int getElementValueByRaw(const QString &fileName, const QString &pathName, const QByteArray &bytes, ElementValue *elevalue);
    int setElementValueInRaw(const QString &fileName, const QString &pathName, RawDataType &rawData, ElementValue elementValue);
    int callServiceMethodByDll(ServiceId serviceId,MethodId methodId,const FieldValue* paramit, bool needResp);
    int getInstanceUsingEventGroupIds(const QString &fileName, const QString &instanceName, QStringList& retList);
    int modifyVectorCppByRawData(const QString &fileName, const QString &pathName, const QByteArray &bytes);
    void setServiceMethodCallRun(ServiceId serviceId, MethodId methodId);
    int readLastMethodCallInfo(ServiceId serviceId, MethodId methodId, RawDataType &in, RawDataType &out, char &returnCode);
    bool isUsingSomeip();
    bool isInstanceExisting(const QString &fileName,const QString &instanceName);
    void setServiceValueVectorSize(const QString fileName, const QString &namePath, int size);
    int getServiceValueVectorSize(const QString fileName, const QString &namePath);
    int getServiceValueVectorMaxSize(const QString &fileName, const QString &namePath);
    int getServiceValueArraySize(const QString &fileName, const QString &namePath);
    int setSomeipItemValue(const QString& filename, const QString &namePath, const ElementValue &value);
signals:
    void sigRecvFieldValue(ServiceId serviceId,MethodId method,const QString& fieldName,const QByteArray& bytes);
    void sigUpDateFieldData(ServiceId serviceId,MethodId method,const QString& fieldName,const QByteArray& bytes);
    void sigRecvMethodValue(ServiceId serviceId, MethodId method, const QByteArray& bytes, char returnCode);
    void updateVectorSize(const QString &fileName, const QString &fieldName);
    void updataMethodOutValueItem(ServiceId serviceId, MethodId methodId, RawDataType inData, RawDataType outData);
    // 用于将所有的SomeIp相关消息传递到Trace窗口
    void sigSomeIpDataReady(const std::shared_ptr<SomeIpRawData> ethRawData);
    void sigsubscripteStateChange(const QList<SubscriptState> &offersState, const QList<SubscriptState> &requiredState);
    void sigInstanceRoleChange(const QString &instanceName,InstanceRole role);

private:
    static SomeIpManager* self;
    static QMutex mutex;
    // 用于记录已经加载的服务实例
    QList<uint16_t> m_serverList;
    QList<uint16_t> m_clientList;
    explicit SomeIpManager(QObject *parent = nullptr);
    QMap<ServiceId,QList<WindowId>> OfferedServiceInfo;
    QMap<ServiceId,QList<WindowId>> RequiredServiceInfo;
    bool checkServiceIsOfferdByOtherWind();
    void recvSomeIpValueNotifier(ServiceId serviceId, MethodId method, const FieldValue* value,char returncode, const char *fieldName);
    // void recvSomeIpMethodNotifier(ServiceId serviceId, MethodId methodId, const FieldValue* result, char returnCode);
    void MethodRun(ServiceId serviceId,MethodId methodId,const FieldValue* in,FieldValue* out);
    void ethernetRawDataCallBack(const PEthRawData&& ethRawData);
    void ethernetRawDataCallBackFromSDK(const PEthRawDataFromSomeIp&& ethRawData);
    void SubscripteStateCallback(const SubscriptState* offersState,int offersStateNumber,const SubscriptState* requiresState,int requiresNumber);
    int makeRawDataInVector(RawDataType &rawData, std::shared_ptr<Cpp> cpp);
    int makeRawDataInArray(RawDataType &rawData, std::shared_ptr<Cpp> cpp);
    int makeRawDataInStructure(RawDataType &rawData, std::shared_ptr<Cpp> cpp);
    int makeRawDataInTypeReference(RawDataType &rawData, std::shared_ptr<Cpp> cpp);
    int makeRawDataInString(RawDataType &rawData, std::shared_ptr<Cpp> cpp);
    int makeRawDataByCategory(RawDataType &rawData, std::shared_ptr<Cpp> cpp, FieldCategory category);
    void insertLengthData(RawDataType &rawData, int len);
    static bool m_configStatus;
};

#endif // SOMEIPMANAGER_H
