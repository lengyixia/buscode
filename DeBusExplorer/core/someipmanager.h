#ifndef SOMEIPMANAGER_H
#define SOMEIPMANAGER_H

#include <QObject>
#include "Debus_SomeIpDefine.h"
#include <QMap>
#include <QMutex>
#include <vector>
#include <memory>
#include "ethernetarxmlparse.h"
#include "ethernetarxmlfile.h"
#include "Debus_ETHERNET.h"


typedef std::vector<char> CharVector;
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
    QMap<ServiceId,QString> ServiceIdOfFileName;

    //在程序的最后调用
    int someIpInit();
    bool WillStartSomeIP();
    static void WillStopSomeIP();
    void removeAllServiceInstance();
    int changeSomeIpSDInterface(const QString& faceIp,int port);
    int getInitResult()const{return initResult;}

    int addOfferService(WindowId winid, const QString &filePath, const QString &instanceName, const EndPoint *GateWayMappedipAddr = nullptr);
    int removeOfferService(WindowId winid, ServiceId id);

    int addRequiredService(WindowId winid, const QString &filePath, const QString &instanceName, EventGroupInfoForSuscript groupToSubcript,
                           const EndPoint* GateWayMappedipAddr = nullptr);
    int removeRequiredService(WindowId winid, ServiceId id);

    int readServiceFieldValue(ServiceId id, const QString fieldName, FieldValue *value);
    int setServiceFieldValue(ServiceId id, const QString fieldName, const FieldValue *value);

    bool configInstanceArxmlDefault(WindowId Winid, const QString fileName, const QString instanceName);
    bool configInstanceToServer(WindowId Winid,const QString fileName,const QString instanceName);
    bool configInstanceToClient(WindowId Winid,const QString fileName,const QString instanceName,EventGroupMode mode=EventGroupMode::AllGroup,EventGroupId id=0);
    bool switchInstanceToServer(WindowId Winid, const QString &fileName,const QString instanceName);
    bool switchInstanceTClient(WindowId Winid, const QString &fileName,const QString instanceName,EventGroupMode mode=EventGroupMode::AllGroup, EventGroupId id=0);
    InstanceRole getInstanceRole(const QString &fileName,const QString &instanceName);
    void removeInstanceInNetwork(WindowId winid,const QString &fileName,const QString &instanceName);
    bool isUsingSomeip();
    bool isInstanceExisting(const QString &fileName,const QString &instanceName);
    void makeRawdatafromDatabase(const QString &arxmlfilePath, const QString &instanceName, const QString &fieldName, CharVector &rawdata);
    void makeMethodArgDataArrayFromDb(const QString &arxmlfilePath, const QString &instanceName, const QString &methodName, CharVector &rawdata);
    void callServiceMethod(ServiceId serviceid, MethodId methodid, const FieldValue *paramit, bool neewResp); // 该方法主要用于实现field的get逻辑
    int modifyFieldInfoByRawData(const QString &arxmlfilePath, const QString& fieldName, const QByteArray& rawdata);
    int modifyFieldInfoByRawdataIgnoreVectorSize(const QString &arxmlfilePath, const QString& fieldName, const QByteArray& rawdata);
    QList<EventId> getRequiredServiceSubscribedEventGroup(ServiceId serviceid);
    int rebuildMethodOutArgument(const QString &arxmlfilePath, const QString &instanceName, const QString &methodName, const QByteArray &rawdata);
    int rebuildMethodInArgument(const QString &arxmlfilePath, const QString &instanceName, const QString &methodName, const QByteArray &rawdata);
    int readLastMethodCallInfo(ServiceId serviceId, MethodId methodId, QByteArray &in, QByteArray &out, char &returnCode);

signals:
    // 作为客户端服务端notifier时调用该函数，可在函数内部获取到fieldrawdata
    void sigRecvFieldValue(ServiceId serviceId,MethodId method,const QString& fieldName,const QByteArray& bytes,int status);
    // 作为客户端服务端返回远程调用结果时调用该函数，可在函数内部获得远程调用结果
    void sigRecvMethodValue(ServiceId serviceId, MethodId method, const QByteArray& bytes, char returnCode);
    // 作为客户端服务端返回远程调用结果后调用该函数刷新ecu仿真页面参数节点
    void updataMethodOutValueItem(ServiceId serviceId, MethodId methodId, CharVector inData, CharVector outData);
    // 用于将所有的SomeIp相关消息传递到Trace窗口
    void sigSomeIpDataReady(const std::shared_ptr<SomeIpRawData> ethRawData);
    // 实例工作状态改变(订阅<-->非订阅)时调用该函数刷新实例左侧图标
    void sigsubscripteStateChange(const QList<SubscriptState> &offersState, const QList<SubscriptState> &requiredState);
    // 我们可在ecu仿真界面更改实例在网络中的角色，当更改成功后，发送该信号刷新ecu实例图标
    void sigInstanceRoleChange(const QString &instanceName, InstanceRole role);
    void sigUpDateFieldData(ServiceId serviceId,MethodId method,const QString& fieldName,int status);

private:
    static SomeIpManager* self;
    static QMutex mutex;
    int initResult=-1;
    // 用于记录已经加载的服务实例
    QList<uint16_t> m_serverList;
    QList<uint16_t> m_clientList;
    explicit SomeIpManager(QObject *parent = nullptr);
    QMap<ServiceId,QList<WindowId>> OfferedServiceInfo;
    QMap<ServiceId,QList<WindowId>> RequiredServiceInfo;
    QList<QPair<QString, QString>> m_instancePair;


    // required端时服务端发送notifier或者服务器返回远程调用结果该函数被调用
    void serviceFieldValueMethodCallRespCallBack(ServiceId serviceId, MethodId methodId, const FieldValue* value, char returncode, const char *fieldName);
    // void recvSomeIpMethodNotifier(ServiceId serviceId, MethodId methodId, const FieldValue* result, char returnCode);
    void MethodRun(ServiceId serviceId,MethodId methodId,const FieldValue* in,FieldValue* out);
    void ethernetRawDataCallBack(const PEthRawData&& ethRawData);
    void ethernetRawDataCallBackFromSDK(const PEthRawDataFromSomeIp&& ethRawData);
    void SubscripteStateCallback(const SubscriptState* offersState,int offersStateNumber,const SubscriptState* requiresState,int requiresNumber);
    void setServiceMethodCallRun(ServiceId serviceId, MethodId methodId);

};

#endif // SOMEIPMANAGER_H
