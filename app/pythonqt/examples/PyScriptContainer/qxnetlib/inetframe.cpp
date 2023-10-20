#include "inetframe.h"
#include "inetframe_p.h"
#include "icommdefine.h"
#include "inetclient.h"

#include <QLoggingCategory>

Q_LOGGING_CATEGORY(ican_frame, "ican.frame", QtInfoMsg);

//#define DBG_INFRM_COPYONWRITE

namespace ICB_NAMESPACE {

static const char g_frameEndStr[2] = {(char)0xFF, (char)0x00};
static const char g_frameEscapeChar = 0xFF;
static const quint8 g_linVersion = LIN_VER_2_0;

struct busType_t {
    quint8 value;
    int idx;
    QString description;
};

static const struct busType_t g_busTypes[] = {
    {PROTOCOL_ID_CAN1,  BUS_CAN1,   QStringLiteral("CAN 1")},
    {PROTOCOL_ID_CAN2,  BUS_CAN2,   QStringLiteral("CAN 2")},
    {PROTOCOL_ID_LIN,   BUS_LIN1,   QStringLiteral("LIN 1")}
};

int INetFramePrivate::getBusTypeIndex(quint8 value)
{
    for (quint8 i = 0; i < ARRAY_SIZE(g_busTypes); i++) {
        if (g_busTypes[i].value == value)
            return g_busTypes[i].idx;
    }

    return -1;
}

quint8 INetFramePrivate::getBusTypeValue(int index)
{
    for (quint8 i = 0; i < ARRAY_SIZE(g_busTypes); i++) {
        if (g_busTypes[i].idx == index)
            return g_busTypes[i].value;
    }

    return 0;
}

QString INetFramePrivate::getBusTypeDescriptionByValue(quint8 value)
{
    for (quint8 i = 0; i < ARRAY_SIZE(g_busTypes); i++) {
        if (g_busTypes[i].value == value)
            return g_busTypes[i].description;
    }

    return QString();
}

QString INetFramePrivate::getBusTypeDescriptionByIndex(int index)
{
    for (quint8 i = 0; i < ARRAY_SIZE(g_busTypes); i++) {
        if (g_busTypes[i].idx == index)
            return g_busTypes[i].description;
    }

    return QString();
}

QStringList INetFramePrivate::getBusTypeDescriptions()
{
    QStringList l;

    for (quint8 i = 0; i < ARRAY_SIZE(g_busTypes); i++) {
        l.append(g_busTypes[i].description);
    }

    return l;
}

INetFramePrivate::INetFramePrivate(INetDb *db, INetFrame *parent)
    : q_ptr(parent)
    , m_db(db)
{
    Q_Q(INetFrame);
#ifdef DBG_INFRM_COPYONWRITE
    qCDebug(ican_frame) << QObject::tr("INetFramePrivate[0x%1] construct").arg((quint32)this, 8, 16, QChar('0'));
#endif
}

INetFramePrivate::INetFramePrivate(INetDb *db, INetFrame *parent,
                                   quint32 id, const QByteArray &data, int bus)
    : q_ptr(parent)
    , m_db(db)
    , m_bus(bus)
{
    Q_Q(INetFrame);

    m_isValidFrame = false;

    m_protocolId = getBusTypeValue(bus);
    if (m_protocolId == 0)
        return;

    m_isCommand = false;
    m_isTimeStampInc = false;
    m_isTxFrame = true;

    switch (m_protocolId) {
        case PROTOCOL_ID_CAN1:
        case PROTOCOL_ID_CAN2:
            m_u.canInfo.type = FrameType::DataFrame;
            m_u.canInfo.id = id;
            m_data = data;
            break;
        case PROTOCOL_ID_LIN:
            // not support
        default:
            return;
    }

    m_isValidFrame = true;
}

INetFramePrivate::~INetFramePrivate()
{
#ifdef DBG_INFRM_COPYONWRITE
    qCDebug(ican_frame) << QObject::tr("INetFramePrivate[0x%1] disconstruct").arg((quint32)this, 8, 16, QChar('0'));
#endif
}

INetFramePrivate &INetFramePrivate::operator=(const INetFramePrivate &other)
{
#ifdef DBG_INFRM_COPYONWRITE
    qCDebug(ican_frame) << QObject::tr("INetFramePrivate[0x%1] copyed from 0x%2").\
                     arg((quint32)this, 8, 16, QChar('0')).\
                     arg((quint32)(&other), 8, 16, QChar('0'));
#endif
    m_db = other.m_db;
    m_protocolId = other.m_protocolId;
    m_isCommand = other.m_isCommand;
    m_isTxFrame = other.m_isTxFrame;
    m_isTimeStampInc = other.m_isTimeStampInc;
    m_isValidFrame = other.m_isValidFrame;
    m_bus = other.m_bus;
    if ((m_protocolId == PROTOCOL_ID_CAN1)||
            (m_protocolId == PROTOCOL_ID_CAN2)) {
        memcpy(&m_u.canInfo, &other.m_u.canInfo, sizeof(m_u.canInfo));
    } else if (m_protocolId == PROTOCOL_ID_LIN) {
        memcpy(&m_u.linInfo, &other.m_u.linInfo, sizeof(m_u.linInfo));
    } else {
        m_u.cmdId = other.m_u.cmdId;
    }

    m_data = other.m_data;
    m_completeCode = other.m_completeCode;
    m_timestamp = other.m_timestamp;

    return *this;
}

INetFramePrivate::INetFramePrivate(INetDb *db, INetFrame *parent, const QByteArray &pdu, int parseFlag)
    : q_ptr(parent)
    , m_db(db)
{
    Q_Q(INetFrame);
#ifdef DBG_INFRM_COPYONWRITE
    qCDebug(ican_frame) << QObject::tr("INetFramePrivate[0x%1] construct").arg((quint32)this, 8, 16, QChar('0'));
#endif
    int i = 0;
    m_isValidFrame = false;

    if (pdu.isEmpty())
        return;

    quint8 header = pdu.at(i++);
    m_isCommand = IS_BIT_SET(header, 2);
    m_isTxFrame = IS_BIT_SET(header, 1);
    m_isTimeStampInc = IS_BIT_SET(header, 0);
    m_protocolId = header & PROTOCOL_ID_MASK;
    switch (m_protocolId) {
    case PROTOCOL_ID_CAN1:
        m_bus = BUS_CAN1;
        break;
    case PROTOCOL_ID_CAN2:
        m_bus = BUS_CAN2;
        break;
    case PROTOCOL_ID_LIN:
        m_bus = BUS_LIN1;
        break;
    case PROTOCOL_ID_CONFIGURATION:
    case PROTOCOL_ID_UPGRADE:
        break;
    default:
        return;
    }

    if (m_protocolId == PROTOCOL_ID_UPGRADE) {
        m_isValidFrame = true;
        return;
    }

    // parse command frames
    if (m_isCommand || (m_protocolId == PROTOCOL_ID_CONFIGURATION)) {
        if (pdu.size() < 2) {
            return;
        }
        m_u.cmdId = pdu.at(i++);
        m_data = pdu.mid(i);

        m_isValidFrame = true;
        return;
    }

    if (parseFlag == INetFrame::ParseOnlyCommand)
        return;

    // parse pdu frames
    switch (m_protocolId) {
    case PROTOCOL_ID_CAN1:
    case PROTOCOL_ID_CAN2:
        if (parseCanFrame(pdu, i) == -1)
            return;

        break;
    case PROTOCOL_ID_LIN:
        if (parseLinFrame(pdu, i) == -1)
            return;

        break;
    default:
        return;
    }

    m_isValidFrame = true;
}

int INetFramePrivate::parseCanFrame(const QByteArray &pdu, int offset, bool isCompleteCodeInc)
{
    int i = offset;

    if (pdu.count() <= i)
        return -1;

    quint8 c = pdu.at(i++);

    m_u.canInfo.isExtendedFrame = (c & 0x80) >> 7;
    if (m_u.canInfo.isExtendedFrame && (pdu.size() < 5)) {
#ifndef F_NO_DEBUG
        qCWarning(ican_frame) << "extended frame with size invalid";
#endif
        return -1;
    }

    if ((c & 0x20) >> 5)
        m_u.canInfo.type = FrameType::RemoteRequestFrame;
    else
        m_u.canInfo.type = FrameType::DataFrame;

    if (m_u.canInfo.type != FrameType::DataFrame) {
#ifndef F_NO_DEBUG
        qCWarning(ican_frame) << "frame is not pdu frame";
#endif
        return -1;
    }

    if (!m_u.canInfo.isExtendedFrame) {
        m_u.canInfo.id = (c & 0x07) << 8;
        m_u.canInfo.id |= (pdu.at(i++) & 0xFF) ;
    } else {
        m_u.canInfo.id = (c & 0x1F) << 24;
        m_u.canInfo.id |= (pdu.at(i++) & 0xFF) << 16;
        m_u.canInfo.id |= (pdu.at(i++) & 0xFF) << 8;
        m_u.canInfo.id |= (pdu.at(i++) & 0xFF);
    }

    //qDebug() << "id = 0x" << QString::number(id, 16);
    int payloadLen = pdu.size() - i;
    if (isCompleteCodeInc) {
        payloadLen -= COMPLETE_CODE_LEN;
    }
    if (m_isTimeStampInc) payloadLen -= TIME_STAMP_LEN;
    if (payloadLen < 0) return -1;

    m_data = pdu.mid(i, payloadLen);
    i += payloadLen;

    if (isCompleteCodeInc) {
        m_completeCode = pdu.at(i++) & 0xFF;
    }

    if (m_isTimeStampInc) {
        m_timestamp = (pdu.at(i++) & 0xFF) << 8;
        m_timestamp |= (pdu.at(i) & 0xFF);
    }

    return 0;
}

int INetFramePrivate::parseLinFrame(const QByteArray &pdu, int offset, bool isCompleteCodeInc, bool isChecksumInc)
{
    int i = offset;

    if (pdu.count() <= i)
        return -1;

    quint8 c = pdu.at(i++);

    m_u.linInfo.id = c & 0x3F;
    m_u.linInfo.parity = (c & 0xC0) >> 6;

    int payloadLen = pdu.size() - i;
    if (isChecksumInc) {
        payloadLen -= LIN_CHECKSUM_LEN;
    }
    if (isCompleteCodeInc) {
        payloadLen -= COMPLETE_CODE_LEN;
    }
    if (m_isTimeStampInc) payloadLen -= TIME_STAMP_LEN;
    if (payloadLen < 0) return -1;

    m_data = pdu.mid(i, payloadLen);
    i += payloadLen;

    if (isChecksumInc) {
        m_u.linInfo.cksum = pdu.at(i++) & 0xFF;
    }
    if (isCompleteCodeInc) {
        m_completeCode = pdu.at(i++) & 0xFF;
    }

    if (m_isTimeStampInc) {
        m_timestamp = (pdu.at(i++) & 0xFF) << 8;
        m_timestamp |= (pdu.at(i) & 0xFF);
    }

    return 0;
}

static quint8 linCalculateIdParity(quint8 id)
{
    quint8 p0 = 0, p1 = 0;
    quint8 IdCalculated = id;

    p0 = (IS_BIT_SET(id, 0) + IS_BIT_SET(id, 1) + IS_BIT_SET(id, 2) + IS_BIT_SET(id, 4))& 0x1;
    p1 = (IS_BIT_SET(id, 1) + IS_BIT_SET(id, 3) + IS_BIT_SET(id, 4) + IS_BIT_SET(id, 5) + 1)& 0x1;

    if(p0){
        SET_BIT(IdCalculated, 6);
    }
    else{
        CLEAR_BIT(IdCalculated, 6);
    }

    if(p1){
        SET_BIT(IdCalculated, 7);
    }
    else{
        CLEAR_BIT(IdCalculated, 7);
    }
    return IdCalculated;
}

static quint8 linCalculateChecksumInternal(const quint8 *pdata, quint8 len)
{
    quint16 sum = 0, i = 0;
    quint8 checksum = 0;
    quint16 tmp1 = 0 , tmp2 = 0;

    for(i = 0; i < len; i++){
        sum += pdata[i];
        tmp1 = sum >> 8;
        tmp2 = sum & 0xFF;
        sum = tmp1 + tmp2;

    }

    checksum = 0xFF - sum;
    return checksum;
}

quint8 INetFramePrivate::linCalculateChecksum(const QByteArray &data, quint8 id, bool isParityInc)
{
    quint8 checksum = 0;
    quint8 pid = id;

    if (!isParityInc) {
        pid = linCalculateIdParity(id);
    }

    if (g_linVersion == LIN_VER_2_0) {
        QByteArray ba = data;
        ba.append(pid);
        checksum = linCalculateChecksumInternal((const quint8 *)ba.constData(), ba.count());
    } else {
        checksum = linCalculateChecksumInternal((const quint8 *)data.constData(), data.count());
    }

    return checksum;
}

void INetFramePrivate::setLINId(quint8 id)
{
    quint8 c = linCalculateIdParity(id);
    m_u.linInfo.id = c & 0x3F;
    m_u.linInfo.parity = (c & 0xC0) >> 6;
}

QByteArray INetFramePrivate::buildHeader(quint32 id, int bus, bool tm, bool rx, FrameType type)
{
    QByteArray ba;
    char protocol, c;

    protocol = ((bus == 0)?PROTOCOL_ID_CAN1:PROTOCOL_ID_CAN2);
    c = (protocol) + (rx?0:(1<<1)) + (tm?1:0);
    ba.append(c);
    c = 0;
    if (IS_EXTENDED(id)) SET_BIT(c, 7);
    if (type != FrameType::DataFrame) SET_BIT(c, 5);
    if (!IS_EXTENDED(id)) {
        c |= (id >> 8)&0x07;
        ba.append(c);
        ba.append(id & 0xFF);
    }
    else {
        c |= (id >> 24)&0x1F;
        ba.append(c);
        ba.append((id >> 16) & 0xFF);
        ba.append((id >> 8) & 0xFF);
        ba.append((id) & 0xFF);
    }

    return ba;
}

QByteArray INetFramePrivate::packFrame(const QByteArray &data)
{
    QByteArray buffer;

    // escape 0xFF
    for (int i = 0; i < data.count(); i++) {
        buffer.append(data.at(i));
        if (data.at(i) == g_frameEscapeChar) {
            buffer.append(g_frameEscapeChar);
        }
    }

    // append the end
    buffer.append(QByteArray::fromRawData(g_frameEndStr, sizeof(g_frameEndStr)));

    return buffer;
}

int INetFramePrivate::getCANMsgCycleTime() const
{
    Q_Q(const INetFrame);
    IMessage *pMsg = NULL;
    if ((NULL == m_db) ||
            (NULL == (pMsg = m_db->network()->getMessageById(q->id())))) {
        return -1;
    }

    return m_db->getMessageCycleTime(pMsg, (const quint8*)m_data.constData());
}

QDebug operator<<(QDebug dbg, const INetFrame &frame)
{
    dbg.noquote();
    dbg << QString::number(frame.id(), 16)
        << frame.dlc()
        << frame.data().toHex(' ');

    return dbg;
}

INetFrame::INetFrame(INetDb *db)
    : d_ptr(new INetFramePrivate(db, this))
    , m_refCount(new int(1))
{
    Q_D(INetFrame);
#ifdef DBG_INFRM_COPYONWRITE
    qCDebug(ican_frame) << QObject::tr("INetFrame[0x%1] construct").arg((quint32)this, 8, 16, QChar('0'));
#endif
}

INetFrame::INetFrame(const QByteArray &pdu, int parseFlag, INetDb *db)
    : d_ptr(new INetFramePrivate(db, this, pdu, parseFlag))
    , m_refCount(new int(1))
{
#ifdef DBG_INFRM_COPYONWRITE
    qCDebug(ican_frame) << QObject::tr("INetFrame[0x%1] construct").arg((quint32)this, 8, 16, QChar('0'));
#endif
}

INetFrame::INetFrame(quint32 id, const QByteArray &data, int bus, INetDb *db)
    : d_ptr(new INetFramePrivate(db, this, id, data, bus))
    , m_refCount(new int(1))
{
#ifdef DBG_INFRM_COPYONWRITE
    qCDebug(ican_frame) << QObject::tr("INetFrame[0x%1] construct").arg((quint32)this, 8, 16, QChar('0'));
#endif
}

INetFrame::INetFrame(const INetFrame &other)
{
#ifdef DBG_INFRM_COPYONWRITE
    qCDebug(ican_frame) << QObject::tr("INetFrame[0x%1] copyed from 0x%2").\
                     arg((quint32)this, 8, 16, QChar('0')).\
                     arg((quint32)(&other), 8, 16, QChar('0'));
#endif
    m_refCount = other.m_refCount;
    d_ptr = other.d_ptr;
    (*m_refCount)++;
}

INetFrame::INetFrame(INetFramePrivate &d)
    : d_ptr(&d)
    , m_refCount(new int(1))
{

}

#if 0
INetFrame &INetFrame::operator=(const INetFrame &other)
{
    if (d_ptr != other.d_ptr) {
        if (--(*m_refCount) == 0) {
            delete d_ptr;
            delete m_refCount;
        }

        d_ptr = other.d_ptr;
        m_refCount = other.m_refCount;
        (*m_refCount)++;
    }

    return *this;
}
#else

// We should not use reference for operator=, since copy on wirte only needed
// for signal/slot
//
INetFrame &INetFrame::operator=(const INetFrame &other)
{
    if (d_ptr != other.d_ptr) {
        if (--(*m_refCount) == 0) {
            delete d_ptr;
            delete m_refCount;
        }
        d_ptr = new INetFramePrivate(NULL, this);
        m_refCount = new int(1);
        *d_ptr = *(other.d_ptr);
    }

    return *this;
}
#endif

INetFrame::~INetFrame()
{
#ifdef DBG_INFRM_COPYONWRITE
    qCDebug(ican_frame) << QObject::tr("INetFrame[0x%1] disconstruct").arg((quint32)this, 8, 16, QChar('0'));
#endif
    if (--(*m_refCount) == 0) {
        delete d_ptr;
        delete m_refCount;

    }
}

quint8 INetFrame::protocolId() const
{
    Q_D(const INetFrame);
    return d->m_protocolId;
}

quint8 INetFrame::cmdId() const
{
    Q_D(const INetFrame);
    return d->m_u.cmdId;
}

bool INetFrame::hasTimeStamp() const
{
    Q_D(const INetFrame);
    return d->m_isTimeStampInc;
}

int INetFrame::bus() const
{
    Q_D(const INetFrame);
    return d->m_bus;
}

void INetFrame::setBus(int i)
{
    Q_D(INetFrame);
    d->m_bus = i;
    d->m_protocolId = d->getBusTypeValue(i);
}

int INetFrame::dlc() const
{
    Q_D(const INetFrame);
    return d->m_data.size();
}

void INetFrame::setDlc(int dlc)
{
    Q_D(INetFrame);
    if (dlc > d->m_data.size()) {
        QByteArray ba((dlc - d->m_data.size()), 0);
        d->m_data.append(ba);
    } else {
        d->m_data.truncate(dlc);
    }
}

quint32 INetFrame::id() const
{
    Q_D(const INetFrame);
    if (isCANFrame())
        return d->m_u.canInfo.id;
    else
        return d->m_u.linInfo.id;
}

void INetFrame::setId(quint32 v)
{
    Q_D(INetFrame);
    if (isCANFrame())
        d->m_u.canInfo.id = v;
    else
        d->setLINId((quint8)v);
}

QByteArray INetFrame::sdu() const
{
    Q_D(const INetFrame);
    return d->m_data;
}

QByteArray INetFrame::data() const
{
    Q_D(const INetFrame);
    return d->m_data;
}

void INetFrame::setData(const QByteArray &adu)
{
    Q_D(INetFrame);
    d->m_data = adu;
}

void INetFrame::setDataItem(int i, char ch)
{
    Q_D(INetFrame);
    if (i < d->m_data.size()) {
        d->m_data[i] = ch;
    }
}

quint64 INetFrame::timestamp() const
{
    Q_D(const INetFrame);
    return d->m_timestamp;
}

bool INetFrame::isValid() const
{
    Q_D(const INetFrame);
    return d->m_isValidFrame;
}

bool INetFrame::isReceived() const
{
    Q_D(const INetFrame);
    return !d->m_isTxFrame;
}

bool INetFrame::isCANFrame() const
{
    Q_D(const INetFrame);
    return ((d->m_protocolId == PROTOCOL_ID_CAN1)||
            (d->m_protocolId == PROTOCOL_ID_CAN2));
}

bool INetFrame::isLINFrame() const
{
    Q_D(const INetFrame);
    return (d->m_protocolId == PROTOCOL_ID_LIN);
}

bool INetFrame::isConfigCommand() const
{
    Q_D(const INetFrame);
    return (d->m_protocolId == PROTOCOL_ID_CONFIGURATION);
}

bool INetFrame::isProtocolCommand() const
{
    Q_D(const INetFrame);
    return d->m_isCommand;
}

bool INetFrame::isCommand() const
{
    Q_D(const INetFrame);
    return (isConfigCommand()||
            isProtocolCommand()
            );
}

bool INetFrame::isUpgrade() const
{
    Q_D(const INetFrame);
    return ((d->m_isCommand) &&
            (d->m_protocolId == PROTOCOL_ID_UPGRADE));
}

bool INetFrame::isISOTPMessage() const
{
    Q_D(const INetFrame);
    return ((!d->m_isCommand) &&
            ((d->m_protocolId == PROTOCOL_ID_ISO15765_CAN1)||
             (d->m_protocolId == PROTOCOL_ID_ISO15765_CAN2)));
}

void INetFrame::attachDatabase(INetDb *db)
{
    Q_D(INetFrame);
    d->m_db = db;
}

void INetFrame::attachDatabase(INetClient *nc, int bus)
{
    Q_D(INetFrame);
    d->m_db =nc->getDatabase(bus);
}

void INetFrame::setCANMsgDefaultData()
{
    Q_D(INetFrame);
    QByteArray ba(dlc(), 0);
    IMessage *pMsg = NULL;

    if ((NULL == d->m_db) ||
            (NULL == (pMsg = d->m_db->network()->getMessageById(id())))) {
        d->m_data = ba;
        return;
    }

    d->m_data = d->m_db->getMessageDefaultData(pMsg);
    return;
}

int INetFrame::getCANMsgCycleTime() const
{
    Q_D(const INetFrame);
    return d->getCANMsgCycleTime();
}

int INetFrame::setSignalPhyValue(const QString &name, double value)
{
    Q_D(INetFrame);
    if (NULL == d->m_db) {
#ifndef F_NO_DEBUG
        qCWarning(ican_frame) << QObject::tr("database is invalid");
#endif
        return -1;
    }

    IMessage *pMsg = NULL;
    if (NULL == (pMsg = d->m_db->network()->getMessageById(id()))) {
#ifndef F_NO_DEBUG
        qCWarning(ican_frame) << QObject::tr("get message(%1) failed").arg(id());
#endif
        return -1;
    }

    ISignal *pSignal = NULL;
    if (NULL == (pSignal = pMsg->getSignalByName(name))) {
#ifndef F_NO_DEBUG
        qCWarning(ican_frame) << QObject::tr("get signal(%1) failed").arg(name);
#endif
        return -1;
    }

    quint8 *msgData = (quint8 *)(d->m_data.data());
    pSignal->encodePhy(msgData, value);

    return 0;
}

int INetFrame::setSignalRawValue(const QString &name, quint64 value)
{
    Q_D(INetFrame);
    if (NULL == d->m_db)
        return -1;

    IMessage *pMsg = NULL;
    if (NULL == (pMsg = d->m_db->network()->getMessageById(id())))
        return -1;

    ISignal *pSignal = NULL;
    if (NULL == (pSignal = pMsg->getSignalByName(name)))
        return -1;

    quint8 *msgData = (quint8 *)(d->m_data.data());
    pSignal->encode(msgData, value);

    return 0;
}

} // ICB_NAMESPACE
