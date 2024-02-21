#include <QDebug>
#include <functional>

#include "bscore.h"
#include "framedata.h"
#include "databasemanager.h"
#include "xbusframe.h"
#include "xcmdframe.h"
#include "scriptConstants.h"
//#include "deviceconfig.h"
#include "utils.h"
#include "mainwindow.h"
//#include "simulationframe.h"
//#include "fr_commander.h"
#include "xcommdefine.h"
#include <QMutexLocker>
#include "wizbus_basic.h"
#include "connobject.h"
#include "xblock/xblock.h"

int BsMessageWrapper::getSignalRawValue(BsMessage* o, const QString &signalName)
{
    if (!o->m_frameData->sigs.contains(signalName)) {
        return -1;
    }

    return o->m_frameData->sigs.value(signalName).rawValue;
}

double BsMessageWrapper::getSignalPhyValue(BsMessage* o, const QString &signalName)
{
    if (!o->m_frameData->sigs.contains(signalName)) {
        return -1;
    }

    return o->m_frameData->sigs.value(signalName).phyValue;
}

BsCore::BsCore(QObject *parent)
    : QObject(parent)
{
    qRegisterMetaType<BsCore::eventType>("BsCore::eventType");
    connect(this, &BsCore::eventTrigger, this, &BsCore::eventOperation);
    connect(this, &BsCore::eventTriggerByModule, this, &BsCore::eventOperationByModule);
    m_container = new PyContainer();
    m_container->addBsCore(this);
    qRegisterMetaType<BsMessage>("BsMessage");
    qRegisterMetaType<BsMessage*>("BsMessage*");
    qRegisterMetaType<QList<BsMessage>>("QList<BsMessage>");
    initFucMap();
    //    qRegisterMetaType<TestMessage>("TestMessage");
}

BsCore::~BsCore()
{
    if(m_container)
        m_container->deleteLater();

}

void BsCore::log(const QString &msg)
{
    qInfo() <<msg;
}

void BsCore::convertSlotId(QString &para_temp){

    bool ok = false;
    para_temp.remove("0x");
    para_temp.remove("0X");

    int id = para_temp.toInt(&ok, 16);
    if (ok) {
        para_temp = Utils::Base::formatHexNum(id);
    }

}

int BsCore::registerFuc(int type, const QString &fucName, const QString &para)
{
    if (!m_registerFucMap.contains(static_cast<eventType>(type))) {
        return -1;
    }
    m_registerFucMap.value(static_cast<eventType>(type))(type, fucName, para);
    return 0;
}

bool BsCore::getRegisterFuc(const QString &moduleName, eventType type, QVariant para, QString &fucName)
{
    FrameDataWrapper wrapper;
    bool is;
    switch (uint8_t(type)) {
    case eMessage:
        wrapper = para.value<FrameDataWrapper>();
        return getRegisterFucByModule(moduleName, type, wrapper.m_fdPtr->message_id, fucName);
    case eSignal:
        wrapper = para.value<FrameDataWrapper>();
        is = getRegisterFucByModule(moduleName, type, wrapper.m_fdPtr->message_id, fucName);
        return is;
    default:
        return getRegisterFucByModule(moduleName, type, para.toString(), fucName);

    }
}

bool BsCore::getRegisterFucByModule(const QString &moduleName, eventType type, QVariant para, QString &fucName)
{
    if (!m_modulesInfo.contains(moduleName)) {
        return false;
    }
    if (!m_modulesInfo[moduleName].registerFucs.contains(type)) {
        return false;
    }
    if (!m_modulesInfo[moduleName].registerFucs[type].contains(para.toString())) {
        return false;
    }
    fucName = m_modulesInfo[moduleName].registerFucs[type][para.toString()];
    return true;
}

QString BsCore::newTimer(const QString &timerName, const QString &moduleName)
{
    m_modulesInfo[moduleName].timerMap[timerName] = new QTimer(this);
    m_modulesInfo[moduleName].timerMap[timerName]->setSingleShot(true);
    return timerName;
}

int BsCore::setTimer(const QString &timerName, int msecs, const QString &moduleName)
{
    if (!m_modulesInfo.contains(moduleName) || !m_modulesInfo[moduleName].timerMap.contains(timerName)) {
        return -1;
    }
    m_modulesInfo[moduleName].timerMap[timerName]->blockSignals(false);
    m_modulesInfo[moduleName].timerMap[timerName]->start(msecs);
    return 0;
}

int BsCore::deleteTimer(const QString &timerName, const QString &moduleName)
{
    if (!m_modulesInfo.contains(moduleName))
        return -1;
    if (!m_modulesInfo[moduleName].timerMap.contains(timerName))
        return -1;
    m_modulesInfo[moduleName].timerMap[timerName]->blockSignals(true);
    return 0;
//    m_modulesInfo[moduleName].timerMap.remove(timerName);

//    QString fucName = "";
//    if (!getRegisterFucByModule(moduleName, eTimer, timerName, fucName)) {
//        return;
//    }

//    m_modulesInfo[moduleName].registerFucs[eTimer].remove(timerName);
}

int BsCore::sendFrame(QString busName, quint32 slotID, QByteArray data)
{
    int bus = XCD_CONSTANTS::getBusIndex(busName);
    QString realChannel = AppSingleton<ConnObject>::instance().getRealName(curChannel);
    TxDataMessage message;
    message.m_Id.canId = slotID;
    message.dataLen = data.count();
    message.data = (wb_uint8_t*)data.data();
    message.option.CanOption.option = 0;
//    if(m_isFd) message.option.CanOption.option |= 1<<7;
//    if(m_isBrs) message.option.CanOption.option |= 1<<6;
    wbSendMsg(realChannel.toLatin1().data(),&message);
    if (bus == -1)
        return -1;
    if (m_pro != nullptr) {
        XBusFrame *frm = new XBusFrame(bus, false, slotID, data);
//        m_pro->sendFrame(frm);


    }
    return 0;
}

int BsCore::updateFrameByName(QString frName, QByteArray data, QString moduleName)
{
//    QList<SimulationWindow*> smlist = m_pro->getMw()->getSmWindow();
//    int index = m_pro->currentTab();
//    if (smlist.size() <= index)
//        return -1;
//    SimulationWindow* window = smlist[index];
//    if (window == nullptr) return -1;
//    QList<XBlock*> xbs = window->getView()->getXbs();
//    for (int j = 0; j < xbs.size(); j++) {
//        if (xbs[j] == nullptr) continue;
//        if (xbs[j]->getName() != moduleName) continue;
//        XFrameData *frm = xbs[j]->getSendDataFrameByName(frName);
//        frm->setPayload(data);
//    }
    return 0;
}

int BsCore::updateFrameById(quint32 slotId, QByteArray data, QString moduleName)
{
//    QList<SimulationWindow*> smlist = m_pro->getMw()->getSmWindow();
//    int index = m_pro->currentTab();
//    if (smlist.size() <= index)
//        return -1;
//    SimulationWindow* window = smlist[index];
//    if (window == nullptr) return -1;
//    QList<XBlock*> xbs = window->getView()->getXbs();
//    for (int j = 0; j < xbs.size(); j++) {
//        if (xbs[j] == nullptr) continue;
//        if (xbs[j]->getName() != moduleName) continue;
//        XFrameData *frm = xbs[j]->getSendDataFrameById(slotId);
//        frm->setPayload(data);
//    }
    return 0;
}

int BsCore::updateSignalByName(QString frName, QString sigName, double phyValue, QString moduleName)
{
//    QList<SimulationWindow*> smlist = m_pro->getMw()->getSmWindow();
//    int index = m_pro->currentTab();
//    if (smlist.size() <= index)
//        return -1;
//    SimulationWindow* window = smlist[index];
//    if (window == nullptr) return -1;
//    QList<XBlock*> xbs = window->getView()->getXbs();
//    for (int j = 0; j < xbs.size(); j++) {
//        if (xbs[j] == nullptr) continue;
//        if (xbs[j]->getName() != moduleName) continue;
//        int row = xbs[j]->getSendDataIndexByName(frName);
//        if (row == -1)
//            return -1;
//        XFrameData &frm = bs.second->getSendDataCyclicMap()[row];
//        QList<Modifier> &modifiers = frm.m_modifiers;
//        QMap<QString, Modifier> &modifiersMap = frm.m_modifiersMap;
//        if (IS_BUS_FLEXRAY(frm.bus())) {
//            for (int i = 0; i < modifiers.count(); i++) {
//                if (modifiers[i].m_xDbSignal.name() == sigName) {
//                    const ASAM::FIBEX::FBSignal *pSignal = modifiers.at(i).m_xDbSignal.getFibexSignalPtr();
//                    if (pSignal) {
//                        modifiers[i].m_phyValue = phyValue;
//                        modifiers[i].m_rawValue = pSignal->physicalToRawValue(modifiers[i].m_phyValue);
//                        pSignal->encode((uint8_t *)frm.data().data(), modifiers[i].m_rawValue);
//                        if (modifiersMap.contains(modifiers[i].m_xDbSignal.name()))
//                            modifiersMap[modifiers[i].m_xDbSignal.name()] = modifiers[i];
//                    }
//                    break;
//                }
//            }
//        } else if (IS_BUS_CAN(frm.bus())) {
//            for (int i = 0; i < modifiers.count(); i++) {
//                if (modifiers[i].m_xDbSignal.name() == sigName) {
//                    const Vector::DBC::Signal *pSignal = modifiers.at(i).m_xDbSignal.getDbcSignalPtr();
//                    if (pSignal) {
//                        modifiers[i].m_phyValue = phyValue;
//                        modifiers[i].m_rawValue = pSignal->physicalToRawValue(modifiers[i].m_phyValue);
//                        pSignal->encode((uint8_t *)frm.data().data(), modifiers[i].m_rawValue);
//                        if (modifiersMap.contains(modifiers[i].m_xDbSignal.name()))
//                            modifiersMap[modifiers[i].m_xDbSignal.name()] = modifiers[i];
//                    }
//                    break;
//                }
//            }
//        }
//    }
    return 0;
}

int BsCore::updateSignalById(quint32 slotId, QString sigName, double phyValue, QString moduleName)
{
//    QList<SimulationWindow*> smlist = m_pro->getMw()->getSmWindow();
//    int index = m_pro->currentTab();
//    if (smlist.size() <= index)
//        return -1;
//    SimulationWindow* window = smlist[index];
//    if (window == nullptr) return -1;
//    QList<XBlock*> xbs = window->getView()->getXbs();
//    for (int j = 0; j < xbs.size(); j++) {
//        if (xbs[j] == nullptr) continue;
//        if (xbs[j]->getName() != moduleName) continue;
//        int row = xbs[j]->getSendDataIndexById(slotId);
//        if (row == -1)
//            return -1;
//        XFrameData &frm = bs.second->getSendDataCyclicMap()[row];
//        QList<Modifier> &modifiers = frm.m_modifiers;
//        QMap<QString, Modifier> &modifiersMap = frm.m_modifiersMap;
//        if (IS_BUS_CAN(frm.bus())) {
//            for (int i = 0; i < modifiers.count(); i++) {
//                if(modifiers[i].m_xDbSignal.name() == sigName){
//                    const Vector::DBC::Signal *pSignal = modifiers.at(i).m_xDbSignal.getDbcSignalPtr();
//                    if (pSignal) {
//                        modifiers[i].m_phyValue = phyValue;
//                        modifiers[i].m_rawValue = pSignal->physicalToRawValue(modifiers[i].m_phyValue);
//                        pSignal->encode((uint8_t *)frm.data().data(), modifiers[i].m_rawValue);
//                        //                    SimulationFRNodeFrame *simulationCanfrm = reinterpret_cast<SimulationFRNodeFrame *>(xb->getFrame());
//                        //                    if (simulationCanfrm->igBlockConfig != nullptr)
//                        //                        simulationCanfrm->igBlockConfig->getModelMessage()->rowChanged(row);
//                        if (modifiersMap.contains(modifiers[i].m_xDbSignal.name()))
//                            modifiersMap[modifiers[i].m_xDbSignal.name()] = modifiers[i];
//                    }
//                    break;
//                }
//            }
//        }
//    }
    return 0;
}

int BsCore::updateFlexrayFrame(QString frName, QByteArray data, QString moduleName)
{
//    ASAM::FIBEX::Fibex *frNetwork = AppSingleton<DataBaseManager>::Instance()->getFibexNetwork(BUS_FLEXRAY1);
//    auto frm = frNetwork->getFrameByName(frName);
//    QSharedPointer<XFrameData> frPtr = AppSingleton<TotalMessage>::instance().GetFrame(FibexFrameKey(frm->m_slotId, frm->m_baseCycle, frm->m_cycleRepetition), frNetwork);
//    if (frPtr.isNull()) return -1;
//    frPtr->setEnable(true);
//    frPtr->setData(data);
//    FRCommander::updateFrMsg2Device(*(frPtr.data()), m_pro);
    return 0;
}

int BsCore::updateFlexrayFrame(qint32 slotId, qint16 baseCycle, qint16 cycleRepetition, QByteArray data, QString moduleName)
{
//    FibexFrameKey frmKey(slotId, baseCycle, cycleRepetition);
//    ASAM::FIBEX::Fibex *frNetwork = AppSingleton<DataBaseManager>::Instance()->getFibexNetwork(BUS_FLEXRAY1);
//    if (frNetwork == nullptr) return -1;
//    QSharedPointer<XFrameData> frPtr = AppSingleton<TotalMessage>::instance().GetFrame(frmKey, frNetwork);
//    if (frPtr.isNull()) return -1;
//    frPtr->setEnable(true);
//    frPtr->setData(data);
//    FRCommander::updateFrMsg2Device(*(frPtr.data()), m_pro);
    return 0;
}

int BsCore::updateFlexraySignal(QString frName, QString sigName, double phyValue, QString moduleName)
{
//    ASAM::FIBEX::Fibex *frNetwork = AppSingleton<DataBaseManager>::Instance()->getFibexNetwork(BUS_FLEXRAY1);
//    auto frm = frNetwork->getFrameByName(frName);
//    QSharedPointer<XFrameData> frPtr = AppSingleton<TotalMessage>::instance().GetFrame(FibexFrameKey(frm->m_slotId, frm->m_baseCycle, frm->m_cycleRepetition), frNetwork);
//    if (frPtr.isNull()) return -1;
//    QList<Modifier> &modifiers = frPtr.data()->m_modifiers;
//    frPtr.data()->setEnable(true);
//    for (auto &modifier : modifiers) {
//        ASAM::FIBEX::FBSignal *pSignal = const_cast<ASAM::FIBEX::FBSignal *>(modifier.m_xDbSignal.getFibexSignalPtr());
//        if (pSignal->name() != sigName) continue;
//        double rawValue = pSignal->physicalToRawValue(phyValue);
//        pSignal->encode((uint8_t *)frPtr->data().data(), rawValue);

//    }
//    FRCommander::updateFrMsg2Device(*(frPtr.data()), m_pro);
    return 0;
}

int BsCore::updateFlexraySignal(quint32 slotId, qint16 baseCycle, qint16 cycleRepetition, QString sigName, double phyValue, QString moduleName)
{

//    FibexFrameKey frmKey(slotId, baseCycle, cycleRepetition);
//    ASAM::FIBEX::Fibex *frNetwork = DataBaseManager::Instance()->getFibexNetwork(BUS_FLEXRAY1);
//    if (frNetwork == nullptr) return -1;
//    QSharedPointer<XFrameData> frPtr = AppSingleton<TotalMessage>::instance().GetFrame(frmKey, frNetwork);
//    if (frPtr.isNull()) return -1;
//    QList<Modifier> &modifiers = frPtr.data()->m_modifiers;
//    frPtr.data()->setEnable(true);
//    for (auto &modifier : modifiers) {
//        ASAM::FIBEX::FBSignal *pSignal = const_cast<ASAM::FIBEX::FBSignal *>(modifier.m_xDbSignal.getFibexSignalPtr());
//        if (pSignal->name() != sigName) continue;
//        double rawValue = pSignal->physicalToRawValue(phyValue);
//        pSignal->encode((uint8_t *)frPtr->data().data(), rawValue);
//    }
//    FRCommander::updateFrMsg2Device(*(frPtr.data()), m_pro);
    return 0;
}

void BsCore::eventOperation(BsCore::eventType type, const QVariant &para)
{
    for (auto it = m_modulesInfo.begin(); it != m_modulesInfo.end(); it++) {
        eventOperationByModule(it.key(), type, para);
    }
}

void BsCore::addNodeFile(const QString &filePath, QVariant parent)
{
    XBlock *node = parent.value<XBlock *>();
    QString nodeName = parent.toString();
    if (node != nullptr)
        nodeName = node->getName();
    m_currentModuleName = nodeName;
    if (filePath.endsWith(".sapy") ||  filePath.endsWith(".py")){
        m_container->deleteModule(nodeName);
        deleteModule(nodeName);
    }
    m_modulesInfo.insert(nodeName, ModuleInfo());
    m_modulesInfo[nodeName].parent = parent;
    m_modulesInfo[nodeName].scriptPath = filePath;
    m_container->evalFileByModuleName(filePath, nodeName);
}

int BsCore::eventOperationByModule(const QString &moduleName, BsCore::eventType type, const QVariant &para)
{
//    if (m_pro->getAction() != 1) // if the communication have not started;
//        return -1;
    if (!m_eventOperationMap.contains(static_cast<eventType>(type))) {
        return -1;
    }
//    if (type == eMessage) {   //可能会阻塞在这里
//        emit eventTriggerByModule(moduleName, eSignal, para);
//    }
    m_eventOperationMap.value(static_cast<eventType>(type))(moduleName, type, para);
    return 0;
}

int BsCore::setCanFrequency(QString busName, int frequency)
{
    int bus = XCD_CONSTANTS::getBusIndex(busName);
    QByteArray raw = XCmdFrame::buildCanCmdSetFrequency(bus, frequency);
    m_pro->sendMsgRaw(raw);
    return 0;
}

int BsCore::setCanFdOption(QString busName, bool canFdEnable, bool brsEnable, int arbiRate, int dataRate)
{
    int bus = XCD_CONSTANTS::getBusIndex(busName);
    int arbiIndex = getfdArbitrationRateIndexByValue(arbiRate);
    int dataIndex = getfdDataRateIndexByValue(dataRate);
    if (arbiIndex == -1 || dataIndex == -1)
        return -1;
    QByteArray raw = XCmdFrame::buildCanCmdSetFdOptions(bus, canFdEnable, brsEnable, arbiIndex, dataIndex);
    m_pro->sendMsgRaw(raw);
    return 0;
}

int BsCore::setCanEnable(QString busName, bool enable)
{
    int bus = XCD_CONSTANTS::getBusIndex(busName);
    if (bus == -1)
        return -1;
    int m_enableProtocolId = XBusFrame::getBusTypeValue(bus);
    if (m_enableProtocolId == 0)
        return -1;
    m_protocolIdMap[m_enableProtocolId] = enable;
    m_pro->sendMsgRaw(XCmdFrame::buildCfgCmdGetSSBusProtocols());
    return 0;
}

int BsCore::sendProtocolEnableMsg()
{
    static QByteArray oldArray;
    oldArray = protocolArray;
    for (auto iter = m_protocolIdMap.begin(); iter != m_protocolIdMap.end(); iter++) {
        if (iter.value()){
            if (!protocolArray.contains(iter.key()))
                protocolArray.append(iter.key());
        } else {
            if (protocolArray.contains(iter.key()))
                removeFromByteArray(protocolArray, iter.key());
        }
    }
    if (!isArrayDifferent(protocolArray, oldArray))
        return -1;
    m_pro->sendMsgRaw(XCmdFrame::buildCfgCmdSetSSBusProtocols(protocolArray));
    return 0;
}

void BsCore::handleCmdResponse(const QByteArray &raw) {
    XCmdFrame frame(raw);
    if (!frame.isValid() && (!frame.isCommandFrame())) {
        return;
    }
    XCmdFrame::CommandType type = frame.getCmdType();

    if (!frame.isProtocolCommandFrame()) {
        switch (quint8(type)) {
            case XCmdFrame::CMD_CFG_REQSSBUS:
            {
                 protocolArray = frame.data();
                 sendProtocolEnableMsg();
            }
        }
    }
}

bool BsCore::isArrayDifferent(QByteArray newArray, QByteArray oldArray)
{
    if (newArray.size() != oldArray.size())
        return true;
    for (auto elem : newArray) {
        if (!oldArray.contains(elem)) {
            return true;
        }
    }
    return false;
}

PyContainer *BsCore::container() const
{
    return m_container;
}

void BsCore::transToStrPara(BsCore::eventType type, const QVariant &para, QString &strPara)
{
    switch(type) {
        case eKey:
        {
            int key = para.toInt();
            QString strKey = "";
            strKey.append(key);
            strPara = strKey.toLower();
            break;
        }
        case eMessage:
        {
            FrameDataWrapper wrapper = para.value<FrameDataWrapper>();
            strPara = wrapper.m_fdPtr->message_id;
            break;
        }
        default:
            strPara = para.toString();
            break;
    }
}

void BsCore::initFucMap()
{
    m_registerFucMap.insert(eKey, std::bind(&BsCore::registerKeyEvent, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_registerFucMap.insert(eMessage, std::bind(&BsCore::registerMessageEvent, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_registerFucMap.insert(eStart, std::bind(&BsCore::registerDefaultEvent, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_registerFucMap.insert(eStop, std::bind(&BsCore::registerDefaultEvent, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_registerFucMap.insert(eSignal, std::bind(&BsCore::registerSignalEvent, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_registerFucMap.insert(eTimer, std::bind(&BsCore::registerTimerEvent, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_registerFucMap.insert(eSignalUpdate, std::bind(&BsCore::registerDefaultEvent, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));

    m_eventOperationMap.insert(eKey, std::bind(&BsCore::eventDefaultOperation, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_eventOperationMap.insert(eMessage, std::bind(&BsCore::eventMessageOperation, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_eventOperationMap.insert(eStart, std::bind(&BsCore::eventDefaultOperation, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_eventOperationMap.insert(eStop, std::bind(&BsCore::eventDefaultOperation, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_eventOperationMap.insert(eSignal, std::bind(&BsCore::eventSignalOperation, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_eventOperationMap.insert(eTimer, std::bind(&BsCore::eventDefaultOperation, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_eventOperationMap.insert(eSignalUpdate, std::bind(&BsCore::eventDefaultOperation, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
}

void BsCore::deleteModule(QString moduleName){
    if(m_modulesInfo.contains(moduleName)) {
        if (m_modulesInfo[moduleName].msgFilter != nullptr) {
            delete m_modulesInfo[moduleName].msgFilter;
            m_modulesInfo[moduleName].msgFilter = nullptr;
        }

        m_modulesInfo.remove(moduleName);
    }
}

void BsCore::setIProject(IProject *pro)
{
    m_pro = pro;
    connect(m_pro, &IProject::halCmdFrameResponse, this, &BsCore::handleCmdResponse);
}


void BsCore::registerDefaultEvent(int type, const QString &fucName, const QString &para)
{
    m_modulesInfo[m_currentModuleName].registerFucs[static_cast<eventType>(type)][para] = fucName;
}

void BsCore::registerTimerEvent(int /*type*/, const QString &fucName, const QString &para)
{
    m_modulesInfo[m_currentModuleName].registerFucs[eTimer][para] = fucName;
    connect(m_modulesInfo[m_currentModuleName].timerMap[para], &QTimer::timeout, [=] () {
        eventOperationByModule(m_currentModuleName, eTimer, para);
    });
}

//! @param para formats example: "signalName", "signalName1, signalName2"
void BsCore::registerSignalEvent(int /*type*/, const QString &fucName , const QString &para)
{
    if (m_modulesInfo.contains(m_currentModuleName)) {
        XBlock *node = m_modulesInfo.value(m_currentModuleName).parent.value<XBlock *>();
        if (node == nullptr)
            return;
        QString msgName;
        if (IS_BUS_CAN(node->bus())) {
            auto database = AppSingleton<DataBaseManager>::instance().getDbcNetwork(curChannel);
            if (database == nullptr) {
                return;
            }

            auto signal = database->findSignalByName(para);
            if (signal == nullptr) {
                return;
            }

            auto msg = signal->parentMessage;
            if (msg == nullptr) {
                return;
            }
            msgName = msg->name;
        } else if (IS_BUS_FLEXRAY(node->bus())) {
//            auto database = AppSingleton<DataBaseManager>::instance().getFibexNetwork(curChannel);
//            if (database == nullptr) {
//                return;
//            }

//            for (auto frm : database->m_frames) {
//                for (auto sig : frm->m_signals) {
//                    if (sig->name() == para) {
//                        msgName = frm->name();
//                        break;
//                    }
//                }
//            }
        } else if (IS_BUS_LIN(m_pro->currentTab())) {

        }

        m_modulesInfo[m_currentModuleName].registerSignals[msgName].push_back(para);
        m_modulesInfo[m_currentModuleName].registerFucs[eSignal][para] = fucName;
    }
}

//! @param para formats example: "0x12", "0x12, 0x13", "messagename", "messagename1, messagename2"
//! "0x12-0x14", "*". "*" means triggered by all frames, need special operation
void BsCore::registerMessageEvent(int /*type*/, const QString &fucName, const QString &para)
{
    QStringList msgIdList;
    QString paraTemp = para.simplified();
    if (paraTemp.contains('-')) {
        QStringList paraList = paraTemp.split('-');
        bool ok = false;
        int start = paraList[0].toInt(&ok, 16);
        if (!ok) return;
        int end = paraList[1].toInt(&ok, 16);
        if (!ok) return;
        for(int i = start; i <= end; i++){
            msgIdList.append(QString::number(i, 16));
        }
    } else {
        msgIdList = paraTemp.split(',');
    }
    for(auto &elem : msgIdList) {
        convertSlotId(elem);
        m_modulesInfo[m_currentModuleName].registerFucs[eMessage][elem] = fucName;
    }
}

void BsCore::registerKeyEvent(int /*type*/, const QString &fucName, const QString &para)
{
    QString keyStr = para.toLower();
    QString keyValue;
    if (keyMap.contains(keyStr)) {
        keyValue = QString::number(keyMap[keyStr],16);
        m_modulesInfo[m_currentModuleName].registerFucs[eKey][keyValue] = fucName;
    }
}

void BsCore::killThreads()
{
    qInfo()<<"kill进程";
    for(auto bindingList : threadsManager) {
        for (auto binding : bindingList) {
            if (binding->thread->isRunning()) {
                binding->thread->terminate();
                binding->thread->deleteLater();
            }
            qInfo()<<binding->thread->isFinished();
        }
    }
    threadsManager.clear();

    m_containerMutex.tryLock();//无论锁是否被锁，都尝试锁住，然后解锁，确保锁变成解锁状态。
    m_containerMutex.unlock();
}

void BsCore::eventDefaultOperation(const QString &moduleName, BsCore::eventType type, const QVariant &para)
{
    QString fucName = "";
//    bool iseStopExist = true;
    if (!getRegisterFucByModule(moduleName, type, para.toString(), fucName)) {
            return;
    }
    /// @date: 2023-12-25  17:58 change by ly
    /// @brief:经测试该功能禁用，属遗留问题，会开启多线程，导致程序报错
//    if (!fucName.isEmpty()) {
//        EventThread *thread = getEventThread(moduleName, fucName);
//        if (thread->isRunning())
//            return;
//        thread->setContent(m_container, moduleName, fucName, m_modulesInfo[moduleName].scriptPath);
//        thread->start();
//        if (type == eStop)
//            while(thread->isRunning());
//    }
//    if (type == eStop) {
//        killThreads();
//    }
    m_container->callByModuleName(moduleName, fucName);

}

void BsCore::eventMessageOperation(const QString &moduleName, BsCore::eventType /*type*/, const QVariant &para)
{

    FrameDataWrapper wrapper = para.value<FrameDataWrapper>();
    if (m_modulesInfo[moduleName].logger != nullptr && m_modulesInfo[moduleName].msgFilter->isPassed(wrapper.m_fdPtr->m_bfPtr->id())) {
        m_modulesInfo[moduleName].logger->writeFrame(*(para.value<FrameDataWrapper>().m_fdPtr));
    }
    if (!wrapper.m_isRx) { //消息tx就跳过
        return;
    }
    emit eventTriggerByModule(moduleName, eSignal, para);
    QString fucName = "";
    if (!getRegisterFucByModule(moduleName, eMessage, wrapper.m_fdPtr->message_id, fucName)) {
        return;
    }
    BsMessage msg(para.value<FrameDataWrapper>());
    /// @date: 2023-12-25  17:58 change by ly
    /// @brief:经测试该功能禁用，属遗留问题，会开启多线程，导致程序报错
//    EventThread *thread = getEventThread(moduleName, fucName);
//    if (thread->isRunning())
//        return;
//    thread->setContent(m_container, moduleName, fucName, m_modulesInfo[moduleName].scriptPath, QVariantList() << QVariant::fromValue(msg));
//    thread->start();
    m_container->callByModuleName(moduleName, fucName, {QVariant::fromValue(&msg)});
}

void BsCore::eventSignalOperation(const QString &moduleName, BsCore::eventType /*type*/, const QVariant &para)
{
    FrameDataWrapper wrapper = para.value<FrameDataWrapper>();
    if (!m_modulesInfo.contains(moduleName)) {
        return;
    }

    if (!m_modulesInfo[moduleName].registerSignals.contains(wrapper.m_fdPtr->name)) {
        return;
    }
    QString fucName = "";
    for (auto &sig : m_modulesInfo[moduleName].registerSignals[wrapper.m_fdPtr->name]) {
        if (!getRegisterFucByModule(moduleName, eSignal, sig, fucName)) {
            continue;
        }

        BsSignalInfo sigInfo(wrapper, sig);
        /// @date: 2023-12-25  17:58 change by ly
        /// @brief:经测试该功能禁用，属遗留问题，会开启多线程，导致程序报错
//        EventThread *thread = getEventThread(moduleName, fucName);
//        qInfo()<<thread<<thread->isRunning();
//        if (thread->isRunning())
//            return;
//        thread->setContent(m_container, moduleName, fucName, m_modulesInfo[moduleName].scriptPath, QVariantList() << QVariant::fromValue(sigInfo));
//        thread->start();
        m_container->callByModuleName(moduleName, fucName, QVariantList() << QVariant::fromValue(&sigInfo));
    }
}

EventThread *BsCore::getEventThread(QString moduleName, QString funName)
{
    qInfo()<<moduleName<<funName;
    for (auto binding:threadsManager[moduleName]) {
        qInfo()<<binding->functionName<<binding->thread;
        if (binding->functionName == funName)
            return binding->thread;
    }
    EventThread *thread = new EventThread();
    qInfo()<<"********"<<thread;
    ThreadFunctionBinding *threadFunctionBinding = new ThreadFunctionBinding();
    threadFunctionBinding->functionName = funName;
    threadFunctionBinding->thread = thread;
    threadsManager[moduleName].append(threadFunctionBinding);
    return thread;
}

QVariantList BsCore::syncDiaRequest(const QString &serviceName, int timeout)
{
//    QByteArray responseData{};
//    UDSClient* client = getUDSClient();
//    UdsServiceObject* service = getServiceByName(serviceName);

//    if (client == nullptr || service == nullptr) {
//        return QVariantList() << QVariant(-1) << QVariant(responseData);
//    }
////    m_pro->diagSettingIsotp();

//    int res = client->request(service->getRequestID(), service->getRawData(), responseData, service->getSuppressPosRspMsgIndicationBit(), timeout);

////    qInfo() << "diag res = " << res;
////    qInfo() << responseData;

//    return QVariantList() << QVariant(res) << QVariant(responseData);
}

int BsCore::setServiceDataDirectly(const QString &serviceName, const QByteArray &rawData)
{
//    UdsServiceObject* service = getServiceByName(serviceName);
//    if (service == nullptr) {
//        return -1;
//    }

//    service->setRawData(rawData);
//    m_pro->updateDiagWidget(service);
    return 0;
}

//UdsServiceObject* BsCore::getServiceByName(const QString &serviceName)
//{
//    return m_pro->getServiceObjectByName(serviceName);
//}

//UDSClient* BsCore::getUDSClient()
//{
//    return m_pro->getUDSClient();
//}

int BsCore::setLogFileName(const QString &filename, const QString &moduleName)
{
    if (m_modulesInfo.find(moduleName) == m_modulesInfo.end()) {
        return -1;
    }

//    XBlock *node = m_modulesInfo[moduleName].parent.value<XBlock *>();
//    int bus = node->bus();

//    if (IS_BUS_FLEXRAY(bus)) {
//        m_modulesInfo[moduleName].logger = new XFlexRayFrameLogger(m_pro);
//    } else if (IS_BUS_CAN(bus)) {
//        m_modulesInfo[moduleName].logger = new XCANFrameLogger();
//    } else if (IS_BUS_LIN(bus)) {
//        m_modulesInfo[moduleName].logger = new XLINFrameLogger();
//    } else {
//        m_modulesInfo[moduleName].logger = new XBLFFrameLogger();
//    }

//    m_modulesInfo[moduleName].msgFilter = new MsgFilter();
//    m_modulesInfo[moduleName].logFileName = filename;
    return 0;
}

int BsCore::startLogging(const QString &moduleName)
{
    return switchLog(moduleName, true);
}

int BsCore::stopLogging(const QString &moduleName)
{
    return switchLog(moduleName, false);
}

int BsCore::switchLog(const QString &moduleName, bool isLogging)
{
    if (m_modulesInfo.find(moduleName) == m_modulesInfo.end()) {
        return -1;
    }

    if (m_modulesInfo[moduleName].logger == nullptr) {
        return -1;
    }

    if (isLogging) {
        m_modulesInfo[moduleName].logger->startLog(m_modulesInfo[moduleName].logFileName);
    } else {
        m_modulesInfo[moduleName].logger->stopLog();
    }
    return 0;
}

int BsCore::appendPassFilter(quint64 key, const QString &moduleName)
{
    if (m_modulesInfo.find(moduleName) == m_modulesInfo.end()) {
        return -1;
    }

    if (m_modulesInfo[moduleName].msgFilter == nullptr) {
        return -1;
    }

    m_modulesInfo[moduleName].msgFilter->appendBlockFilter(key);
    return 0;
}

int BsCore::removePassFilter(quint64 key, const QString &moduleName)
{
    if (m_modulesInfo.find(moduleName) == m_modulesInfo.end()) {
        return -1;
    }

    if (m_modulesInfo[moduleName].msgFilter == nullptr) {
        return -1;
    }

    m_modulesInfo[moduleName].msgFilter->removePassFilter(key);
    return 0;
}

int BsCore::clearPassFilter(const QString &moduleName)
{
    if (m_modulesInfo.find(moduleName) == m_modulesInfo.end()) {
        return -1;
    }

    if (m_modulesInfo[moduleName].msgFilter == nullptr) {
        return -1;
    }

    m_modulesInfo[moduleName].msgFilter->clearPassFilter();
    return 0;
}

int BsCore::appendBlockFilter(quint64 key, const QString &moduleName)
{
    if (m_modulesInfo.find(moduleName) == m_modulesInfo.end()) {
        return -1;
    }

    if (m_modulesInfo[moduleName].msgFilter == nullptr) {
        return -1;
    }

    m_modulesInfo[moduleName].msgFilter->appendBlockFilter(key);
    return 0;
}

int BsCore::removeBlockFilter(quint64 key, const QString &moduleName)
{
    if (m_modulesInfo.find(moduleName) == m_modulesInfo.end()) {
        return -1;
    }

    if (m_modulesInfo[moduleName].msgFilter == nullptr) {
        return -1;
    }

    m_modulesInfo[moduleName].msgFilter->removeBlockFilter(key);
    return 0;
}

int BsCore::clearBlockFilter(const QString &moduleName)
{
    if (m_modulesInfo.find(moduleName) == m_modulesInfo.end()) {
        return -1;
    }

    if (m_modulesInfo[moduleName].msgFilter == nullptr) {
        return -1;
    }

    m_modulesInfo[moduleName].msgFilter->clearBlockFilter();
    return 0;
}

int BsCore::setActivedFilter(int t, const QString &moduleName)
{
    if (m_modulesInfo.find(moduleName) == m_modulesInfo.end()) {
        return -1;
    }

    if (m_modulesInfo[moduleName].msgFilter == nullptr) {
        return -1;
    }

    m_modulesInfo[moduleName].msgFilter->setActivedFilter(MsgFilter::FilterType(t));
    return 0;
}
