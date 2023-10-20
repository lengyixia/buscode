#include "udsserviceobject.h"
#include <QDebug>
#include <QHashIterator>
#include <QLibrary>
#include "udsservicefactory.h"
#include "utils.h"
#include <QMessageBox>
#include <QFileInfo>
#include <QTimer>

/// @date: 2023.08.30 change by name
/// @brief:

ServiceObject::ServiceObject(QString name, ServiceType type, ServiceObject *parent)
    :m_serviceName(name),
     m_serviceType(type),
     m_parent(parent),
     QObject(parent),
     m_isLongTimeRunningService(false),
     m_curProgress(0)
{

}

QString ServiceObject::serviceName() const
{
    return m_serviceName;
}

void ServiceObject::setServiceName(const QString &serviceName)
{
    m_serviceName = serviceName;
}

QByteArray ServiceObject::getRawData() const
{
    return m_rawData;
}

void ServiceObject::setRawData(const QByteArray &value)
{
    m_rawData = value;
}

ServiceType ServiceObject::getType() const
{
    return m_serviceType;
}

void ServiceObject::setType(const ServiceType &type)
{
    m_serviceType = type;
}

ServiceObject *ServiceObject::getParent() const
{
    return m_parent;
}

void ServiceObject::setParent(ServiceObject *parent)
{
    m_parent = parent;
}

QString ServiceObject::state() const
{
    /*
     * STOPPED,
        RUNNING,
        SUCCESSED,
        FAILED
     */
    if (m_serviceState == STOPPED) {
        return "Stopped";
    } else if (m_serviceState == RUNNING) {
        return "Running";
    } else if (m_serviceState == SUCCESSED) {
        return "Successed";
    } else if (m_serviceState == FAILED) {
        return "FAILED";
    }
    return QString();
}

bool ServiceObject::isEnabled() const
{
    return m_isEnabled;
}

void ServiceObject::setEnabled(bool isEnabled)
{
    m_isEnabled = isEnabled;
}

QVariant ServiceObject::data(int column) const
{
    if (column == 0) {
        return QVariant(serviceName());
    } else if (column == 1) {
        switch (m_serviceState) {
        case RUNNING:
            if (m_isLongTimeRunningService) {
                return QVariant(QString("%1%").arg(m_curProgress));
            }
            return QVariant(QString("Running"));
        case STOPPED:
            return QVariant(QString("Stopped"));
        case SUCCESSED:
            return QVariant(QString("Successed"));
        case FAILED:
            return QVariant(QString("Failed"));
        default:
            return QVariant(QString("unkonwn"));
        }
    } else {
        return QVariant();
    }
}


GroupServiceObject::GroupServiceObject(QString name, quint32 interval, ServiceObject *parent)
    : ServiceObject(name, ServiceGroup, parent),
      m_serviceIntervals(interval)
{

}

GroupServiceObject::~GroupServiceObject()
{
    qDeleteAll(m_serviceList);
}

//void GroupServiceObject::initNewServiceButton()
//{
//    m_serviceList.clear();
//    UdsServiceObject *service = new UdsServiceObject(Q_NULLPTR, "", "New Service", ServiceMenu);
//    m_serviceList.append(service);
//    qInfo() << __func__ << m_serviceList.size();
//}

int GroupServiceObject::sendCmd(QByteArray &ret)
{
    qInfo() << __func__ << " " << __LINE__;
    // start send information
    for (auto service : m_serviceList) {
        QByteArray ret;
        service->sendCmd(ret);
    }
    // end send information
    return 0;
}

void GroupServiceObject::addService(UdsServiceObject *service)
{
    service->setParent(this);
    m_serviceList.insert(m_serviceList.size() - 1, service);
}

void GroupServiceObject::insertService(int position, UdsServiceObject *service)
{
    m_serviceList.insert(position, service);
}

void GroupServiceObject::removeService(UdsServiceObject *service)
{
    m_serviceList.removeAll(service);
}

int GroupServiceObject::serviceIntervals() const
{
    return m_serviceIntervals;
}

void GroupServiceObject::setServiceIntervals(int serviceIntervals)
{
    m_serviceIntervals = serviceIntervals;
}

UdsServiceObject *GroupServiceObject::serviceAt(int row)
{
    if (row >= m_serviceList.size()) {
        return Q_NULLPTR;
    }
    return m_serviceList.at(row);
}

int GroupServiceObject::size()
{
    qInfo() << __func__;
    return m_serviceList.size();
}

void GroupServiceObject::serviceUpdateStateAndSendLogBeforeSendCmd(ServiceObject *service)
{

}

void GroupServiceObject::serviceUpdateStateAndSendLogAfterSendCmd(QByteArray &ret, int &state, ServiceObject *service, bool isCallingBySelf)
{

}


QSharedPointer<UdsTesterPresentCyclic> UdsServiceObject::m_testerPresentCyclic = QSharedPointer<UdsTesterPresentCyclic>(new UdsTesterPresentCyclic);
//UdsServiceObject
UdsServiceObject::UdsServiceObject(UDSClient *client, QString nameHead, QString name, ServiceType type, ServiceObject *parent)
    : ServiceObject(name, type, parent),
      m_fixedNameHead(nameHead),
      m_serviceId(static_cast<quint8>(type)),
      m_client(client),
      m_phyRequest(true)
{
    if (m_serviceType != WriteDataByIDFuncBlock \
            && m_serviceType != SecurityAccessFunctionBlock \
            && m_serviceType != DownloadFunctionBlock \
            && serviceName() != "TesterPresentCyclic") {
        if(m_client)
        connect(m_client, &UDSClient::negativePendingReceived,[&](const QByteArray &adu){
            if (m_serviceState == RUNNING) {
                handleNegativePending(adu);
            }
        });
    }
}

UdsServiceObject::~UdsServiceObject()
{

}

quint32 UdsServiceObject::getRequestID() const
{
    return m_requestID;
}

quint32 UdsServiceObject::getResponseID() const
{
    return m_responseID;
}

void UdsServiceObject::setRequestID(quint32 reqId)
{
    m_requestID = reqId;
}

void UdsServiceObject::setResponseID(quint32 resId)
{
    m_responseID = resId;
}

void UdsServiceObject::setSuppressPosRspMsgIndicationBit(bool state)
{
    m_suppressPosRspMsgIndicationBit = state;
    updateRawData();
}

bool UdsServiceObject::getSuppressPosRspMsgIndicationBit() const
{
    return m_suppressPosRspMsgIndicationBit;
}

void UdsServiceObject::handleNegativePending(const QByteArray &adu)
{
    UdsLogFormat negativePendingLogItem;
    negativePendingLogItem.service = this;
    negativePendingLogItem.timestamp = QDateTime::currentDateTime();
    negativePendingLogItem.dir = RECEIVE;
    negativePendingLogItem.state = (int)UDSReply::NegativePending;
    negativePendingLogItem.serviceId = static_cast<quint8>(getType());
    negativePendingLogItem.data = adu;
    negativePendingLogItem.reqResId = getResponseID();
    negativePendingLogItem.noResponseRequested = getSuppressPosRspMsgIndicationBit();
    emit sigServiceLog(negativePendingLogItem);
}

ServiceObject::ServiceState ServiceObject::serviceState() const
{
    return m_serviceState;
}

void ServiceObject::setServiceState(const ServiceObject::ServiceState &serviceState)
{
    m_serviceState = serviceState;
}

bool UdsServiceObject::getPhyRequest() const
{
    return m_phyRequest;
}

void UdsServiceObject::setPhyRequest(bool phyRequest)
{
    m_phyRequest = phyRequest;
}

//QString UdsServiceObject::serviceName() const
//{
//    return m_fixedNameHead + ServiceObject::serviceName();
//}

void UdsServiceObject::serviceUpdateStateAndSendLogBeforeSendCmd(ServiceObject *service)
{
    if (service == nullptr) {
        service = this;
    }

    UdsServiceObject *udsService = qobject_cast<UdsServiceObject*>(service);
    if (udsService == nullptr) {
        return;
    }
    UdsLogFormat txLogItem;
    txLogItem.service = udsService;
    txLogItem.timestamp = QDateTime::currentDateTime();
    txLogItem.dir = SEND;    
    txLogItem.state = (int)UDSReply::NoError;
    txLogItem.serviceId = static_cast<quint8>(udsService->getType());
    txLogItem.data = service->getRawData();
    txLogItem.reqResId = udsService->getRequestID();
    emit sigServiceLog(txLogItem);
    setServiceState(RUNNING);
}

void UdsServiceObject::serviceUpdateStateAndSendLogAfterSendCmd(QByteArray &ret, int &state, ServiceObject *service, bool isCallingBySelf)
{
    if (service == nullptr) {
        service = this;
    }

    UdsServiceObject *udsService = qobject_cast<UdsServiceObject*>(service);
    if (udsService == nullptr) {
        return;
    }

    UdsLogFormat rxLogItem;
    rxLogItem.service = udsService;
    rxLogItem.timestamp = QDateTime::currentDateTime();
    rxLogItem.dir = RECEIVE;
    rxLogItem.state = state;
    rxLogItem.serviceId = static_cast<quint8>(service->getType());
    rxLogItem.data = ret;
    rxLogItem.reqResId = udsService->getResponseID();
    rxLogItem.noResponseRequested = udsService->getSuppressPosRspMsgIndicationBit();
    /*
     * state : Timeout
     *      physical Request : send signal
     *      functional Request: no send signal (state = No Error)
     * state : No Error
     *      Positive Resposne:
     *          physical Request: send signal
     *          function Request: send signal
     *      Negative Response:
     *          physical Request: protocol error, send signal
     *          physical Request: protocol error, send signal
     *
     */
    if (state == static_cast<int>(UDSReply::TimeoutError)) {
        if (m_phyRequest) {
            emit sigServiceLog(rxLogItem);
        } else {
            // no send signal
            state = static_cast<int>(UDSReply::NoError);
        }
    } else {
        //handle negative response
        handleNegativeResponseState(ret, state); // TODO change name
        rxLogItem.state = state;
        emit sigServiceLog(rxLogItem);
    }

    if (state == static_cast<int>(UDSReply::NoError)) {
        setServiceState(SUCCESSED);
    } else {
        setServiceState(FAILED);
    }

    UdsTesterPresentCyclic *testerPresent = m_testerPresentCyclic.data();
    if (!isCallingBySelf && testerPresent->isEnabled() && testerPresent->isTimeOut()) {
        if (m_client != nullptr) {
            serviceUpdateStateAndSendLogBeforeSendCmd(testerPresent);
            QByteArray ret;
            int state = m_client->request(testerPresent->getRequestID(), testerPresent->getRawData(), ret, testerPresent->getSuppressPosRspMsgIndicationBit());
            serviceUpdateStateAndSendLogAfterSendCmd(ret, state, testerPresent, true);
        }
    }
}

int UdsServiceObject::sendCyclicTesterPresentOnce()
{
    int state = 0;

    qInfo() << "send once";
    UdsTesterPresentCyclic *testerPresent = m_testerPresentCyclic.data();
    if (testerPresent->isEnabled()) {
        if (m_client != nullptr) {
            serviceUpdateStateAndSendLogBeforeSendCmd(testerPresent);
            QByteArray ret;
            state = m_client->request(testerPresent->getRequestID(), testerPresent->getRawData(), ret, testerPresent->getSuppressPosRspMsgIndicationBit());
            serviceUpdateStateAndSendLogAfterSendCmd(ret, state, testerPresent, true);
        }
    }

    return state;
}

void UdsServiceObject::handleNegativeResponseState(const QByteArray &ret, int &state)
{
    if ((ret.size() >= 3) \
            && (ret.at(0) == UDS_NEGATIVE_RESPONSE_SID) \
            && (state == static_cast<int>(UDSReply::NoError))) {
        state = static_cast<int>(UDSReply::ProtocolError);
    }
}

bool UdsServiceObject::isReqIdCustomized() const
{
    return reqIdCustomized;
}

void UdsServiceObject::setReqIdCustomized(bool newReqIdCustomized)
{
    reqIdCustomized = newReqIdCustomized;
}

//UdsEcuReset
UdsEcuReset::UdsEcuReset(UDSClient *client, UdsServiceObject *parent)
    : UdsServiceObject(client, QString("$11 - "), QString("ECUReset"), ECU_RESET, parent),
      m_resetType(ISOSAEReserved)
{
    updateRawData();
}

void UdsEcuReset::setResetType(quint8 type)
{
    m_resetType = static_cast<ResetType>(type);
    updateRawData();
}

quint8 UdsEcuReset::getResetType() const
{
    return static_cast<quint8>(m_resetType);
}

int UdsEcuReset::sendCmd(QByteArray &ret)
{   
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state =  m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    UdsServiceObject::serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

void UdsEcuReset::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    quint8 subFunction = 0;
    quint8 resetType = static_cast<quint8>(m_resetType);
    subFunction = resetType & 0x7F;
    if (m_suppressPosRspMsgIndicationBit) {
        subFunction |= 0x80;
    }
    m_rawData.append(subFunction);
}

void UdsEcuReset::setRawData(const QByteArray &rawData)
{
    if (rawData.size() != 2) {
        return;
    }
    quint8 resetType = rawData.at(1);
    m_suppressPosRspMsgIndicationBit = ((resetType & 0x80) != 0) ? true : false;
    m_resetType = static_cast<ResetType>(resetType & 0x7F);
}

//UdsAddServiceItem
//UdsAddServiceItem::UdsAddServiceItem(UDSClient *udsClient, UdsServiceObject *parent)
//    :UdsServiceObject(udsClient, QString(), QString("+ New Service"), ADD_NEW_SERVICE, parent)
//{

//}

//UdsAddServiceItem::~UdsAddServiceItem()
//{

//}

//QVariant UdsAddServiceItem::data(int column) const
//{
//    if (column == 0) {
//        return QVariant(serviceName());
//    } else {
//        return QVariant();
//    }
//}


//UdsRootService
UdsRootService::UdsRootService(UDSClient *udsClient, UdsServiceObject *parent)
    : UdsServiceObject(udsClient, QString(), QString("User Jobs"), USER_JOBS, parent)
{
    //m_addServiceItem = new UdsAddServiceItem(udsClient);
    //m_children.append(m_addServiceItem);
}

UdsRootService::~UdsRootService()
{
    qDeleteAll(m_children);
}

int UdsRootService::row(UdsServiceObject *service) const
{
    if (service) {
        return m_children.indexOf(service);
    } else {
        return 0;
    }
}

int UdsRootService::rowCount() const
{
    return m_children.size();
}

UdsServiceObject *UdsRootService::child(int index)
{
    if (index >= 0 && index < m_children.size()) {
        return m_children.value(index);
    } else {
        return nullptr;
    }
}

void UdsRootService::addService(UdsServiceObject *service)
{
    m_children.insert(m_children.size() - 1, service);
}

void UdsRootService::deleteService(UdsServiceObject *service)
{
    m_children.removeOne(service);
}

UdsServiceObject *UdsRootService::deleteService(int index)
{
    return m_children.takeAt(index);
}

int UdsRootService::indexOfService(UdsServiceObject *service)
{
    return m_children.indexOf(service);
}

void UdsRootService::insertService(int position, UdsServiceObject *service)
{
    m_children.insert(position, service);
}

QList<UdsServiceObject *> *UdsRootService::getChildList()
{
    return &m_children;
}

void UdsRootService::setRequestID(quint32 reqId)
{
    for (auto item : m_children) {
        if (item->getPhyRequest())
            item->setRequestID(reqId);
    }
}

void UdsRootService::setResponseID(quint32 resId)
{
    for (auto item : m_children) {
        if (item->getPhyRequest())
            item->setResponseID(resId);
    }
}

int UdsRootService::getServiceIndex(UdsServiceObject *service)
{
    int index = -1;
    for (int i = 0; i < m_children.size(); i++) {
        if (service == m_children.at(i)) {
            index = i;
            break;
        }
    }
    return index;
}

QVariant UdsRootService::data(int column) const
{
    if (column == 0) {
        return QVariant(serviceName());
    } else {
        return QVariant();
    }
}

// $10 - Diagnostic Session Control
UdsDiagSessionCtrl::UdsDiagSessionCtrl(UDSClient *udsClient, UdsServiceObject *parent)
    : UdsServiceObject(udsClient, QString("$10 - "), QString("Diagnostic Session Control"), DiagSessionCtrl, parent)
    , m_sessionType(DefaultSession)

{
    updateRawData();
}

void UdsDiagSessionCtrl::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    quint8 subFunction = 0;
    quint8 sessionType = static_cast<quint8>(m_sessionType);
    subFunction = sessionType & 0x7F;
    if (m_suppressPosRspMsgIndicationBit) {
        subFunction |= 0x80;
    }
    m_rawData.append(subFunction);
}

void UdsDiagSessionCtrl::setSessionType(quint8 type)
{
    m_sessionType = static_cast<SessionType>(type);
    updateRawData();
}

quint8 UdsDiagSessionCtrl::getSessionType() const
{
    return static_cast<quint8>(m_sessionType);
}

int UdsDiagSessionCtrl::sendCmd(QByteArray &ret)
{
    //return m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state =  m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

void UdsDiagSessionCtrl::setRawData(const QByteArray &rawData)
{
    if (rawData.size() < 2) {
        return;
    }

    quint8 subFunction = rawData.at(1);

    m_suppressPosRspMsgIndicationBit = ((subFunction & 0x80) != 0) ? true : false;
    m_sessionType = static_cast<SessionType>(subFunction & 0x7F);
    updateRawData();
}

UdsSecurityAccess::UdsSecurityAccess(UDSClient *udsClient, UdsServiceObject *parent)
    : UdsServiceObject(udsClient, QString("$27 - "), QString("Security Access"), SecurityAccess, parent)
    ,m_accessType(1)
    ,m_seedSize(0)
    ,m_keySize(0)
{
    updateRawData();
}

void UdsSecurityAccess::setKeyData(const QByteArray &key)
{
    m_keyData = key;
    updateRawData();
}

void UdsSecurityAccess::setKeySize(quint8 size)
{
    m_keySize = size;
    updateRawData();
}

void UdsSecurityAccess::setAccessType(quint8 accessType)
{
    m_accessType = accessType;
    updateRawData();
}

void UdsSecurityAccess::setSeedSize(quint8 size)
{
    m_seedSize = size;
    updateRawData();
}

QByteArray UdsSecurityAccess::getKeyData() const
{
    return m_keyData;
}

quint8 UdsSecurityAccess::getKeySize() const
{
    return m_keySize;
}

quint8 UdsSecurityAccess::getAccessType() const
{
    return m_accessType;
}

quint8 UdsSecurityAccess::getSeedSize() const
{
    return m_seedSize;
}

int UdsSecurityAccess::sendCmd(QByteArray &ret)
{  
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state =  m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

void UdsSecurityAccess::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    quint8 accessType = m_suppressPosRspMsgIndicationBit ? (m_accessType | (1 << 7)) : (m_accessType & ~(1 << 7));
    m_rawData.append(accessType);
    if ((m_accessType % 2) == 0) {
        m_rawData.append(m_keyData);
    } else {
        m_rawData.append(m_dataRecord);
    }
}

QByteArray UdsSecurityAccess::getDataRecord() const
{
    return m_dataRecord;
}

void UdsSecurityAccess::setDataRecord(const QByteArray &dataRecord)
{
    m_dataRecord = dataRecord;
    updateRawData();
}

void UdsSecurityAccess::setRawData(const QByteArray &rawData)
{
    if (rawData.size() < 2) {
        return;
    }
    quint8 accessType = rawData.at(1);

    m_suppressPosRspMsgIndicationBit = ((accessType & 0x80) != 0) ? true : false;
    m_accessType = accessType & 0x7F;
    if (accessType == 0) {
        return;
    }

    if ((accessType % 2) == 0) {
        m_keyData = rawData.right(rawData.size() - 2);
    } else {
        m_dataRecord = rawData.right(rawData.size() - 2);
    }
    updateRawData();
}

UdsCommunicationCtrl::UdsCommunicationCtrl(UDSClient *udsClient, UdsServiceObject *parent)
    :UdsServiceObject(udsClient, QString("$28 - "), QString("Communication Control"), CommunicationCtrl, parent),
      m_controlType(EnableRxAndTx),
      m_communicationType(0)
{
    updateRawData();
}

void UdsCommunicationCtrl::setControlType(quint8 type)
{
    qDebug() << "set control type:" << type;
    m_controlType = static_cast<ControlType>(type);
    updateRawData();
}

quint8 UdsCommunicationCtrl::getControlType() const
{
    qDebug() << "control Type enum:" << m_controlType;
    return static_cast<quint8>(m_controlType);
}

void UdsCommunicationCtrl::setEnableNormalCommunication(bool checked)
{
    if (checked) {
        m_communicationType |= 1;
    } else {
        m_communicationType &= ~1;
    }
    updateRawData();
}

void UdsCommunicationCtrl::setEnableNetworkManagement(bool checked)
{
    if (checked) {
        m_communicationType |= (1 << 1);
    } else {
        m_communicationType &= ~(1 << 1);
    }
    updateRawData();
}

void UdsCommunicationCtrl::setNetWorkType(quint8 netWorkType)
{
    m_communicationType &= 0x0F;
    m_communicationType |= (netWorkType << 4);
    updateRawData();
}

quint8 UdsCommunicationCtrl::getCommunicationType() const
{
    return m_communicationType;
}

int UdsCommunicationCtrl::sendCmd(QByteArray &ret)
{
    //return m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state =  m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

void UdsCommunicationCtrl::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    quint8 subFunction = static_cast<quint8>(m_controlType);
    if (m_suppressPosRspMsgIndicationBit) {
        subFunction |= 0x80;
    } else {
        subFunction &= ~0x80;
    }
    m_rawData.append(subFunction);
    m_rawData.append(m_communicationType);
}

void UdsCommunicationCtrl::setRawData(const QByteArray &rawData)
{
    if (rawData.size() < 2) {
        return;
    }
    quint8 subFunction = rawData.at(1);
    m_suppressPosRspMsgIndicationBit = ((subFunction & 0x80) != 0) ? true : false;

    m_controlType = static_cast<ControlType>(subFunction & 0x7F);

    qDebug() << "set controlType :" << subFunction;
    if (rawData.size() == 3) {
        m_communicationType = rawData.at(2);
    }

}

UdsTesterPresent::UdsTesterPresent(UDSClient *udsClient, UdsServiceObject *parent)
    :UdsServiceObject(udsClient, QString("$3E - "), QString("Tester Present"), TesterPresent, parent),
      m_subFunction(0)
{
    updateRawData();
}

UdsTesterPresent::~UdsTesterPresent()
{

}

void UdsTesterPresent::setSubFunction(quint8 subfunction)
{
    m_subFunction = subfunction;
    updateRawData();
}

quint8 UdsTesterPresent::getSubFunction() const
{
    return m_subFunction;
}

int UdsTesterPresent::sendCmd(QByteArray &ret)
{
    //return m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state =  m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

void UdsTesterPresent::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    if (m_suppressPosRspMsgIndicationBit) {
        m_rawData.append(m_subFunction | 0x80);
    } else {
        m_rawData.append(m_subFunction);
    }
}

void UdsTesterPresent::setRawData(const QByteArray &rawData)
{
    if (rawData.isNull() || rawData.size() != 2) {
        return;
    }
    quint8 subFunction = rawData.at(1);
    m_suppressPosRspMsgIndicationBit = ((subFunction & 0x80) != 0) ? true : false;

    m_subFunction = subFunction & 0x7F;
    updateRawData();
}

UdsTesterPresentCyclic::UdsTesterPresentCyclic(UDSClient *client, UdsServiceObject *parent)
    : UdsServiceObject(client, QString("$3E - "), QString("TesterPresentCyclic"), TesterPresent, parent),
      m_subFunction(0)
{
    setEnabled(false);
    setSubFunction(0);
    m_timer = new QTimer(this);
    m_timer->setSingleShot(true);
    connect(m_timer, &QTimer::timeout, this, &UdsTesterPresentCyclic::testerPresentTimeout);
}

int UdsTesterPresentCyclic::sendCmd(QByteArray &ret)
{
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state = m_client->sendRequestNoResponse(m_requestID, m_payLoadData);
//    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    state = UDSReply::NoError;
    return state;
}

bool UdsTesterPresentCyclic::isTimeOut()
{   

    if (m_isTimeout) {
        m_isTimeout = false;
        QMetaObject::invokeMethod(m_timer, "start",
                                  Qt::QueuedConnection);
        return true;
    }
    return m_isTimeout;
}

void UdsTesterPresentCyclic::testerPresentTimeout()
{
    m_isTimeout = true;
}

quint8 UdsTesterPresentCyclic::getSubFunction() const
{
    return m_subFunction;
}

void UdsTesterPresentCyclic::setSubFunction(const quint8 &subFunction)
{
    m_subFunction = subFunction;
    updateRawData();
    qInfo()<<m_rawData.toHex(' ');
}

quint32 UdsTesterPresentCyclic::getInterval() const
{
    return m_interval;
}

void UdsTesterPresentCyclic::setInterval(const quint32 &value)
{
    m_interval = value;
    m_timer->setInterval(m_interval);
}

quint8 UdsTesterPresentCyclic::getPadding() const
{
    return m_padding;
}

void UdsTesterPresentCyclic::setPadding(const quint8 &padding)
{
    m_padding = padding;
    updateRawData();
}

bool UdsTesterPresentCyclic::getPaddingEnabled() const
{
    return m_paddingEnabled;
}

void UdsTesterPresentCyclic::setPaddingEnabled(bool paddingEnabled)
{
    m_paddingEnabled = paddingEnabled;
    updateRawData();
}

void UdsTesterPresentCyclic::startSend()
{
    m_timer->start();
}

void UdsTesterPresentCyclic::stopSend()
{
    m_timer->stop();
}

void UdsTesterPresentCyclic::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    if (m_suppressPosRspMsgIndicationBit) {
        m_rawData.append(m_subFunction | 0x80);
    } else {
        m_rawData.append(m_subFunction);
    }
}

void UdsTesterPresentCyclic::setRawData(const QByteArray &rawData)
{
    if (rawData.isNull() || rawData.size() != 2) {
        return;
    }
    quint8 subFunction = rawData.at(1);
    m_suppressPosRspMsgIndicationBit = ((subFunction & 0x80) != 0) ? true : false;

    m_subFunction = subFunction & 0x7F;
    updateRawData();
}


UdsReadDataByIdentifier::UdsReadDataByIdentifier(UDSClient *udsClient, UdsServiceObject *parent)
    :UdsServiceObject(udsClient, QString("$22 - "), QString("Read Data By Identifier"), ReadDataByID, parent)
{
    m_dataIdentifiers.clear();
    updateRawData();
}

void UdsReadDataByIdentifier::setDataIdentifiers(const QList<DIDInfo> &ids)
{
    m_dataIdentifiers = ids;
    updateRawData();
}

QList<DIDInfo> UdsReadDataByIdentifier::getDataIdentifiers() const
{
    return m_dataIdentifiers;
}

int UdsReadDataByIdentifier::sendCmd(QByteArray &ret)
{
    //return m_client->request(m_requestID, m_rawData, ret);
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state =  m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

void UdsReadDataByIdentifier::setRawData(const QByteArray &rawData)
{
    if (rawData.isNull() || rawData.isEmpty()) {
        return;
    }
    m_dataIdentifiers.clear();
    //0. service id
    //1 - 2: id 0
    //2 - 3: id 1
    DIDInfo didElement;
    quint8 id;
    quint16 identifier = 0;
    QByteArray data = rawData;
    QDataStream stream(&data, QIODevice::ReadOnly);
    stream >> id;
    for (int i = 0; i < (data.size() - 1) / 2; i++) {
        stream >> identifier;
        didElement.did = identifier;
        m_dataIdentifiers.append(didElement);
    }
    updateRawData();
}

QByteArray UdsReadDataByIdentifier::getRawData() const
{
    return m_rawData;
}

void UdsReadDataByIdentifier::updateRawData()
{
    m_rawData.clear();

    //m_rawData.append(m_serviceId);
    QDataStream stream(&m_rawData, QIODevice::WriteOnly);
    stream << m_serviceId;
    for (auto item : m_dataIdentifiers) {
        stream << item.did;
    }
}

UdsReadMemoryByAddress::UdsReadMemoryByAddress(UDSClient *udsClient, UdsServiceObject *parent)
    :UdsServiceObject(udsClient, QString("$23 - "), QString("Read Memory By Address"), ReadMemByAddr, parent),
      m_addressAndLengthFormatIdentifier(0x11),
      m_memorySizeLength(1),
      m_memoryAddrLength(1)
{
    updateRawData();
}

void UdsReadMemoryByAddress::setMemoryAddressLength(quint8 memAddrLen)
{

    //memoryAddrLength 0 - 3 bits of the addressAndLengthFormatIdentifier
    m_memoryAddrLength = memAddrLen;
    m_memoryAddrLength &= 0x0f;
    m_addressAndLengthFormatIdentifier &= 0xf0;
    m_addressAndLengthFormatIdentifier |= m_memoryAddrLength;
    qDebug() << "set m_memoryAddrLength:" << m_memoryAddrLength;
    updateRawData();
}

quint8 UdsReadMemoryByAddress::getMemoryAddressLength()
{
    qDebug() << "get m_memoryAddrLength:" << m_memoryAddrLength;
    return m_memoryAddrLength;
}

void UdsReadMemoryByAddress::setMemoryAddress(QByteArray &addr)
{
    m_memoryAddress = addr;
    qDebug() << "set m_memoryAddress:" << m_memoryAddrLength;
    updateRawData();
}

QByteArray UdsReadMemoryByAddress::getMemoryAddress() const
{
    return m_memoryAddress;
}

void UdsReadMemoryByAddress::setMemorySize(QByteArray &memSize)
{
    m_memorySize = memSize;
    qDebug() << "set m_memorySize:" << m_memorySize;
    updateRawData();
}

QByteArray UdsReadMemoryByAddress::getMemorySize() const
{
    return m_memorySize;
}

void UdsReadMemoryByAddress::setMemorySizeLen(quint8 sizeLen)
{
    //memorySize 4 - 7 bits of the addressAndLengthFormatIdentifier
    m_memorySizeLength = sizeLen;
    m_memorySizeLength &= 0x0f;
    m_addressAndLengthFormatIdentifier &= 0x0f;
    m_addressAndLengthFormatIdentifier |= (m_memorySizeLength << 4);
    updateRawData();
}

quint8 UdsReadMemoryByAddress::getMemorySizeLen()
{
    return m_memorySizeLength;
}

int UdsReadMemoryByAddress::sendCmd(QByteArray &ret)
{
    //return m_client->request(m_requestID, m_rawData, ret);
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state =  m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

void UdsReadMemoryByAddress::setRawData(const QByteArray &rawData)
{
    if (rawData.isNull() || rawData.isEmpty() || rawData.size() < 2) {
        return;
    }

    //0. service id
    //1. m_addressAndLengthFormatIdentifier
    //2. address
    //3. addressSize
    m_addressAndLengthFormatIdentifier = rawData.at(1);

    //calculate memaddrLength
    //calculate mem size
    m_memoryAddrLength = m_addressAndLengthFormatIdentifier & 0x0f;
    m_memorySizeLength = (m_addressAndLengthFormatIdentifier >> 4) & 0x0f;

    if (rawData.size() != (2 + m_memorySizeLength + m_memoryAddrLength)) {
        return;
    }

    //23 11 xx xx YY YY
    m_memoryAddress = rawData.mid(2, m_memoryAddrLength);
    m_memorySize = rawData.mid(2 + m_memoryAddrLength, m_memorySizeLength);

    m_rawData = rawData;
}

void UdsReadMemoryByAddress::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    m_rawData.append(m_addressAndLengthFormatIdentifier);

    for (int i = 0; i < m_memoryAddrLength - m_memoryAddress.size(); i++) {
        quint8 pad = 0x00;
        m_rawData.append(pad);
    }
    m_rawData.append(m_memoryAddress.right(m_memoryAddrLength));

    for (int i = 0; i < m_memorySizeLength - m_memorySize.size(); i++) {
        quint8 pad = 0x00;
        m_rawData.append(pad);
    }
    m_rawData.append(m_memorySize.right(m_memorySizeLength));
}

//"$19 - Read DTC Information"
UdsReadDTCInformation::UdsReadDTCInformation(UDSClient *udsClient, UdsServiceObject *parent)
    :UdsServiceObject(udsClient, QString("$19 - "), QString("Read DTC Information"), ReadDTCInfo, parent),
      m_subFunction(reportDTCReserved),
      m_dtcStatusMask(0),
      m_snapshotRecordNumber(0),
      m_storedDataRecordNumber(0),
      m_extDataRecord(0),
      m_dtcMaskRecord(QByteArray(3, 0))
{
    updateRawData();
}

int UdsReadDTCInformation::sendCmd(QByteArray &ret)
{
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state =  m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

quint8 UdsReadDTCInformation::dtcStatusMask() const
{
    return m_dtcStatusMask;
}

void UdsReadDTCInformation::setDtcStatusMask(const quint8 &dtcStatusMask)
{
    m_dtcStatusMask = dtcStatusMask;
    updateRawData();
}

UdsReadDTCInformation::SUB_FUNCTION_TYPE UdsReadDTCInformation::subFunction() const
{
    return m_subFunction;
}

void UdsReadDTCInformation::setSubFunction(const SUB_FUNCTION_TYPE &subFunction)
{
    m_subFunction = subFunction;
    updateRawData();
}

quint8 UdsReadDTCInformation::functionalGroupIdentifier() const
{
    return m_functionalGroupIdentifier;
}

void UdsReadDTCInformation::setFunctionalGroupIdentifier(const quint8 &functionalGroupIdentifier)
{
    m_functionalGroupIdentifier = functionalGroupIdentifier;
    updateRawData();
}

quint8 UdsReadDTCInformation::memSelection() const
{
    return m_memSelection;
}

void UdsReadDTCInformation::setMemSelection(const quint8 &memSelection)
{
    m_memSelection = memSelection;
    updateRawData();
}

quint8 UdsReadDTCInformation::dtcSeverityMask() const
{
    return m_dtcSeverityMask;
}

void UdsReadDTCInformation::setDtcSeverityMask(const quint8 &dtcSeverityMask)
{
    m_dtcSeverityMask = dtcSeverityMask;
    updateRawData();
}

quint8 UdsReadDTCInformation::extDataRecord() const
{
    return m_extDataRecord;
}

void UdsReadDTCInformation::setExtDataRecord(const quint8 &extDataRecord)
{
    m_extDataRecord = extDataRecord;
    updateRawData();
}

quint8 UdsReadDTCInformation::storedDataRecordNumber() const
{
    return m_storedDataRecordNumber;
}

void UdsReadDTCInformation::setStoredDataRecordNumber(const quint8 &storedDataRecordNumber)
{
    m_storedDataRecordNumber = storedDataRecordNumber;
    updateRawData();
}

QByteArray UdsReadDTCInformation::dtcMaskRecord() const
{
    return m_dtcMaskRecord;
}

void UdsReadDTCInformation::setDtcMaskRecord(const QByteArray &dtcMaskRecord)
{
    m_dtcMaskRecord = dtcMaskRecord;
    updateRawData();
}

quint8 UdsReadDTCInformation::snapshotRecordNumber() const
{
    return m_snapshotRecordNumber;
}

void UdsReadDTCInformation::setSnapshotRecordNumber(const quint8 &snapshotRecordNumber)
{
    m_snapshotRecordNumber = snapshotRecordNumber;
    updateRawData();
}

void UdsReadDTCInformation::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    if (m_suppressPosRspMsgIndicationBit) {
        m_rawData.append(static_cast<quint8>(m_subFunction) | (1 << 7));
    } else {
        m_rawData.append(static_cast<quint8>(m_subFunction) & ~(1 << 7));
    }

    switch (m_subFunction) {
    case reportDTCReserved:
    case reportSupportedDTC:
    case reportFirstTestFailedDTC:
    case reportFirstConfirmedDTC:
    case reportMostRecentTestFailedDTC:
    case reportMostRecentConfirmedDTC:
    case reportDTCFaultDetectionCounter:
    case reportDTCWithPermanentStatus:
        break;
    case reportNumberOfDTCByStatusMask:
    case reportDTCByStatusMask:
    case reportMirrorMemoryDTCByStatusMask:
    case reportNumberOfMirrorMemoryDTCByStatusMask:
    case reportNumberOfEmissionsOBDDTCByStatusMask:
    case reportEmissionsOBDDTCByStatusMask:
        m_rawData.append(m_dtcStatusMask);
        break;
    case reportDTCStoredDataByRecordNumber:
        m_rawData.append(m_storedDataRecordNumber);
        break;
    case reportDTCExtDataRecordByDTCNumber:
    case reportMirrorMemoryDTCExtDataRecordByDTCNumber:
        m_rawData.append(m_dtcMaskRecord);
        m_rawData.append(m_extDataRecord);
        break;
    case reportDTCSnapshotIdentification:
        break;
    case reportDTCSnapshotRecordByDTCNumber:
        m_rawData.append(m_dtcMaskRecord);
        m_rawData.append(m_snapshotRecordNumber);
        break;
    case reportNumberOfDTCBySeverityMaskRecord:
    case reportDTCBySeverityMaskRecord:
        m_rawData.append(m_dtcSeverityMask);
        m_rawData.append(m_dtcStatusMask);
        break;
    case reportSeverityInformationOfDTC:
        m_rawData.append(m_dtcMaskRecord);
        break;
    case reportDTCExtDataRecordByRecordNumber:
        m_rawData.append(m_extDataRecord);
        break;
    case reportUserDefMemoryDTCByStatusMask:
        m_rawData.append(m_dtcStatusMask);
        m_rawData.append(m_memSelection);
        break;
    case reportUserDefMemoryDTCSnapshotRecordByDTCNumber:
        m_rawData.append(m_dtcMaskRecord);
        m_rawData.append(m_snapshotRecordNumber);
        m_rawData.append(m_memSelection);
        break;
    case reportUserDefMemoryDTCExtDataRecordByDTCNumber:
        m_rawData.append(m_dtcMaskRecord);
        m_rawData.append(m_extDataRecord);
        m_rawData.append(m_memSelection);
        break;
    case reportWWHOBDDTCByMaskRecord:
        m_rawData.append(m_functionalGroupIdentifier);
        m_rawData.append(m_dtcStatusMask);
        m_rawData.append(m_dtcSeverityMask);
        break;
    case reportWWHOBDDTCWithPermanentStatus:
        m_rawData.append(m_functionalGroupIdentifier);
        break;
    default:
        ;
    }
}

void UdsReadDTCInformation::setRawData(const QByteArray &rawData)
{
    if (rawData.size() < 2) {
        return;
    }
    // byte 0 -> service id
    // byte 1 -> subFunction
    quint8 subFunction = rawData.at(1);
    m_suppressPosRspMsgIndicationBit = ((subFunction & 0x80) != 0) ? true : false;
    m_subFunction = static_cast<SUB_FUNCTION_TYPE>(subFunction & 0x7F);
    switch (m_subFunction) {
    case reportSupportedDTC:
    case reportFirstTestFailedDTC:
    case reportFirstConfirmedDTC:
    case reportMostRecentTestFailedDTC:
    case reportMostRecentConfirmedDTC:
    case reportDTCFaultDetectionCounter:
    case reportDTCWithPermanentStatus:
        break;
    case reportNumberOfDTCByStatusMask:
    case reportDTCByStatusMask:
    case reportMirrorMemoryDTCByStatusMask:
    case reportNumberOfMirrorMemoryDTCByStatusMask:
    case reportEmissionsOBDDTCByStatusMask:
    case reportNumberOfEmissionsOBDDTCByStatusMask:
        if(rawData.size() > 2)
            m_dtcStatusMask = rawData.at(2);
        break;
    case reportDTCStoredDataByRecordNumber:
        m_storedDataRecordNumber = rawData.at(2);
        break;
    case reportDTCExtDataRecordByDTCNumber:
    case reportMirrorMemoryDTCExtDataRecordByDTCNumber:
        if (rawData.size() == 6) {
            m_dtcMaskRecord = rawData.mid(2, 3);
            m_extDataRecord = rawData.at(5);
        }
        break;

    case reportDTCSnapshotIdentification:
        break;
    case reportDTCSnapshotRecordByDTCNumber:
        if (rawData.size() > 5) {
            m_dtcMaskRecord = rawData.mid(2, 3);
            m_snapshotRecordNumber =rawData.at(5);
        }
        break;
    case reportNumberOfDTCBySeverityMaskRecord:
    case reportDTCBySeverityMaskRecord:
        if (rawData.size() == 4) {
            m_dtcSeverityMask = rawData.at(2);
            m_dtcStatusMask =rawData.at(3);
        }
        break;
    case reportSeverityInformationOfDTC:
        if (rawData.size() == 5) {
            m_dtcMaskRecord = rawData.mid(2, 3);
        }
        break;
    case reportDTCExtDataRecordByRecordNumber:
    {
        m_extDataRecord = rawData.at(2);
        break;
    }
    case reportUserDefMemoryDTCByStatusMask:
    {
        if (rawData.size() == 4) {
            m_dtcStatusMask = rawData.at(2);
            m_memSelection = rawData.at(3);
        }
        break;
    }

    case reportUserDefMemoryDTCSnapshotRecordByDTCNumber:
    {
        if (rawData.size() == 7) {
            m_dtcMaskRecord = rawData.mid(2, 3);
            m_snapshotRecordNumber = rawData.at(5);
            m_memSelection = rawData.at(6);
        }
        break;
    }
    case reportUserDefMemoryDTCExtDataRecordByDTCNumber:
    {
        if (rawData.size() == 7) {
            m_dtcMaskRecord = rawData.mid(2, 3);
            m_extDataRecord = rawData.at(5);
            m_memSelection = rawData.at(6);
        }
        break;
    }
    case reportWWHOBDDTCByMaskRecord:
    {
        if (rawData.size() == 5) {
            m_functionalGroupIdentifier = rawData.at(2);
            m_dtcStatusMask = rawData.at(3);
            m_dtcSeverityMask = rawData.at(4);
        }
        break;
    }
    case reportWWHOBDDTCWithPermanentStatus:
    {
        if (m_rawData.size() == 3) {
            m_functionalGroupIdentifier = rawData.at(2);
        }
        break;
    }
    default:
        ;
    }
    updateRawData();
}



// # 0xFF
UdsCustomizedService::UdsCustomizedService(UDSClient *udsClient, UdsServiceObject *parent)
    :UdsServiceObject(udsClient, QString("$FF - "), QString("Customized Service"), CustomizedService, parent)
{

}

int UdsCustomizedService::sendCmd(QByteArray &ret)
{
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state =  m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

void UdsCustomizedService::setRawData(const QByteArray &rawData)
{
    m_rawData = rawData;
}

UdsDelayService::UdsDelayService(UDSClient *udsClient, UdsServiceObject *parent)
    :UdsServiceObject(udsClient, QString("$FE - "), QString("Delay"), DelayService, parent)
{

}

int UdsDelayService::sendCmd(QByteArray &ret)
{
    Q_UNUSED(ret);
    int state = (int)UDSReply::NoError;
    serviceUpdateStateAndSendLogBeforeSendCmd();
    Utils::Base::msleep(this->delayMs());
    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

quint32 UdsDelayService::delayMs() const
{
    return m_delayMs;
}

void UdsDelayService::setDelayMs(const quint32 &delayMs)
{
    m_delayMs = delayMs;
    updateRawData();
}

void UdsDelayService::setRawData(const QByteArray &rawData)
{
    if (rawData.size() <= 1) {
        return;
    }
    QByteArray delayMs = rawData.mid(1);
    m_delayMs = delayMs.toUInt();
    updateRawData();
}

void UdsDelayService::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    m_rawData.append(QByteArray::number(m_delayMs, 10));
}


UdsReadScalingDataByIdentifier::UdsReadScalingDataByIdentifier(UDSClient *client, UdsServiceObject *parent)
    :UdsServiceObject(client, QString("$24 - "), QString("Read Scaling Data By Identifier"), ReadScaleDataByID, parent)
{
    quint8 did = 0;
    m_dataIdentifier.append(did);
    m_dataIdentifier.append(did);
    updateRawData();
}

int UdsReadScalingDataByIdentifier::sendCmd(QByteArray &ret)
{
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state =  m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

void UdsReadScalingDataByIdentifier::setRawData(const QByteArray &rawData)
{
    if (rawData.size() != 3) {
        return;
    }

    m_dataIdentifier = rawData.mid(1, 2);
    updateRawData();
}

void UdsReadScalingDataByIdentifier::setDataIdentifier(const QByteArray &did)
{
    if (did.isEmpty()) {
        return;
    }
    m_dataIdentifier.clear();
    if (did.size() == 1) {
        quint8 pad = 0x00;
        m_dataIdentifier.append(pad);
        m_dataIdentifier.append(did);
    } else if (did.size() == 2) {
        m_dataIdentifier = did;
    } else {
        m_dataIdentifier = did.right(2);
    }

    updateRawData();
}

QByteArray UdsReadScalingDataByIdentifier::getDataIdentifier() const
{
    return m_dataIdentifier;
}

void UdsReadScalingDataByIdentifier::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    m_rawData.append(m_dataIdentifier);
}

UdsReadDataByPeriodicIdentifier::UdsReadDataByPeriodicIdentifier(UDSClient *client, UdsServiceObject *parent)
    :UdsServiceObject(client, QString("$2A - "), QString("Read Data By Periodic Identifier"), ReadDataByPeriodicID, parent),
      m_transmissionMode(1),
      m_periodicDataIdentifiers(QByteArray())
{
    updateRawData();
}

int UdsReadDataByPeriodicIdentifier::sendCmd(QByteArray &ret)
{
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state =  m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

void UdsReadDataByPeriodicIdentifier::setRawData(const QByteArray &rawData)
{
    if (rawData.size() < 2) {
        return;
    }
    m_transmissionMode = rawData.at(1);
    m_periodicDataIdentifiers = rawData.right(rawData.size() - 2);
    updateRawData();
}

void UdsReadDataByPeriodicIdentifier::setTransmissionMode(quint8 mode)
{
    m_transmissionMode = mode;
    updateRawData();
}

quint8 UdsReadDataByPeriodicIdentifier::getTransmissionMode() const
{
    return m_transmissionMode;
}

QByteArray UdsReadDataByPeriodicIdentifier::getPeriodicDataIdentifiers() const
{
    return m_periodicDataIdentifiers;
}

void UdsReadDataByPeriodicIdentifier::setPeriodicDataIdentifiers(const QByteArray &periodicDataIdentifiers)
{
    m_periodicDataIdentifiers = periodicDataIdentifiers;
    updateRawData();
}

void UdsReadDataByPeriodicIdentifier::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    m_rawData.append(m_transmissionMode);
    m_rawData.append(m_periodicDataIdentifiers);
}



UdsWriteDataByIdentifier::UdsWriteDataByIdentifier(UDSClient *client, UdsServiceObject *parent)
    :UdsServiceObject(client, QString("$2E - "), QString("Write Data By Identifier"), WriteDataByID, parent),
      m_dataIdentifier(0),
      m_dataRecord(QByteArray())
{
    updateRawData();
}

int UdsWriteDataByIdentifier::sendCmd(QByteArray &ret)
{
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state =  m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

void UdsWriteDataByIdentifier::setRawData(const QByteArray &rawData)
{
    //id dataIdentifier dataRecord
    if (rawData.size() < 3) {
        return;
    }
    quint8 byte1 = rawData.at(1);
    quint8 byte2 = rawData.at(2);
    m_dataIdentifier = (byte1 << 8) | byte2;
    m_dataRecord = rawData.right(rawData.size() - 3);
    updateRawData();
}

void UdsWriteDataByIdentifier::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    m_rawData.append((m_dataIdentifier >> 8) & 0xff);
    m_rawData.append(m_dataIdentifier & 0xff);
    m_rawData.append(m_dataRecord);
}

QByteArray UdsWriteDataByIdentifier::dataRecord() const
{
    return m_dataRecord;
}

void UdsWriteDataByIdentifier::setDataRecord(const QByteArray &dataRecord)
{
    m_dataRecord = dataRecord;
    updateRawData();
}

quint16 UdsWriteDataByIdentifier::dataIdentifier() const
{
    return m_dataIdentifier;
}

void UdsWriteDataByIdentifier::setDataIdentifier(const quint16 &dataIdentifier)
{
    m_dataIdentifier = dataIdentifier;
    updateRawData();
}

UdsClearDiagnosticInformation::UdsClearDiagnosticInformation(UDSClient *client, UdsServiceObject *parent)
    : UdsServiceObject(client, QString("$14 - "), QString("Clear Diagnostic Information"), ClearDiagInfo, parent)
{
    //m_suppressPosRspMsgIndicationBit = false;
    quint8 zero = 0x0;
    m_rawData.append(zero);
    m_rawData.append(zero);
    m_rawData.append(zero);
    updateRawData();
}

int UdsClearDiagnosticInformation::sendCmd(QByteArray &ret)
{
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state =  m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

void UdsClearDiagnosticInformation::setRawData(const QByteArray &rawData)
{
    if (rawData.size() != 4) {
        return;
    }
    m_groupOfDTC = rawData.mid(1, 3);
    updateRawData();
}

void UdsClearDiagnosticInformation::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    m_rawData.append(m_groupOfDTC);
}

bool UdsClearDiagnosticInformation::isPreDefinedClear() const
{
    return m_isPreDefinedClear;
}

void UdsClearDiagnosticInformation::setIsPreDefinedClear(bool isPreDefinedClear)
{
    m_isPreDefinedClear = isPreDefinedClear;
}

QByteArray UdsClearDiagnosticInformation::groupOfDTC() const
{
    return m_groupOfDTC;
}

void UdsClearDiagnosticInformation::setGroupOfDTC(const QByteArray &groupOfDTC)
{
    switch (groupOfDTC.size()) {
    case 0:
    {
        return;
    }
    case 1:
    {
        quint8 val = 0;
        m_groupOfDTC.clear();
        m_groupOfDTC.append(val);
        m_groupOfDTC.append(val);
        break;
    }
    case 2: {
        quint8 val = 0;
        m_groupOfDTC.clear();
        m_groupOfDTC.append(val);
        break;
    }
    case 3:
    {
        m_groupOfDTC.clear();
        break;
    }
    default:
        return;
    }
    m_groupOfDTC.append(groupOfDTC);
    updateRawData();
}

UdsRequestDownload::UdsRequestDownload(UDSClient *client, UdsServiceObject *parent)
    : UdsServiceObject(client, QString("$34 - "), QString("Request Download"), ReqDownload, parent)
    , m_dataFormatIdentifier(0)
    , m_addressAndLengthFormatIdentifier(0)
{
    updateRawData();
}

int UdsRequestDownload::sendCmd(QByteArray &ret)
{
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state = m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

void UdsRequestDownload::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    m_rawData.append(m_dataFormatIdentifier);
    m_rawData.append(m_addressAndLengthFormatIdentifier);
    m_rawData.append(m_memoryAddress);
    m_rawData.append(m_memorySize);
    m_requestBytes = m_rawData.right(m_rawData.size() - 1);
}

QByteArray UdsRequestDownload::memorySize() const
{
    return m_memorySize;
}

void UdsRequestDownload::setMemorySize(const QByteArray &memorySize)
{
    quint8 memAddrSizeLength = (m_addressAndLengthFormatIdentifier >> 4) & 0x0F;
    m_memorySize = memorySize.rightJustified(memAddrSizeLength, 0, true);
    updateRawData();
}

QByteArray UdsRequestDownload::memoryAddress() const
{
    return m_memoryAddress;
}

void UdsRequestDownload::setMemoryAddress(const QByteArray &memoryAddress)
{
    quint8 memAddressLength = m_addressAndLengthFormatIdentifier & 0x0F;
    m_memoryAddress = memoryAddress.rightJustified(memAddressLength, 0, true);
    updateRawData();
}

quint8 UdsRequestDownload::addressAndLengthFormatIdentifier() const
{
    return m_addressAndLengthFormatIdentifier;
}

void UdsRequestDownload::setAddressAndLengthFormatIdentifier(const quint8 &addressAndLengthFormatIdentifier)
{
    m_addressAndLengthFormatIdentifier = addressAndLengthFormatIdentifier;
    updateRawData();
}

quint8 UdsRequestDownload::dataFormatIdentifier() const
{
    return m_dataFormatIdentifier;
}

void UdsRequestDownload::setDataFormatIdentifier(const quint8 &dataFormatIdentifier)
{
    m_dataFormatIdentifier = dataFormatIdentifier;
    updateRawData();
}

void UdsRequestDownload::setRawData(const QByteArray &rawData)
{
    if (rawData.size() < 4) {
        return;
    }
    setRequestBytes(rawData.right(rawData.size() - 1));
}

QByteArray UdsRequestDownload::requestBytes() const
{
    return m_requestBytes;
}

void UdsRequestDownload::setRequestBytes(const QByteArray &requestBytes)
{
    if (requestBytes.size() < 3) {
        return;
    }
    m_dataFormatIdentifier = requestBytes.at(0);
    m_addressAndLengthFormatIdentifier = requestBytes.at(1);

    quint8 memSize = (m_addressAndLengthFormatIdentifier >> 4) & 0xF;
    quint8 memAddress = m_addressAndLengthFormatIdentifier & 0xF;
    m_memoryAddress = requestBytes.mid(2, memAddress);
    m_memorySize = requestBytes.mid(2 + memAddress, memSize);

    updateRawData();
}

UdsRequestUpload::UdsRequestUpload(UDSClient *client, UdsServiceObject *parent)
    : UdsServiceObject(client, QString("$35 - "), QString("Request Upload"), ReqUpload, parent)
{
    updateRawData();
}

int UdsRequestUpload::sendCmd(QByteArray &ret)
{
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state =  m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

void UdsRequestUpload::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    m_rawData.append(m_requestBytes);
}

void UdsRequestUpload::setRawData(const QByteArray &rawData)
{
    if (rawData.size() < 2) {
        return;
    }
    m_requestBytes = rawData.mid(1, rawData.size() - 1);
}

QByteArray UdsRequestUpload::requestBytes() const
{
    return m_requestBytes;
}

void UdsRequestUpload::setRequestBytes(const QByteArray &requestBytes)
{
    m_requestBytes = requestBytes;
    updateRawData();
}

// "$36 - Transfer Data"
UdsTransferData::UdsTransferData(UDSClient *client, UdsServiceObject *parent)
    : UdsServiceObject(client, QString("$36 - "), QString("Transfer Data"), TransferData, parent)
{
    updateRawData();
}

int UdsTransferData::sendCmd(QByteArray &ret)
{
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state = m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

void UdsTransferData::setRawData(const QByteArray &rawData)
{
    if (rawData.size() < 2) {
        return;
    }
    setRequestBytes(rawData.right(rawData.size() - 1));
}

void UdsTransferData::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    m_rawData.append(m_blockSequence);
    m_rawData.append(m_payLoadData);
}

QByteArray UdsTransferData::payLoadData() const
{
    return m_payLoadData;
}

void UdsTransferData::setPayLoadData(const QByteArray &payLoadData)
{
    m_payLoadData = payLoadData;
    updateRawData();
}

quint8 UdsTransferData::blockSequence() const
{
    return m_blockSequence;
}

void UdsTransferData::setBlockSequence(const quint8 &blockSequence)
{
    m_blockSequence = blockSequence;
    updateRawData();
}

QByteArray UdsTransferData::requestBytes() const
{
    return m_requestBytes;
}

void UdsTransferData::setRequestBytes(const QByteArray &requestBytes)
{
    if (requestBytes.size() < 2) {
        return;
    }
    m_blockSequence = requestBytes.at(0);
    m_payLoadData = requestBytes.right(requestBytes.size() - 1);
    m_requestBytes = requestBytes;
    updateRawData();
}


UdsReqTransferExit::UdsReqTransferExit(UDSClient *udsClient, UdsServiceObject *parent)
    :UdsServiceObject(udsClient, QString("$37 - "), QString("Request Transfer Exit"), ReqTransferExit, parent)
{
    updateRawData();
}

int UdsReqTransferExit::sendCmd(QByteArray &ret)
{
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state =  m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

void UdsReqTransferExit::setRawData(const QByteArray &rawData)
{
    if (rawData.size() < 2) {
        return;
    }
    m_requestBytes = rawData.mid(1, rawData.size() - 1);
}

QByteArray UdsReqTransferExit::requestBytes() const
{
    return m_requestBytes;
}

void UdsReqTransferExit::setRequestBytes(const QByteArray &requestBytes)
{
    m_requestBytes = requestBytes;
    updateRawData();
}

void UdsReqTransferExit::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    m_rawData.append(m_requestBytes);
}

UdsWriteMemoryByAddress::UdsWriteMemoryByAddress(UDSClient *client, UdsServiceObject *parent)
    :UdsCustomizedDataService(client, QString("$3D - "), QString("Write Memory By Address"), WriteMemByAddr, parent)
{

}


// # UdsCustomizedDataService
UdsCustomizedDataService::UdsCustomizedDataService(UDSClient *client, QString nameHead, QString name, ServiceType type, UdsServiceObject *parent)
    :UdsServiceObject(client, nameHead, name, type, parent)
{
    updateRawData();
}

int UdsCustomizedDataService::sendCmd(QByteArray &ret)
{
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state = m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

void UdsCustomizedDataService::setRawData(const QByteArray &rawData)
{
    if (rawData.size() < 2) {
        return;
    }
    m_requestBytes = rawData.right(rawData.size() - 1);
    updateRawData();
}

QByteArray UdsCustomizedDataService::requestBytes() const
{
    return m_requestBytes;
}

void UdsCustomizedDataService::setRequestBytes(const QByteArray &requestBytes)
{
    m_requestBytes = requestBytes;
    updateRawData();
}

void UdsCustomizedDataService::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    m_rawData.append(m_requestBytes);
}

UdsAccessTimingParameter::UdsAccessTimingParameter(UDSClient *client, UdsServiceObject *parent)
    :UdsCustomizedDataService(client, QString("$83 - "), QString("Access Timing Parameter"), AccessTimeParam, parent)
{

}

UdsSecuredDataTransmission::UdsSecuredDataTransmission(UDSClient *client, UdsServiceObject *parent)
    :UdsCustomizedDataService(client, QString("$84 - "), QString("Secured Data Transmission"), SecuredDataTransmission, parent)
{

}

UdsControlDTCSetting::UdsControlDTCSetting(UDSClient *client, UdsServiceObject *parent)
    :UdsServiceObject(client, QString("$85 - "), QString("Control DTC Setting"), ControlDTCSetting, parent),
      m_subFunction(0)
{
    updateRawData();
}

quint8 UdsControlDTCSetting::subFunction() const
{
    return m_subFunction;
}

void UdsControlDTCSetting::setSubFunction(const quint8 &subFunction)
{
    m_subFunction = subFunction;
    updateRawData();
}

int UdsControlDTCSetting::sendCmd(QByteArray &ret)
{
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state =  m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

void UdsControlDTCSetting::setRawData(const QByteArray &rawData)
{
    if (rawData.size() < 2) {
        return;
    }
    quint8 subFunction = rawData.at(1);
    m_suppressPosRspMsgIndicationBit = ((subFunction & 0x80) != 0) ? true : false;
    m_subFunction = subFunction & 0x7F;
    updateRawData();
}

void UdsControlDTCSetting::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    if (m_suppressPosRspMsgIndicationBit) {
        m_rawData.append(m_subFunction | (1 << 7));
    } else {
        m_rawData.append(m_subFunction & ~(1 << 7));
    }
}

UdsResponseOnEvent::UdsResponseOnEvent(UDSClient *client, UdsServiceObject *parent)
    :UdsCustomizedDataService(client, QString("$86 - "), QString("Response On Event"), ResponseOnEvent, parent)
{

}

UdsLinkControl::UdsLinkControl(UDSClient *client, UdsServiceObject *parent)
    :UdsCustomizedDataService(client, QString("$87 - "), QString("Link Control"), LinkCtrl, parent)
{

}

UdsRoutineControl::UdsRoutineControl(UDSClient *client, UdsServiceObject *parent)
    :UdsServiceObject(client, QString("$31 - "), QString("Routine Control"), RoutineCtrl, parent),
    m_subFunction(0),
    m_routineIdentifier(0)
{
    updateRawData();
}

int UdsRoutineControl::sendCmd(QByteArray &ret)
{
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state =  m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

void UdsRoutineControl::setRawData(const QByteArray &rawData)
{
    /**
    A_Data byte Parameter Name Cvt Byte Value Mnemonic
    #1 RoutineControl Request SID M 0x31 RC
    #2 sub-function = [ routineControlType ]  0x00 0xFF
    #3
    #4    routineIdentifier [] = [ byte#1 (MSB)  byte#2 (LSB) ]  0x00  0xFF  0x00  0xFF
    #5
    :
    #n    routineControlOptionRecord[] = [    routineControlOption#1:
    routineControlOption#m ]
    0x00  0xFF
    */
    if (rawData.size() < 4) {
        return;
    }

    quint8 upper = rawData.at(2);
    quint8 lower = rawData.at(3);

    m_routineIdentifier = ((upper << 8) | (lower));
    quint8 subFunction = rawData.at(1);
    if (subFunction & 0x80) {
        m_suppressPosRspMsgIndicationBit = true;
    } else {
        m_suppressPosRspMsgIndicationBit = false;
    }
    m_subFunction = subFunction & 0x7F;

    if (rawData.size() > 4) {
        m_routineControlOptionRecord = rawData.right(rawData.size() - 4);
    } else {
        m_routineControlOptionRecord.clear();
    }

    updateRawData();
}

void UdsRoutineControl::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    if (m_suppressPosRspMsgIndicationBit) {
        m_rawData.append(m_subFunction | 0x80);
    } else {
        m_rawData.append(m_subFunction);
    }

    quint8 upper = (m_routineIdentifier >> 8) & 0xFF;
    quint8 lower = m_routineIdentifier & 0xff;
    m_rawData.append(upper);
    m_rawData.append(lower);
    m_rawData.append(m_routineControlOptionRecord);
}

QByteArray UdsRoutineControl::routineControlOptionRecord() const
{
    return m_routineControlOptionRecord;
}

void UdsRoutineControl::setRoutineControlOptionRecord(const QByteArray &routineControlOptionRecord)
{
    m_routineControlOptionRecord = routineControlOptionRecord;
    updateRawData();
}

quint8 UdsRoutineControl::subFunction() const
{
    return m_subFunction;
}

void UdsRoutineControl::setSubFunction(const quint8 &subFunction)
{
    m_subFunction = subFunction;
    updateRawData();
}

quint16 UdsRoutineControl::routineIdentifier() const
{
    return m_routineIdentifier;
}

void UdsRoutineControl::setRoutineIdentifier(const quint16 &routineIdentifier)
{
    m_routineIdentifier = routineIdentifier;
    updateRawData();
}

UdsInputOutputControlByIdentifier::UdsInputOutputControlByIdentifier(UDSClient *client, UdsServiceObject *parent)
    :UdsServiceObject(client, QString("$2F - "), QString("Input/Output Control By Identifier"), InOutCtrlByID, parent),
      m_dataIdentifier(0),
      m_ioControlParameter(false),
      m_addControlMaskEnabled(false),
      m_controlOptionRecord(-1),
      m_controlState(QByteArray()),
      m_controlEnableMask(QByteArray())
{
    updateRawData();
}

int UdsInputOutputControlByIdentifier::sendCmd(QByteArray &ret)
{
    /*
    QByteArray rawData;
    rawData.append(m_serviceId);
    rawData.append((quint8)((m_dataIdentifier >> 8) & 0xFF));
    rawData.append((quint8)(m_dataIdentifier & 0xFF));
    if (m_controlOptionRecord != -1) {
        m_ioControlParameter = true;
        rawData.append(m_controlOptionRecord);
        if (m_controlOptionRecord == 3) {
            rawData.append(m_controlState);
        }
        if (m_addControlMaskEnabled) {
            rawData.append(m_controlEnableMask);
        }
    } else {
        m_addControlMaskEnabled = false;
        m_ioControlParameter = false;
    }
    */
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state =  m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

quint16 UdsInputOutputControlByIdentifier::dataIdentifier() const
{
    return m_dataIdentifier;
}

void UdsInputOutputControlByIdentifier::setDataIdentifier(const quint16 &dataIdentifier)
{
    m_dataIdentifier = dataIdentifier;
    updateRawData();
}

bool UdsInputOutputControlByIdentifier::ioControlParameter() const
{
    return m_ioControlParameter;
}

void UdsInputOutputControlByIdentifier::setIoControlParameter(bool ioControlParameter)
{
    m_ioControlParameter = ioControlParameter;
    updateRawData();
}

quint8 UdsInputOutputControlByIdentifier::controlOptionRecord() const
{
    return m_controlOptionRecord;
}

void UdsInputOutputControlByIdentifier::setControlOptionRecord(const quint8 &controlOptionRecord)
{
    m_controlOptionRecord = controlOptionRecord;
    updateRawData();
}

QByteArray UdsInputOutputControlByIdentifier::controlState() const
{
    return m_controlState;
}

void UdsInputOutputControlByIdentifier::setControlState(const QByteArray &controlState)
{
    m_controlState = controlState;
    updateRawData();
}

bool UdsInputOutputControlByIdentifier::addControlMask() const
{
    return m_addControlMaskEnabled;
}

void UdsInputOutputControlByIdentifier::setAddControlMask(bool addControlMask)
{
    m_addControlMaskEnabled = addControlMask;
    updateRawData();
}

QByteArray UdsInputOutputControlByIdentifier::controlEnableMask() const
{
    return m_controlEnableMask;
}

void UdsInputOutputControlByIdentifier::setControlEnableMask(const QByteArray &controlEnableMask)
{
    m_controlEnableMask = controlEnableMask;
    updateRawData();
}

void UdsInputOutputControlByIdentifier::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    m_rawData.append((quint8)((m_dataIdentifier >> 8) & 0xFF));
    m_rawData.append((quint8)(m_dataIdentifier & 0xFF));
    if (m_ioControlParameter) {
        m_rawData.append(m_controlOptionRecord);
        m_rawData.append(m_controlState);
        if (m_addControlMaskEnabled) {
            m_rawData.append(m_controlEnableMask);
        }
    }
    /*
    if (m_controlOptionRecord != -1) {
        m_ioControlParameter = true;
        m_rawData.append(m_controlOptionRecord);
        if (m_controlOptionRecord == 3) {
            //m_rawData.append((quint8)(m_controlState.size())); no size
            m_rawData.append(m_controlState);
        }
        if (m_addControlMaskEnabled) {
            //m_rawData.append((quint8)(m_controlEnableMask.size()));
            m_rawData.append(m_controlEnableMask);
        }
    } else {
        m_addControlMaskEnabled = false;
        m_ioControlParameter = false;
    }
    */
}

void UdsInputOutputControlByIdentifier::setRawData(const QByteArray &rawData)
{
    if (rawData.size() < 3) {
        return;
    }
    quint8 upper = rawData.at(1);
    quint8 lower = rawData.at(2);
    m_dataIdentifier = (upper << 8) | lower;

    if (rawData.size() > 3) {
        m_ioControlParameter = true;
        m_controlOptionRecord = rawData.at(3);
        if (rawData.size() > 4 && m_controlOptionRecord == 3) {
            quint8 controlStateSize = rawData.at(4);
            m_controlState = rawData.mid(4, controlStateSize);
            if (rawData.size() > (4 + controlStateSize + 1)) {
                m_addControlMaskEnabled = true;
                quint8 controlEnableMaskSize = rawData.at(4 + controlStateSize + 1);
                m_controlEnableMask = rawData.mid(4 + controlStateSize + 1 + 1, controlEnableMaskSize);
            }
        }

    }
    updateRawData();
}

UdsDynamicallyDefineDataIdentifier::UdsDynamicallyDefineDataIdentifier(UDSClient *client, UdsServiceObject *parent)
    :UdsServiceObject(client, QString("$2C - "), QString("Dynamically Define Data Identifier"), DynamicDefDataID, parent),
      m_definitionType(defineByIdentifier),
      m_dynamicallyDefinedDataIdentifier(0),
      m_dataRecords(QByteArray())
{
    updateRawData();
}

UdsDynamicallyDefineDataIdentifier::DEFINITION_TYPE UdsDynamicallyDefineDataIdentifier::definitionType() const
{
    return m_definitionType;
}

void UdsDynamicallyDefineDataIdentifier::setDefinitionType(const DEFINITION_TYPE &definitionType)
{
    m_definitionType = definitionType;
    updateRawData();
}

quint16 UdsDynamicallyDefineDataIdentifier::dynamicallyDefinedDataIdentifier() const
{
    return m_dynamicallyDefinedDataIdentifier;
}

void UdsDynamicallyDefineDataIdentifier::setDynamicallyDefinedDataIdentifier(const quint16 &dynamicallyDefinedDataIdentifier)
{
    m_dynamicallyDefinedDataIdentifier = dynamicallyDefinedDataIdentifier;
    updateRawData();
}

QByteArray UdsDynamicallyDefineDataIdentifier::dataRecords() const
{
    return m_dataRecords;
}

void UdsDynamicallyDefineDataIdentifier::setDataRecords(const QByteArray &dataRecords)
{
    m_dataRecords = dataRecords;
    updateRawData();
}

int UdsDynamicallyDefineDataIdentifier::sendCmd(QByteArray &ret)
{
    //return m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogBeforeSendCmd();
    int state =  m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    serviceUpdateStateAndSendLogAfterSendCmd(ret, state);
    return state;
}

void UdsDynamicallyDefineDataIdentifier::setRawData(const QByteArray &rawData)
{
    if (rawData.size() < 4) {
        return;
    }
    m_definitionType = static_cast<DEFINITION_TYPE>(rawData.at(1));
    quint8 upper = rawData.at(2);
    quint8 lower = rawData.at(3);
    m_dynamicallyDefinedDataIdentifier = (upper << 8) | lower;
    if (rawData.size() > 4) {
        m_dataRecords = rawData.right(rawData.size() - 4);
    } else {
        m_dataRecords.clear();
    }
    updateRawData();

}

void UdsDynamicallyDefineDataIdentifier::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    m_rawData.append(static_cast<quint8>(m_definitionType));
    m_rawData.append((m_dynamicallyDefinedDataIdentifier >> 8) & 0xFF);
    m_rawData.append(m_dynamicallyDefinedDataIdentifier & 0xFF);
    switch(m_definitionType) {
    case defineByIdentifier:
    case defineByMemoryAddress:
        if (!m_dataRecords.isEmpty()) {
            m_rawData.append(m_dataRecords);
        }
        break;
    case clearDynamicallyDefinedDataIdentifier:
        break;
    default:
        return;
    }

}

UdsWriteDIDsFunctionBlock::UdsWriteDIDsFunctionBlock(UDSClient *udsClient, UdsServiceObject *parent)
    :UdsServiceObject(udsClient, QString("@FB - "), QString("Write Data By Identifier Function Block"), WriteDataByIDFuncBlock, parent)
{
    updateRawData();
}

UdsWriteDIDsFunctionBlock::~UdsWriteDIDsFunctionBlock()
{

}

QList<DIDData> UdsWriteDIDsFunctionBlock::didList() const
{
    return m_didList;
}

void UdsWriteDIDsFunctionBlock::setDidList(const QList<DIDData> &didList)
{
    m_didList = didList;
    updateRawData();
}

void UdsWriteDIDsFunctionBlock::clearDidList()
{
    m_didList.clear();
    updateRawData();
}

void UdsWriteDIDsFunctionBlock::removeDidAt(int row)
{
    if (m_didList.size() < row) {
        return;
    }
    m_didList.removeAt(row);
    updateRawData();
}

int UdsWriteDIDsFunctionBlock::sendCmd(QByteArray &ret)
{
    //serviceStateIndicationBeforeSendCmd();
    //int state =  m_client->request(m_requestID, m_rawData, ret, m_suppressPosRspMsgIndicationBit);
    //serviceStateIndicationAfterReceieveCmd(ret, state);
    //return state;
    // for every did in the list
    // 1. create a service
    // 2. set the serivce id
    // 3. send the service
    // 4. get the service ret
    // emit RUNNING state
    int state = -1;
    setServiceState(RUNNING);
    DIDData didData;
    UdsWriteDataByIdentifier service(m_client, this);
    connect(&service, &UdsWriteDataByIdentifier::sigServiceLog, this, &UdsWriteDIDsFunctionBlock::sigServiceLog);

    service.setRequestID(m_requestID);
    service.setResponseID(m_responseID);
    for (int i = 0; i < m_didList.size(); i++) {
        didData = m_didList.at(i);
        service.setDataIdentifier(didData.id);
        service.setDataRecord(didData.data);
        state = service.sendCmd(ret);
        handleNegativeResponseState(ret, state);
        if (state != (int)UDSReply::NoError) {
            break;
        }
    }
    if (state == (int)UDSReply::NoError) {
        setServiceState(SUCCESSED);
    } else {
        setServiceState(FAILED);
    }
    return state;
}

void UdsWriteDIDsFunctionBlock::setRawData(const QByteArray &rawData)
{
    if (rawData.size() < 2) {
        return;
    }

    int index = 1;
    //1 : 2 did
    //2 : 4 datalen
    //4 : datalen + 4
    DIDData didData;
    while (index < rawData.size()) {
        //did len data
        quint16 did = 0;
        quint16 dataLen = 0;

        quint8 upper = 0;
        quint8 lower = 0;

        // DID
        if (index + 1 >= rawData.size()) {
            break;
        }

        upper = rawData.at(index);
        lower = rawData.at(index + 1);

        did = (upper << 8) | lower;

        // dataLen
        index += 2;
        if (index + 1 >= rawData.size()) {
            break;
        }

        upper = rawData.at(index);
        lower = rawData.at(index + 1);

        dataLen = (upper << 8) | lower;

        // data
        index += 2;
        QByteArray baData = rawData.mid(index, dataLen);

        didData.id = did;
        didData.data = baData;

        m_didList.append(didData);

        index += dataLen;
    }
    updateRawData();
}

void UdsWriteDIDsFunctionBlock::updateRawData()
{
    // id3 id2 id1 id0 did0 dl0 dl2 data0 data1 data2 ...
    m_rawData.clear();
    m_rawData.append(m_requestID);
    for (auto did : m_didList) {
        quint16 dataLen = did.data.size();
        m_rawData.append((did.id >> 8) & 0xFF);
        m_rawData.append((did.id) & 0xFF);
        m_rawData.append((dataLen >> 8) & 0xFF);
        m_rawData.append((dataLen) & 0xFF);
        m_rawData.append(did.data);
    }
}

UdsSecurityAccessFuncBlock::UdsSecurityAccessFuncBlock(UDSClient *udsClient, UdsServiceObject *parent)
    :UdsServiceObject(udsClient, QString("@FC - "), QString("Security Access Function Block"), SecurityAccessFunctionBlock, parent),
      m_isManual(false),
      m_reqSeedService(new UdsSecurityAccess(udsClient, this)),
      m_sendKeyService(new UdsSecurityAccess(udsClient, this))

{
    connect(m_reqSeedService, &UdsSecurityAccess::sigServiceLog, this, &UdsSecurityAccessFuncBlock::sigServiceLog);
    connect(m_sendKeyService, &UdsSecurityAccess::sigServiceLog, this, &UdsSecurityAccessFuncBlock::sigServiceLog);
    setReqSeedType(1);
    updateRawData();
}

UdsSecurityAccessFuncBlock::~UdsSecurityAccessFuncBlock()
{
    m_lib.unload();
}

int UdsSecurityAccessFuncBlock::sendCmd(QByteArray &ret)
{
    //send request seed
    //calculate key by using received seed
    //send request key
    setServiceState(RUNNING);
    int state = m_reqSeedService->sendCmd(ret);
    handleNegativeResponseState(ret, state);
    if (state == (int)UDSReply::NoError) {
        //parse seed
        if (ret.size() <= 2) {
            setServiceState(FAILED);
            return (int)UDSReply::UnknownError;
        }
        QByteArray seed = std::move(ret.right(ret.size() - 2));
        QByteArray keyData(seed.size(), 0); //assume the size of the key equals size of seed
        unsigned int oActualKeyArraySize = 0;

        if (!m_isManual) {
            VKeyGenResultEx retGen = KGRE_UnspecifiedError;
            if (m_calculateKeyFunc != nullptr) {
                retGen = m_calculateKeyFunc((const unsigned char*)seed.data(), seed.size(), m_reqSeedService->getAccessType(), nullptr, (unsigned char*)keyData.data(), keyData.size(), oActualKeyArraySize);
            }
            if (retGen == KGRE_Ok) {
                m_sendKeyService->setKeyData(keyData);
            } else {
                //qDebug() << "gen key from seed faild Error Code:" << retGen;
                return (int)(UDSReply::NoError);
            }
        }

        state = m_sendKeyService->sendCmd(ret);
        handleNegativeResponseState(ret, state);
    }
    if (state == (int)UDSReply::NoError) {
        setServiceState(SUCCESSED);
    } else {
        setServiceState(FAILED);
    }
    return state;

}

quint8 UdsSecurityAccessFuncBlock::reqSeedType() const
{
    return m_reqSeedService->getAccessType();
}

void UdsSecurityAccessFuncBlock::setReqSeedType(const quint8 &reqSeedType)
{
    m_reqSeedService->setAccessType(reqSeedType);

    m_sendKeyService->setAccessType(reqSeedType + 1);

    updateRawData();
}

QByteArray UdsSecurityAccessFuncBlock::dataRecord() const
{
    return m_reqSeedService->getDataRecord();
}

void UdsSecurityAccessFuncBlock::setDataRecord(const QByteArray &dataRecord)
{
    m_reqSeedService->setDataRecord(dataRecord);

    updateRawData();
}

QByteArray UdsSecurityAccessFuncBlock::key() const
{
    return m_sendKeyService->getKeyData();
}

void UdsSecurityAccessFuncBlock::setKey(const QByteArray &key)
{
    m_sendKeyService->setKeyData(key);

    updateRawData();
}

bool UdsSecurityAccessFuncBlock::isManual() const
{
    return m_isManual;
}

void UdsSecurityAccessFuncBlock::setIsManual(bool isManual)
{
    m_isManual = isManual;
    updateRawData();
}

void UdsSecurityAccessFuncBlock::setSuppressPosRspMsgIndicationBit(bool suppress)
{
    m_sendKeyService->setSuppressPosRspMsgIndicationBit(suppress);
    updateRawData();
}

bool UdsSecurityAccessFuncBlock::getSuppressPosRspMsgIndicationBit() const
{
    return m_sendKeyService->getSuppressPosRspMsgIndicationBit();
}

quint8 UdsSecurityAccessFuncBlock::sendKeyType() const
{
    return m_sendKeyService->getAccessType();
}

QString UdsSecurityAccessFuncBlock::scriptFileName() const
{
    return m_scriptFileName;
}

int UdsSecurityAccessFuncBlock::setScriptFileName(const QString &scriptFileName)
{
    if (m_lib.isLoaded()) {
        m_lib.unload();
    }

    m_scriptFileName = scriptFileName;
    updateRawData();

    m_lib.setFileName(m_scriptFileName);
    if (m_lib.load()) {
        m_calculateKeyFunc = (calculateKey)m_lib.resolve("GenerateKeyEx");
        if (!m_calculateKeyFunc) {
            return -2;
        }
    } else {
        return -1;
    }
    return 0;
}

void UdsSecurityAccessFuncBlock::setRequestID(quint32 reqId)
{
    UdsServiceObject::setRequestID(reqId);
    m_reqSeedService->setRequestID(reqId);
    m_sendKeyService->setRequestID(reqId);
}

void UdsSecurityAccessFuncBlock::setResponseID(quint32 resId)
{
    UdsServiceObject::setResponseID(resId);
    m_reqSeedService->setResponseID(resId);
    m_sendKeyService->setResponseID(resId);
}

void UdsSecurityAccessFuncBlock::updateRawData()
{
    //serviceId
    //SuppressPosRspMsgIndicationBit
    //reqSeedType
    //dataRecord

    //manual or not
    //keyData
    //script name
    // serviceId suppressPosRspMsgIndicationBit accessType isManual dataRecordLen dataRecord keyDataLen keyData scriptFileNameLen scriptFileName

    // dataRecord and keyData are all 255 bytes max
    m_rawData.clear();

    // service id
    m_rawData.append(m_serviceId);

    // suppressPosRspMsgIndicationBit
    m_rawData.append((quint8)m_sendKeyService->getSuppressPosRspMsgIndicationBit());

    // reqSeedType
    m_rawData.append(m_reqSeedService->getAccessType());

    // isManual
    m_rawData.append(m_isManual);

    // dataRecord
    QByteArray dataRecord = m_reqSeedService->getDataRecord();
    quint8 dataRecordLen = dataRecord.size();

    m_rawData.append(dataRecordLen);

    if (dataRecordLen != 0) {
        m_rawData.append(dataRecord);
    }


    // key Data
    QByteArray keyData = m_sendKeyService->getKeyData();

    quint8 keyDataLen = keyData.size();

    m_rawData.append(keyDataLen);

    if (keyDataLen != 0) {
        m_rawData.append(keyData);
    }

    // script file length
    quint8 scriptFileNameLen = m_scriptFileName.length();

    m_rawData.append(scriptFileNameLen);

    if (scriptFileNameLen != 0) {
        m_rawData.append(m_scriptFileName.toLatin1());
    }
}

bool UdsSecurityAccessFuncBlock::increaseIndexByLen(quint8 &index, quint8 step, quint8 segLen, const QByteArray &rawData)
{
    index += step;
    return (index + segLen) < rawData.size();
}

void UdsSecurityAccessFuncBlock::setRawData(const QByteArray &rawData)
{
    // serviceId suppressPosRspMsgIndicationBit accessType isManual dataRecordLen dataRecord keyDataLen keyData scriptFileNameLen scriptFileName
    if (rawData.size() < 7) {
        return;
    }

    // suppressPosRspMsgIndicationBit
    quint8 index = 1;
    quint8 step = 1;
    bool suppressPosRsp = static_cast<bool>(rawData.at(index));
    setSuppressPosRspMsgIndicationBit(suppressPosRsp);

     //access type
    // increase the index and check if it is beyond of the total byteArray
    quint8 accessTypeLen = 1;
    if (!increaseIndexByLen(index, step, accessTypeLen, rawData)) {
        return;
    }

    quint8 reqSeedType  = rawData.at(index);
    setReqSeedType(reqSeedType);

    // isManual
    if (!increaseIndexByLen(index, step, 1, rawData)) {
        return;
    }

    m_isManual = static_cast<bool>(rawData.at(index));


    // dataRecordLen
    if (!increaseIndexByLen(index, step, 1, rawData)) {
        return;
    }

    quint8 dataRecordLen = rawData.at(index);
    // dataRecord
    if (dataRecordLen > 0) {
        if (!increaseIndexByLen(index, step, dataRecordLen, rawData)) {
            return;
        }
        QByteArray dataRecord = rawData.mid(index, dataRecordLen);
        setDataRecord(dataRecord);
    }


    if (dataRecordLen > 0) {
        step = dataRecordLen;
    } else {
        step = 1;
    }
    if (!increaseIndexByLen(index, step, 1, rawData)) {
        return;
    }


    quint8 keyDataLen = rawData.at(index);

    if(keyDataLen > 0) {
        // keyData
        if (!increaseIndexByLen(index, 1, keyDataLen, rawData)) {
            return;
        }
        QByteArray keyData = rawData.mid(index, keyDataLen);
        setKey(keyData);
    }

    if (keyDataLen > 0) {
        // script
        if (!increaseIndexByLen(index, keyDataLen, 1, rawData)) {
            return;
        }
    } else {
        // script
        if (!increaseIndexByLen(index, 1, 1, rawData)) {
            return;
        }
    }


    quint8 scriptFileNameLen = rawData.at(index);

    if (scriptFileNameLen > 0) {
        if (!increaseIndexByLen(index, 1, 1, rawData)) {
            return;
        }
        QByteArray fileNameBa = rawData.mid(index, scriptFileNameLen);
        m_scriptFileName = QString::fromLatin1(fileNameBa);
        setScriptFileName(m_scriptFileName);
    }

    updateRawData();
}

UdsDownloadFuncBlock::UdsDownloadFuncBlock(UDSClient *udsClient, UdsServiceObject *parent)
    : UdsServiceObject(udsClient, QString("@FD - "), QString("Download Function Block"), DownloadFunctionBlock, parent)
    , m_reqDownloadService(new UdsRequestDownload(udsClient, this))
    , m_transferDataService(new UdsTransferData(udsClient, this))
    , m_reqTransferExitService(new UdsReqTransferExit(udsClient, this))
    , m_process(new QProcess(this))
{
    DownloadContent *baseDownloadInfo = new DownloadContent;
    baseDownloadInfo->addressIdentifier = 0;
    baseDownloadInfo->dataFormatIdentifier = 0;
    baseDownloadInfo->memAddress = 0;
    baseDownloadInfo->memSize = 0;
    m_downloadInfo.append(baseDownloadInfo);

    m_isLongTimeRunningService = true;
    connect(m_reqDownloadService, &UdsRequestDownload::sigServiceLog, this, &UdsDownloadFuncBlock::sigServiceLog);
    connect(m_transferDataService, &UdsTransferData::sigServiceLog, this, &UdsDownloadFuncBlock::sigServiceLog);
    connect(m_reqTransferExitService, &UdsRequestDownload::sigServiceLog, this, &UdsDownloadFuncBlock::sigServiceLog);
    updateRawData();
}

UdsDownloadFuncBlock::~UdsDownloadFuncBlock()
{
    //delete m_pFullSrecordFile;
    //delete m_downloadInfo;
}

QString UdsDownloadFuncBlock::fileName() const
{
    return m_fileName;
}

void UdsDownloadFuncBlock::setFileName(const QString &fileName)
{
    m_fileName = fileName;
    parseFileToDownloadInfo(fileName);
    updateRawData();
}

int UdsDownloadFuncBlock::parseFileToDownloadInfo(const QString &fileName)
{
    clearDownloadList();
    if (fileName.endsWith("bin", Qt::CaseInsensitive)) {
        QByteArray &rawData = m_downloadInfo[0]->data;
        QFile file(fileName);
        if (!file.open(QIODevice::ReadOnly)) {
            return -1;
        }
        QDataStream stream(&file);
        rawData.resize(file.size());
        stream.readRawData(rawData.data(), file.size());
    } else if (fileName.endsWith("hex", Qt::CaseInsensitive)) {
        // input hex
        // output s19
        // then call this fun again
        //QString program = "C:\\Users\\cxl\\Documents\\build-hexfileDecoder-Desktop_Qt_5_10_1_MinGW_32bit-Release\\release\\srec_cat.exe";
        QString program = "srec_cat.exe";
        QFileInfo fileInfo(fileName);
        QFileInfo programInfo(program);
        if (!programInfo.exists()) {
            QMessageBox::information(nullptr, tr("Tranlate Info"), tr("Cannot Find srec_cat.exe tools!"));
            return -1;
        }
        QString outputfileName = fileInfo.absolutePath() +"/"+ fileInfo.baseName() + ".s19";
        QStringList args;
        args.append(fileName);
        args.append("-intel");
        args.append("-output");
        args.append(outputfileName);
        args.append("-Motorola");
        args.append("-address-length=3");
        m_process->start(program, args);
        parseFileToDownloadInfo(outputfileName);
    } else if (fileName.endsWith("s19", Qt::CaseInsensitive)){
        m_pFullSrecordFile = new SrecFile();
        if (m_pFullSrecordFile->load(m_fileName) == -1) {
            delete m_pFullSrecordFile;
            return -1;
        }

        QByteArray block;
        quint32 startAddr = 0;
        int index = 0;
        while (m_pFullSrecordFile->getNextContinuousBlock(&startAddr, &block) != -1) {
            DownloadContent *tmpDownloadContent = nullptr;
            if (index == 0) {
                tmpDownloadContent = m_downloadInfo[0];
            } else {
                tmpDownloadContent = new DownloadContent;
                tmpDownloadContent->dataFormatIdentifier = m_reqDownloadService->dataFormatIdentifier();
                tmpDownloadContent->addressIdentifier = m_reqDownloadService->addressAndLengthFormatIdentifier();
            }

            tmpDownloadContent->memAddress = Utils::Base::hexString2ByteArray(QString::number(startAddr, 16));
            tmpDownloadContent->memSize = Utils::Base::hexString2ByteArray(QString::number(block.size(), 16));
            tmpDownloadContent->data.append(block);
            if (index != 0) {
                m_downloadInfo.push_back(tmpDownloadContent);
            }
            if (index == 0) {
                setMemoryAddress(tmpDownloadContent->memAddress);
                setMemorySize(tmpDownloadContent->memSize);
            }
            startAddr = startAddr + block.size();

            index++;
        }
        delete m_pFullSrecordFile;
    }
    m_totalSize = 0;
    for (int i = 0; i < m_downloadInfo.size(); i++) {
        m_totalSize += m_downloadInfo.at(i)->data.size();
    }
    updateRawData();
    return 0;
}

void UdsDownloadFuncBlock::clearDownloadList()
{
    m_downloadInfo[0]->memAddress.clear();
    m_downloadInfo[0]->memSize.clear();
    m_downloadInfo[0]->data.clear();
    for (int i = 1; i < m_downloadInfo.size(); i++) {
        DownloadContent *p = m_downloadInfo.at(i);
        delete p;
    }
    if (m_downloadInfo.size() > 1) {
        m_downloadInfo.remove(1, m_downloadInfo.size()-1);
    }
}

void UdsDownloadFuncBlock::setRawData(const QByteArray &rawData)
{
    if (rawData.size() < 2) {
        return;
    }
    // 0xfd dataFormatIdentifier addrAndLength memAddress memAddressSize fileName
    setDataFormatIdentifier(rawData.at(1));
    setAddressAndLengthFormatIdentifier(rawData.at(2));

    quint8 memoryAddressLen = (quint8(rawData.at(2))) & 0x0F;
    quint8 memorySizeLen = ((quint8(rawData.at(2))) & 0xF0) >> 4;

    setMemoryAddress(rawData.mid(3, memoryAddressLen));
    setMemorySize(rawData.mid(3 + memoryAddressLen, memorySizeLen));

    QByteArray fileNameBa = rawData.mid(3+memoryAddressLen+memorySizeLen, rawData.size());
    m_fileName = QString::fromLatin1(fileNameBa);
    setFileName(m_fileName);
    updateRawData();
}

void UdsDownloadFuncBlock::updateRawData()
{
    m_rawData.clear();
    m_rawData.append(m_serviceId);
    m_rawData.append(m_reqDownloadService->dataFormatIdentifier());
    m_rawData.append(m_reqDownloadService->addressAndLengthFormatIdentifier());
    m_rawData.append(m_reqDownloadService->memoryAddress());
    m_rawData.append(m_reqDownloadService->memorySize());
    m_rawData.append(m_fileName.toLatin1());
}

void UdsDownloadFuncBlock::setRequestID(quint32 reqId)
{
    UdsServiceObject::setRequestID(reqId);
    m_reqDownloadService->setRequestID(reqId);
    m_transferDataService->setRequestID(reqId);
    m_reqTransferExitService->setRequestID(reqId);
}

void UdsDownloadFuncBlock::setResponseID(quint32 resId)
{
    UdsServiceObject::setResponseID(resId);
    m_reqDownloadService->setResponseID(resId);
    m_transferDataService->setResponseID(resId);
    m_reqTransferExitService->setResponseID(resId);
}

QByteArray UdsDownloadFuncBlock::memorySize() const
{
    return m_reqDownloadService->memorySize();
}

void UdsDownloadFuncBlock::setMemorySize(const QByteArray &memorySize)
{
    m_reqDownloadService->setMemorySize(memorySize);
    m_downloadInfo[0]->memSize = m_reqDownloadService->memorySize();
    updateRawData();
}

QByteArray UdsDownloadFuncBlock::memoryAddress() const
{
    return m_reqDownloadService->memoryAddress();
}

void UdsDownloadFuncBlock::setMemoryAddress(const QByteArray &memoryAddress)
{
    m_reqDownloadService->setMemoryAddress(memoryAddress);   
    m_downloadInfo[0]->memAddress = m_reqDownloadService->memoryAddress();
    updateRawData();
}

quint8 UdsDownloadFuncBlock::addressAndLengthFormatIdentifier() const
{
    return m_reqDownloadService->addressAndLengthFormatIdentifier();
}

void UdsDownloadFuncBlock::setAddressAndLengthFormatIdentifier(const quint8 &addressAndLengthFormatIdentifier)
{
    m_reqDownloadService->setAddressAndLengthFormatIdentifier(addressAndLengthFormatIdentifier);
    for (int i = 0; i < m_downloadInfo.size(); i++) {
        m_downloadInfo[i]->addressIdentifier = addressAndLengthFormatIdentifier;
    }
    updateRawData();
}

quint8 UdsDownloadFuncBlock::dataFormatIdentifier() const
{
    return m_reqDownloadService->dataFormatIdentifier();
}

void UdsDownloadFuncBlock::setDataFormatIdentifier(const quint8 &dataFormatIdentifier)
{
    m_reqDownloadService->setDataFormatIdentifier(dataFormatIdentifier);
    for (int i = 0; i < m_downloadInfo.size(); i++) {
        m_downloadInfo[i]->dataFormatIdentifier = dataFormatIdentifier;
    }
    updateRawData();
}
// TODO add stop feature
// progress
int UdsDownloadFuncBlock::sendCmd(QByteArray &ret)
{
    setServiceState(RUNNING);
    int state = -1;
    m_curProgress = 0;
    for (int i = 0; i < m_downloadInfo.size(); i++) {
        state = requestDownload(m_downloadInfo.at(i), ret);
        if (state == (int)UDSReply::NoError) {
            int maxNumberOfBlockLength = parsemaxNumberOfBlockLength(ret);
            if (maxNumberOfBlockLength == -1) {
                state = (int)UDSReply::UnknownError;
            } else {
                state = transferData(m_downloadInfo.at(i), maxNumberOfBlockLength);
                state = transferExit(ret);
            }
        }
    }


    if (state == (int)UDSReply::NoError) {
        setServiceState(SUCCESSED);
    } else {
        setServiceState(FAILED);
    }
    return state;
}

int UdsDownloadFuncBlock::requestDownload(const DownloadContent *pdownloadInfo, QByteArray &ret)
{
    int state = -1;
    m_reqDownloadService->setDataFormatIdentifier(pdownloadInfo->dataFormatIdentifier);
    m_reqDownloadService->setAddressAndLengthFormatIdentifier(pdownloadInfo->addressIdentifier);
    m_reqDownloadService->setMemoryAddress(pdownloadInfo->memAddress);
    m_reqDownloadService->setMemorySize(pdownloadInfo->memSize);
    state = m_reqDownloadService->sendCmd(ret);
    handleNegativeResponseState(ret, state);
    return state;
}

int UdsDownloadFuncBlock::transferExit(QByteArray &ret)
{
    int state = -1;
    state = m_reqTransferExitService->sendCmd(ret);
    handleNegativeResponseState(ret, state);
    return state;
}

int UdsDownloadFuncBlock::transferData(const DownloadContent* downloadinfo, int maxNumberOfBlockLength)
{
    //serviceStateIndicationBeforeSendCmd();
    // 1. request Download get maxTransferData size
    // 2. calculate payload size
    // 3. construct package date for every transfer data and increase
    int state = -1;
    QByteArray ret;
    quint8 blockSequence = 1;
    //QByteArray rawData(maxNumberOfBlockLength - 2, 0);
    //quint64 prePos = 0;    
    int pos = 0;
    while (pos < downloadinfo->data.size() && m_serviceState == RUNNING) {
        QByteArray rawData = downloadinfo->data.mid(pos, maxNumberOfBlockLength - 2);
        pos += (maxNumberOfBlockLength - 2);
        handleCurrentProcess(rawData.size());

        m_transferDataService->setBlockSequence(blockSequence);
        m_transferDataService->setPayLoadData(rawData);
        int state = m_transferDataService->sendCmd(ret);
        handleNegativeResponseState(ret, state);

        // parse ret
        // if failed send out error
        if (state != (int)UDSReply::NoError) {
            break;
        }
        blockSequence++;
        if (blockSequence % 0xFF == 0) {
            QCoreApplication::processEvents();
        }
    }
    m_sizeAccumulated = 0;
    m_curPos = 0;
    return state;
}

int UdsDownloadFuncBlock::transferData(QString binFileName, int maxNumberOfBlockLength)
{
    // handle file
    QFile file(binFileName);
    if (!file.open(QIODevice::ReadOnly)) {
        return UDSReply::UnknownError;
    }
    QDataStream stream(&file);
    //serviceStateIndicationBeforeSendCmd();
    // 1. request Download get maxTransferData size
    // 2. calculate payload size
    // 3. construct package date for every transfer data and increase
    const quint64 totalSize = file.size();

    int state = -1;
    QByteArray ret;
    quint8 blockSequence = 1;
    QByteArray rawData(maxNumberOfBlockLength - 2, 0);
    quint64 prePos = 0;
    m_curProgress = 0;
    while (!stream.atEnd() && m_serviceState == RUNNING) {
        quint32 readSize = stream.readRawData(rawData.data(), maxNumberOfBlockLength - 2);
        handleCurrentProcess(file, prePos, totalSize);

        m_transferDataService->setBlockSequence(blockSequence);
        m_transferDataService->setPayLoadData(rawData.left(readSize));
        int state = m_transferDataService->sendCmd(ret);
        handleNegativeResponseState(ret, state);

        // parse ret
        // if failed send out error
        if (state != (int)UDSReply::NoError) {
            break;
        }
        blockSequence++;
        if (blockSequence % 0xFF == 0) {
            QCoreApplication::processEvents();
        }
    }
    file.close();
    return state;
}

void UdsDownloadFuncBlock::handleCurrentProcess(const QFile &file, quint64 &prePos,const quint64 &totalSize)
{
    double curPos = file.pos();
    if ((curPos - prePos) * 1.0 / totalSize >= 0.01) {
        m_curProgress = QVariant(curPos * 100.0 / totalSize).toInt();
        emit sigCurrTransferDataProgress(m_curProgress);
    }
}

void UdsDownloadFuncBlock::handleCurrentProcess(int sizeSended)
{
    m_sizeAccumulated += sizeSended;
    if (m_sizeAccumulated * 1.0 / m_totalSize >= 0.01) {
        m_curPos += m_sizeAccumulated;
        m_sizeAccumulated = 0;
        m_curProgress = QVariant(m_curPos * 100.0 / m_totalSize).toInt();
        emit sigCurrTransferDataProgress(m_curProgress);
    }
}
int UdsDownloadFuncBlock::parsemaxNumberOfBlockLength(QByteArray &ret)
{
    if (ret.size() <= 2) {
        // get maxNumberOfBlockLength failed;
        setServiceState(FAILED);
        return -1;
    }
    QByteArray maxNumberOfBlockLengthBa = ret.right(ret.size() - 2);

    quint32 maxNumberOfBlockLength = Utils::Base::byteArray2Ux(maxNumberOfBlockLengthBa, maxNumberOfBlockLengthBa.size());

    if (maxNumberOfBlockLength == 0) {
        setServiceState(FAILED);
        return -1;
    }

    return maxNumberOfBlockLength;
}

#if 0
UdsDownloadFuncBlockS19::UdsDownloadFuncBlockS19(UDSClient *udsClient, UdsServiceObject *parent)
    : UdsDownloadFuncBlock(udsClient)
{
    this->setServiceName("Download Function Block S19");
    m_serviceType = DownloadFunctionBlockS19;
    m_nameHead = QString("@FD - ");
    m_pFullSrecordFile = new SrecFile();
    m_pDownloadInfo = new QVector<DownloadContent>();
}

UdsDownloadFuncBlockS19::~UdsDownloadFuncBlockS19()
{
    delete m_pFullSrecordFile;
    delete m_pDownloadInfo;
}

int UdsDownloadFuncBlockS19::sendCmd(QByteArray &ret)
{
    for(DownloadContent item : *m_pDownloadInfo) {
        //m_reqDownloadService->setDataFormatIdentifier(m_da);
        //m_reqDownloadService->setAddressAndLengthFormatIdentifier();
        m_reqDownloadService->setMemoryAddress(item.memAddress);
        m_reqDownloadService->setMemorySize(item.memSize);
        int state = m_reqDownloadService->sendCmd(ret);
        handleNegativeResponseState(ret, state);
        if (state == (int)UDSReply::NoError) {
            if (ret.size() <= 2) {
                // get maxNumberOfBlockLength failed;
                setServiceState(FAILED);
                return (int)UDSReply::UnknownError;
            }
            QByteArray maxNumberOfBlockLengthBa = ret.right(ret.size() - 2);

            quint32 maxNumberOfBlockLength = Utils::Base::byteArray2Ux(maxNumberOfBlockLengthBa, maxNumberOfBlockLengthBa.size());

            if (maxNumberOfBlockLength == 0) {
                setServiceState(FAILED);
                return (int)UDSReply::UnknownError;
            }

            quint8 blockSequence = 1;
            QByteArray rawData;
            rawData.resize(maxNumberOfBlockLength - 2);
            quint64 prePos = 0;
            m_curProgress = 0;
            while (!stream.atEnd() && m_serviceState == RUNNING) {
                quint32 readSize = stream.readRawData(rawData.data(), maxNumberOfBlockLength - 2);
                double curPos = file.pos();
                if ((curPos - prePos) * 1.0 / totalSize >= 0.01) {
                    emit sigCurrTransferDataProgress(QVariant(curPos*100.0/totalSize).toInt());
                    m_curProgress = QVariant(curPos*100.0/totalSize).toInt();
                }
                m_transferDataService->setBlockSequence(blockSequence);
                m_transferDataService->setPayLoadData(rawData.left(readSize));
                state = m_transferDataService->sendCmd(ret);
                handleNegativeResponseState(ret, state);
                // parse ret
                // if failed send out error
                // if success continue;
                if (state != (int)UDSReply::NoError) {
                    break;
                }
                blockSequence++;
                if (blockSequence % 0xFF == 0) {
                    QCoreApplication::processEvents();
                }

            }

            state = m_reqTransferExitService->sendCmd(ret);
            handleNegativeResponseState(ret, state);



        }

        if (state == (int)UDSReply::NoError) {
            setServiceState(SUCCESSED);
        } else {
            setServiceState(FAILED);
        }
        return state;

    }
    // handle file
    QFile file(m_fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        return UDSReply::UnknownError;
    }
    QDataStream stream(&file);
    //serviceStateIndicationBeforeSendCmd();
    // 1. request Download get maxTransferData size
    // 2. calculate payload size
    // 3. construct package date for every transfer data and increase
    quint64 totalSize = file.size();
    setServiceState(RUNNING);
    int state = m_reqDownloadService->sendCmd(ret);
    handleNegativeResponseState(ret, state);
    if (state == (int)UDSReply::NoError) {
        if (ret.size() <= 2) {
            // get maxNumberOfBlockLength failed;
            setServiceState(FAILED);
            return (int)UDSReply::UnknownError;
        }
        QByteArray maxNumberOfBlockLengthBa = ret.right(ret.size() - 2);

        quint32 maxNumberOfBlockLength = Utils::Base::byteArray2Ux(maxNumberOfBlockLengthBa, maxNumberOfBlockLengthBa.size());

        if (maxNumberOfBlockLength == 0) {
            setServiceState(FAILED);
            return (int)UDSReply::UnknownError;
        }
        quint8 blockSequence = 1;
        QByteArray rawData;
        rawData.resize(maxNumberOfBlockLength - 2);
        quint64 prePos = 0;
        m_curProgress = 0;
        while (!stream.atEnd() && m_serviceState == RUNNING) {
            quint32 readSize = stream.readRawData(rawData.data(), maxNumberOfBlockLength - 2);
            double curPos = file.pos();
            if ((curPos - prePos) * 1.0 / totalSize >= 0.01) {
                emit sigCurrTransferDataProgress(QVariant(curPos*100.0/totalSize).toInt());
                m_curProgress = QVariant(curPos*100.0/totalSize).toInt();
            }
            m_transferDataService->setBlockSequence(blockSequence);
            m_transferDataService->setPayLoadData(rawData.left(readSize));
            state = m_transferDataService->sendCmd(ret);
            handleNegativeResponseState(ret, state);
            // parse ret
            // if failed send out error
            // if success continue;
            if (state != (int)UDSReply::NoError) {
                break;
            }
            blockSequence++;
            if (blockSequence % 0xFF == 0) {
                QCoreApplication::processEvents();
            }

        }

        state = m_reqTransferExitService->sendCmd(ret);
        handleNegativeResponseState(ret, state);
    }
    file.close();
    if (state == (int)UDSReply::NoError) {
        setServiceState(SUCCESSED);
    } else {
        setServiceState(FAILED);
    }
    return state;
}

void UdsDownloadFuncBlockS19::setFileName(const QString &fileName)
{
    m_fileName = fileName;
    parseS19ToDownloadInfo();
}
#endif

