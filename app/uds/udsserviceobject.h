#ifndef UDSSERVICEOBJECT_H
#define UDSSERVICEOBJECT_H
/// @date: 2023.08.30 change by name
/// @brief:
#include "serviceinfo.h"
#include "udsclient.h"
#include "udsaddservicemenu.h"
#include "srecfile.h"
#include <QObject>
#include <QList>
#include <QModelIndex>
#include <QLibrary>
#include <QProcess>
#include <QDateTime>
#include <QMetaType>
#include <QFile>

class UdsAddServiceItem;
class QTimer;

enum UDSDIR {
    SEND,
    RECEIVE
};



/*
class TpTesterPresentSettings {
public:
    TpTesterPresentSettings() {

    }

    static const QByteArray defaultRequest() {return QByteArrayLiteral("\x3E\x80");}
    static constexpr const quint32 TPS_DEFAULT_INTERVAL = 4000;
    void setPadding(quint8 padding);
    bool isEnabled = false;
    quint32 interval = TPS_DEFAULT_INTERVAL;   // ms
    bool isUsingDefaultRequest = true;
    QByteArray m_rawData = QByteArrayLiteral("\x3E\x80\x00\x00\x00\x00\x00\x00");
    quint32 requestId = 0;
    quint32 responseId = 0;
    quint8 m_padding = 0;
    bool m_isPaddingEnable = false;
    QByteArray rawData() const;
    void setRawData(const QByteArray &rawData);
};
*/
class UdsServiceObject;
class UdsTesterPresentCyclic;

//enum ServiceType {
//    GroupService = 0,
//    MenuService,

//    // uds start
//    // standard uds start
//    DiagSessionCtrl = 0x10,
//    ECU_RESET = 0x11,
//    SecurityAccess = 0x27,
//    CommunicationCtrl = 0x28,
//    TesterPresent = 0x3E,
//    AccessTimeParam = 0x83,
//    SecuredDataTransmission = 0x84,
//    ControlDTCSetting = 0x85,
//    ResponseOnEvent = 0x86,
//    LinkCtrl = 0x87,

//    ReadDataByID = 0x22,
//    ReadMemByAddr = 0x23,
//    ReadScaleDataByID = 0x24,
//    ReadDataByPeriodicID = 0x2A,
//    DynamicDefDataID = 0x2C,
//    WriteDataByID = 0x2E,
//    WriteMemByAddr = 0x3D,
//    ClearDiagInfo = 0x14,
//    ReadDTCInfo = 0x19,
//    InOutCtrlByID = 0x2F,

//    RoutineCtrl = 0x31,
//    ReqDownload = 0x34,
//    ReqUpload = 0x35,
//    TransferData = 0x36,
//    ReqTransferExit = 0x37,
//    // standard uds end

//    // function block start
//    WriteDataByIDFuncBlock = 0xFB,
//    SecurityAccessFunctionBlock = 0xFC,
//    DownloadFunctionBlock = 0xFD,

//    // function block end

//    // other service start
//    DelayService    = 0xFE,
//    CustomizedService = 0xFF,
//    // other service end
//    UDSTYPE_INVALID
//    // uds end
//};


struct UdsLogFormat {
public:
    UdsLogFormat() {
        qRegisterMetaType<UdsLogFormat>("UdsLogFormat");
    }
    UdsServiceObject *service;
    QDateTime timestamp;
    UDSDIR dir;
    bool noResponseRequested;
    int state;
    quint32 reqResId;
    quint8 serviceId;
    QByteArray data;
};


class ServiceObject : public QObject {
    Q_OBJECT
public:

    enum ServiceState {
        STOPPED,
        RUNNING,
        SUCCESSED,
        FAILED,
        INVALID
    };

    explicit ServiceObject(QString name, ServiceType type, ServiceObject *parent = Q_NULLPTR);

    virtual void updateRawData() {}

    virtual int sendCmd(QByteArray &ret) = 0;

    virtual QVariant data(int column) const;

    bool isEnabled() const;

    void setEnabled(bool isEnabled);

    virtual QString serviceName() const;

    void setServiceName(const QString &serviceName);

    ServiceState serviceState() const;

    void setServiceState(const ServiceObject::ServiceState &serviceState);

    virtual void serviceUpdateStateAndSendLogBeforeSendCmd(ServiceObject *service = nullptr) = 0;
    virtual void serviceUpdateStateAndSendLogAfterSendCmd(QByteArray &ret, int &state, ServiceObject *service = nullptr, bool isCallingBySelf = false) = 0;
    // add for send one test present service before each group service or single service
    virtual int sendCyclicTesterPresentOnce() { return 0; }

    virtual QByteArray getRawData() const;

    virtual void setRawData(const QByteArray &value);

    ServiceType getType() const;
    void setType(const ServiceType &type);

    ServiceObject *getParent() const;
    void setParent(ServiceObject *parent);

    QString state() const;
    QByteArray m_receivedata;
protected:
    ServiceType m_serviceType;

    QString m_serviceName;

    bool m_isEnabled = false;

    QByteArray m_rawData;

    ServiceObject *m_parent = Q_NULLPTR;

    ServiceState m_serviceState = STOPPED;


    bool m_isLongTimeRunningService;

    int m_curProgress;
};

class  GroupServiceObject : public ServiceObject {
    Q_OBJECT
public:
    explicit GroupServiceObject(QString name, quint32 interval, ServiceObject *parent = Q_NULLPTR);
    ~GroupServiceObject();

    virtual int sendCmd(QByteArray &ret);

    void addService(UdsServiceObject *serivce);

    void insertService(int position, UdsServiceObject *service);

    void removeService(UdsServiceObject *serivce);

    int serviceIntervals() const;

    void setServiceIntervals(int serviceIntervals);

    UdsServiceObject *serviceAt(int col);

    int size();

    virtual void serviceUpdateStateAndSendLogBeforeSendCmd(ServiceObject *service = nullptr);
    virtual void serviceUpdateStateAndSendLogAfterSendCmd(QByteArray &ret, int &state, ServiceObject *service = nullptr, bool isCallingBySelf = false);

private:
    /// @date: 2023.05.31 change by mahg
    /// @brief:注释，无用的函数
//    void initNewServiceButton();

    QList<UdsServiceObject*> m_serviceList;

    int m_serviceIntervals = 0;
};

class UdsServiceObject : public ServiceObject
{
    Q_OBJECT
public:
    explicit UdsServiceObject(UDSClient *client, QString nameHead, QString name, ServiceType type = UDSTYPE_INVALID, ServiceObject *parent = nullptr);

    virtual ~UdsServiceObject();

    quint32 getRequestID() const;
    quint32 getResponseID() const;

    bool isRequestIdValid() const {return (m_requestID != 0);}
    bool isResponseIdValid() const {return (m_responseID != 0);}

    virtual void setRequestID(quint32 reqId);
    virtual void setResponseID(quint32 resId);

    void setUdsLogIndex(int idx) {
        m_udsLogIndex = idx;
    }

    int getUdsLogIndex() {
        return m_udsLogIndex;
    }

    virtual void setSuppressPosRspMsgIndicationBit(bool);
    virtual bool getSuppressPosRspMsgIndicationBit() const;

    bool getPhyRequest() const;
    void setPhyRequest(bool phyRequest);

    static QSharedPointer<UdsTesterPresentCyclic> m_testerPresentCyclic;

//    QString serviceName() const;

    void serviceUpdateStateAndSendLogBeforeSendCmd(ServiceObject *service = nullptr);
    void serviceUpdateStateAndSendLogAfterSendCmd(QByteArray &ret, int &state, ServiceObject *service = nullptr, bool isCallingBySelf = false)
;

    // add for send one test present service before each group service or single service
    virtual int sendCyclicTesterPresentOnce();
signals:
    void sigNegativePendingReceived(const QByteArray &adu);
    void sigServiceLog(const UdsLogFormat &log);

public slots:
     void handleNegativePending(const QByteArray &adu);

protected:
    void handleNegativeResponseState(const QByteArray &ret, int &state);

    QString m_fixedNameHead;

    int m_requestID = 0;
    int m_responseID = 0;

    bool m_suppressPosRspMsgIndicationBit = false;

    const quint8 m_serviceId; 

    UDSClient *m_client;    

    int m_udsLogIndex = -1;

    bool m_phyRequest = true;

    // ServiceObject interface
public:
    int sendCmd(QByteArray &arr/*ret*/) {return arr.size();}
    bool isReqIdCustomized() const;
    void setReqIdCustomized(bool newReqIdCustomized);

private:
    bool reqIdCustomized = false;
};

// parent class of customized data service


class UdsCustomizedDataService : public UdsServiceObject
{
    Q_OBJECT
public:
    explicit UdsCustomizedDataService(UDSClient *client, QString nameHead, QString name, ServiceType type = UDSTYPE_INVALID, UdsServiceObject *parent = nullptr);

    ~UdsCustomizedDataService(){}

    virtual int sendCmd(QByteArray &ret);

    virtual void setRawData(const QByteArray &rawData) override;

    QByteArray requestBytes() const;

    void setRequestBytes(const QByteArray &requestBytes);

protected:
    virtual void updateRawData() override;

private:
    QByteArray m_requestBytes;
};


//#10 UdsDiagSessionCtrl
class UdsDiagSessionCtrl : public UdsServiceObject
{
public:
    explicit UdsDiagSessionCtrl(UDSClient *client, UdsServiceObject *parent = nullptr);
    enum SessionType {
        ReservedSessionType = 0,
        DefaultSession,
        ProgrammingSession,
        ExtendedDiagnosticSession,
        SafetySystemDiagnosticSession,
        SessionTypeCount
    };

    void setSessionType(quint8 type);
    quint8 getSessionType() const;

    virtual int sendCmd(QByteArray &ret);
    virtual void setRawData(const QByteArray &rawData);
protected:
    void updateRawData();

private:
    SessionType m_sessionType;
};

//#11 UdsEcuReset
class UdsEcuReset : public UdsServiceObject
{
    Q_OBJECT
public:
    explicit UdsEcuReset(UDSClient *client, UdsServiceObject *parent = nullptr);
    enum ResetType {
        ISOSAEReserved = 0,
        HardReset,
        KeyOffOnReset,
        SoftReset,
        EnableRapidPowerShutDown,
        DisableRapidPowerShutDown,
        ISOSAEReserved_Start = 0x06,
        ISOSAEReserved_End = 0x3F,
        SystemSupplierSpecific_Start = 0x60,
        SystemSupplierSpecific_End = 0x7E,
    };
    void setResetType(quint8 type);
    quint8 getResetType() const;
    virtual int sendCmd(QByteArray &ret);
protected:
    void updateRawData();
private:
    ResetType m_resetType;

    // UdsServiceObject interface
public:
    virtual void setRawData(const QByteArray &rawData) override;
};

// "$27 - Security Access"
class UdsSecurityAccess : public UdsServiceObject
{
    Q_OBJECT
public:
    explicit UdsSecurityAccess(UDSClient *client, UdsServiceObject *parent = nullptr);

    void setAccessType(quint8 accessType);
    quint8 getAccessType() const;

    void setKeyData(const QByteArray &key);
    QByteArray getKeyData() const;

    void setKeySize(quint8 size);
    quint8 getKeySize() const;

    void setSeedSize(quint8 size);
    quint8 getSeedSize() const;

    QByteArray getDataRecord() const;
    void setDataRecord(const QByteArray &dataRecord);

    virtual int sendCmd(QByteArray &ret) override;

    virtual void setRawData(const QByteArray &rawData) override;
protected:
    void updateRawData() override;
private:
    quint8 m_accessType;

    QByteArray m_keyData;
    QByteArray m_dataRecord;

    quint8 m_seedSize;
    quint8 m_keySize;
};

//#  "$28 - Communication Control"
class UdsCommunicationCtrl : public UdsServiceObject
{
    Q_OBJECT
public:
    explicit UdsCommunicationCtrl(UDSClient *client, UdsServiceObject *parent = nullptr);
    enum ControlType {
        EnableRxAndTx = 0,
        EnableRxAndDisableTx,
        DisableRxAndEnableTx,
        DisableRxAndTx,
        ControlTypeReserved1,
        ControlTypeReserved2,
        ControlTypeReserved3,
        ControlTypeReserved4
    };

    void setControlType(quint8 type);
    quint8 getControlType() const;

    void setEnableNormalCommunication(bool checked);
    void setEnableNetworkManagement(bool checked);
    void setNetWorkType(quint8 netWorkType);

    quint8 getCommunicationType() const;
    virtual int sendCmd(QByteArray &ret) override;
protected:
    void updateRawData() override;
private:
    ControlType m_controlType;
    quint8 m_communicationType;

    // UdsServiceObject interface
public:
    virtual void setRawData(const QByteArray &rawData) override;
};

//# "$3E - Tester Present"
class UdsTesterPresent : public UdsServiceObject
{
    Q_OBJECT
public:
    explicit UdsTesterPresent(UDSClient *client, UdsServiceObject *parent = nullptr);
    ~UdsTesterPresent();

    virtual void setRawData(const QByteArray &rawData) override;

    void setSubFunction(quint8 subfunction);
    quint8 getSubFunction() const;

    virtual int sendCmd(QByteArray &ret) override;

protected:
    virtual void updateRawData() override;

private:
    quint8 m_subFunction;
};

class UdsTesterPresentCyclic : public UdsServiceObject
{
    Q_OBJECT
public:
    explicit UdsTesterPresentCyclic(UDSClient *client = nullptr, UdsServiceObject *parent = nullptr);

    virtual int sendCmd(QByteArray &ret) override;

    bool isTimeOut();

    quint32 getInterval() const;
    void setInterval(const quint32 &value);

    quint8 getPadding() const;
    void setPadding(const quint8 &padding);

    bool getPaddingEnabled() const;
    void setPaddingEnabled(bool paddingEnabled);

    bool getUsingDefaultRequest() const;
    void setUsingDefaultRequest(bool usingDefaultRequest);

    void startSend();
    void stopSend();

    quint8 getSubFunction() const;
    void setSubFunction(const quint8 &subFunction);

public slots:
    void testerPresentTimeout();
private:
    static constexpr const quint32 TPS_DEFAULT_INTERVAL = 4000;
    quint32 m_interval = TPS_DEFAULT_INTERVAL;   // ms
    quint8 m_padding = 0;
    bool m_paddingEnabled = false;
    QTimer *m_timer = nullptr;
    bool m_isTimeout = false;
    quint8 m_subFunction;
    QByteArray m_payLoadData;

    // UdsServiceObject interface
protected:
    virtual void updateRawData() override;

    // UdsServiceObject interface
public:
    virtual void setRawData(const QByteArray &rawData) override;
};

//# $83 - Access Timing Parameter
class UdsAccessTimingParameter : public UdsCustomizedDataService
{
    Q_OBJECT
public:
    UdsAccessTimingParameter(UDSClient *client, UdsServiceObject *parent = nullptr);
};

//# $84 - Secured Data Transmission
class UdsSecuredDataTransmission : public UdsCustomizedDataService
{
    Q_OBJECT
public:
    UdsSecuredDataTransmission(UDSClient *client, UdsServiceObject *parent = nullptr);
};

// $85 - Control DTC Setting
class UdsControlDTCSetting : public UdsServiceObject
{
    Q_OBJECT
public:
    UdsControlDTCSetting(UDSClient *client, UdsServiceObject *parent = nullptr);
    quint8 subFunction() const;
    void setSubFunction(const quint8 &subFunction);
protected:

private:
    quint8 m_subFunction;

    // UdsServiceObject interface
public:
    virtual int sendCmd(QByteArray &ret) override;
    virtual void setRawData(const QByteArray &rawData) override;

protected:
    virtual void updateRawData() override;
};

// $86 - Response On Event
class UdsResponseOnEvent : public UdsCustomizedDataService
{
    Q_OBJECT
public:
    UdsResponseOnEvent(UDSClient *client, UdsServiceObject *parent = nullptr);
};

//"$87 - Link Control"
class UdsLinkControl : public UdsCustomizedDataService
{
    Q_OBJECT
public:
    UdsLinkControl(UDSClient *client, UdsServiceObject *parent = nullptr);
};

struct DIDInfo {
  quint16 did;
  QString value;
};

//# "$22 - Read Data By Identifier"
class UdsReadDataByIdentifier : public UdsServiceObject
{
    Q_OBJECT
public:
    explicit UdsReadDataByIdentifier(UDSClient *client, UdsServiceObject *parent = nullptr);
    typedef quint16 TypeDataIdentifier;
    void setDataIdentifiers(const QList<DIDInfo> &ids);
    QList<DIDInfo> getDataIdentifiers() const;
    virtual int sendCmd(QByteArray &ret);
    virtual void setRawData(const QByteArray &rawData) override;
    virtual QByteArray getRawData() const override;
protected:
    void updateRawData();
private:
    //QVector<quint16> *m_dataIdentifiers;
    QList<DIDInfo> m_dataIdentifiers;

    // UdsServiceObject interface

};

//# "$23 - Read Memory By Address"
class UdsReadMemoryByAddress : public UdsServiceObject
{
    Q_OBJECT
public:
    explicit UdsReadMemoryByAddress(UDSClient *client, UdsServiceObject *parent = nullptr);

    void setMemoryAddressLength(quint8 memAddrLen);
    quint8 getMemoryAddressLength();

    void setMemoryAddress(QByteArray &addr);
    QByteArray getMemoryAddress() const;

    void setMemorySize(QByteArray &memSize);
    QByteArray getMemorySize() const;

    void setMemorySizeLen(quint8 sizeLen);
    quint8 getMemorySizeLen();

    virtual int sendCmd(QByteArray &ret);
    virtual void setRawData(const QByteArray &rawData);
protected:
    void updateRawData();

private:
    quint8 m_addressAndLengthFormatIdentifier;
    quint8 m_memorySizeLength;
    quint8 m_memoryAddrLength;
    QByteArray m_memorySize;   
    QByteArray m_memoryAddress;
};

//# "$24 - ReadScalingDataByIdentifier"
class UdsReadScalingDataByIdentifier : public UdsServiceObject
{
    Q_OBJECT
public:
    explicit UdsReadScalingDataByIdentifier(UDSClient *client, UdsServiceObject *parent = nullptr);

    virtual int sendCmd(QByteArray &ret) override;
    virtual void setRawData(const QByteArray &rawData) override;

    void setDataIdentifier(const QByteArray &did);
    QByteArray getDataIdentifier() const;

protected:
    virtual void updateRawData() override;
private:
    QByteArray m_dataIdentifier;
};

//# "$2A - ReadDataByPeriodicIdentifier"
class UdsReadDataByPeriodicIdentifier : public UdsServiceObject
{
    Q_OBJECT
public:
    explicit UdsReadDataByPeriodicIdentifier(UDSClient *client, UdsServiceObject *parent = nullptr);

    virtual int sendCmd(QByteArray &ret) override;
    virtual void setRawData(const QByteArray &rawData) override;

    void setTransmissionMode(quint8 mode);
    quint8 getTransmissionMode() const;

    QByteArray getPeriodicDataIdentifiers() const;

    void setPeriodicDataIdentifiers(const QByteArray &periodicDataIdentifiers);

protected:
    virtual void updateRawData() override;
private:
    quint8 m_transmissionMode;
    QByteArray m_periodicDataIdentifiers;
};

//# "$2C - DynamicallyDefineDataIdentifier"
class UdsDynamicallyDefineDataIdentifier : public UdsServiceObject {
    Q_OBJECT
public:
    UdsDynamicallyDefineDataIdentifier(UDSClient *client, UdsServiceObject *parent = nullptr);
    enum DEFINITION_TYPE {
        defineByIdentifier = 1,
        defineByMemoryAddress,
        clearDynamicallyDefinedDataIdentifier
    };
    DEFINITION_TYPE definitionType() const;
    void setDefinitionType(const DEFINITION_TYPE &definitionType);

    quint16 dynamicallyDefinedDataIdentifier() const;
    void setDynamicallyDefinedDataIdentifier(const quint16 &dynamicallyDefinedDataIdentifier);

    QByteArray dataRecords() const;
    void setDataRecords(const QByteArray &dataRecords);

    virtual int sendCmd(QByteArray &ret) override;
    virtual void setRawData(const QByteArray &rawData) override;

protected:
    virtual void updateRawData() override;

private:
    DEFINITION_TYPE m_definitionType;
    quint16 m_dynamicallyDefinedDataIdentifier;
    QByteArray m_dataRecords;
};


//# "$2E - Write Data By Identifier"
class UdsWriteDataByIdentifier : public UdsServiceObject {
  Q_OBJECT
public:
    UdsWriteDataByIdentifier(UDSClient *client, UdsServiceObject *parent = nullptr);

    virtual int sendCmd(QByteArray &ret) override;
    virtual void setRawData(const QByteArray &rawData) override;

    quint16 dataIdentifier() const;
    void setDataIdentifier(const quint16 &dataIdentifier);

    QByteArray dataRecord() const;
    void setDataRecord(const QByteArray &dataRecord);

protected:
    virtual void updateRawData() override;
private:
    quint16 m_dataIdentifier;
    QByteArray m_dataRecord;
};

// $3D - Write Memory By Address
class UdsWriteMemoryByAddress : public UdsCustomizedDataService {
    Q_OBJECT
public:
    UdsWriteMemoryByAddress(UDSClient *client, UdsServiceObject *parent = nullptr);
};

// # "$14 Clear Diagnostic Information"
class UdsClearDiagnosticInformation : public UdsServiceObject {
    Q_OBJECT
public:
    UdsClearDiagnosticInformation(UDSClient *client, UdsServiceObject *parent = nullptr);

    virtual int sendCmd(QByteArray &ret) override;
    virtual void setRawData(const QByteArray &rawData) override;

    QByteArray groupOfDTC() const;
    void setGroupOfDTC(const QByteArray &groupOfDTC);

    bool isPreDefinedClear() const;
    void setIsPreDefinedClear(bool isPreDefinedClear);

protected:
    virtual void updateRawData() override;
private:
    QByteArray m_groupOfDTC;
    bool m_isPreDefinedClear;
};

// # "$19 - Read DTC Information"
class UdsReadDTCInformation : public UdsServiceObject
{
    Q_OBJECT
public:
    enum SUB_FUNCTION_TYPE {
        reportDTCReserved = 0x00,
        reportNumberOfDTCByStatusMask = 0X01,
        reportDTCByStatusMask = 0x02,

        reportDTCSnapshotIdentification = 0x03,
        reportDTCSnapshotRecordByDTCNumber = 0x04,

        reportDTCStoredDataByRecordNumber = 0x05,

        reportDTCExtDataRecordByDTCNumber = 0x06,

        reportNumberOfDTCBySeverityMaskRecord = 0x07,

        reportDTCBySeverityMaskRecord = 0x08,

        reportSeverityInformationOfDTC = 0x09,

        reportSupportedDTC = 0x0A,
        reportFirstTestFailedDTC = 0x0B,
        reportFirstConfirmedDTC = 0x0C,
        reportMostRecentTestFailedDTC = 0x0D,
        reportMostRecentConfirmedDTC = 0x0E,
        reportMirrorMemoryDTCByStatusMask = 0x0F,

        reportMirrorMemoryDTCExtDataRecordByDTCNumber = 0x10,


        reportNumberOfMirrorMemoryDTCByStatusMask = 0x11,
        reportNumberOfEmissionsOBDDTCByStatusMask = 0x12,

        reportEmissionsOBDDTCByStatusMask = 0x13,

        reportDTCFaultDetectionCounter = 0x14,
        reportDTCWithPermanentStatus = 0x15,

        reportDTCExtDataRecordByRecordNumber = 0x16,

        reportUserDefMemoryDTCByStatusMask = 0x17,

        reportUserDefMemoryDTCSnapshotRecordByDTCNumber = 0x18,

        reportUserDefMemoryDTCExtDataRecordByDTCNumber = 0x19,

        reportWWHOBDDTCByMaskRecord = 0x42,

        reportWWHOBDDTCWithPermanentStatus = 0x55
    };
    UdsReadDTCInformation(UDSClient *client, UdsServiceObject *parent = nullptr);

    virtual int sendCmd(QByteArray &ret);

    quint8 dtcStatusMask() const;
    void setDtcStatusMask(const quint8 &dtcStatusMask);

    SUB_FUNCTION_TYPE subFunction() const;
    void setSubFunction(const SUB_FUNCTION_TYPE &subFunction);

private:
    SUB_FUNCTION_TYPE m_subFunction;
    quint8 m_dtcStatusMask;
    quint8 m_snapshotRecordNumber;
    quint8 m_storedDataRecordNumber;
    quint8 m_extDataRecord;
    quint8 m_dtcSeverityMask;
    QByteArray m_dtcMaskRecord;    
    quint8 m_memSelection;
    quint8 m_functionalGroupIdentifier;

    // UdsServiceObject interface
protected:
    virtual void updateRawData() override;

    // UdsServiceObject interface
public:
    virtual void setRawData(const QByteArray &rawData) override;
    quint8 snapshotRecordNumber() const;
    void setSnapshotRecordNumber(const quint8 &snapshotRecordNumber);
    QByteArray dtcMaskRecord() const;
    void setDtcMaskRecord(const QByteArray &dtcMaskRecord);
    quint8 storedDataRecordNumber() const;
    void setStoredDataRecordNumber(const quint8 &storedDataRecordNumber);
    quint8 extDataRecord() const;
    void setExtDataRecord(const quint8 &extDataRecord);
    quint8 dtcSeverityMask() const;
    void setDtcSeverityMask(const quint8 &dtcSeverityMask);
    quint8 memSelection() const;
    void setMemSelection(const quint8 &memSelection);
    quint8 functionalGroupIdentifier() const;
    void setFunctionalGroupIdentifier(const quint8 &functionalGroupIdentifier);
};

// # $2F Input/Output Control By Identifier
class UdsInputOutputControlByIdentifier : public UdsServiceObject
{
    Q_OBJECT
public:
    UdsInputOutputControlByIdentifier(UDSClient *client, UdsServiceObject *parent = nullptr);

    // UdsServiceObject interface
public:
    virtual int sendCmd(QByteArray &ret) override;

    quint16 dataIdentifier() const;
    void setDataIdentifier(const quint16 &dataIdentifier);

    bool ioControlParameter() const;
    void setIoControlParameter(bool ioControlParameter);

    quint8 controlOptionRecord() const;
    void setControlOptionRecord(const quint8 &controlOptionRecord);

    QByteArray controlState() const;
    void setControlState(const QByteArray &controlState);

    virtual void setRawData(const QByteArray &rawData) override;

    QByteArray controlEnableMask() const;
    void setControlEnableMask(const QByteArray &controlEnableMask);

    bool addControlMask() const;
    void setAddControlMask(bool addControlMask);

private:
    quint16 m_dataIdentifier;
    bool m_ioControlParameter;
    bool m_addControlMaskEnabled;
    qint8 m_controlOptionRecord;
    QByteArray m_controlState;
    QByteArray m_controlEnableMask;

protected:
    virtual void updateRawData() override;

};

// "$31 - Routine Control"
class UdsRoutineControl : public UdsServiceObject {
    Q_OBJECT
public:
    explicit UdsRoutineControl(UDSClient *client, UdsServiceObject *parent = nullptr);

    virtual int sendCmd(QByteArray &ret) override;
    virtual void setRawData(const QByteArray &rawData) override;

    quint16 routineIdentifier() const;
    void setRoutineIdentifier(const quint16 &routineIdentifier);

    quint8 subFunction() const;
    void setSubFunction(const quint8 &subFunction);

    QByteArray routineControlOptionRecord() const;
    void setRoutineControlOptionRecord(const QByteArray &routineControlOptionRecord);

protected:
    virtual void updateRawData() override;
private:
    quint8 m_subFunction;
    quint16 m_routineIdentifier;    
    QByteArray m_routineControlOptionRecord;

};

// "$34 - Request Download"
class UdsRequestDownload : public UdsServiceObject
{
    Q_OBJECT
public:
    explicit UdsRequestDownload(UDSClient *client, UdsServiceObject *parent = nullptr);
    virtual int sendCmd(QByteArray &ret) override;
    QByteArray requestBytes() const;
    void setRequestBytes(const QByteArray &requestBytes);

    virtual void setRawData(const QByteArray &rawData) override;

    quint8 dataFormatIdentifier() const;
    void setDataFormatIdentifier(const quint8 &dataFormatIdentifier);

    quint8 addressAndLengthFormatIdentifier() const;
    void setAddressAndLengthFormatIdentifier(const quint8 &addressAndLengthFormatIdentifier);

    QByteArray memoryAddress() const;
    void setMemoryAddress(const QByteArray &memoryAddress);

    QByteArray memorySize() const;
    void setMemorySize(const QByteArray &memorySize);

protected:
    void updateRawData() override;
private:
    QByteArray m_requestBytes;
    quint8 m_dataFormatIdentifier;
    quint8 m_addressAndLengthFormatIdentifier;
    QByteArray m_memoryAddress;
    QByteArray m_memorySize;
};

// "$35 - Request Upload"
class UdsRequestUpload : public UdsServiceObject
{
    Q_OBJECT
public:
    explicit UdsRequestUpload(UDSClient *client, UdsServiceObject *parent = nullptr);
    virtual int sendCmd(QByteArray &ret) override;

    QByteArray requestBytes() const;
    void setRequestBytes(const QByteArray &requestBytes);

    virtual void setRawData(const QByteArray &rawData) override;

protected:
    void updateRawData() override;
private:
    QByteArray m_requestBytes;
};

// "$36 - Transfer Data"
class UdsTransferData : public UdsServiceObject
{
    Q_OBJECT
public:
    explicit UdsTransferData(UDSClient *client, UdsServiceObject *parent = nullptr);
    virtual int sendCmd(QByteArray &ret) override;

    virtual void setRawData(const QByteArray &rawData) override;

    QByteArray requestBytes() const;
    void setRequestBytes(const QByteArray &requestBytes);

    quint8 blockSequence() const;
    void setBlockSequence(const quint8 &blockSequence);

    QByteArray payLoadData() const;
    void setPayLoadData(const QByteArray &payLoadData);

protected:
    void updateRawData() override;
private:
    QByteArray m_requestBytes;
    quint8 m_blockSequence;
    QByteArray m_payLoadData;
};

// "$37 - Request Transfer Exit"
class UdsReqTransferExit : public UdsServiceObject
{
    Q_OBJECT
public:
    explicit UdsReqTransferExit(UDSClient *client, UdsServiceObject *parent = nullptr);
    virtual int sendCmd(QByteArray &ret);
    virtual void setRawData(const QByteArray &rawData) override;

    QByteArray requestBytes() const;
    void setRequestBytes(const QByteArray &requestBytes);

protected:
    virtual void updateRawData() override;
private:
    QByteArray m_requestBytes;
};

// "$FE - Delay Service"
class UdsDelayService : public UdsServiceObject
{
    Q_OBJECT
public:
    explicit UdsDelayService(UDSClient *client, UdsServiceObject *parent = nullptr);

    virtual int sendCmd(QByteArray &ret);
    virtual void setRawData(const QByteArray &rawData) override;

    quint32 delayMs() const;
    void setDelayMs(const quint32 &delayMs);

protected:
    virtual void updateRawData() override;
private:
    quint32 m_delayMs = 0;
};

// "$FF - Customize Service"
class UdsCustomizedService : public UdsServiceObject
{
    Q_OBJECT
public:
    explicit UdsCustomizedService(UDSClient *client, UdsServiceObject *parent = nullptr);
    virtual int sendCmd(QByteArray &ret);
    void setRawData(const QByteArray &rawData);
};

//# User Jobs
class UdsRootService : public UdsServiceObject
{
    Q_OBJECT
public:
    explicit UdsRootService(UDSClient *udsClient, UdsServiceObject *parent = nullptr);
    ~UdsRootService();
    int row(UdsServiceObject * service = nullptr) const;
    int rowCount() const;
    UdsServiceObject *child(int index);
    void addService(UdsServiceObject *);
    void deleteService(UdsServiceObject *service);
    UdsServiceObject *deleteService(int index);
    void insertService(int position, UdsServiceObject *service);
    int indexOfService(UdsServiceObject *service);
    QList<UdsServiceObject *> *getChildList();
    void setRequestID(quint32 reqId);
    void setResponseID(quint32 resId);
    int getServiceIndex(UdsServiceObject *service);
    virtual QVariant data(int column) const;
private:
    void initServiceInfo();
    QHash<QString, ServiceType> m_serviceInfo;
    UdsAddServiceItem *m_addServiceItem;
    QList<UdsServiceObject *> m_children;
};

//# Add Service button
//class UdsAddServiceItem : public UdsServiceObject
//{
//    Q_OBJECT
//public:
//    explicit UdsAddServiceItem(UDSClient *udsClient, UdsServiceObject *parent = nullptr);
//    ~UdsAddServiceItem();
//    virtual QVariant data(int column) const;
//};

//# Write Data By Identifier Function Block
struct DIDData {
      quint16 id;
      QByteArray data;
};


class UdsWriteDIDsFunctionBlock : public UdsServiceObject
{
    Q_OBJECT
public:
    explicit UdsWriteDIDsFunctionBlock(UDSClient *udsClient, UdsServiceObject *parent = nullptr);
    ~UdsWriteDIDsFunctionBlock();

    QList<DIDData> didList() const;
    void setDidList(const QList<DIDData> &didList);
    void clearDidList();
    void removeDidAt(int row);

    virtual int sendCmd(QByteArray &ret) override;
    virtual void setRawData(const QByteArray &rawData) override;
protected:
    virtual void updateRawData() override;

private:
    QList<DIDData> m_didList;
};

//# Security Access Function Block
class UdsSecurityAccessFuncBlock : public UdsServiceObject {
    Q_OBJECT
public:

    enum VKeyGenResultEx
    {
      KGRE_Ok = 0,
      KGRE_BufferToSmall = 1,
      KGRE_SecurityLevelInvalid = 2,
      KGRE_VariantInvalid = 3,
      KGRE_UnspecifiedError = 4
    };


    typedef VKeyGenResultEx (*calculateKey)(
            const unsigned char* ipSeedArray,          /* Array for the seed [in] */
            unsigned int iSeedArraySize,               /* Length of the array for the seed [in] */
            const unsigned int iSecurityLevel,         /* Security level [in] */
            const char* ipVariant,                     /* Name of the active variant [in] */
            unsigned char* iopKeyArray,                /* Array for the key [in, out] */
            unsigned int iMaxKeyArraySize,             /* Maximum length of the array for the key [in] */
            unsigned int& oActualKeyArraySize);         /* Length of the key [out] */
    //typedef void (*calculateKey)(char *, const char *);

    explicit UdsSecurityAccessFuncBlock(UDSClient *udsClient, UdsServiceObject *parent = nullptr);
    ~UdsSecurityAccessFuncBlock();

    virtual int sendCmd(QByteArray &ret) override;

    QByteArray dataRecord() const;
    void setDataRecord(const QByteArray &dataRecord);

    QByteArray key() const;
    void setKey(const QByteArray &key);

    virtual void setRawData(const QByteArray &rawData) override;
    QString scriptFileName() const;
    int setScriptFileName(const QString &scriptFileName);

    virtual void setRequestID(quint32 reqId) override;
    virtual void setResponseID(quint32 resId) override;

    quint8 reqSeedType() const;
    void setReqSeedType(const quint8 &reqSeedType);

    quint8 sendKeyType() const;
    void setSendKeyType(const quint8 &sendKeyType);

    bool isManual() const;
    void setIsManual(bool isManual);

    virtual void setSuppressPosRspMsgIndicationBit(bool) override;
    virtual bool getSuppressPosRspMsgIndicationBit() const override;
protected:
    virtual void updateRawData() override;
private:
    bool increaseIndexByLen(quint8 &index, quint8 step, quint8 contenLen, const QByteArray &rawData);
    bool m_isManual;
    UdsSecurityAccess *m_reqSeedService;
    UdsSecurityAccess *m_sendKeyService;
    QString m_scriptFileName;
    QLibrary m_lib;
    calculateKey m_calculateKeyFunc = nullptr;

};

struct DownloadContent {
    quint8 dataFormatIdentifier;
    quint8 addressIdentifier;
    QByteArray memAddress;
    QByteArray memSize;
    QByteArray data;
    QString fileName;
};
//# Download Function Block
class UdsDownloadFuncBlock : public UdsServiceObject
{
    Q_OBJECT
public:
    explicit UdsDownloadFuncBlock(UDSClient *udsClient, UdsServiceObject *parent = nullptr);
    ~UdsDownloadFuncBlock();

    virtual int sendCmd(QByteArray &ret) override;
    quint8 dataFormatIdentifier() const;
    void setDataFormatIdentifier(const quint8 &dataFormatIdentifier);
    quint8 addressAndLengthFormatIdentifier() const;
    void setAddressAndLengthFormatIdentifier(const quint8 &addressAndLengthFormatIdentifier);
    QByteArray memoryAddress() const;
    void setMemoryAddress(const QByteArray &memoryAddress);
    QByteArray memorySize() const;
    void setMemorySize(const QByteArray &memorySize);
    QString fileName() const;
    void setFileName(const QString &fileName);

    virtual void setRawData(const QByteArray &rawData) override;
    virtual void setRequestID(quint32 reqId) override;
    virtual void setResponseID(quint32 resId) override;
signals:
    void sigCurrTransferDataProgress(int value);
protected:
    int transferData(const DownloadContent* downloadinfo, int maxNumberOfBlockLength);
    int transferData(QString binFileName, int maxNumberOfBlockLength);
    int parsemaxNumberOfBlockLength(QByteArray &ret);
    int requestDownload(const DownloadContent *pdownloadInfo, QByteArray &ret);
    int transferExit(QByteArray &ret);
    void handleCurrentProcess(const QFile &file, quint64 &prePos, const quint64 &totalSize);
    int parseFileToDownloadInfo(const QString &fileName);
    void clearDownloadList();
    void handleCurrentProcess(int sizeSended);
    UdsRequestDownload *m_reqDownloadService;
    UdsTransferData *m_transferDataService;
    UdsReqTransferExit *m_reqTransferExitService;

    QString m_fileName;

    // support s19 file format
    bool m_s19Format = false;
    QVector<DownloadContent*> m_downloadInfo;
    SrecFile *m_pFullSrecordFile;
    virtual void updateRawData() override;
    QProcess *m_process = nullptr;

    quint64 m_totalSize = 0;
    quint64 m_curPos = 0;
    quint64 m_sizeAccumulated = 0;
};
#endif // UDSSERVICEOBJECT_H
