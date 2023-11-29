#include "xtrigger.h"
#include "utils.h"
#include "libqtdbc/inc/DBC.h"
#include "libqtfibex/inc/FibexFile.h"
#include "databasemanager.h"
#include <QDebug>
#include "framedata.h"
/// @date: 2023.08.30 change by name
/// @brief:
using namespace Vector::DBC;


static const QStringList g_itemCbChannel = QStringList() << "CAN1" << "CAN2";
static const QStringList g_itemCbFrameType = QStringList() << "Data" /* << "Remote" */;

XFrameData::XFrameData() :
    XBusFrame(),
    m_enabled(false),
    m_count(0),
    m_frameType(0),
    m_xDbMessage(),
    m_triggers(),
    m_modifiers()
{

}

XFrameData::XFrameData(XBusFrame &f) :
    XBusFrame(),
    m_enabled(true),
    m_count(0),
    m_frameType(0),
    m_xDbMessage(),
    m_triggers(),
    m_modifiers()

{
    m_bus = f.bus();
    m_data = f.payload();
}

XFrameData::XFrameData(const int bus, const QByteArray &data) :
    XBusFrame(),
    m_enabled(true),
    m_count(0),
    m_frameType(0),
    m_xDbMessage(),
    m_triggers(),
    m_modifiers()

{
    m_bus = bus;
    m_data = data;
}

XFrameData::XFrameData(int bus, int dataSize, quint32 msgId, const QByteArray &data,
        int cycletime, int d, bool enable, Vector::DBC::Network *pNetwork)
    : XBusFrame(bus)
    , m_frameType(0)
    , m_xDbMessage()
    , m_triggers()
    , m_modifiers()
{
    setId(msgId);
    setDataLen(dataSize);
    setData(data);
    setEnable(enable);

    Trigger trigger(cycletime);
//	trigger.milliseconds = cycletime;
//    trigger.maxCount = 0;  //最大发送次数
    /// @date: 2023.05.31 change by mahg
    /// @brief:注释掉，默认最大发送次数为0，无限发送
//	if (trigger.milliseconds == 0)
//		trigger.maxCount = 1;

    m_triggers.append(trigger);
    m_delay = d;

    // dbc network only used for CAN buses
    if (!IS_BUS_CAN(bus))
        return;

    if (pNetwork) {
        Vector::DBC::Message *pMessage = pNetwork->findMsgByID(msgId);
        m_xDbMessage = XDbMessage(pMessage);
        if (pMessage) {
            if (DBCHelper::isMessageForamtFD(pMessage, pNetwork)) {
                setFlexibleDataRateFormat(true);
            }
            m_modifiers.clear();
            QMap<QString, Signal>::const_iterator end = pMessage->m_signals.constEnd();
            for (QMap<QString, Signal>::const_iterator ci = pMessage->m_signals.constBegin();
                 ci != end;
                 ci++) {
                Modifier modifier;
                const Vector::DBC::Signal *pSignal = &ci.value();
                modifier.m_xDbSignal = XDbSignal(pSignal);
                modifier.m_step = ((1<<ci.value().bitSize)-1)/20;
                double v;
                pSignal->processAsDouble((uint8_t *)data.data(), v);
                modifier.m_phyValue = v;
                modifier.m_rawValue = pSignal->physicalToRawValue(modifier.m_phyValue);
                m_modifiers.append(modifier);
                m_modifiersMap.insert(pSignal->name, modifier);
            }
        }
    }
    sortSignalsByName();
}

XFrameData::XFrameData(int bus, int dataSize, quint8 msgId, const QByteArray &data,
        bool enable, ASAM::LDF::LdfNetwork *pNetwork)
    : XBusFrame(bus)
    , m_frameType(0)
    , m_xDbMessage()
    , m_triggers()
    , m_modifiers()
{
    setId(msgId);
    setDataLen(dataSize);
    setData(data);
    setEnable(enable);

    // dbc network only used for CAN buses
    if (!IS_BUS_CAN(bus))
        return;

    if (pNetwork) {
        ASAM::LDF::LdfFrame *pMessage = pNetwork->getFrameById(msgId);
        m_xDbMessage = XDbMessage(pMessage);
        if (pMessage) {
            m_modifiers.clear();
            QMap<QString, ASAM::LDF::SignalOffset>::const_iterator end = pMessage->mySignals().constEnd();
            for (QMap<QString, ASAM::LDF::SignalOffset>::const_iterator ci = pMessage->mySignals().constBegin();
                 ci != end;
                 ci++) {
                Modifier modifier;
                ASAM::LDF::LdfSignal *pSignal = ci.value().signal;
                modifier.m_xDbSignal = XDbSignal(pSignal);
                uint64_t v;
                v = pMessage->decode((uint8_t *)data.data(), pSignal->name());
                modifier.m_rawValue = v;
                modifier.m_phyValue = pSignal->rawToPhysicalValue(v);
                m_modifiers.append(modifier);
                m_modifiersMap.insert(pSignal->name(), modifier);
            }
        }
    }
    sortSignalsByName();
}

void XFrameData::setEnable(bool f)
{
    m_enabled = f;
    if (f == false) {
        m_firstCycle = true;
        QList<Trigger>::iterator it;
        for (it = m_triggers.begin(); it != m_triggers.end(); it++) {
            it->msCounter = 0;
        }
    }
}

void XFrameData::setCycleTime(int i)
{
    if(i==m_triggers[0].milliseconds)
        return;
    if(m_triggers[0].milliseconds==0)//由0改为非0
        m_triggers[0].maxCount=0;

    //非0改为0
    if(i==0)
        m_triggers[0].maxCount=1;
    m_triggers[0].milliseconds = i;
}

XFrameData::XFrameData(const quint32 msgId, Network *pNetwork, const int bus) :
    XBusFrame(bus),
    m_enabled(false),
    m_frameType(0),
    m_xDbMessage(),
    m_triggers(),
    m_modifiers()
{
    //setBus(bus);
    Vector::DBC::Message *pMessage = NULL;

    if (pNetwork) {
        pMessage = pNetwork->findMsgByID(msgId);
    }
    m_xDbMessage = XDbMessage(pMessage);

    if (pMessage) {
        setId(pMessage->id);
        setDataLen(pMessage->size);
        if (DBCHelper::isMessageForamtFD(pMessage, pNetwork)) {
            setFlexibleDataRateFormat(true);
        } else {
            setFlexibleDataRateFormat(false);
        }
        m_modifiers.clear();
        QMap<QString, Signal>::const_iterator end = pMessage->m_signals.constEnd();
        for (QMap<QString, Signal>::const_iterator ci = pMessage->m_signals.constBegin();
                ci != end;
                ci++) {
            Modifier modifier;
            const Vector::DBC::Signal *pSignal = &ci.value();
            modifier.m_xDbSignal = XDbSignal(pSignal);
            modifier.m_step = ((1<<ci.value().bitSize)-1)/20;
            bool ok;
            modifier.m_rawValue = DBCHelper::getDefaultSignalValue(pSignal, pNetwork, &ok);
            modifier.m_phyValue = ci.value().rawToPhysicalValue(modifier.m_rawValue);
            m_modifiers.append(modifier);
            m_modifiersMap.insert(pSignal->name, modifier);
            QByteArray &ba = data();
            pSignal->encode((uint8_t *)ba.data(), modifier.m_rawValue);
        }


        int milliseconds =
            DBCHelper::getMessageCycleTime(pMessage, pNetwork, (quint8 *)data().data());
        Trigger trigger(milliseconds);
//		trigger.maxCount = 0;
        /// @date: 2023.05.31 change by mahg
        /// @brief:注释
//		if (trigger.milliseconds == 0)
//			trigger.maxCount = 1;
        m_triggers.append(trigger);

        int d = DBCHelper::getMessageDelayTime(pMessage, pNetwork);
        if(d > 0)
            m_delay = d;
    } else {
        setId(msgId);
        setDlc(8);

        Trigger trigger(0);
//		trigger.milliseconds = 0;
        m_triggers.append(trigger);
    }
    sortSignalsByName();
}

XFrameData::XFrameData(const quint32 msgId, ASAM::LDF::LdfNetwork *pNetwork, const int bus)
    : XBusFrame(bus),
      m_enabled(false),
      m_frameType(0),
      m_xDbMessage(),
      m_triggers(),
      m_modifiers()
{
    ASAM::LDF::LdfFrame *pMessage = nullptr;
    if (pNetwork) {
        pMessage = pNetwork->getFrameById(msgId);
    }

    m_xDbMessage = XDbMessage(pMessage);

    if (pMessage) {
        setId(pMessage->id());
        setDataLen(pMessage->size());
        m_modifiers.clear();
        QMap<QString, ASAM::LDF::SignalOffset>::const_iterator end = pMessage->mySignals().constEnd();
        for (QMap<QString, ASAM::LDF::SignalOffset>::const_iterator ci = pMessage->mySignals().constBegin();
                ci != end;
                ci++) {
            Modifier modifier;
            const ASAM::LDF::LdfSignal *pSignal = ci.value().signal;
            modifier.m_xDbSignal = XDbSignal(pSignal);
            modifier.m_step = ((1<<ci.value().signal->size())-1)/20;
            modifier.m_rawValue = (double)pSignal->defaultValue().at(0);  //may be an array(could cause crash)
            modifier.m_phyValue = ci.value().signal->rawToPhysicalValue(modifier.m_rawValue);
            m_modifiers.append(modifier);
            m_modifiersMap.insert(pSignal->name(), modifier);
            QByteArray &ba = data();
            pMessage->encode((uint8_t *)ba.data(), modifier.m_rawValue, pSignal->name());
        }
    } else {
        setId(msgId);
        setDlc(8);

        Trigger trigger(0);
//        trigger.milliseconds = 0;
        m_triggers.append(trigger);
    }
    sortSignalsByName();
}

void XFrameData::checkAndCorrectFrStaticPayloadLength(const ASAM::FIBEX::FBFrame *pMessage, int &payLoadLength)
{
    if (pMessage == nullptr) return;
//    ASAM::FIBEX::File *pFibexFile = DataBaseManager::Instance()->getFibexHandler(BUS_FLEXRAY1);
//    if (pFibexFile == nullptr || pFibexFile->fibex() == nullptr) {
//        return;
//    }
//    const ASAM::FIBEX::FBCluster *fbCluster = pFibexFile->fibex()->getFirstCluster();
//    if (fbCluster == nullptr || fbCluster->m_frCluster == nullptr) {
//        return;
//    }
//    int gPayloadLengthStatic = fbCluster->m_frCluster->m_payloadLengthStatic;
//    int gNumberOfStaticSlots = fbCluster->m_frCluster->m_numberOfStaticSlots;
//    if (pMessage->m_slotId <= gNumberOfStaticSlots) {
//        if (pMessage->m_fxFrame->m_byteLength != 2 * gPayloadLengthStatic) {
//            payLoadLength = 2 * gPayloadLengthStatic;
//        }
//    }
}

XFrameData::XFrameData(const FibexFrameKey &frameKey, ASAM::FIBEX::Fibex *pNetwork, const int bus)
    : XBusFrame(bus)
    , m_enabled(false)
    , m_frameType(0)
    , m_xDbMessage()
    , m_triggers()
    , m_modifiers()
{
    const ASAM::FIBEX::FBFrame *pMessage = nullptr;

    if (!IS_BUS_FLEXRAY(bus)) {
        return;
    }

    if (pNetwork) {
        const ASAM::FIBEX::FBChannel *channel = pNetwork->getChannelByName();
        pMessage = channel->m_frames.value(frameKey, nullptr);
    }
    m_xDbMessage = XDbMessage(pMessage);

    if (pMessage) {
        setId(static_cast<quint32>(pMessage->m_slotId));
        setFrOffset(static_cast<quint8>(pMessage->m_baseCycle));
        setFrRepetition(static_cast<quint8>(pMessage->m_cycleRepetition));

        int dataLen = pMessage->m_fxFrame->m_byteLength;

        checkAndCorrectFrStaticPayloadLength(pMessage, dataLen);

        setDataLen(static_cast<int>(dataLen));
        setFrTxMode(pMessage->m_isTimeTriggered
                    ? static_cast<int>(XBusFrame::FRTxMode::eCyclic)
                    : static_cast<int>(XBusFrame::FRTxMode::eEvent));

        m_modifiers.clear();
        for (auto pSignal : pMessage->m_signals) {
            Modifier modifier;
            modifier.m_xDbSignal = XDbSignal(pSignal);
            modifier.m_step = ((1<<pSignal->m_bitSize)-1)/20;
            double value = 0;
            pSignal->getDefaultValue(value);
            modifier.m_rawValue = value;
            modifier.m_phyValue = pSignal->rawToPhysicalValue(modifier.m_rawValue);
            m_modifiers.append(modifier);
            m_modifiersMap.insert(pSignal->name(), modifier);
            QByteArray &ba = data();
            char *da = ba.data();
            pSignal->encode((uint8_t *)(da), modifier.m_rawValue);

        }

//        Trigger trigger;
//        trigger.milliseconds = static_cast<int>(pMessage->m_cycleTime);
//        trigger.maxCount = 0;
       int milliseconds = static_cast<int>(pMessage->m_cycleTime);
       Trigger trigger(milliseconds);
        /// @date: 2023.05.31 change by mahg
        /// @brief:注释
//        if (trigger.milliseconds == 0)
//            trigger.maxCount = 1;
        m_triggers.append(trigger);
        m_delay = 0;

    } else {
        setId(frameKey.m_slotId);
        setFrOffset(frameKey.m_baseCycle);
        setFrRepetition(frameKey.m_cycleRepetition);
        setDataLen(32);

        Trigger trigger(0);
//        trigger.milliseconds = 0;
        m_triggers.append(trigger);
    }
    sortSignalsByName();
}

XFrameData::XFrameData(quint16 flags,
                       quint32 id,
                       quint8 baseCycle,
                       quint8 repetition,
                       quint8 channel,
                       quint8 txMode,
                       QByteArray data,
                       bool enable,
                       ASAM::FIBEX::Fibex *pNetwork,
                       const int bus)
    : XBusFrame(bus)
    , m_enabled(false)
    , m_frameType(0)
    , m_xDbMessage()
    , m_triggers()
    , m_modifiers()
{
    const ASAM::FIBEX::FBFrame *pMessage = nullptr;

    if (!IS_BUS_FLEXRAY(bus)) {
        return;
    }

    if (pNetwork) {
        const ASAM::FIBEX::FBChannel *channel = pNetwork->getChannelByName();
        pMessage = channel->m_frames.value(FibexFrameKey(id, baseCycle, repetition), nullptr);
    }
    m_xDbMessage = XDbMessage(pMessage);

    setId(id);
    setData(data);

    setEnable(enable);

    setFrFlags(flags);
    setFrOffset(baseCycle);
    setFrRepetition(repetition);
    setFrChannel(channel);
    setFrTxMode(txMode);

    if (pMessage) {
        int dataLen = pMessage->m_fxFrame->m_byteLength;

        checkAndCorrectFrStaticPayloadLength(pMessage, dataLen);

        setDataLen(dataLen);

        m_modifiers.clear();
        for (auto pSignal : pMessage->m_signals) {
            Modifier modifier;
            modifier.m_xDbSignal = XDbSignal(pSignal);
            modifier.m_step = ((1<<pSignal->m_bitSize)-1)/20;
            double value = 0;
            pSignal->getDefaultValue(value);
            modifier.m_rawValue = value;
            modifier.m_phyValue = pSignal->rawToPhysicalValue(modifier.m_rawValue);
            m_modifiers.append(modifier);
            m_modifiersMap.insert(pSignal->name(), modifier);
            QByteArray &ba = data;
            if (modifier.m_rawValue != 0.0) {
                pSignal->encode(reinterpret_cast<uint8_t *>(ba.data()),
                                static_cast<quint64>(modifier.m_rawValue));
            }
        }

//        Trigger trigger;
//        trigger.milliseconds = static_cast<int>(pMessage->m_cycleTime);
//        trigger.maxCount = 0;

        int milliseconds = static_cast<int>(pMessage->m_cycleTime);
        Trigger trigger(milliseconds);
//        trigger.maxCount = 0;
        /// @date: 2023.05.31 change by mahg
        /// @brief:注释
//        if (trigger.milliseconds == 0)
//            trigger.maxCount = 1;
        m_triggers.append(trigger);
        m_delay = 0;

    } else {
        Trigger trigger(0);
//        trigger.milliseconds = 0;
        m_triggers.append(trigger);
    }

    m_isValidFrame = true;
    sortSignalsByName();
}

void XFrameData::sortSignalsByName()
{
    std::sort(m_modifiers.begin(), m_modifiers.end());
}

void XFrameData::setPayload(const QByteArray &data)
{
    m_data = data;
    QList<Modifier> &modifiers = m_modifiers;
    if (IS_BUS_FLEXRAY(m_bus)) {
        for (int i = 0; i < modifiers.count(); i++) {
            const ASAM::FIBEX::FBSignal *pSignal = modifiers.at(i).m_xDbSignal.getFibexSignalPtr();
            if (pSignal) {
                double v;
                pSignal->processAsDouble(reinterpret_cast<const quint8 *>(m_data.data()), v);
                if (qFuzzyCompare(v, modifiers[i].m_phyValue) == true) {
                    modifiers[i].m_phyValue = v;
                    modifiers[i].m_rawValue = pSignal->physicalToRawValue(modifiers[i].m_phyValue);
                    if (m_modifiersMap.contains(modifiers[i].m_xDbSignal.name()))
                        m_modifiersMap[modifiers[i].m_xDbSignal.name()] = modifiers[i];
                }
            }
        }
    } else if (IS_BUS_CAN(m_bus)) {
        for (int i = 0; i < modifiers.count(); i++) {
            const Vector::DBC::Signal *pSignal = modifiers.at(i).m_xDbSignal.getDbcSignalPtr();
            if (pSignal) {
                double v;
                pSignal->processAsDouble((uint8_t *)m_data.data(), v);
                modifiers[i].m_phyValue = v;
                modifiers[i].m_rawValue = pSignal->physicalToRawValue(modifiers[i].m_phyValue);
                if (m_modifiersMap.contains(modifiers[i].m_xDbSignal.name()))
                    m_modifiersMap[modifiers[i].m_xDbSignal.name()] = modifiers[i];
            }
        }
    }
}

QString XFrameData::name() const
{
//    if (!m_xDbMessage.isDbAttached() || !DataBaseManager::Instance()->isLoadDatabase(Channel(m_chnName,Channel::CHANNEL_TYPE(m_bus+1)))) {
//        return Utils::Base::formatHexNum(id());
//    }

    QString name;
    switch (m_bus) {
        case BUS_CAN1:
        case BUS_CAN2:
            name = getDbcMessagePtr()->name;
            break;
        case BUS_LIN1:
        case BUS_LIN2:
            name = getLdfFramePtr()->name();
            break;
        case BUS_FLEXRAY1:
            name = getFibexFramePtr()->name();
            break;
        default:
            break;
    }

    return name;
}

QString XFrameData::getname(quint32 id) const
{
//    bool ok = false;
//    auto dbcmsg = AppSingleton<DataBaseManager>::instance().getDbcMessage(m_chnName,id,ok);
//    if(ok){
//        for(auto it = dbcmsg.m_signals.constBegin();it!=dbcmsg.m_signals.constEnd();++it)
//        {
//            Vector::DBC::Signal sig = it.value();
//            SigValueInfo info;

//            info.rawValue = sig.decode((unsigned char*)data.data());
//            info.phyValue = sig.rawToPhysicalValue(info.rawValue);
//            info.unit = sig.unit;
//            info.description = sig.comment;
//            info.maxRawValue = sig.maximumRawValue();
//            info.minRawValue = sig.minimumRawValue();
//            bool ret = sig.getTextValues((unsigned char*)data.data(), info.valueString, info.valueDescription);
//            if(ret) sigmap.insert(sig.name,info);
//        }
//    }
}

QString XFrameData::channel() const
{
    return getBusTypeDescriptionByIndex(m_bus);
    /*
    Q_ASSERT((m_bus >= 0) && (m_bus < g_itemCbChannel.count()));
    return g_itemCbChannel.at(m_bus);
    */
}

void XFrameData::setChannel(QString s)
{
    //int bus = g_itemCbChannel.indexOf(s);
    int bus = getBusTypeByDescription(s);
    Q_ASSERT(bus != -1);
    m_bus = bus;
}

QString XFrameData::chnName() const
{
    return m_chnName;
}

void XFrameData::setChnName(const QString &n)
{
    m_chnName = n;
}

QString XFrameData::frameType() const
{
    Q_ASSERT((m_frameType >= 0) && (m_frameType < g_itemCbFrameType.count()));
    return g_itemCbFrameType.at(m_frameType);

}

void XFrameData::setFrameType(QString s)
{
    int type = g_itemCbFrameType.indexOf(s);
    Q_ASSERT(type != -1);

    m_frameType = type;
}

QStringList XFrameData::getChannelStrings(int bus)
{
    if (IS_BUS_CAN(bus)) {
        return getCanBusTypeDescriptions();
    } else if (IS_BUS_LIN(bus)) {
        return getLinBusTypeDescriptions();
    }
    return getPhyBusTypeDescriptions();
}

QStringList XFrameData::getCanChannelStrings()
{
    return getCanBusTypeDescriptions();
}

QStringList XFrameData::getFrameTypeStrings()
{
    return g_itemCbFrameType;
}

Modifier::~Modifier()
{

}
