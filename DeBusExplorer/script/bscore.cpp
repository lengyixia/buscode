#include <QDebug>
#include <functional>
#include "lasaLog.h"
#include "bscore.h"
#include "framedata.h"
#include "databasemanager.h"
#include "scriptConstants.h"
#include "utils.h"
#include "mainwindow.h"
#include "xcommdefine.h"
#include <QMutexLocker>
#include "Debus_Common.h"
#include "Debus_FLEXRAY.h"
#include "devicelinkmanager.h"
#include "sendcanmsgwidget.h"
#include "canconfigurationwidget.h"
#include "canperiodicmessage.h"
#include "projectobject.h"
#include "tracepage.h"
#include "periodicmsgreceiver.h"
#include "busdataframe.h"
#include "fxrperiodicmessage.h"
#include "projectsavehelper.h"
#include "Debus_CAN.h"
#include "Debus_LIN.h"
#include "Debus_Someip_global.h"
#include "pycontainer.h"
#include "msgfilter.h"
#include "eventThread.h"
#include "simulationarea.h"
#include "simulationpage.h"
#include "canpredefinednode.h"
#include "blflogwritter.h"
#include "SysVar.h"
#include "framedata.h"
#include "udstracemodel.h"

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

const QString BsCore::m_calcE2eModuleName{"calculateCanE2eModule"};
const QString BsCore::m_calcE2eFuncKey{"calculate_can_e2e"};


BsCore::BsCore(QObject *parent)
    : QObject(parent)
{
    qRegisterMetaType<BsCore::eventType>("BsCore::eventType");
    connect(this, &BsCore::eventTrigger, this, &BsCore::eventOperation);
    connect(this, &BsCore::eventTriggerByModule, this, &BsCore::eventOperationByModule);
    m_container = new PyContainer();
    m_container->addBsCore(this);//将bscore对象通过PythonQt暴露给Python

    qRegisterMetaType<BsMessage>("BsMessage");
    qRegisterMetaType<BsMessage*>("BsMessage*");
    qRegisterMetaType<QList<BsMessage>>("QList<BsMessage>");
    initFucMap();
    //接收到消息时都发送给BsCore用于触发脚本
    connect(pMsgReciever,&PeriodicMsgReceiver::readyRead,this,&BsCore::recvRawMsg);
    connect(pMsgReciever,&PeriodicMsgReceiver::readyRead,this,&BsCore::logRawMsg);
    createDoipInstance(&m_doipCurInstance);
}

BsCore::~BsCore()
{
    if(m_container)
        m_container->deleteLater();
    destroyDoipInstance(m_doipCurInstance);

}

void BsCore::log(const QString &msg)
{
    sainfo <<msg;
}

int BsCore::registerFuc(int type, const QString &fucName, const QString &para)
{
    if (!m_registerFucMap.contains(static_cast<eventType>(type)))
    {
        sawarn << "registerFuc fail." <<"type:"<<type<<"functin name:"<< fucName<<"para:"<< para;
        return -1;
    }
    m_registerFucMap.value(static_cast<eventType>(type))(type, fucName, para);
    return 0;
}

int BsCore::registerFuc(int type, const QString &fucName, const QString &panelName, const QString &moduleName)
{
    if (!m_registerFucMap.contains(static_cast<eventType>(type))) {
        sawarn << "registerFuc fail"<< fucName << moduleName;
        return -1;
    }
    m_registerFucMap.value(static_cast<eventType>(type))(type, fucName, moduleName);

    //发送到组件中进行回调函数的注册
    if(type == eventType::ePanelValue)
    {
        emit regisetPanelFuc(fucName,panelName,moduleName);
    }

    return 0;
}

bool BsCore::getRegisterFuc(const QString &moduleName, eventType type, QVariant para, QString &fucName)
{
    FrameDataWrapper wrapper;
    switch (uint8_t(type)) {
    case eMessage:
        wrapper = para.value<FrameDataWrapper>();
        return getRegisterFucByModule(moduleName, type, wrapper.m_fdPtr->message_id, fucName);
    case eSignal:
        wrapper = para.value<FrameDataWrapper>();
        return getRegisterFucByModule(moduleName, type, wrapper.m_fdPtr->message_id, fucName);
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
    //m_modulesInfo[moduleName].timerMap[timerName]->setSingleShot(true);
    return timerName;
}

int BsCore::setTimer(const QString &timerName, int msecs, const QString &moduleName,bool isSigleShot)
{
    if (!m_modulesInfo.contains(moduleName) || !m_modulesInfo[moduleName].timerMap.contains(timerName)) {
        return -1;
    }
    auto timer{m_modulesInfo[moduleName].timerMap[timerName]};
    timer->blockSignals(false);
    timer->setSingleShot(isSigleShot);
    timer->start(msecs);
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
}

int BsCore::sendFrame(QString busName, quint32 slotID, QByteArray data)
{
    QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(busName);
    TxDataMessage message;
    message.m_Id.canId = slotID;
    message.dataLen = data.count();
    message.data = (c_uint8_t*)data.data();
    if(busName.startsWith("CAN"))
    {
        message.option.CanOption.option = 0;
    }
    else if(busName.startsWith("LIN"))
    {
        message.option.LinOption.needAddChecksum = 1;
    }
    int ret = SendMsg(realChannel.toLatin1().data(),&message);
    return ret;
}

int BsCore::sendCanFrame(QString busName, quint32 slotID, QByteArray data, quint8 option)
{
    QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(busName);
    TxDataMessage message;
    message.m_Id.canId = slotID;
    message.dataLen = data.count();
    message.data = (c_uint8_t*)data.data();
    if(busName.startsWith("CAN"))
    {
        message.option.CanOption.option = option;
    }
    else if(busName.startsWith("LIN"))
    {
        message.option.LinOption.needAddChecksum = 1;
    }
    int ret = SendMsg(realChannel.toLatin1().data(),&message);
    return ret;
}

int BsCore::updateFrameByName(QString frName, QByteArray data, QString moduleName)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(moduleName);
    if(!network) return -1;
    auto sig = network->findMsgByName(frName); //根据帧名获取id
    if(!sig) return -1;

    QMutexLocker locker(&CanPeriodicMessage::m_allMsgMutex);
    for(const auto &pmsg : CanPeriodicMessage::m_allCycleMessage)
    {
        if(pmsg->getChnName() == moduleName && pmsg->getId() == sig->id)
        {
            pmsg->setMessage(data);
            //为了刷新对应的界面
            emit AppSingleton<ProjectObject>::instance().updateMsgModel(pmsg,true);
        }
    }
    return 0;
}

int BsCore::updateFrameById(quint32 slotId, QByteArray data, QString moduleName)
{
    QMutexLocker locker(&CanPeriodicMessage::m_allMsgMutex);
    for(const auto &pmsg : CanPeriodicMessage::m_allCycleMessage)
    {
        if(pmsg->getChnName() == moduleName && pmsg->getId() == slotId)
        {
            pmsg->setMessage(data);
            //为了刷新对应的界面
            emit AppSingleton<ProjectObject>::instance().updateMsgModel(pmsg,true);
        }
    }
    return 0;
}

int BsCore::updateSignalByName(QString frName, QString sigName, double phyValue, QString moduleName)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(moduleName);
    if(!network) return -1;
    auto sig = network->findMsgByName(frName); //根据帧名获取id
    if(!sig) return -1;
    auto sig1 = network->findSignalByName(sigName);

    QMutexLocker locker(&CanPeriodicMessage::m_allMsgMutex);
    for(const auto &pmsg : CanPeriodicMessage::m_allCycleMessage)
    {
        if(pmsg->getChnName() == moduleName && pmsg->getId() == sig->id)
        {
            sig1->encode((uint8_t*)pmsg->getMessageRef().data(),phyValue);
            //为了刷新对应的界面
            emit AppSingleton<ProjectObject>::instance().updateMsgModel(pmsg,true);
        }
    }
    return 0;
}

int BsCore::updateSignalById(quint32 slotId, QString sigName, double phyValue, QString moduleName)
{
    auto network = AppSingleton<DataBaseManager>::instance().getDbcNetwork(moduleName);
    if(!network) return -1;
    auto sig1 = network->findSignalByName(sigName);

    QMutexLocker locker(&CanPeriodicMessage::m_allMsgMutex);
    for(const auto &pmsg : CanPeriodicMessage::m_allCycleMessage)
    {
        if(pmsg->getChnName() == moduleName && pmsg->getId() == slotId)
        {
            sig1->encode((uint8_t*)pmsg->getMessageRef().data(),phyValue);
            //为了刷新对应的界面
            emit AppSingleton<ProjectObject>::instance().updateMsgModel(pmsg,true);
        }
    }
    return 0;
}

int BsCore::updateFlexrayFrame(QString frName, QByteArray data, QString moduleName)
{
    auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(moduleName);
    auto frm = network->getFrameByName(frName);

    for(const auto &pmsg : FxrPeriodicMessage::m_allFxrMsg)
    {
        if(pmsg->getChnName() == moduleName && pmsg->getId() == frm->m_slotId)
        {
            pmsg->setMessage(data);
            //为了刷新对应的界面
            emit AppSingleton<ProjectObject>::instance().updateFxrMsgModel();
        }
    }
    return 0;
}

int BsCore::updateFlexrayFrame(qint32 slotId, qint16 baseCycle, qint16 cycleRepetition, QByteArray data, QString moduleName)
{   
    for(const auto &pmsg : FxrPeriodicMessage::m_allFxrMsg)
    {
        if(pmsg->getChnName() == moduleName && pmsg->getId() == slotId
                && pmsg->getRepetition() == cycleRepetition
                && pmsg->getOffset() == baseCycle)
        {
            pmsg->setMessage(data);
            //为了刷新对应的界面
            emit AppSingleton<ProjectObject>::instance().updateFxrMsgModel();
        }
    }
    return 0;
}

int BsCore::updateFlexraySignal(QString frName, QString sigName, double phyValue, QString moduleName)
{
    auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(moduleName);
    if(!network) return -1;
    auto frm = network->getFrameByName(frName);
    auto sig1 = network->findSignalByName(sigName);

    for(const auto &pmsg : FxrPeriodicMessage::m_allFxrMsg)
    {
        if(pmsg->getChnName() == moduleName && pmsg->getId() == frm->m_slotId)
        {
            QByteArray ba = pmsg->getMessage();
            sig1->encode((uint8_t*)ba.data(),phyValue);
            pmsg->setMessage(ba);
            //为了刷新对应的界面
            emit AppSingleton<ProjectObject>::instance().updateFxrMsgModel();
        }
    }
    return 0;
}

int BsCore::updateFlexraySignal(quint32 slotId, qint16 baseCycle, qint16 cycleRepetition, QString sigName, double phyValue, QString moduleName)
{
    auto network = AppSingleton<DataBaseManager>::instance().getFibexNetwork(moduleName);
    if(!network) return -1;
    auto sig1 = network->findSignalByName(sigName);

    for(const auto &pmsg : FxrPeriodicMessage::m_allFxrMsg)
    {
        if(pmsg->getChnName() == moduleName && pmsg->getId() == slotId
                && pmsg->getRepetition() == cycleRepetition
                && pmsg->getOffset() == baseCycle)
        {
            QByteArray ba = pmsg->getMessage();
            sig1->encode((uint8_t*)ba.data(),phyValue);
            pmsg->setMessage(ba);
            //为了刷新对应的界面
            emit AppSingleton<ProjectObject>::instance().updateFxrMsgModel();
        }
    }
    return 0;
}

QVariant BsCore::eventOperation(BsCore::eventType type, const QVariant &para)
{
    QVariant ret{""};
    for (auto it = m_modulesInfo.begin(); it != m_modulesInfo.end(); it++)
    {
        if(it->m_isInstalled)
        {
            ret=eventOperationByModule(it.key(), type, para);
        }
    }
    return ret;
}

void BsCore::addNodeFile(const QString &filePath, QString nodeName)
{
    if (!m_modulesInfo.contains(nodeName))
    {
        m_modulesInfo.insert(nodeName, ModuleInfo(nodeName));
        m_modulesInfo[nodeName].parent = nodeName;
    }
    m_modulesInfo[nodeName].m_scriptPathList.append(filePath);
    if(m_modulesInfo[nodeName].m_isInstalled)
    {
        m_container->evalFileByModuleName(filePath, nodeName);
    }
}

void BsCore::addSapyFile(const QString &filePath, const QString &channelName)
{
    if (!m_modulesInfo.contains(channelName))
    {
        m_modulesInfo.insert(channelName, ModuleInfo(channelName));
        m_modulesInfo[channelName].parent = channelName;
    }
    m_modulesInfo[channelName].m_sapyPathList.append(filePath);
}

void BsCore::removeNodeFile(const QString &filePath, QString nodeName)
{
    if (!m_modulesInfo.contains(nodeName))
    {
        return;
    }
    m_modulesInfo[nodeName].m_scriptPathList.removeAll(filePath);
    if(m_modulesInfo[nodeName].m_isInstalled)
    {
        auto filePathList{m_modulesInfo[nodeName].m_scriptPathList};
        m_container->deleteModule(nodeName);//移除掉原注册好的回调函数
        addNodeFiles(filePathList,nodeName);
    }
}

void BsCore::removeSapyFile(const QString &filePath, const QString &channelName)
{
    if (!m_modulesInfo.contains(channelName))
    {
        return;
    }
    m_modulesInfo[channelName].m_sapyPathList.removeAll(filePath);
}

void BsCore::addNodeFiles(const QStringList &filePathList, QString nodeName)
{
    m_currentModuleName = nodeName;
    auto sapyfilePathList{m_modulesInfo[nodeName].m_sapyPathList};
    deleteModule(nodeName);
    m_modulesInfo.insert(nodeName, ModuleInfo(nodeName));
    m_modulesInfo[nodeName].parent = nodeName;
    m_modulesInfo[nodeName].m_scriptPathList = filePathList;
    m_modulesInfo[nodeName].m_sapyPathList = sapyfilePathList;
    m_modulesInfo[nodeName].m_isInstalled=true;
    for(auto const &filePath:filePathList)
    {
        m_container->evalFileByModuleName(filePath, nodeName);
    }
}

void BsCore::deleTest(QString nodeName)
{
    //stopAllTimer
    if (!m_modulesInfo.contains(nodeName))
    {
        return ;
    }
    m_modulesInfo[nodeName].m_isInstalled=false;
    for(auto it : m_modulesInfo[nodeName].timerMap)
    {
        it->blockSignals(true);
    }
    m_container->deleteModule(nodeName);//移除掉原注册好的回调函数
    for (auto it = m_modulesInfo[nodeName].registerFucs.constBegin(); it != m_modulesInfo[nodeName].registerFucs.constEnd(); ++it)
    {
        if (it.key() == BsCore::eventType::ePanelValue)
        {
            const QHash<QString, QString> &funcs = it.value();
            for (auto iem = funcs.constBegin(); iem != funcs.constEnd(); ++iem)
            {
                emit deleRegisteredPanelFunc(iem.key(),iem.value());
            }
        }
    }
}

QVariant BsCore::eventOperationByModule(const QString &moduleName, BsCore::eventType type, const QVariant &para)
{
    if (!m_eventOperationMap.contains(static_cast<eventType>(type))) {
        return "";
    }
    /// @date: 2024.05.06 change by jyq
    /// @brief:stop时关闭所有的计时器
    if(type == BsCore::eventType::eStop)
    {
        //stopAllTimer
        if (!m_modulesInfo.contains(moduleName))
            return "";
        for(auto it : m_modulesInfo[moduleName].timerMap)
        {
            it->blockSignals(true);
        }
    }
    auto ret{m_eventOperationMap.value(static_cast<eventType>(type))(moduleName, type, para)};
    return ret;
}

int BsCore::setCanFrequency(QString busName, int frequency)
{

    return 0;
}

int BsCore::setCanFdOption(QString busName, bool canFdEnable, bool brsEnable, int arbiRate, int dataRate)
{
    auto realChannel{AppSingleton<DeviceLinkManager>::instance().getRealName(busName)};
    if(realChannel.isEmpty())
    {
        return -1;
    }
    int ret;
    QByteArray byteArray = realChannel.toUtf8();
    c_int8_t* name = byteArray.data();
    ret = SetCanfdOption(name,canFdEnable,brsEnable);
    if(ret != 0)
        return -1;
    ret =SetCanDataBaudrate(name,dataRate);
    if(ret != 0)
        return -1;
    ret =SetCanBaudrate(name,arbiRate);
    if(ret != 0)
        return -1;

    return ret;
}

int BsCore::setCanEnable(QString busName, bool enable)
{
    auto realChannel{AppSingleton<DeviceLinkManager>::instance().getRealName(busName)};
    if(realChannel.isEmpty())
    {
        return -1;
    }
    int ret;
    QByteArray byteArray = realChannel.toUtf8();
    c_int8_t* name = byteArray.data();
    if(enable)
    {
        ret = OpenChn(name,10);
        if(ret != 0)
            return -1;
    }
    else
    {
        ret = CloseChn(name);
        if(ret != 0)
            return -1;
    }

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
    return 0;
}

void BsCore::handleCmdResponse(const QByteArray &raw) {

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

const QHash<QString, BsCore::ModuleInfo> &BsCore::getModuleInfoHash() const
{
    return  m_modulesInfo;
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
    m_registerFucMap.insert(ePanelValue, std::bind(&BsCore::registerPanelEvent, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_registerFucMap.insert(eSysVar, std::bind(&BsCore::registerSysVarChangedEvent,this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_registerFucMap.insert(eUds, std::bind(&BsCore::registerUdsDataProcessEvent,this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_registerFucMap.insert(eCalcCanE2e, std::bind(&BsCore::registerCalcCanE2eEvent,this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));

    m_eventOperationMap.insert(eKey, std::bind(&BsCore::eventDefaultOperation, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_eventOperationMap.insert(eMessage, std::bind(&BsCore::eventMessageOperation, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_eventOperationMap.insert(eStart, std::bind(&BsCore::eventDefaultOperation, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_eventOperationMap.insert(eStop, std::bind(&BsCore::eventDefaultOperation, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_eventOperationMap.insert(eSignal, std::bind(&BsCore::eventSignalOperation, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_eventOperationMap.insert(eTimer, std::bind(&BsCore::eventDefaultOperation, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_eventOperationMap.insert(eSignalUpdate, std::bind(&BsCore::eventDefaultOperation, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_eventOperationMap.insert(ePanelValue, std::bind(&BsCore::eventDefaultOperation, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_eventOperationMap.insert(eSysVar, std::bind(&BsCore::eventSysVarOperation, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
    m_eventOperationMap.insert(eUds, std::bind(&BsCore::eventUdsDataOperation, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
}

void BsCore::deleteModule(QString moduleName){
    if(m_modulesInfo.contains(moduleName))
    {
        m_modulesInfo.remove(moduleName);
    }
}

void BsCore::registerDefaultEvent(int type, const QString &fucName, const QString &para)
{
    m_modulesInfo[m_currentModuleName].registerFucs[static_cast<eventType>(type)][para] = fucName;
}

void BsCore::registerTimerEvent(int /*type*/, const QString &fucName, const QString &para)
{
    m_modulesInfo[m_currentModuleName].registerFucs[eTimer][para] = fucName;
    QString nm=m_modulesInfo[m_currentModuleName].m_currentModuleName;
    connect(m_modulesInfo[m_currentModuleName].timerMap[para], &QTimer::timeout, [=] () {
        eventOperationByModule(nm, eTimer, para);
    });
}

//! @param para formats example: "signalName", "signalName1, signalName2"
void BsCore::registerSignalEvent(int /*type*/, const QString &fucName , const QString &para)
{
    if (m_modulesInfo.contains(m_currentModuleName))
    {
        QStringList msgIdList;
        QString paraTemp = para.simplified();
        msgIdList = paraTemp.split(',');

        //不需要存储帧的名字，以后有需要再加（by jyq）
        QString msgName = "dafault";

        for(auto &elem : msgIdList)
        {
            m_modulesInfo[m_currentModuleName].registerSignals[msgName].push_back(para);
            m_modulesInfo[m_currentModuleName].registerFucs[eSignal][elem] = fucName;
        }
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
        m_modulesInfo[m_currentModuleName].registerFucs[eMessage][elem] = fucName;
    }
}


void BsCore::registerKeyEvent(int /*type*/, const QString &fucName, const QString &para)
{
    QString keyStr = para.toLower();
    QString keyValue;
    if (keyMap.contains(keyStr)) {
        keyValue = QString::number((int)keyMap[keyStr],16);
        m_modulesInfo[m_currentModuleName].registerFucs[eKey][keyValue] = fucName;
    }
}

//! @param para formats example: "panel-1", "trackbar1"
void BsCore::registerPanelEvent(int /*type*/, const QString &fucName, const QString &para)
{
    m_modulesInfo[m_currentModuleName].registerFucs[ePanelValue][para] = fucName;
}

void BsCore::registerSysVarChangedEvent(int type, const QString &fucName, const QString &sysVarName)
{
    Q_UNUSED(type);
    if (m_modulesInfo.contains(m_currentModuleName))
    {
        QStringList sysVarList;
        QString paraTemp = sysVarName.simplified();
        sysVarList = paraTemp.split(',');
        for(auto &elem : sysVarList)
        {
            m_modulesInfo[m_currentModuleName].registerFucs[eSysVar][elem] = fucName;
        }
    }
}

void BsCore::registerUdsDataProcessEvent(int type, const QString &fucName, const QString &udsServiceName)
{
    Q_UNUSED(type);
    if (m_modulesInfo.contains(m_currentModuleName))
    {
        auto paraTemp = udsServiceName.simplified();
        auto serviceNameList = paraTemp.split(',');
        for(auto &elem : serviceNameList)
        {
            m_modulesInfo[m_currentModuleName].registerFucs[eUds][elem] = fucName;
        }
    }
}

void BsCore::registerCalcCanE2eEvent(int type, const QString &fucName, const QString &calcE2eFuncKey)
{
    Q_UNUSED(type);
    if (m_modulesInfo.contains(m_currentModuleName)&&(m_calcE2eFuncKey==calcE2eFuncKey))
    {
        m_modulesInfo[m_currentModuleName].registerFucs[eCalcCanE2e][m_calcE2eFuncKey] = fucName;
        setE2eCalcScriptStatus(true);//标记注册了脚本
    }
    QString calcCanE2eFucName = "";
}

void BsCore::killThreads()
{
    for(auto& bindingList : threadsManager) {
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

void BsCore::setE2eCalcScriptStatus(const bool &hasE2eCalcScript) noexcept
{
    CanPeriodicMessage::m_hasE2eCalcScript=hasE2eCalcScript;
}

QVariant BsCore::eventDefaultOperation(const QString &moduleName, BsCore::eventType type, const QVariant &para)
{
    QString fucName = "";
    if (!getRegisterFucByModule(moduleName, type, para.toString(), fucName)) {
        return QVariant{""};
    }
    return m_container->callByModuleName(moduleName, fucName);
}

QVariant BsCore::eventMessageOperation(const QString &moduleName, BsCore::eventType /*type*/, const QVariant &para)
{
    FrameDataWrapper wrapper = para.value<FrameDataWrapper>();
    if (!wrapper.m_isRx) { //消息tx就跳过
        return QVariant{""};
    }
    emit eventTriggerByModule(moduleName, eSignal, para);
    QString fucName = "";
    if (!getRegisterFucByModule(moduleName, eMessage, wrapper.m_fdPtr->message_id, fucName)) {
        return QVariant{""};
    }
    BsMessage msg(para.value<FrameDataWrapper>());
    return m_container->callByModuleName(moduleName, fucName, {QVariant::fromValue(&msg)});
}

QVariant BsCore::eventSignalOperation(const QString &moduleName, BsCore::eventType /*type*/, const QVariant &para)
{
    FrameDataWrapper wrapper = para.value<FrameDataWrapper>();
    if (!m_modulesInfo.contains(moduleName)) {
        return QVariant{""};
    }

    if (!m_modulesInfo[moduleName].registerSignals.contains(wrapper.m_fdPtr->name)) {
        return QVariant{""};
    }
    QString fucName = "";
    for (auto &sig : m_modulesInfo[moduleName].registerSignals[wrapper.m_fdPtr->name]) {
        if (!getRegisterFucByModule(moduleName, eSignal, sig, fucName)) {
            continue;
        }

        BsSignalInfo sigInfo(wrapper, sig);
        m_container->callByModuleName(moduleName, fucName, QVariantList() << QVariant::fromValue(&sigInfo));
    }
    return QVariant{""};
}

QVariant BsCore::eventSysVarOperation(const QString &moduleName, BsCore::eventType type, const QVariant &sysVarPtr)
{
    if (!m_modulesInfo.contains(moduleName))
    {
        return QVariant{""};
    }
    auto varPtr{sysVarPtr.value<SysVar*>()};
    QString para="";
    if(nullptr!=varPtr)
    {
        para=varPtr->m_name;
    }
    else
    {
        sawarn<<"nullptr==varPtr";
    }
    sabug<<"para:"<<para;
    QString fucName = "";
    if (!getRegisterFucByModule(moduleName, type, para, fucName))
    {
        return QVariant{""};
    }
    sabug<<"fucName:"<<fucName;
    return m_container->callByModuleName(moduleName, fucName, QVariantList() << QVariant::fromValue(varPtr->value()));
}

QVariant BsCore::eventUdsDataOperation(const QString &moduleName, BsCore::eventType type, const QVariant &udsDataPtrVar)
{
    if("csvLogModule"==moduleName)
    {

        for(auto &moduleInfo:m_modulesInfo)
        {
            QString logFucName = "";
            if(getRegisterFucByModule(moduleInfo.m_currentModuleName, type, "csv_log", logFucName))
            {
                auto udsDataPtr{udsDataPtrVar.value<UdsTraceData*>()};
                return m_container->callByModuleName(moduleInfo.m_currentModuleName, logFucName, QVariantList() << QVariant::fromValue(QDateTime::currentDateTime().toString("yyyy.MM.dd hh:mm:ss zzz"))<< QVariant::fromValue(udsDataPtr->m_channelName)<< QVariant::fromValue(udsDataPtr->type)<< QVariant::fromValue(udsDataPtr->ret)<< QVariant::fromValue(udsDataPtr->data)<< QVariant::fromValue(udsDataPtr->m_serviceName));
            }
        }
    }
    if (!m_modulesInfo.contains(moduleName))
    {
        return QVariant{""};
    }
    auto udsDataPtr{udsDataPtrVar.value<UdsTraceData*>()};

    QString fucName = "";
    if (!getRegisterFucByModule(moduleName, type, udsDataPtr->m_serviceName, fucName))
    {
        return QVariant{""};
    }
    return m_container->callByModuleName(moduleName, fucName, QVariantList() << QVariant::fromValue(udsDataPtr->requestData) << QVariant::fromValue(udsDataPtr->data));
}

QByteArray BsCore::eventCalcE2eOperation(const QString &moduleName, BsCore::eventType type, const QString &msgName, const quint32 &id, const quint32 &rollingCount, const QByteArray &data) noexcept
{
    if(m_calcE2eModuleName==moduleName)
    {
        for(auto &moduleInfo:m_modulesInfo)
        {
            QString calcCanE2eFucName = "";
            if(getRegisterFucByModule(moduleInfo.m_currentModuleName, type, m_calcE2eFuncKey, calcCanE2eFucName))//获取注册好的回调函数
            {
                auto dataHasE2e{m_container->callByModuleName(moduleInfo.m_currentModuleName,
                                                              calcCanE2eFucName,
                                                              QVariantList()
                                                              << QVariant::fromValue(msgName)
                                                              << QVariant::fromValue(id)
                                                              << QVariant::fromValue(rollingCount)
                                                              << data)};
                if(dataHasE2e.canConvert(QMetaType::QVariantList))
                {
                    auto &&byteList{dataHasE2e.toList()};
                    std::vector<char> data(byteList.length(),0);
                    for(std::vector<char>::size_type i{0};i!=data.size();++i)
                    {
                        data[i]=byteList.at(i).toInt();
                    }
                    return QByteArray::fromRawData(data.data(),data.size());
                }
                else
                {
                    sawarn<<"dataHasE2e convert to bytearray failed."<<dataHasE2e;
                }
            }
            else
            {
                sawarn<<"Get calculate can e2e function failed.";
            }
        }
    }
    else
    {
        sawarn<<"Unknow module name.";
    }
    return data;
}

EventThread *BsCore::getEventThread(QString moduleName, QString funName)
{
    for (auto binding:threadsManager[moduleName])
    {
        if (binding->functionName == funName)
            return binding->thread;
    }
    EventThread *thread = new EventThread();
    ThreadFunctionBinding *threadFunctionBinding = new ThreadFunctionBinding();
    threadFunctionBinding->functionName = funName;
    threadFunctionBinding->thread = thread;
    threadsManager[moduleName].append(threadFunctionBinding);
    return thread;
}

QVariantList BsCore::syncDiaRequest(const QString &serviceName, int timeout)
{
    return QVariantList();
}

int BsCore::setServiceDataDirectly(const QString &serviceName, const QByteArray &rawData)
{
    return 0;
}

int BsCore::startUdsService(const QString &serviceName)
{
    int result{0};
    emit this->sigStartUdsService(serviceName,result);
    return result;
}

int BsCore::startUdsServiceGroup(const QString &groupName)
{
    int result{0};
    emit this->sigStartUdsServiceGroup(groupName,result);
    return result;
}

void BsCore::messageBox(const QString &title, const QString &text)
{
    QMessageBox::information(nullptr,title,text);
}

int BsCore::setDoCanIds(const QString &channelName,const int &requestId, const int &responseId)
{
    auto &&realChannelStr{AppSingleton<DeviceLinkManager>::instance().getRealName(channelName).toUtf8()};
    auto realChannel{realChannelStr.data()};
    auto &&ret{EnableDoCanByChn(realChannel,1)};
    ret=SetDoCanIds(realChannel,requestId,responseId);
    return ret;
}

int BsCore::sendDoCanRawData(const QString &channelName, const QByteArray &rawData)
{
    auto &&realChannelStr{AppSingleton<DeviceLinkManager>::instance().getRealName(channelName).toUtf8()};
    auto realChannel{realChannelStr.data()};
    auto &&ret{SendDoCanData(realChannel,(uint8_t*)rawData.data(),rawData.length(),0)};
    return ret;
}

QVariantList BsCore::recvDoCanData(const QString &channelName)
{
    auto &&realChannelStr{AppSingleton<DeviceLinkManager>::instance().getRealName(channelName).toUtf8()};
    auto realChannel{realChannelStr.data()};

    uint16_t bufferLen{4096};
    uint8_t buffer[4096]{0};
    auto &&ret{RecvDoCanData(realChannel,buffer,&bufferLen,2*1000)};
    QByteArray doCanData;
    if(SUCCESS==ret)
    {
        doCanData.setRawData((char*)buffer,bufferLen);
    }
    return QVariantList{ret,doCanData};
}

int BsCore::sendLinRawData(const QString &channelName, quint8 id,QByteArray data,quint8 autoChecksum)
{
    auto &&realChannelStr{AppSingleton<DeviceLinkManager>::instance().getRealName(channelName).toUtf8()};
    auto realChannel{realChannelStr.data()};
    auto &&ret{LinMasterSendHeadWithData(realChannel,id,(uint8_t*)data.data(),data.length(),autoChecksum)};
    return ret;
}

int BsCore::sdevLinMasterSendFrame(const QString &channelName, const QString &frameName, quint8 autoChecksum, quint8 userChecksum)
{
    auto &&realChannelStr{AppSingleton<DeviceLinkManager>::instance().getRealName(channelName).toUtf8()};
    auto realChannel{realChannelStr.data()};
    auto &&ret{LinMasterSendFrame(realChannel,frameName.toUtf8().data(),autoChecksum,userChecksum)};
    return ret;
}

int BsCore::setDoLinMode(const QString &channelName, const bool &isSlaveMode)
{
    auto &&realChannelStr{AppSingleton<DeviceLinkManager>::instance().getRealName(channelName).toUtf8()};
    auto realChannel{realChannelStr.data()};
    auto &&ret{EnableDoLin(realChannel,true)};
    ret=SetDoLinMode(realChannel,isSlaveMode);
    return ret;
}

int BsCore::setDoLinMasterNad(const QString &channelName, const int &nad)
{
    auto &&realChannelStr{AppSingleton<DeviceLinkManager>::instance().getRealName(channelName).toUtf8()};
    auto realChannel{realChannelStr.data()};

    auto &&ret{SetDoLinMasterNad(realChannel,nad)};
    return ret;
}

QVariantList BsCore::sendDoLinRawData(const QString &channelName, const QByteArray &rawData)
{
    auto &&realChannelStr{AppSingleton<DeviceLinkManager>::instance().getRealName(channelName).toUtf8()};
    auto realChannel{realChannelStr.data()};
    bool enableNad7f=false;
    c_uint8_t nrcTimes=0;
    c_uint8_t nad;
    c_uint8_t response[4096];
    c_uint16_t respSz=sizeof(response);
    auto &&ret{SendDoLinDataWaitResp(realChannel,
                                     (uint8_t*)rawData.data(),
                                     rawData.length(),
                                     enableNad7f,
                                     1000,
                                     true,
                                     100,
                                     1000*3,
                                     2000*5,
                                     &nrcTimes,
                                     &nad,
                                     response,
                                     &respSz)};
    return QVariantList{ret,QByteArray{(char*)response,respSz}};
}

QVariantList BsCore::recvDoLinData(const QString &channelName)
{
    auto &&realChannelStr{AppSingleton<DeviceLinkManager>::instance().getRealName(channelName).toUtf8()};
    auto realChannel{realChannelStr.data()};
    uint8_t id{0};
    uint8_t nad{0};
    uint16_t bufferLen{4096};
    uint8_t buffer[4096]{0};
    auto &&ret{RecvDoLinData(realChannel,&id,&nad,buffer,&bufferLen,3*1000)};
    QByteArray doLinData;
    if(SUCCESS==ret)
    {
        doLinData.setRawData((char*)buffer,bufferLen);
    }

    return QVariantList{ret,doLinData};
}

int BsCore::setLogicAddress(const int &srcAddr,const int &targetAddr)
{
    return setDoipAddress(m_doipCurInstance,srcAddr,targetAddr);
}

int BsCore::setDoipRoutingActiveType(const int &type)
{
    return setRoatingActiveType(m_doipCurInstance,type);
}

int BsCore::connectToEcu(const QString &ecuIpAddress,const int &ecuPort)
{
    auto &&buffer{ecuIpAddress.toUtf8()};
    return setConnectECUDirectly(m_doipCurInstance,true,buffer.data(),ecuPort);
}

int BsCore::setDoipMaxRespTime(const int &ms)
{
    return setMaxRespTime(m_doipCurInstance,ms);
}

int BsCore::setTcpBlockedConnect(const bool &isBlocked)
{
    return setConnectTcpType(m_doipCurInstance,isBlocked);
}

int BsCore::setDoipUserSrcIp(const bool &enable, const QString &ip, const int &port)
{
    auto &&buffer{ip.toUtf8()};
    return setUserSrcIp(m_doipCurInstance,enable,buffer.data(),port);
}

QVariantList BsCore::sendDoipRequest(const int &serviceId, const QByteArray &requestData)
{
    char buffer[4*1024];
    int realResponseByteCount{4*1024};
    QByteArray tmp{requestData};
    int ackType{11};
    int nackCode{22};
    auto ret{sendRequestWaitResponse(m_doipCurInstance,serviceId,tmp.data(),requestData.length(),&ackType,&nackCode,buffer,sizeof (buffer),&realResponseByteCount)};
    QByteArray result;
    if(SUCCESS==ret)
    {
        result.setRawData(buffer,realResponseByteCount);
    }
    QVariantList resultList;
    resultList.append(ret);
    resultList.append(ackType);
    resultList.append(nackCode);
    resultList.append(result);
    return resultList;
}

int BsCore::setLogFileName(const QString &filename, const QString &moduleName)
{
    if (m_modulesInfo.find(moduleName) == m_modulesInfo.end()) {
        return -1;
    }

    m_modulesInfo[moduleName].logFileName = filename; //设置录制路径
    return 0;
}

int BsCore::startLogging(const QString &moduleName)
{
    if (m_modulesInfo.find(moduleName) == m_modulesInfo.end()) {
        return -1;
    }

    if(m_modulesInfo[moduleName].logFileName.endsWith("blf",Qt::CaseInsensitive))
    {
        m_blfLogger = new BlfLogWritter(m_modulesInfo[moduleName].logFileName,m_maxLogFileNumber,m_maxLogFileSize,this);

    }else if(m_modulesInfo[moduleName].logFileName.endsWith("asc",Qt::CaseInsensitive))
    {
        m_ascLogger = new AscLogWritter(m_modulesInfo[moduleName].logFileName,m_maxLogFileNumber,m_maxLogFileSize,this);

    }else{
        return -1;
    }

    m_isLogging = true;
    return 0;
}

int BsCore::stopLogging(const QString &)
{
    m_isLogging = false;
    if(m_blfLogger){
        m_blfLogger->deleteLater();
        m_blfLogger = nullptr;
    }

    if(m_ascLogger)
    {
        m_ascLogger->deleteLater();
        m_ascLogger = nullptr;
    }

    return 0;
}

int BsCore::appendPassFilter(quint64 key, const QString &moduleName)
{
    QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(moduleName);

    if (m_modulesInfo.find(moduleName) == m_modulesInfo.end()) {
        return -1;
    }
    m_modulesInfo[moduleName].msgFilter.appendPassFilter(key);
    if(m_modulesInfo[moduleName].msgFilter.activedFilter()==MsgFilter::FilterType::PassFilter)
    {
        setActivedFilter(0,moduleName);
    }
    //    //设置filter
    //    wbMessageFilter filter;
    //    filter.directionFilter = 2;  //消息方向过滤，0：只接收rx，1：只接收tx,2:tx，rx都接收
    //    filter.filterType = 2;       //过滤类型 0时为id段过滤，1时为mask过滤，2时为 按用户指定地址列表list过滤
    //    filter.filterMode = 0;      //过滤模式：0时为白名单（white），1时为black
    //    filter.protocol = 0;        //当为can总线时，0：can/canfd都接收，1：只接收can，2：只接收canfd，其他协议该字段无效

    //    int size = m_modulesInfo[moduleName].msgFilter.passFilters().size();
    //    MessageID idlist[size];


    //    auto passFilters = m_modulesInfo[moduleName].msgFilter.passFilters();
    //    for(int i = 0; i < size; ++i) {
    //        idlist[i].msgid = passFilters[i];
    //    }

    //    filter.idList = idlist;
    //    filter.idLeng = size;

    //    int ret = wbSetRecvFilter(realChannel.toLatin1().data(),&filter);
    //    if(ret != 0) return -1;

    return 0;
}

int BsCore::removePassFilter(quint64 key, const QString &moduleName)
{
    QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(moduleName);

    if (m_modulesInfo.find(moduleName) == m_modulesInfo.end()) {
        return -1;
    }

    m_modulesInfo[moduleName].msgFilter.removePassFilter(key);

    //设置filter
    tagMessageFilter filter;
    filter.directionFilter = BothRxAndTx;  //消息方向过滤，0：只接收rx，1：只接收tx,2:tx，rx都接收
    filter.idFilterType = IdList;       //过滤类型 0时为id段过滤，1时为mask过滤，2时为 按用户指定地址列表list过滤
    filter.idFilterMode = White;      //过滤模式：0时为白名单（white），1时为black
    filter.protocol = CanAndCanfd;        //当为can总线时，0：can/canfd都接收，1：只接收can，2：只接收canfd，其他协议该字段无效

    int size = m_modulesInfo[moduleName].msgFilter.passFilters().size();
    MessageID idlist[size];


    auto passFilters = m_modulesInfo[moduleName].msgFilter.passFilters();
    for(int i = 0; i < size; ++i) {
        idlist[i].msgid = passFilters[i];
    }

    filter.idList = idlist;
    filter.idLeng = size;

    int ret = SetRecvFilter(realChannel.toLatin1().data(),&filter);
    if(ret != 0) return -1;

    return 0;
}

int BsCore::clearPassFilter(const QString &moduleName)
{
    QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(moduleName);

    if (m_modulesInfo.find(moduleName) == m_modulesInfo.end()) {
        return -1;
    }

    m_modulesInfo[moduleName].msgFilter.clearPassFilter();
    ClearRecvFilter(realChannel.toLatin1().data());
    return 0;
}

int BsCore::appendBlockFilter(quint64 key, const QString &moduleName)
{
    QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(moduleName);

    if (m_modulesInfo.find(moduleName) == m_modulesInfo.end()) {
        return -1;
    }
    m_modulesInfo[moduleName].msgFilter.appendBlockFilter(key);
    if(m_modulesInfo[moduleName].msgFilter.activedFilter()==MsgFilter::FilterType::BlockFilter)
    {
        setActivedFilter(1,moduleName);
    }

    //        //设置filter
    //        wbMessageFilter filter;
    //        filter.directionFilter = 2;  //消息方向过滤，0：只接收rx，1：只接收tx,2:tx，rx都接收
    //        filter.filterType = 2;       //过滤类型 0时为id段过滤，1时为mask过滤，2时为 按用户指定地址列表list过滤
    //        filter.filterMode = 1;      //过滤模式：0时为白名单（white），1时为black
    //        filter.protocol = 0;        //当为can总线时，0：can/canfd都接收，1：只接收can，2：只接收canfd，其他协议该字段无效

    //        int size = m_modulesInfo[moduleName].msgFilter.blockFilters().size();
    //        MessageID idlist[size];
    //        //    int i = 0;
    //        //    for(auto it : m_modulesInfo[moduleName].msgFilter.passFilters())
    //        //    {
    //        //        idlist[i].msgid = it;
    //        //        ++i;
    //        //    }

    //        auto blockFilters = m_modulesInfo[moduleName].msgFilter.blockFilters();
    //        for(int i = 0; i < size; ++i) {
    //            idlist[i].msgid = blockFilters[i];
    //        }

    //        filter.idList = idlist;
    //        filter.idLeng = size;

    //        int ret = wbSetRecvFilter(realChannel.toLatin1().data(),&filter);
    //        if(ret != 0) return -1;

    return 0;
}

int BsCore::removeBlockFilter(quint64 key, const QString &moduleName)
{
    QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(moduleName);

    if (m_modulesInfo.find(moduleName) == m_modulesInfo.end()) {
        return -1;
    }

    m_modulesInfo[moduleName].msgFilter.removeBlockFilter(key);
    if(m_modulesInfo[moduleName].msgFilter.activedFilter()==MsgFilter::FilterType::BlockFilter)
    {
        setActivedFilter(1,moduleName);
    }

    //    //设置filter
    //    wbMessageFilter filter;
    //    filter.directionFilter = 2;  //消息方向过滤，0：只接收rx，1：只接收tx,2:tx，rx都接收
    //    filter.filterType = 2;       //过滤类型 0时为id段过滤，1时为mask过滤，2时为 按用户指定地址列表list过滤
    //    filter.filterMode = 1;      //过滤模式：0时为白名单（white），1时为black
    //    filter.protocol = 0;        //当为can总线时，0：can/canfd都接收，1：只接收can，2：只接收canfd，其他协议该字段无效

    //    int size = m_modulesInfo[moduleName].msgFilter.blockFilters().size();
    //    MessageID idlist[size];
    //    //    int i = 0;
    //    //    for(auto it : m_modulesInfo[moduleName].msgFilter.passFilters())
    //    //    {
    //    //        idlist[i].msgid = it;
    //    //        ++i;
    //    //    }
    //    auto blockFilters = m_modulesInfo[moduleName].msgFilter.blockFilters();
    //    for(int i = 0; i < size; ++i) {
    //        idlist[i].msgid = blockFilters[i];
    //    }

    //    filter.idList = idlist;
    //    filter.idLeng = size;

    //    int ret = wbSetRecvFilter(realChannel.toLatin1().data(),&filter);
    //    if(ret != 0) return -1;

    return 0;
}

int BsCore::clearBlockFilter(const QString &moduleName)
{
    QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(moduleName);

    if (m_modulesInfo.find(moduleName) == m_modulesInfo.end()) {
        return -1;
    }

    m_modulesInfo[moduleName].msgFilter.clearBlockFilter();
    ClearRecvFilter(realChannel.toLatin1().data());
    return 0;
}

int BsCore::openCsvFile(const QString &filePath)
{
    if(nullptr!=m_csvWriter)
    {
        return 0;
    }
    else
    {
        m_csvWriter=new CsvWriter{filePath};
        m_csvWriter->m_channelName=m_currentModuleName;
        return m_csvWriter->open();
    }
}

int BsCore::csvLogWriteRow(const QStringList &rowData)
{
    if(nullptr==m_csvWriter)
        return 0;
    return m_csvWriter->writeRow(rowData);
}

int BsCore::closeCsvFile()
{
    if(nullptr!=m_csvWriter&&m_currentModuleName==m_csvWriter->m_channelName)
    {
        delete m_csvWriter;
        m_csvWriter=nullptr;
        return 1;
    }
    else
    {
        return 0;
    }
}

int BsCore::setActivedFilter(int t, const QString &moduleName)
{
    if(0!=t&&1!=t)
    {
        return -1;
    }
    QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(moduleName);
    if (m_modulesInfo.find(moduleName) == m_modulesInfo.end()) {
        return -1;
    }

    m_modulesInfo[moduleName].msgFilter.setActivedFilter(MsgFilter::FilterType(t));

    //设置filter
    tagMessageFilter filter;
    filter.directionFilter = (FilterDirection)2;  //消息方向过滤，0：只接收rx，1：只接收tx,2:tx，rx都接收
    filter.idFilterType = (IdFilterType)2;       //过滤类型 0时为id段过滤，1时为mask过滤，2时为 按用户指定地址列表list过滤
    filter.idFilterMode = (IdFilterMode)t;      //过滤模式：0时为白名单（white），1时为black
    filter.protocol = FilterProtocol(0);        //当为can总线时，0：can/canfd都接收，1：只接收can，2：只接收canfd，其他协议该字段无效

    if(1==filter.idFilterMode)
    {
        auto blockFilters = m_modulesInfo[moduleName].msgFilter.blockFilters();
        int size =blockFilters.size();
        MessageID idlist[size];
        int i = 0;
        // Fill idlist with blockFilters
        for (auto it : blockFilters) {
            idlist[i].msgid = it;
            ++i;
        }
        filter.idList=idlist;
        filter.idLeng=size;
        int ret = SetRecvFilter(realChannel.toLatin1().data(),&filter);
        if(ret != 0)
            return -1;

    }
    else if(0==filter.idFilterMode)
    {
        auto passFilters = m_modulesInfo[moduleName].msgFilter.passFilters();
        int size = passFilters.size();
        MessageID idlist[size];
        int i = 0;
        // Fill idlist with passFilters
        for (auto it : passFilters) {
            idlist[i].msgid = it;
            ++i;
        }
        filter.idList=idlist;
        filter.idLeng=size;
        int ret = SetRecvFilter(realChannel.toLatin1().data(),&filter);
        if(ret != 0)
            return -1;
    }
    return 0;
}

void BsCore::recvRawMsg(const PDataFrames &dataframes)
{
    for(auto node : m_modulesInfo)
    {
        for(auto it = node.registerFucs[eMessage].begin();it != node.registerFucs[eMessage].end();it++)
        {
            for(auto &msg : *dataframes)
            {
                if(it.key()==msg->getIdStr())
                {
                    processMessage(msg);
                }
            }
        }

        for(auto it = node.registerFucs[eSignal].begin();it != node.registerFucs[eSignal].end();it++)
        {
            for(auto &msg : *dataframes)
            {
                if(msg->getSigMap().contains(it.key()))
                {
                    processSignal(msg,it.key());
                }
            }
        }
    }
}

void BsCore::processMessage(const std::shared_ptr<BusDataFrame>& msg)
{
    QByteArray test1(reinterpret_cast<char*>(msg->rxMsg->data),msg->rxMsg->dataLeng);
    QString test = formatByteArray(&test1);
    FrameData frame(QByteArray::fromStdString(test.toStdString()));
    frame.rid = msg->getId();
    frame.chn = msg->rxMsg->chnName;
    frame.name = msg->rxMsg->frameName;
    frame.dir = msg->rxMsg->isTx;
    frame.message_id = msg->getIdStr();
    frame.dataLen = QString::number(msg->rxMsg->dataLeng);
    frame.sigs = msg->getSigMap();
    frame.brs = msg->getBrsStr();
    frame.error = msg->getInfo();
    frame.m_timestamp = msg->rxMsg->m_timestamp.alltime;
    frame.bus = msg->rxMsg->protocol;
    QSharedPointer<FrameData> framePtr = QSharedPointer<FrameData>::create(frame);
    FrameDataWrapper wrapper(framePtr,(bool)msg->rxMsg->isTx);

    QString fucName = "";
    if (!getRegisterFucByModule(msg->vChnName, eMessage, wrapper.m_fdPtr->message_id, fucName))
    {
        sawarn<<"Get function name failed.";
        return;
    }
    BsMessage msg1(wrapper);
    m_container->callByModuleName(msg->vChnName, fucName, {QVariant::fromValue(&msg1)});
}

void BsCore::processSignal(const std::shared_ptr<BusDataFrame> &msg,const QString signame)
{
    QByteArray test1(reinterpret_cast<char*>(msg->rxMsg->data),msg->rxMsg->dataLeng);
    QString test = formatByteArray(&test1);
    FrameData frame(QByteArray::fromStdString(test.toStdString()));
    frame.rid = msg->getId();
    frame.chn = msg->rxMsg->chnName;
    frame.name = msg->rxMsg->frameName;
    frame.dir = msg->rxMsg->isTx;
    frame.message_id = msg->getIdStr();
    frame.dataLen = QString::number(msg->rxMsg->dataLeng);
    frame.sigs = msg->getSigMap();
    frame.brs = msg->getBrsStr();
    frame.error = msg->getInfo();
    frame.m_timestamp = msg->rxMsg->m_timestamp.alltime;
    frame.bus = msg->rxMsg->protocol;
    QSharedPointer<FrameData> framePtr = QSharedPointer<FrameData>::create(frame);
    FrameDataWrapper wrapper(framePtr,(bool)msg->rxMsg->isTx);

    QString fucName = "";
    if (!getRegisterFucByModule(msg->vChnName, eSignal, signame, fucName))
    {
        return;
    }
    BsSignalInfo msg1(wrapper,signame);
    m_container->callByModuleName(msg->vChnName, fucName,  QVariantList() << QVariant::fromValue(&msg1));
}

void BsCore::logRawMsg(const PDataFrames &dataframes)
{
    if(!m_isLogging) return;
    for(uint i =0;i<dataframes->size();++i)
    {
        if(m_blfLogger)
        {
            if(!m_blfLogger->appendNewFrame((*dataframes)[i]))
            {
                stopLogging("");
            }
        }

        if(m_ascLogger)
        {
            if(!m_ascLogger->appendNewFrame((*dataframes)[i]))
            {
                stopLogging("");
            }
        }
    }
}

QString BsCore::formatHexNumber(uint64_t input)
{
    if (input < 256)
        return QString::number(input, 16).toUpper().rightJustified(2,'0');
    if (input < 65536)
        return QString::number(input, 16).toUpper().rightJustified(4,'0');
    if (input < 4294967296)
        return QString::number(input, 16).toUpper().rightJustified(8,'0');
    return QString::number(input, 16).toUpper().rightJustified(16,'0');
}

QString BsCore::formatByteArray(const QByteArray *pba)
{
    QString tempStr;

    for (int i = 0; i < pba->count(); i++)
    {
        tempStr.append(formatHexNumber(pba->at(i)&0xFF));
        if (i < pba->count()-1)
            tempStr.append(" ");
    }
    return tempStr;
}

int BsCore::setSysVarValue(const QString &sysVarName, const QVariant &newValue)
{
    for(auto &sysVar:m_sysVarList)
    {
        if(sysVarName==sysVar.m_name)
        {
            sysVar.setValue(newValue);
            return true;
        }
    }
    return false;
}

QVariant BsCore::getSysVarValue(const QString &sysVarName)
{
    for(auto &sysVar:m_sysVarList)
    {
        if(sysVarName==sysVar.m_name)
        {
            return sysVar.value();
        }
    }
    return m_invalidVar;
}

bool BsCore::loadDb(const QString &channelName, const QString &fileFullName)
{
    bool result{false};
    emit sigLoadDb(channelName,fileFullName,result);
    return result;
}

QString BsCore::onAddEcuNodeByScript(const QString &ecuWindowName, const QString &channelName, const QString &nodeName, const QString &linNodeType)
{
    QString result;
    emit sigAddEcuNodeByScript(ecuWindowName,channelName,nodeName,linNodeType,result);
    return result;
}

QString BsCore::onAddSendMessageByScript(const QString &messgeWindowName, const QString &channelName, const QString &messageName)
{
    QString result;
    emit sigAddSendMessageByScript(messgeWindowName,channelName,messageName,result);
    return result;
}

QString BsCore::onNewEcuWindowByScript(const QString &windowType)
{
    QString result;
    emit sigNewEcuWindowByScript(windowType,result);
    return result;
}

QString BsCore::onNewMessageWindowByScript(const QString &windowType)
{
    QString result;
    emit sigNewMessageWindowByScript(windowType,result);
    return result;
}

QVariantList BsCore::sdevGetCanChns()
{
    std::array<c_int8_t,1024> buffer{0};
    auto &&ret{GetCanChns(buffer.data(),buffer.size())};
    if(ReturnCode::SUCCESS!=ret)
    {
        sabug<<"GetCanChns:"<<ret;
        return QVariantList{ret,QStringList{}};
    }
    QString channelNames{buffer.data()};
    auto &&channelNameList{channelNames.split(',')};
    return QVariantList{ret,channelNameList};
}

int BsCore::sdevOpenCanChn(const QString &chnName, const quint16 &rxQueueSize)
{
    auto &&ret{OpenCanChn(chnName.toUtf8().data(),rxQueueSize)};
    return ret;
}

int BsCore::sdevEnableRecvByCanChn(const QString &chnName, const quint8 &enable)
{
    auto &&ret{EnableRecvByCanChn(chnName.toUtf8().data(),enable)};
    return ret;
}

int BsCore::sdevCloseCanChn(const QString &chnName)
{
    auto &&ret{CloseCanChn(chnName.toUtf8().data())};
    return ret;
}

int BsCore::sdevSetCanBaudrate(const QString &chnName, const quint64 &baudrate)
{
    auto &&ret{EnableRecvByCanChn(chnName.toUtf8().data(),baudrate)};
    return ret;
}

QVariantList BsCore::sdevGetCanBaudrate(const QString &chnName)
{
    c_uint64_t baudrate{0};
    auto &&ret{GetCanBaudrate(chnName.toUtf8().data(),&baudrate)};
    return QVariantList{ret,static_cast<quint64>(baudrate)};
}

int BsCore::sdevEnableCanBusloadCal(const QString &chnName,const quint8 &enable)
{
    auto &&ret{EnableCanBusloadCal(chnName.toUtf8().data(),enable)};
    return ret;
}

QVariantList BsCore::sdevGetCanBusloadCalState(const QString &chnName)
{
    c_uint8_t enable{0};
    auto &&ret{GetCanBusloadCalState(chnName.toUtf8().data(),&enable)};
    return QVariantList{ret,static_cast<quint8>(enable)};
}

QVariantList BsCore::sdevReadCanBusLoad(const QString &chnName)
{
    c_uint16_t percent{0};
    c_uint64_t time{0};
    auto &&ret{ReadCanBusLoad(chnName.toUtf8().data(),&percent,&time)};
    return QVariantList{ret,static_cast<quint16>(percent),static_cast<quint64>(time)};
}

int BsCore::sdevSetCanBusloadCallback(const QString &chnName,BusLoadCallBack callback)
{
    auto &&ret{SetCanBusloadCallback(chnName.toUtf8().data(),callback)};
    return ret;
}

int BsCore::sdevClearCanBusloadCallback(const QString &chnName)
{
    auto &&ret{ClearCanBusloadCallback(chnName.toUtf8().data())};
    return ret;
}

QVariantList BsCore::sdevReadCanErrorStatistics(const QString &chnName)
{
    c_uint8_t rxErrNumber{0};
    c_uint8_t txErrNumber{0};
    c_uint32_t lostNumber{0};
    c_uint64_t time{0};
    auto &&ret{ReadCanErrorStatistics(chnName.toUtf8().data(),&rxErrNumber,&txErrNumber,&lostNumber,&time)};
    return QVariantList{ret,static_cast<quint8>(rxErrNumber),static_cast<quint8>(txErrNumber),static_cast<quint32>(lostNumber),static_cast<quint64>(time)};
}

int BsCore::sdevSetCanErrorCallback(const QString &chnName,BusErrorCallBack callback)
{
    auto &&ret{SetCanErrorCallback(chnName.toUtf8().data(),callback)};
    return ret;
}

int BsCore::sdevClearCanErrorCallback(const QString &chnName)
{
    auto &&ret{ClearCanErrorCallback(chnName.toUtf8().data())};
    return ret;
}

QVariantList BsCore::sdevGetCanfdOption(const QString &chnName)
{
    c_uint8_t enable{0};
    c_uint8_t brsEnable{0};
    auto &&ret{GetCanfdOption(chnName.toUtf8().data(),&enable,&brsEnable)};
    return QVariantList{ret,static_cast<quint8>(enable),static_cast<quint8>(brsEnable)};
}

int BsCore::sdevSetCanfdOption(const QString &chnName,const quint8 &enable,const quint8 &brsEnable)
{
    auto &&ret{SetCanfdOption(chnName.toUtf8().data(),enable,brsEnable)};
    return ret;
}

int BsCore::sdevSetCanDataBaudrate(const QString &chnName,const quint64 &baudrate)
{
    auto &&ret{SetCanDataBaudrate(chnName.toUtf8().data(),baudrate)};
    return ret;
}

QVariantList BsCore::sdevGetCanDataBaudrate(const QString &chnName)
{
    c_uint64_t baudrate{0};
    auto &&ret{GetCanDataBaudrate(chnName.toUtf8().data(),&baudrate)};
    return QVariantList{ret,static_cast<quint64>(baudrate)};
}

int BsCore::sdevSetCanWorkMode(const QString &chnName,const quint8 &mode)
{
    auto &&ret{SetCanWorkMode(chnName.toUtf8().data(),mode)};
    return ret;
}

QVariantList BsCore::sdevGetCanWorkMode(const QString &chnName)
{
    c_uint8_t mode{0};
    auto &&ret{GetCanWorkMode(chnName.toUtf8().data(),&mode)};
    return QVariantList{ret,static_cast<quint8>(mode)};
}

int BsCore::sdevSetCanTxQueueType(const QString &chnName,const quint8 &mode)
{
    auto &&ret{SetCanTxQueueType(chnName.toUtf8().data(),mode)};
    return ret;
}

QVariantList BsCore::sdevGetCanTxQueueType(const QString &chnName)
{
    c_uint8_t mode{0};
    auto &&ret{GetCanTxQueueType(chnName.toUtf8().data(),&mode)};
    return QVariantList{ret,static_cast<quint8>(mode)};
}

int BsCore::sdevEnableCanResistor(const QString &chnName,const quint8 &enable)
{
    auto &&ret{EnableCanResistor(chnName.toUtf8().data(),enable)};
    return ret;
}

QVariantList BsCore::sdevGetCanResistorState(const QString &chnName)
{
    c_uint8_t enable{0};
    auto &&ret{GetCanResistorState(chnName.toUtf8().data(),&enable)};
    return QVariantList{ret,static_cast<quint8>(enable)};
}

int BsCore::sdevSetCanSamplePoint(const QString &chnName,const SamplePoint* sample,const quint8 &option,const quint8 &isDataField)
{
    auto &&ret{SetCanSamplePoint(chnName.toUtf8().data(),sample,option,isDataField)};
    return ret;
}

QVariantList BsCore::sdevGetCanSamplePoint(const QString &chnName,const quint8 &isDataField)
{
    c_uint8_t option{0};
    SamplePoint sample{};
    auto &&ret{GetCanSamplePoint(chnName.toUtf8().data(),&option,&sample,isDataField)};
    QVariantMap map{};
    return QVariantList{ret,static_cast<quint8>(option),map};
}

QVariantList BsCore::sdevGetCanSamplePointList(const QString &chnName,const quint64 &rate,const quint8 &isDataField)
{
    std::array<SamplePoint,50> sampleList{};
    c_uint16_t sampleListLen{static_cast<c_uint16_t>(sampleList.size())};
    auto &&ret{GetCanSamplePointList(chnName.toUtf8().data(),rate,sampleList.data(),&sampleListLen,isDataField)};
    QVariantList pointList{};
    for(c_uint16_t i{0};i<sampleListLen;++i)
    {
        pointList.append(QVariantMap{});
    }
    return QVariantList{ret,pointList,static_cast<quint16>(sampleListLen)};
}

int BsCore::sdevSendCanRemoteMsg(const QString &chnName,const quint32 &id,const quint8 &dlc,const quint8 &useCanfd)
{
    QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(chnName);
    auto &&ret{SendCanRemoteMsg(realChannel.toUtf8().data(),id,dlc,useCanfd)};
    return ret;
}

QVariantList BsCore::sdevRecvCanMsg(const QString &chnName,const quint32 &maxWaitTime)
{
    c_uint8_t flag{0};
    c_uint32_t id{0};
    std::array<c_uint8_t,64> data{0};
    c_uint8_t dataLen{static_cast<c_uint8_t>(data.size())};
    c_uint64_t timeStamp{0};
    c_uint16_t errCode{0};

    auto realChannel{AppSingleton<DeviceLinkManager>::instance().getRealName(chnName).toUtf8()};
    auto &&ret{RecvCanMsg(realChannel.data(),&flag,&id,data.data(),&dataLen,&timeStamp,&errCode,maxWaitTime)};
    QByteArray receivedData(reinterpret_cast<char*>(data.data()),dataLen);
    return QVariantList{ret,flag,id,receivedData,timeStamp,errCode};
}

QVariantList BsCore::sdevRecvCanMsgExt(const QString &chnName,const quint32 &maxWaitTime)
{
    c_uint8_t flag{0};
    c_uint32_t id{0};
    std::array<c_uint8_t,64> data{0};
    c_uint8_t dataLen{static_cast<c_uint8_t>(data.size())};
    c_uint64_t timeStamp{0};
    c_uint16_t errCode{0};
    std::array<c_int8_t,120> msgName{0};
    QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(chnName);
    auto &&ret{RecvCanMsgExt(realChannel.toUtf8().data(),&flag,&id,data.data(),&dataLen,&timeStamp,&errCode,msgName.data(),maxWaitTime)};
    QByteArray receivedData(reinterpret_cast<char*>(data.data()),dataLen);
    QString messageName(msgName.data());
    return QVariantList{ret,flag,id,receivedData,timeStamp,errCode,messageName};
}

int BsCore::sdevClearCanRecvQueue(const QString &chnName)
{
    auto &&ret{ClearCanRecvQueue(const_cast<c_int8_t*>(chnName.toUtf8().data()))};
    return ret;
}

int BsCore::sdevSetCanRecvCallBack(const QString &chnName,CanRecvCallBack callback)
{
    auto &&ret{SetCanRecvCallBack(const_cast<c_int8_t*>(chnName.toUtf8().data()),callback)};
    return ret;
}

int BsCore::sdevClearCanRecvCallBack(const QString &chnName)
{
    auto &&ret{ClearCanRecvCallBack(const_cast<c_int8_t*>(chnName.toUtf8().data()))};
    return ret;
}

int BsCore::sdevLoadCanDbFile(const QString &chnName,const QString &dbcPath)
{
    auto &&ret{LoadCanDbFile(chnName.toUtf8().data(),dbcPath.toUtf8().data())};
    return ret;
}

int BsCore::sdevUnloadCanDbFile(const QString &chnName)
{
    auto &&ret{UnloadCanDbFile(chnName.toUtf8().data())};
    return ret;
}

QVariantList BsCore::sdevGetCanEcuListInDb(const QString &chnName)
{
    std::array<char,1024> buffer{0};
    auto &&ret{GetCanEcuListInDb(chnName.toUtf8().data(),buffer.data(),static_cast<c_uint16_t>(buffer.size()))};
    QString ecuNames{buffer.data()};
    auto &&ecuNameList{ecuNames.split(',')};
    return QVariantList{ret,ecuNameList};
}

int BsCore::sdevSetCanDbHandle(const QString &chnName,PDatabase handle,const int &handleType)
{
    auto &&ret{SetCanDbHandle(chnName.toUtf8().data(),handle,handleType)};
    return ret;
}

QVariantList BsCore::sdevGetCanDbHandle(const QString &chnName)
{
    PDatabase handle{nullptr};
    int handleType{0};
    auto &&ret{GetCanDbHandle(chnName.toUtf8().data(),&handle,&handleType)};
    return QVariantList{ret,reinterpret_cast<quintptr>(handle),handleType};
}

int BsCore::sdevChangeCanSignalRawValue(const QString &chnName,const QString &frameName,const QString &signalName,const qint64 &rawValue)
{
    auto &&ret{ChangeCanSignalRawValue(chnName.toUtf8().data(),frameName.toUtf8().data(),signalName.toUtf8().data(),rawValue)};
    return ret;
}

int BsCore::sdevChangeCanSignalPhyValue(const QString &chnName,const QString &frameName,const QString &signalName,const double &phyValue)
{
    auto &&ret{ChangeCanSignalPhyValue(chnName.toUtf8().data(),frameName.toUtf8().data(),signalName.toUtf8().data(),phyValue)};
    return ret;
}

int BsCore::sdevSendCanFrame(const QString &chnName,const QString &frameName,const quint8 &option)
{
    auto realChannel{AppSingleton<DeviceLinkManager>::instance().getRealName(chnName).toUtf8()};
    auto &&ret{SendCanFrame(realChannel.data(),frameName.toUtf8().data(),option)};
    return ret;
}

QVariantList BsCore::sdevGetCanSignalRawValue(const QString &chnName,const QString &frameName,const QString &signalName)
{
    c_uint64_t rawValue{0};
    auto &&ret{GetCanSignalRawValue(chnName.toUtf8().data(),frameName.toUtf8().data(),signalName.toUtf8().data(),&rawValue)};
    return QVariantList{ret,static_cast<quint64>(rawValue)};
}

QVariantList BsCore::sdevGetCanSignalPhyValue(const QString &chnName,const QString &frameName,const QString &signalName)
{
    double phyValue{0.0};
    auto &&ret{GetCanSignalPhyValue(chnName.toUtf8().data(),frameName.toUtf8().data(),signalName.toUtf8().data(),&phyValue)};
    return QVariantList{ret,phyValue};
}

QVariantList BsCore::sdevGetCanSignalPhyValueFromRaw(const QString &chnName,const QString &frameName,const QString &signalName,const QByteArray &rawData)
{
    double phyValue{0.0};
    auto &&ret{GetCanSignalPhyValueFromRaw(chnName.toUtf8().data(),frameName.toUtf8().data(),signalName.toUtf8().data(),rawData.constData(),static_cast<c_uint16_t>(rawData.size()),&phyValue)};
    return QVariantList{ret,phyValue};
}

QVariantList BsCore::sdevGetCanSignalRawValueFromRaw(const QString &chnName,const QString &frameName,const QString &signalName,const QByteArray &rawData)
{
    c_uint64_t rawValue{0};
    auto &&ret{GetCanSignalRawValueFromRaw(chnName.toUtf8().data(),frameName.toUtf8().data(),signalName.toUtf8().data(),rawData.constData(),static_cast<c_uint16_t>(rawData.size()),&rawValue)};
    return QVariantList{ret,static_cast<quint64>(rawValue)};
}

int BsCore::sdevSetCanSignalPhyValueToFrameRaw(const QString &chnName,QByteArray rawData,const QString &frameName,const QString &signalName,const double &phyValue)
{
    auto &&ret{SetCanSignalPhyValueToFrameRaw(chnName.toUtf8().data(),reinterpret_cast<c_uint8_t*>(rawData.data()),static_cast<c_uint16_t>(rawData.size()),frameName.toUtf8().data(),signalName.toUtf8().data(),phyValue)};
    return ret;
}

int BsCore::sdevSetCanSignalRawValueToFrameRaw(const QString &chnName,QByteArray rawData,const QString &frameName,const QString &signalName,const quint64 &rawValue)
{
    auto &&ret{SetCanSignalRawValueToFrameRaw(chnName.toUtf8().data(),reinterpret_cast<c_uint8_t*>(rawData.data()),static_cast<c_uint16_t>(rawData.size()),frameName.toUtf8().data(),signalName.toUtf8().data(),rawValue)};
    return ret;
}

QVariantList BsCore::sdevGetAllCanFrameNames(const QString &chnName)
{
    std::array<char[120],500> msgsName{};
    int number{0};
    auto &&ret{GetAllCanFrameNames(chnName.toUtf8().data(),msgsName.data(),&number)};
    QStringList frameNames{};
    for(int i{0};i<number;++i)
    {
        frameNames.append(msgsName[i]);
    }
    return QVariantList{ret,frameNames,number};
}

QVariantList BsCore::sdevGetAllCanFrameNamesInEcu(const QString &chnName,const QString &ecuName)
{
    std::array<char[120],500> msgsName{};
    int number{0};
    auto &&ret{GetAllCanFrameNamesInEcu(chnName.toUtf8().data(),ecuName.toUtf8().data(),msgsName.data(),&number)};
    QStringList frameNames{};
    for(int i{0};i<number;++i)
    {
        frameNames.append(msgsName[i]);
    }
    return QVariantList{ret,frameNames,number};
}

QVariantList BsCore::sdevGetAllCanSignalNames(const QString &chnName)
{
    std::array<char[120],1000> signalNames{};
    int number{0};
    auto &&ret{GetAllCanSignalNames(chnName.toUtf8().data(),signalNames.data(),&number)};
    QStringList signalNameList{};
    for(int i{0};i<number;++i)
    {
        signalNameList.append(signalNames[i]);
    }
    return QVariantList{ret,signalNameList,number};
}

QVariantList BsCore::sdevGetCanSignalsInFrame(const QString &chnName,const QString &frameName)
{
    std::array<char[120],100> signalNames{};
    int length{0};
    auto &&ret{GetCanSignalsInFrame(chnName.toUtf8().data(),frameName.toUtf8().data(),signalNames.data(),&length)};
    QStringList signalNameList{};
    for(int i{0};i<length;++i)
    {
        signalNameList.append(signalNames[i]);
    }
    return QVariantList{ret,signalNameList,length};
}

int BsCore::sdevSendCanFrameHasE2E(const QString &chnName,const QString &frameName,const quint8 &option,const int &rollingCounter,updateE2eCallbackFunc f)
{
    auto &&ret{SendCanFrameHasE2E(chnName.toUtf8().data(),frameName.toUtf8().data(),option,rollingCounter,f)};
    return ret;
}

QVariantList BsCore::sdevMakeDataFromDb(const QString &chnName,const QString &frameName)
{
    c_uint32_t canId{0};
    std::array<c_uint8_t,64> data{0};
    c_uint32_t dataLen{static_cast<c_uint32_t>(data.size())};
    c_uint32_t realDataLen{0};
    auto &&ret{MakeDataFromDb(chnName.toUtf8().data(),frameName.toUtf8().data(),&canId,data.data(),dataLen,&realDataLen)};
    QByteArray frameData(reinterpret_cast<char*>(data.data()),realDataLen);
    return QVariantList{ret,static_cast<quint32>(canId),frameData,static_cast<quint32>(realDataLen)};
}

int BsCore::sdevSendCanDataHasE2E(const QString &chnName,const QString &frameName,const quint32 &canId,const quint8 &option,const QByteArray &data,const int &rollingCounter,updateE2eCallbackFunc f)
{
    QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(chnName);
    auto &&ret{SendCanDataHasE2E(realChannel.toUtf8().data(),frameName.toUtf8().data(),canId,option,reinterpret_cast<const c_uint8_t*>(data.constData()),static_cast<c_uint32_t>(data.size()),rollingCounter,f)};
    return ret;
}

int BsCore::sdevAddCalcE2eOption(const QString &chnName,const QString &frameName,const CanE2EOption* option)
{
    auto &&ret{AddCalcE2eOption(chnName.toUtf8().data(),frameName.toUtf8().data(),option)};
    return ret;
}

int BsCore::sdevSendCanFrameHasE2e(const QString &chnName,const QString &frameName,const quint8 &option,const int &rollingCounter,updateE2eCallbackFunc callback)
{
    QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(chnName);
    auto &&ret{SendCanFrameHasE2E(realChannel.toUtf8().data(),frameName.toUtf8().data(),option,rollingCounter,callback)};
    return ret;
}

int BsCore::sdevSendCanDataHasE2eExt(const QString &chnName,const QString &frameName,const quint32 &canId,const quint8 &option,const QByteArray &data,const int &rollingCounter)
{
    QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(chnName);
    auto &&ret{SendCanDataHasE2eExt(realChannel.toUtf8().data(),frameName.toUtf8().data(),canId,option,reinterpret_cast<const c_uint8_t*>(data.constData()),static_cast<c_uint32_t>(data.size()),rollingCounter)};
    return ret;
}

QVariantList BsCore::setCanSignalPhyValueToFrameRaw(const QString &chnName,const QByteArray &rawData,const QString &frameName,const QString &signalName,const double &phyValue) noexcept
{
    QString realChannel = AppSingleton<DeviceLinkManager>::instance().getRealName(chnName);
    auto tmpRawData{rawData};
    auto &&ret{SetCanSignalPhyValueToFrameRaw(realChannel.toUtf8().data(),(c_uint8_t*)tmpRawData.data(),tmpRawData.length(),frameName.toUtf8().data(),signalName.toUtf8().data(),phyValue)};
    return QVariantList{ret,tmpRawData};
}

int BsCore::sdevSetLinSlaveData(const QString &chnName, quint8 id, const QByteArray &data, quint8 autoCheckSum, quint8 saveFlag)
{
    auto realChannel{AppSingleton<DeviceLinkManager>::instance().getRealName(chnName).toUtf8()};
    auto &&ret{SetLinSlaveData(realChannel.data(),id,(c_uint8_t*)data.data(),data.length(),autoCheckSum,saveFlag)};
    return ret;
}

int BsCore::sdevEnableLinSlaveData(const QString &chnName, quint8 id, quint8 enable, quint8 saveFlag)
{
    auto realChannel{AppSingleton<DeviceLinkManager>::instance().getRealName(chnName).toUtf8()};
    auto &&ret{EnableLinSlaveData(realChannel.data(),id,enable,saveFlag)};
    return ret;
}

int BsCore::sdevClearLinSlaveData(const QString &chnName, quint8 id, quint8 saveFlag)
{
    auto realChannel{AppSingleton<DeviceLinkManager>::instance().getRealName(chnName).toUtf8()};
    auto &&ret{ClearLinSlaveData(realChannel.data(),id,saveFlag)};
    return ret;
}

QVariantList BsCore::sdevRecvLinMsg(const QString &chnName, quint32 maxWaitTime)
{
    auto realChannel{AppSingleton<DeviceLinkManager>::instance().getRealName(chnName).toUtf8()};
    c_uint8_t flag{0};
    c_uint8_t id{0};
    std::array<c_uint8_t,64> buffer{0};
    c_uint8_t bufferLen{buffer.size()};
    c_uint8_t checkSum{0};
    c_uint64_t timestamp{0};
    c_uint16_t errorcode{0};
    auto &&ret{RecvLinMsg(realChannel.data(),
                          &flag,
                          &id,
                          buffer.data(),
                          &bufferLen,
                          &checkSum,
                          &timestamp,
                          &errorcode,
                          maxWaitTime)};
    sabug<<QByteArray{(char*)buffer.data(),bufferLen}.toHex(' ');
    return QVariantList{ret,flag,id,QByteArray{(char*)buffer.data(),bufferLen},checkSum,timestamp,errorcode};
}

QVariantList BsCore::sdevRecvLinMsgExt(const QString &chnName, quint32 maxWaitTime)
{
    auto realChannel{AppSingleton<DeviceLinkManager>::instance().getRealName(chnName).toUtf8()};
    c_uint8_t flag{0};
    c_uint8_t id{0};
    std::array<c_uint8_t,64> buffer{0};
    c_uint8_t bufferLen{buffer.size()};
    c_uint8_t checkSum{0};
    c_uint64_t timestamp{0};
    c_uint16_t errorcode{0};
    std::array<char,128> msgNameBuffer{0};
    auto &&ret{RecvLinMsgExt(realChannel.data(),
                             &flag,
                             &id,
                             buffer.data(),
                             &bufferLen,
                             &checkSum,
                             &timestamp,
                             &errorcode,
                             msgNameBuffer.data(),
                             maxWaitTime)};
    sabug<<QByteArray{(char*)buffer.data(),bufferLen}.toHex(' ');

    return QVariantList{ret,flag,id,QByteArray{(char*)buffer.data(),bufferLen},checkSum,timestamp,errorcode,QString{msgNameBuffer.data()}};
}

int BsCore::sdevSendFrMsg(const QString &chnName, quint8 option, quint16 slotid, quint8 offset, quint8 repetition, const QByteArray &data)
{
    auto realChannel{AppSingleton<DeviceLinkManager>::instance().getRealName(chnName).toUtf8()};
    auto &&ret{SendFrMsg(realChannel.data(),option,slotid,offset,repetition,(c_uint8_t*)data.data(),data.length())};
    return ret;
}

QVariantList BsCore::sdevRecvFrMsg(const QString &chnName, quint32 maxWaitTime)
{
    auto realChannel{AppSingleton<DeviceLinkManager>::instance().getRealName(chnName).toUtf8()};
    c_uint8_t flag{0};
    c_uint16_t id{0};
    c_uint8_t offset{0};
    c_uint8_t repetition{0};
    c_uint8_t cycleCount{0};
    std::array<c_uint8_t,64> buffer{0};
    c_uint8_t bufferLen{buffer.size()};
    c_uint64_t timestamp{0};
    c_uint16_t errorcode{0};
    std::array<char,128> msgNameBuffer{0};
    auto &&ret{RecvFrMsg(realChannel.data(),
                         &flag,
                         &id,
                         &offset,
                         &repetition,
                         &cycleCount,
                         buffer.data(),
                         &bufferLen,
                         &timestamp,
                         &errorcode,
                         msgNameBuffer.data(),
                         maxWaitTime)};
    sabug<<QByteArray{(char*)buffer.data(),bufferLen}.toHex(' ');

    return QVariantList{ret,flag,id,offset,repetition,cycleCount,QByteArray{(char*)buffer.data(),bufferLen},timestamp,errorcode,QString{msgNameBuffer.data()}};
}

int BsCore::sdevSendFrFrameOnce(const QString &chnName, const QString &frameName, quint8 option)
{
    auto realChannel{AppSingleton<DeviceLinkManager>::instance().getRealName(chnName).toUtf8()};
    auto &&ret{SendFrFrameOnce(realChannel.data(),frameName.toUtf8().data(),option)};
    return ret;
}

int BsCore::sdevEnableDoCanByChn(const QString &chnName,const quint8 &enable)
{
    auto &&ret{EnableDoCanByChn(chnName.toUtf8().data(),enable)};
    return ret;
}

QVariantList BsCore::sdevGetDoCanEnableState(const QString &chnName)
{
    c_uint8_t enable{0};
    auto &&ret{GetDoCanEnableState(chnName.toUtf8().data(),&enable)};
    return QVariantList{ret,static_cast<quint8>(enable)};
}

int BsCore::sdevClearDoCanConfig(const QString &chnName)
{
    auto &&ret{ClearDoCanConfig(chnName.toUtf8().data())};
    return ret;
}

int BsCore::sdevEnableDoCanCanfd(const QString &chnName,const quint8 &enable,const quint8 &dlc)
{
    auto &&ret{EnableDoCanCanfd(chnName.toUtf8().data(),enable,dlc)};
    return ret;
}

QVariantList BsCore::sdevGetDoCanCanfdState(const QString &chnName)
{
    c_uint8_t enable{0};
    c_uint8_t dlc{0};
    auto &&ret{GetDoCanCanfdState(chnName.toUtf8().data(),&enable,&dlc)};
    return QVariantList{ret,static_cast<quint8>(enable),static_cast<quint8>(dlc)};
}

int BsCore::sdevSetDoCanIds(const QString &chnName,const quint32 &reqId,const quint32 &resId)
{
    auto &&ret{SetDoCanIds(chnName.toUtf8().data(),reqId,resId)};
    return ret;
}

QVariantList BsCore::sdevGetDoCanIds(const QString &chnName)
{
    c_uint32_t reqId{0};
    c_uint32_t resId{0};
    auto &&ret{GetDoCanIds(chnName.toUtf8().data(),&reqId,&resId)};
    return QVariantList{ret,static_cast<quint32>(reqId),static_cast<quint32>(resId)};
}

int BsCore::sdevSetDoCanReqExtId(const QString &chnName,const quint8 &reqExtId,const quint8 &enable)
{
    auto &&ret{SetDoCanReqExtId(chnName.toUtf8().data(),reqExtId,enable)};
    return ret;
}

QVariantList BsCore::sdevGetDoCanReqExtId(const QString &chnName)
{
    c_uint8_t reqExtId{0};
    c_uint8_t enable{0};
    auto &&ret{GetDoCanReqExtId(chnName.toUtf8().data(),&reqExtId,&enable)};
    return QVariantList{ret,static_cast<quint8>(reqExtId),static_cast<quint8>(enable)};
}

int BsCore::sdevSetDoCanReqPadding(const QString &chnName,const quint8 &padding,const quint8 &enable)
{
    auto &&ret{SetDoCanReqPadding(chnName.toUtf8().data(),padding,enable)};
    return ret;
}

QVariantList BsCore::sdevGetDoCanReqPadding(const QString &chnName)
{
    c_uint8_t padding{0};
    c_uint8_t enable{0};
    auto &&ret{GetDoCanReqPadding(chnName.toUtf8().data(),&padding,&enable)};
    return QVariantList{ret,static_cast<quint8>(padding),static_cast<quint8>(enable)};
}

int BsCore::sdevSetDoCanRespExtId(const QString &chnName,const quint8 &respExtId,const quint8 &enable)
{
    auto &&ret{SetDoCanRespExtId(chnName.toUtf8().data(),respExtId,enable)};
    return ret;
}

QVariantList BsCore::sdevGetDoCanRespExtId(const QString &chnName)
{
    c_uint8_t respExtId{0};
    c_uint8_t enable{0};
    auto &&ret{GetDoCanRespExtId(chnName.toUtf8().data(),&respExtId,&enable)};
    return QVariantList{ret,static_cast<quint8>(respExtId),static_cast<quint8>(enable)};
}

QVariantList BsCore::sdevGetDoCanFlowControlSTmin(const QString &chnName)
{
    c_uint8_t stmin{0};
    auto &&ret{GetDoCanFlowControlSTmin(chnName.toUtf8().data(),&stmin)};
    return QVariantList{ret,static_cast<quint8>(stmin)};
}

QVariantList BsCore::sdevGetDoCanFlowControlBlockSize(const QString &chnName)
{
    c_uint8_t blocksize{0};
    auto &&ret{GetDoCanFlowControlBlockSize(chnName.toUtf8().data(),&blocksize)};
    return QVariantList{ret,static_cast<quint8>(blocksize)};
}

int BsCore::sdevSetDoCanFlowControlPadding(const QString &chnName,const quint8 &padding,const quint8 &enable)
{
    auto &&ret{SetDoCanFlowControlPadding(chnName.toUtf8().data(),padding,enable)};
    return ret;
}

QVariantList BsCore::sdevGetDoCanFlowControlPadding(const QString &chnName)
{
    c_uint8_t padding{0};
    c_uint8_t enable{0};
    auto &&ret{GetDoCanFlowControlPadding(chnName.toUtf8().data(),&padding,&enable)};
    return QVariantList{ret,static_cast<quint8>(padding),static_cast<quint8>(enable)};
}

int BsCore::sdevEnableDoCanByChn2(const QString &chnName,const quint8 &enable,const quint8 &enableDoCanOnFd,const quint8 &DocanfdDLC)
{
    auto &&ret{EnableDoCanByChn2(chnName.toUtf8().data(),enable,enableDoCanOnFd,DocanfdDLC)};
    return ret;
}

int BsCore::sdevSetDoCanExtId2(const QString &chnName,const quint8 &enableReqExtId,const quint8 &reqExtId,const quint8 &enableRespExtId,const quint8 &respExtId)
{
    auto &&ret{SetDoCanExtId2(chnName.toUtf8().data(),enableReqExtId,reqExtId,enableRespExtId,respExtId)};
    return ret;
}

int BsCore::sdevSetDoCanPadding2(const QString &chnName,const quint8 &enableReqPadding,const quint8 &reqPadding,const quint8 &enableFCPadding,const quint8 &fcPadding)
{
    auto &&ret{SetDoCanPadding2(chnName.toUtf8().data(),enableReqPadding,reqPadding,enableFCPadding,fcPadding)};
    return ret;
}

int BsCore::sdevSendDoCanData(const QString &chnName,const QByteArray &data,const quint8 &option,const quint32 &maxTime)
{
    auto &&ret{SendDoCanData(chnName.toUtf8().data(),reinterpret_cast<c_uint8_t*>(const_cast<char*>(data.data())),static_cast<c_uint16_t>(data.size()),option,maxTime)};
    return ret;
}

QVariantList BsCore::sdevRecvDoCanData(const QString &chnName,const quint16 &maxWaitTime)
{
    std::array<c_uint8_t,4096> data{0};
    c_uint16_t dataLen{static_cast<c_uint16_t>(data.size())};
    auto &&ret{RecvDoCanData(chnName.toUtf8().data(),data.data(),&dataLen,maxWaitTime)};
    QByteArray receivedData(reinterpret_cast<char*>(data.data()),dataLen);
    return QVariantList{ret,receivedData,static_cast<quint16>(dataLen)};
}

int BsCore::sdevClearDoCanRespBuffer(const QString &chnName)
{
    auto &&ret{ClearDoCanRespBuffer(chnName.toUtf8().data())};
    return ret;
}

int BsCore::sdevSetRecvDoCanDataCallBack(const QString &chnName,DIAGRESPCALLBack callback)
{
    auto &&ret{SetRecvDoCanDataCallBack(chnName.toUtf8().data(),callback)};
    return ret;
}

int BsCore::sdevClearRecvDoCanDataCallBack(const QString &chnName)
{
    auto &&ret{ClearRecvDoCanDataCallBack(chnName.toUtf8().data())};
    return ret;
}

QVariantList BsCore::sdevSendDoCanDataWaitResp(const QString &chnName,const QByteArray &data,const quint8 &option,const quint32 &maxSendReqTime,const quint8 &needResp,const quint32 &maxRecvRespTime,const quint32 &maxTimeIfNRC78)
{
    c_uint8_t recvNRC78{0};
    std::array<c_uint8_t,4096> respData{0};
    c_uint16_t respDataLen{static_cast<c_uint16_t>(respData.size())};
    auto &&ret{SendDoCanDataWaitResp(chnName.toUtf8().data(),reinterpret_cast<c_uint8_t*>(const_cast<char*>(data.data())),static_cast<c_uint16_t>(data.size()),option,maxSendReqTime,needResp,maxRecvRespTime,maxTimeIfNRC78,&recvNRC78,respData.data(),&respDataLen)};
    QByteArray response(reinterpret_cast<char*>(respData.data()),respDataLen);
    return QVariantList{ret,static_cast<quint8>(recvNRC78),response,static_cast<quint16>(respDataLen)};
}

int BsCore::sdevStartDoCanAutoTesterPresent(const QString &chnName,const quint8 &option,const quint32 &maxDelayTime,DIAGRESPCALLBack respCallback)
{
    auto &&ret{StartDoCanAutoTesterPresent(chnName.toUtf8().data(),option,maxDelayTime,respCallback)};
    return ret;
}

int BsCore::sdevStopDoCanAutoTesterPresent(const QString &chnName)
{
    auto &&ret{StopDoCanAutoTesterPresent(chnName.toUtf8().data())};
    return ret;
}
