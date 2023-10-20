#include "xbusframe.h"

//#include "appglobals.h"
#include "globalconstants.h"

#include <QDebug>
/// @date: 2023.08.30 change by name
/// @brief:
static const char g_frameEndStr[2] = {(char)0xFF, (char)0x00};
static const char g_frameEscapeChar = 0xFF;
const quint8 XBusFrame::linVersion = LIN_VER_2_0;
static const QStringList g_itemCanBusFormat = QStringList() << Constants::STR_CANFORMAT_STD << Constants::STR_CANFORMAT_FD;
static const QStringList g_itemLinBusFormat = QStringList() << Constants::STR_LINFORMAT_STD;
static const QStringList g_itemFrBusFormat = QStringList() << Constants::STR_FRFORMAT_STATIC << Constants::STR_FRFORMAT_DYNAMIC;

struct busType_t {
	quint8 value;
    quint8 mask;
	int idx;
	QString description;
};

static const struct busType_t g_busTypes[] = {
//    {PROTOCOL_ID_CAN1,          PROTOCOL_ID_MASK&(~PROTOCOL_ID_BIT_FD), BUS_CAN1,       QString(XCD_CONSTANTS::infNames[BUS_CAN1])},
//    {PROTOCOL_ID_CAN2,          PROTOCOL_ID_MASK&(~PROTOCOL_ID_BIT_FD), BUS_CAN2,       QString(XCD_CONSTANTS::infNames[BUS_CAN2])},
//    {PROTOCOL_ID_LIN1,          PROTOCOL_ID_MASK,                       BUS_LIN1,       QString(XCD_CONSTANTS::infNames[BUS_LIN1])},
//    {PROTOCOL_ID_LIN2,          PROTOCOL_ID_MASK,                       BUS_LIN2,       QString(XCD_CONSTANTS::infNames[BUS_LIN2])},
//    {PROTOCOL_ID_FLEXRAY,       PROTOCOL_ID_MASK,                       BUS_FLEXRAY1,   QString(XCD_CONSTANTS::infNames[BUS_FLEXRAY1])},
//    {PROTOCOL_ID_ALL,           PROTOCOL_ID_MASK,                       BUS_ALL,        QString(XCD_CONSTANTS::infNames[BUS_ALL])},
//    {PROTOCOL_ID_CAN1_FD,       PROTOCOL_ID_MASK,                       BUS_CANFD1,     QString(XCD_CONSTANTS::infNames[BUS_CANFD1])},
//    {PROTOCOL_ID_CAN2_FD,       PROTOCOL_ID_MASK,                       BUS_CANFD2,     QString(XCD_CONSTANTS::infNames[BUS_CANFD2])},
//    {PROTOCOL_ID_ISO15765_CAN1, PROTOCOL_ID_MASK,                       BUS_ISOTP1,     QString(XCD_CONSTANTS::infNames[BUS_ISOTP1])},
//    {PROTOCOL_ID_ISO15765_CAN2, PROTOCOL_ID_MASK,                       BUS_ISOTP2,     QString(XCD_CONSTANTS::infNames[BUS_ISOTP2])}
};

quint8 XBusFrame::getProtocolIdByBusIndex(quint8 bus)
{
    for (quint8 i = 0; i < ARRAY_SIZE(g_busTypes); i++) {
        if (static_cast<quint8>(g_busTypes[i].idx) == bus)
            return g_busTypes[i].value;
    }

    return BUS_CAN1;
}

// can not distinguish (CAN1 and CANFD1) or (CAN2 and CANFD2)
int XBusFrame::getBusTypeByProtocolId(quint8 value)  
{
	for (quint8 i = 0; i < ARRAY_SIZE(g_busTypes); i++) {
        if (g_busTypes[i].value == (value & g_busTypes[i].mask))
			return g_busTypes[i].idx;
	}

	return -1;
}

quint8 XBusFrame::getBusTypeValue(int index)
{
	for (quint8 i = 0; i < ARRAY_SIZE(g_busTypes); i++) {
        if (g_busTypes[i].idx == index)
            return g_busTypes[i].value;
	}

	return 0;
}

QString XBusFrame::getBusTypeDescriptionByValue(quint8 value)
{
	for (quint8 i = 0; i < ARRAY_SIZE(g_busTypes); i++) {
        if (g_busTypes[i].value == (value & g_busTypes[i].mask))
			return g_busTypes[i].description;
	}

	return QString();
}

QString XBusFrame::getBusTypeDescriptionByIndex(int index)
{
	for (quint8 i = 0; i < ARRAY_SIZE(g_busTypes); i++) {
		if (g_busTypes[i].idx == index)
			return g_busTypes[i].description;
	}

	return QString();
}

int XBusFrame::getBusTypeByDescription(QString description)
{
	for (quint8 i = 0; i < ARRAY_SIZE(g_busTypes); i++) {
        if (g_busTypes[i].description == description)
			return g_busTypes[i].idx;
	}

	return -1;
}


QStringList XBusFrame::getBusTypeDescriptions()
{
	QStringList l;

	for (quint8 i = 0; i < ARRAY_SIZE(g_busTypes); i++) {
		l.append(g_busTypes[i].description);
	}

	return l;
}

QStringList XBusFrame::getPhyBusTypeDescriptions()
{
    QStringList phyBusList;

    for (quint8 i = 0; i < BUS_PHY_END_INDEX; i++) {
        phyBusList.append(g_busTypes[i].description);
    }

    return phyBusList;
}

QStringList XBusFrame::getCanBusTypeDescriptions()
{
    QStringList phyBusList;

    for (quint8 i = BUS_CAN_START; i <= BUS_CAN_END; i++) {
        phyBusList.append(g_busTypes[i].description);
    }

    return phyBusList;
}

QStringList XBusFrame::getLinBusTypeDescriptions()
{
    QStringList phyBusList;

    for (quint8 i = BUS_LIN_START; i <= BUS_LIN_END; i++) {
        phyBusList.append(g_busTypes[i].description);
    }

    return phyBusList;
}

QString XBusFrame::format() const
{
    QString fmt;

    if (IS_BUS_CAN(m_bus)) {
        if (hasFlexibleDataRateFormat()) {
            fmt = g_itemCanBusFormat.at(1);
        } else {
            fmt = g_itemCanBusFormat.at(0);
        }
    } else if (IS_BUS_LIN(m_bus)) {
        fmt = g_itemLinBusFormat.at(0);
    } else if (IS_BUS_FLEXRAY(m_bus)){
        if (m_u.frInfo.flags & (quint16)FRFrameFlag::eNullFrame) {
            fmt = QStringLiteral("Raw Frame");
        } else {
            fmt = QStringLiteral("Null Frame");
        }
    }

    return fmt;
}

void XBusFrame::setFormat(QString s)
{
    if (isCanFrame()) {
        int idx = g_itemCanBusFormat.indexOf(s);
        Q_ASSERT(idx != -1);
        setFlexibleDataRateFormat(idx?true:false);
    }
}

void XBusFrame::setTimestamp(const quint64 &timestamp)
{
    m_timestamp = timestamp;
}

void XBusFrame::setIsTxFrame(bool isTxFrame)
{
    m_isTxFrame = isTxFrame;
}

QString XBusFrame::frChannelStr() const
{
    QString s;
    if (isFlexRayFrame()) {
        if (m_u.frInfo.channel & (quint8)FRChannel::eChannelA) {
            s += "A";
        }
        if (m_u.frInfo.channel & (quint8)FRChannel::eChannelB) {
            s += "B";
        }
    }
    return s;
}

void XBusFrame::setFrChannelStr(QString s)
{
    m_u.frInfo.channel = 0;

    if (s.contains("A")) {
        m_u.frInfo.channel |= static_cast<quint8>(FRChannel::eChannelA);
    }
    if (s.contains("B")) {
        m_u.frInfo.channel |= static_cast<quint8>(FRChannel::eChannelB);
    }
}

static const QStringList s_frSyncStrList = {
    "None",
    "Sync",
    "Startup"
};

QString XBusFrame::frSyncStr() const
{
    if (m_u.frInfo.flags & (quint16)FRFrameFlag::eStartup) {
        return s_frSyncStrList[FR_SYNC_STARTUP];
    } else if (m_u.frInfo.flags & (quint16)FRFrameFlag::eSync) {
        return s_frSyncStrList[FR_SYNC_SYNC];
    }

    return s_frSyncStrList[FR_SYNC_NONE];
}

void XBusFrame::setFrSyncStr(QString s)
{
    quint16 maskSync = ~static_cast<quint16>(FRFrameFlag::eSync);
    quint16 maskStartup = ~static_cast<quint16>(FRFrameFlag::eStartup);
    quint16 flags = m_u.frInfo.flags & maskSync & maskStartup;

    if (s == "Startup") {
        flags |= static_cast<quint16>(FRFrameFlag::eSync);
        flags |= static_cast<quint16>(FRFrameFlag::eStartup);
    } else if (s == "Sync") {
        flags |= static_cast<quint16>(FRFrameFlag::eSync);
    }

    m_u.frInfo.flags = flags;
}

static const QStringList s_frTxModdeStrList = {
    "Event Triggered",
    "Time Triggered"
};

QString XBusFrame::frTxModeStr() const
{
    return s_frTxModdeStrList.at(m_u.frInfo.txMode);
}

void XBusFrame::setFrTxModeStr(QString s)
{
    if (s == s_frTxModdeStrList.at(0)) {
        m_u.frInfo.txMode = static_cast<quint8>(FRTxMode::eEvent);
    } else {
        m_u.frInfo.txMode = static_cast<quint8>(FRTxMode::eCyclic);
    }
}

static const quint8 s_frRepetitionValidValues[] = {
    1, 2, 4, 8, 16, 32, 64
};
QList<int> XBusFrame::frRepetitionValidValues()
{
    QList<int> values;
    for (int i = 0; i < ARRAY_SIZE(s_frRepetitionValidValues); i++) {
        values.append(s_frRepetitionValidValues[i]);
    }
    return values;
}

static const QStringList s_frChannelStrList = {
    "A",
    "B",
    "AB"
};

QStringList XBusFrame::frChannelValidValues()
{
    return s_frChannelStrList;
}

QStringList XBusFrame::frTxModeValidValues()
{
    return s_frTxModdeStrList;
}

bool XBusFrame::getNeedDelete() const
{
    return needDelete;
}

void XBusFrame::setNeedDelete(bool value)
{
    needDelete = value;
}

QStringList XBusFrame::frSyncValidValues()
{
    return s_frSyncStrList;
}

QStringList XBusFrame::getFormatStrings(int bus)
{
    return IS_BUS_CAN(bus)?g_itemCanBusFormat:g_itemLinBusFormat;
}

bool XBusFrame::isCommandFrame(const QByteArray &data)
{
	if (data.isEmpty())
		return false;

	quint8 header = data.at(0);
	quint8 protocol = header & PROTOCOL_ID_MASK;
	quint8 isCommand = IS_BIT_SET(header, 2);

	return ((protocol == PROTOCOL_ID_CONFIGURATION)||(isCommand)); 
}

bool XBusFrame::isUpgradeFrame(const QByteArray &data)
{
	if (data.isEmpty())
		return false;

	quint8 header = data.at(0);
	quint8 protocol = header & PROTOCOL_ID_MASK;
	//quint8 isCommand = IS_BIT_SET(header, 2);

	return ((protocol == PROTOCOL_ID_UPGRADE));//||(isCommand)); 
}

void XBusFrame::initFrameAttributes()
{
    if (isCanFrame()) {
        m_u.canInfo.type = FrameType::DataFrame;
        setFlexibleDataRateFormat(false);
    } else if (isLinFrame()) {

    } else if (isFlexRayFrame()) {
        m_u.frInfo.flags = (0|static_cast<quint16>(FRFrameFlag::eNullFrame));
        m_u.frInfo.slotId = 0;
        m_u.frInfo.offset = 0;
        m_u.frInfo.repetition = 0;
        m_u.frInfo.channel = static_cast<quint8>(FRChannel::eChannelA);
        m_u.frInfo.txMode = static_cast<quint8>(FRTxMode::eEvent);
    }
}

XBusFrame::XBusFrame(int bus)
{
    m_bus = bus;
    m_isCommand = false;
    m_isTimeStampInc = false;
    m_isTxFrame = true;
    m_protocolId = XBusFrame::getProtocolIdByBusIndex(bus);
    initFrameAttributes();
    m_isValidFrame = false;
}

XBusFrame::XBusFrame(int bus, bool rx, quint32 id, const QByteArray &pdu)
{
    m_isValidFrame = false;

    m_bus = bus;
	m_protocolId = getBusTypeValue(bus);
	if (m_protocolId == 0)
		return;

    m_isCommand = false;
	m_isTimeStampInc = false;
	m_isTxFrame = !rx;

    initFrameAttributes();

    switch (m_protocolId) {
		case PROTOCOL_ID_CAN1:
		case PROTOCOL_ID_CAN2:
        case PROTOCOL_ID_CAN1_FD:
        case PROTOCOL_ID_CAN2_FD:
            m_u.canInfo.id = id;
            m_data = pdu;
            break;
        case PROTOCOL_ID_FLEXRAY:
            m_u.frInfo.slotId = id;
            m_data = pdu;
            break;
        case PROTOCOL_ID_LIN1:
        case PROTOCOL_ID_LIN2:
            m_u.linInfo.id = id;
            m_data = pdu;
            break;
		default:
			return;
	}

    m_isValidFrame = true;
}

// data include id and payload
// cc: complete code include or not
// ck: LIN checksum include or not
XBusFrame::XBusFrame(int bus, bool tm, bool rx, bool cc, bool ck, const QByteArray &data)
{
	m_isValidFrame = false;

	m_protocolId = getBusTypeValue(bus);
	if (m_protocolId == 0)
		return;

	m_isTimeStampInc = tm;
	m_isTxFrame = !rx;

    initFrameAttributes();

	// parse data frames
	switch (m_protocolId) {
		case PROTOCOL_ID_CAN1:
		case PROTOCOL_ID_CAN2:
			if (parseCanFrame(data, 0, cc) == -1)
				return;
            setFlexibleDataRateFormat(false);
			break;
        case PROTOCOL_ID_LIN1:
        case PROTOCOL_ID_LIN2:
			if (parseLinFrame(data, 0, cc, ck) == -1)
				return;

			break;          
		default:
			return;
	}

    m_isValidFrame = true;
}

XBusFrame::~XBusFrame()
{
    //qDebug() << "XBusFrame destruction";
}

XBusFrame::XBusFrame(const QByteArray &data, int parseFlag)
{
	int i = 0;
	m_isValidFrame = false;
    setFlexibleDataRateFormat(false);

    //qDebug() << "XBusFrame construction";

    if (data.isEmpty())
		return;

	quint8 header = data.at(i++);
	m_protocolId = header & PROTOCOL_ID_MASK;        
	switch (m_protocolId) {
        case PROTOCOL_ID_CAN1_FD:
		case PROTOCOL_ID_CAN1:
			m_bus = BUS_CAN1;
			break;
        case PROTOCOL_ID_CAN2_FD:
		case PROTOCOL_ID_CAN2:
			m_bus = BUS_CAN2;
			break;
        case PROTOCOL_ID_LIN1:
            m_bus = BUS_LIN1;
            break;
        case PROTOCOL_ID_LIN2:
            m_bus = BUS_LIN2;
			break; 
        case PROTOCOL_ID_FLEXRAY:
            m_bus = BUS_FLEXRAY1;
            break;
		case PROTOCOL_ID_CONFIGURATION:
		case PROTOCOL_ID_UPGRADE:
			break;
        case PROTOCOL_ID_ISO15765_CAN1:
            m_bus = BUS_CAN1;
            break;
        case PROTOCOL_ID_ISO15765_CAN2:
            m_bus = BUS_CAN2;
            break;
		default:
			return;
	}
	m_isCommand = IS_BIT_SET(header, 2);
	m_isTxFrame = IS_BIT_SET(header, 1);
	m_isTimeStampInc = IS_BIT_SET(header, 0);

	// parse command frames
	if (m_isCommand || (m_protocolId == PROTOCOL_ID_CONFIGURATION)) {
		if (data.size() < 2) {
			return;
		}
		m_u.cmdId = data.at(i++);
        int payloadLen = data.size() - i;
        if (m_isTimeStampInc) payloadLen -= TIME_STAMP_LEN;
        if (payloadLen < 0) return;

        m_data = data.mid(i, payloadLen);
		m_isValidFrame = true;
		return;
	}

    if ((m_protocolId == PROTOCOL_ID_UPGRADE)
        ||(m_protocolId == PROTOCOL_ID_ISO15765_CAN1)
        ||(m_protocolId == PROTOCOL_ID_ISO15765_CAN2)
            ) {
        m_isValidFrame = true;
        return;
    }
	if (parseFlag == ParseOnlyCommand)
		return;

    initFrameAttributes();

	// parse data frames
	switch (m_protocolId) {
        case PROTOCOL_ID_CAN1_FD:
        case PROTOCOL_ID_CAN2_FD:
            setFlexibleDataRateFormat(true);
            if (parseCanFrame(data, i) == -1)
                return;
            break;
		case PROTOCOL_ID_CAN1:
		case PROTOCOL_ID_CAN2:
			if (parseCanFrame(data, i) == -1)
				return;
			break;
        case PROTOCOL_ID_LIN1:
        case PROTOCOL_ID_LIN2:
			if (parseLinFrame(data, i) == -1)
				return;
            break;
        case PROTOCOL_ID_FLEXRAY:
            if (parseFlexRayFrame(data, i) == -1)
                return;
            break;
		default:
			return;
	}

	m_isValidFrame = true;
}

int XBusFrame::parseCanFrame(const QByteArray &data, int offset, bool isCompleteCodeInc)
{
	int i = offset;

	if (data.count() <= i)
		return -1;

	quint8 c = data.at(i++);

	m_u.canInfo.isExtendedFrame = (c & 0x80) >> 7;
	if (m_u.canInfo.isExtendedFrame && (data.size() < 5))
	{
#ifndef F_NO_DEBUG
		qDebug() << "extended frame with size invalid";
#endif
		return -1;
	}

	if ((c & 0x20) >> 5)
		m_u.canInfo.type = FrameType::RemoteRequestFrame;
	else
		m_u.canInfo.type = FrameType::DataFrame;

	if (m_u.canInfo.type != FrameType::DataFrame)
	{
#ifndef F_NO_DEBUG
		qDebug() << "frame is not data frame";
#endif
		return -1;
	}

	if (!m_u.canInfo.isExtendedFrame)
	{
		m_u.canInfo.id = (c & 0x07) << 8;
		m_u.canInfo.id |= (data.at(i++) & 0xFF) ;
	}
	else
	{
		m_u.canInfo.id = (c & 0x1F) << 24;
		m_u.canInfo.id |= (data.at(i++) & 0xFF) << 16;
		m_u.canInfo.id |= (data.at(i++) & 0xFF) << 8;
		m_u.canInfo.id |= (data.at(i++) & 0xFF);
	}

	//qDebug() << "id = 0x" << QString::number(id, 16);
	int payloadLen = data.size() - i;
	if (isCompleteCodeInc) {
		payloadLen -= COMPLETE_CODE_LEN;
	}
	if (m_isTimeStampInc) payloadLen -= TIME_STAMP_LEN;
	if (payloadLen < 0) return -1;

	m_data = data.mid(i, payloadLen);
	i += payloadLen;

	if (isCompleteCodeInc) {
		m_completeCode = data.at(i++) & 0xFF;
	}

	if (m_isTimeStampInc) {
		m_timestamp = (data.at(i++) & 0xFF) << 8;
		m_timestamp |= (data.at(i) & 0xFF);
	}

	return 0;
}

int XBusFrame::parseLinFrame(const QByteArray &data, int offset, bool isCompleteCodeInc, bool isChecksumInc)
{
	int i = offset;

	if (data.count() <= i)
		return -1;

	quint8 c = data.at(i++);

	m_u.linInfo.id = c & 0x3F;
	m_u.linInfo.parity = (c & 0xC0) >> 6;

	//qDebug() << "id = 0x" << QString::number(m_u.linInfo.id, 16);
	int payloadLen = data.size() - i;
	if (isChecksumInc) {
		payloadLen -= LIN_CHECKSUM_LEN;
	}
	if (isCompleteCodeInc) {
		payloadLen -= COMPLETE_CODE_LEN;
	}
	if (m_isTimeStampInc) payloadLen -= TIME_STAMP_LEN;
	if (payloadLen < 0) return -1;

	m_data = data.mid(i, payloadLen);
	i += payloadLen;

	if (isChecksumInc) {
		m_u.linInfo.cksum = data.at(i++) & 0xFF;
	}
	if (isCompleteCodeInc) {
		m_completeCode = data.at(i++) & 0xFF;
	}

	if (m_isTimeStampInc) {
		m_timestamp = (data.at(i++) & 0xFF) << 8;
		m_timestamp |= (data.at(i) & 0xFF);
	}

    return 0;
}

/*
 * Byte 1: Header, 8 bits
 * Byte 2(b7~b3): Indicators
 *  - b7: Reserved
 *  - b6: Payload Preamble Indicator
 *  - b5: Null Frame Indicator
 *  - b4: Sync Frame Indicator
 *  - b3: Startup Frame Indicator
 * Byte 2(b2~b0), Byte 3: Slot ID, 11 bits
 * Byte 4(b7~b2): Reserved
 * Byte 4(b1~b0): Channel
 *  - b1: Channel A
 *  - b0: Channel B
 * Byte 5: Reserved
 * Byte 6: Reserved
 * Byte 7~(6+N): N Data Bytes
 * Byte (7+N): Completion Code
 * Byte (8+N)~(9+N): 1ms resolution Time Stamp
 */
int XBusFrame::parseFlexRayFrame(const QByteArray &data, int offset, bool isCompleteCodeInc)
{
    int i = offset;

    if (data.count() <= i)
        return -1;

    quint8 c = data.at(i++);

    m_u.frInfo.flags = 0;
    m_u.frInfo.flags = c & FR_INDICATOR_MASK;
    m_u.frInfo.slotId = (c & 0x07) << 8;
    m_u.frInfo.slotId |= (data.at(i++) & 0xFF);
    m_u.frInfo.channel = data.at(i++) & FR_CHANNEL_MASK;
    m_u.frInfo.cycleCount = data.at(i++);
    m_u.frInfo.offset = 0;
    m_u.frInfo.repetition = 0;
    i++;
    int payloadLen = data.size() - i;
    if (isCompleteCodeInc) {
        payloadLen -= COMPLETE_CODE_LEN;
    }
    if (m_isTimeStampInc) payloadLen -= TIME_STAMP_LEN;
    if (payloadLen < 0) return -1;
    m_data = data.mid(i, payloadLen);
    /// @date: 2023.02.15 change by mahg
    /// @brief: WIZBUS会返回 e3201e020104086f81 等消息，导致m_data解析为空
    /// 当m_data 为空时，后续调用 convert解析会导致程序崩溃，data数据为空时返回错误
    if(m_data.isEmpty())
        return 1;
    //----------------------------
    i += payloadLen;

    if (isCompleteCodeInc) {
        m_completeCode = data.at(i++) & 0xFF;
    }

    if (m_isTimeStampInc) {
        m_timestamp = (data.at(i++) & 0xFF) << 8;
        m_timestamp |= (data.at(i) & 0xFF);
    }

    return 0;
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

quint8 XBusFrame::linCalculateChecksum(const QByteArray &data, quint8 id, bool isParityInc)
{
	quint8 checksum = 0;
	quint8 pid = id;

	if (!isParityInc) {
		pid = linCalculateIdParity(id);
	}

	if (linVersion == LIN_VER_2_0) {
		QByteArray ba = data;
		ba.append(pid);
		checksum = linCalculateChecksumInternal((const quint8 *)ba.constData(), ba.count());
	} else {
		checksum = linCalculateChecksumInternal((const quint8 *)data.constData(), data.count());
	}

	return checksum;
}

quint8 XBusFrame::linCalculateIdParity(quint8 id)
{
	quint8 p0 = 0, p1 = 0;
	quint8 new_id = id;

	p0 = (IS_BIT_SET(id, 0) + IS_BIT_SET(id, 1) + IS_BIT_SET(id, 2) + IS_BIT_SET(id, 4))& 0x1;
	p1 = (IS_BIT_SET(id, 1) + IS_BIT_SET(id, 3) + IS_BIT_SET(id, 4) + IS_BIT_SET(id, 5) + 1)& 0x1;

	if(p0){
		SET_BIT(new_id, 6);
	}
	else{
		CLEAR_BIT(new_id, 6);
	}

	if(p1){
		SET_BIT(new_id, 7);
	}
	else{
		CLEAR_BIT(new_id, 7);
	}
	return new_id;
}

void XBusFrame::setLINId(quint8 id)
{
	quint8 c = linCalculateIdParity(id);
	m_u.linInfo.id = c & 0x3F;
	m_u.linInfo.parity = (c & 0xC0) >> 6;
}

void XBusFrame::packFrame(QByteArray &data)
{
	int pos, from = 0;

	// escape 0xFF
	while ((pos = data.indexOf(g_frameEscapeChar, from)) != -1) {
		data.insert(pos, g_frameEscapeChar);
		from = pos + 2; //jump 2 escape chars
	}

	// append the end
	data.append(QByteArray::fromRawData(g_frameEndStr, sizeof(g_frameEndStr)));
}

QByteArray XBusFrame::packFrame(const QByteArray &data)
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

static QString cvtCompleCode2Str(quint8 ccode)
{
	switch (ccode) {
		case 0:
			return QStringLiteral("Reserved");
			break;
		case 0x01:
			return QStringLiteral("StuffError");
			break;
		case 0x02:
			return QStringLiteral("FormError");
			break;
		case 0x03:
			return QStringLiteral("AckError");
			break;
		case 0x04:
			return QStringLiteral("Bit1Error");
			break;
		case 0x05:
			return QStringLiteral("Bit0Error");
			break;
		case 0x06:
			return QStringLiteral("CRCError");
			break;
		case 0x07:
			return QStringLiteral("Reserved");
			break;
		case 0x08:
			return QStringLiteral("Success");
			break;
		case 0x09:
			return QStringLiteral("Reserved");
			break;
		case 0x10:
			return QStringLiteral("Success");
			break;
		case 0x20:
			return QStringLiteral("BufferOverrun");
			break;
		case 0x30:
			return QStringLiteral("OutofOrder");
			break;
		default:
			return QStringLiteral("UnknowError");
			break;
	}

	return QStringLiteral("Reserved");
}

struct LinCompleteErrorMapping_t {
	int bitpos;
	QString description;
};

static const struct LinCompleteErrorMapping_t g_linCompleteErrorMapping[] = {
	{0,     QStringLiteral("SlaveNotResponding")},
	{1,     QStringLiteral("TframeError")},
	{2,     QStringLiteral("ChecksumError")},
	{3,     QStringLiteral("ParityError")},
	{4,     QStringLiteral("SyncError")},
	{5,     QStringLiteral("LoopBackError")},
	{6,     QStringLiteral("ReceiveFramingError")},
	{7,     QStringLiteral("RxBuffOverflow")}
};

static QString cvtLinCompleCode2Str(quint8 ccode)
{
	QString response = QString();

	for (quint8 i = 0; i < ARRAY_SIZE(g_linCompleteErrorMapping); i++) {
		if (ccode & (1 << g_linCompleteErrorMapping[i].bitpos)) {
			if (!response.isEmpty()) response.append(QChar('|'));
			response.append(g_linCompleteErrorMapping[i].description);
		}
	}

	if (response.isEmpty()) {
		response = QStringLiteral("Success");
	}

	return response;
}

QString XBusFrame::getCompleCodeString()
{
	QString response = QString();

    if (isCanFrame()) {
        response = cvtCompleCode2Str(m_completeCode);
    } else if (isLinFrame()) { // LIN frame
        response = cvtLinCompleCode2Str(m_completeCode);
    } else{
        response = cvtCompleCode2Str(m_completeCode);
	}

	return response;
}

bool XBusFrame::isFrameError(QString ccodeStr)
{
	if (ccodeStr.contains(QStringLiteral("Success"))) {
		return false;
	}
	return true;
}

QByteArray XBusFrame::getPureRawData()
{
	QByteArray ba;
	char /*protocol,*/ c;

	c = (m_protocolId) + (m_isTxFrame?(1<<1):0) + (m_isTimeStampInc?1:0);
	ba.append(c);
	c = 0;
	switch (m_protocolId) {
		case PROTOCOL_ID_CAN1:
		case PROTOCOL_ID_CAN2:
			{
				if (IS_EXTENDED(m_u.canInfo.id)) SET_BIT(c, 7);
				if (m_u.canInfo.type != FrameType::DataFrame) SET_BIT(c, 5);
				if (!IS_EXTENDED(m_u.canInfo.id)) {
					c |= (m_u.canInfo.id >> 8)&0x07;
					ba.append(c);
					ba.append(m_u.canInfo.id & 0xFF);
				}
				else {
					c |= (m_u.canInfo.id >> 24)&0x1F;
					ba.append(c);
					ba.append((m_u.canInfo.id >> 16) & 0xFF);
					ba.append((m_u.canInfo.id >> 8) & 0xFF);
					ba.append((m_u.canInfo.id) & 0xFF);
				}            

				ba.append(m_data);

				break;
			}
        case PROTOCOL_ID_LIN1:
        case PROTOCOL_ID_LIN2:
			{
				c = linCalculateIdParity(m_u.linInfo.id);
				ba.append(c);

				ba.append(m_data);

				c = linCalculateChecksum(m_data, c);
				ba.append(c);
				break;
			}
	}

	return ba;
}

QByteArray XBusFrame::buildFrTxFrame(quint16 flags, quint16 slotId,
                                     quint8 offset, quint8 repetition, quint8 channel, quint8 txMode,
                                     const QByteArray &data)
{
    QByteArray ba;
    char protocol = static_cast<char>(PROTOCOL_ID_FLEXRAY|TXRX_MASK);
    char c = protocol;

    ba.append(c);
    c = static_cast<char>(flags & 0xFF);
    c |= (slotId >> 8)&0x07;
    ba.append(c);
    ba.append(static_cast<char>(slotId & 0xFF));
    c = static_cast<char>(channel);
    if (txMode == static_cast<quint8>(FRTxMode::eCyclic)) {
        SET_BIT(c, FR_BIT_TXMODE);
    }
    ba.append(c);
    ba.append(static_cast<char>(offset));
    ba.append(static_cast<char>(repetition));
    ba.append(data);

    return ba;
}

QByteArray XBusFrame::buildHeader(quint32 id, int bus, bool isFD, bool tm, bool rx, FrameType type)
{
	QByteArray ba;
	char protocol, c;

    protocol = XBusFrame::getBusTypeValue(bus);
    if (protocol == 0) {
        qDebug() << "buildHeader with wrong bus parameter";
        return ba;
    }

    if (IS_BUS_CAN(bus) && isFD) {
        protocol |= PROTOCOL_ID_BIT_FD;
    }

    c = (protocol) + (rx ? 0 : (1 << 1)) + (tm ? 1 : 0);
	ba.append(c);

    QByteArray idArray = buildIdArray(id, bus);
    ba.append(idArray);

	return ba;
}

QByteArray XBusFrame::buildIdArray(quint32 id, int bus, FrameType type)
{
	QByteArray ba;
	quint8 protocol; 
	char c = 0;

	protocol = XBusFrame::getBusTypeValue(bus);
	if (protocol == 0)
		return ba;

	switch (protocol) {
		case PROTOCOL_ID_CAN1:
		case PROTOCOL_ID_CAN2:
			{
				if (IS_EXTENDED(id)) SET_BIT(c, 7);
                if (type != XBusFrame::FrameType::DataFrame)
                    SET_BIT(c, 5);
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

				break;
			}
        case PROTOCOL_ID_LIN1:
        case PROTOCOL_ID_LIN2:
			{
				c = linCalculateIdParity(id);
				ba.append(c);

				break;  
			}
		default:
			break;
	}

	return ba;
}

QByteArray XBusFrame::buildTailer(bool tm, quint16 timestamp)
{
	QByteArray ba;

	if (tm) {
		ba.append((timestamp >> 8) & 0xFF);
		ba.append(timestamp & 0xFF);
	}

	return ba;
}

QByteArray XBusFrame::buildLinFrame(/*quint8 id, */QByteArray &data, quint8 chksum)
{
	QByteArray ba;
	quint8 c;

	c = linCalculateIdParity(m_u.linInfo.id);
	ba.append(c);

	ba.append(data);

	if (chksum) {
		c = chksum;
	} else {
		c = linCalculateChecksum(data, c);
	}

	ba.append(c);

	return ba;
}

#define IS_EXTENDED(id) ((id & 0x1FFFF800U)?1:0)
// SOF + Arbitration field + Control field
static QString makeFields4Crc(quint32 id, quint8 dlc)
{
    QString s;

    if (IS_EXTENDED(id)) {
        for (int i = 0; i <4; i++) {
            s.prepend((dlc&(1<<i))?"1":"0");
        }
        s.prepend("000"); // RTR, r0, r1
        for (int i = 0; i <18; i++) {
            s.prepend((id&(1U<<i))?"1":"0");
        }
        s.prepend("11"); // SRR, IDE
        for (int i = 18; i <28; i++) {
            s.prepend((id&(1U<<i))?"1":"0");
        }
    } else {
        for (int i = 0; i <4; i++) {
            s.prepend((dlc&(1<<i))?"1":"0");
        }
        s.prepend("000"); // RTR, IDE, r0
        for (int i = 0; i <11; i++) {
            s.prepend((id&(1U<<i))?"1":"0");
        }
    }
    s.prepend("0"); // SOF
    return s;
}

#define CANCRCSIZ 15
static QString makeCANCrc(QString bitStr)
{
    QString crcStr;
    QByteArray crc(CANCRCSIZ, 0);
    int i;
    char doInvert;

    for (i = 0; i < CANCRCSIZ; i++) {
        crc[i] = 0;
    }

    for (i = 0; i < bitStr.size(); i++) {
        doInvert = (QChar('1') == bitStr.at(i)) ^ crc[14];
        crc[14] = crc[13] ^ doInvert;
        crc[13] = crc[12];
        crc[12] = crc[11];
        crc[11] = crc[10];
        crc[10] = crc[9] ^ doInvert;
        crc[9] = crc[8];
        crc[8] = crc[7] ^ doInvert;
        crc[7] = crc[6] ^ doInvert;
        crc[6] = crc[5];
        crc[5] = crc[4];
        crc[4] = crc[3] ^ doInvert;
        crc[3] = crc[2] ^ doInvert;
        crc[2] = crc[1];
        crc[1] = crc[0];
        crc[0] = doInvert;
    }

    for (i = CANCRCSIZ-1; i >= 0; i--) {
        crcStr += crc.at(i) ? '1' : '0'; // convert binary to ascii
    }

    return crcStr;
}

static QString bitStuffing(const QString &bits)
{
    QByteArray baIn(bits.toStdString().data());
    QByteArray baOut;
    int bitCount = 0;
    int bit0Cnt = 0;
    int bit1Cnt = 0;

    foreach (const qint8 &c, baIn) {

        baOut.append(c);
        bitCount++;

        if (c == '0') {
            bit1Cnt = 0; bit0Cnt++;
        } else {
            bit0Cnt = 0; bit1Cnt++;
        }
        if (bit0Cnt == 5) {
            baOut.append('1');
            bitCount++;
            bit0Cnt = 0; bit1Cnt = 1;
        }
        if (bit1Cnt == 5) {
            baOut.append('0');
            bitCount++;
            bit1Cnt = 0; bit0Cnt = 1;
        }
    }

    return QString::fromStdString(baOut.toStdString());
}

static QString byteArray2BitStr(QByteArray &ba)
{
    QString s;
    foreach (const quint8 &c, ba) {
        for (int i = 7; i >=0; i--) {
            s += (c&(1<<i))?"1":"0";
        }
    }
    return s;
}

int XBusFrame::getBitCount()
{
    QString strData = byteArray2BitStr(m_data);
    QString bitStr = makeFields4Crc(id(), dlc());
    bitStr += strData;
    QString crcStr = makeCANCrc(bitStr);
    bitStr += crcStr;
    QString bitStrStuffed = bitStuffing(bitStr);
    bitStrStuffed += "1011111111111"; // ACK(3) + EOF(7) + InterFrame(3)
    return bitStrStuffed.size();
}

quint64 XBusFrame::getNsLength(quint32 baudrate, int bitCount)
{
    quint64 nsPerBit = 1*1000000000UL/baudrate;

    if (!bitCount) bitCount = getBitCount();
    bitCount -= 3;  // remove 3 interframe space

    return (bitCount*nsPerBit);
}

static quint8 dlc2DataSize(quint8 dlc)
{
   quint8  dataSize = 0;

   switch(dlc)
   {
      case 0:
      case 1: case 2: case 3: case 4:
      case 5: case 6: case 7: case 8:
         dataSize = dlc;
         break;

      case 9:
         dataSize = 12;
         break;

      case 10:
         dataSize = 16;
         break;

      case 11:
         dataSize = 20;
         break;

      case 12:
         dataSize = 24;
         break;

      case 13:
         dataSize = 32;
         break;

      case 14:
         dataSize = 48;
         break;

      case 15:
         dataSize = 64;
         break;

      default:
         dataSize = 0;
         break;

   }

   return(dataSize);
}

quint8 XBusFrame::dataSize2Dlc(quint8 dataSize)
{
   quint8  dlc = 0;

   switch(dataSize)
   {
      case 0:
      case 1: case 2: case 3: case 4:
      case 5: case 6: case 7: case 8:
         dlc = dataSize;
         break;

      case 12:
         dlc = 9;
         break;

      case 16:
         dlc = 10;
         break;

      case 20:
         dlc = 11;
         break;

      case 24:
         dlc = 12;
         break;

      case 32:
         dlc = 13;
         break;

      case 48:
         dlc = 14;
         break;

      case 64:
         dlc = 15;
         break;

      default:
         dlc = 0;
         break;

   }

   return(dlc);
}

int XBusFrame::dataLen() const
{
    return m_data.count();
}

void XBusFrame::setDataLen(int dataSize)
{
    if (dataSize > m_data.count()) {
        QByteArray ba((dataSize-m_data.count()), 0);
        m_data.append(ba);
    } else {
        m_data.truncate(dataSize);
    }
}

int XBusFrame::dlc() const
{
    return dataSize2Dlc(m_data.count());
}

void XBusFrame::setDlc(int dlc)
{
    quint8 dataSize = dlc2DataSize(dlc);
    setDataLen(dataSize);
}

quint32 XBusFrame::id() const
{
    if (isCanFrame()) {
        return m_u.canInfo.id;
    } else if (isLinFrame()) {
        return m_u.linInfo.id;
    } else if (isFlexRayFrame()) {
        return m_u.frInfo.slotId;
    }

    return 0;
}

void XBusFrame::setId(quint32 v)
{
    if (isCanFrame()) {
        m_u.canInfo.id = v;
    } else if (isLinFrame()) {
        setLINId((quint8)v);
    } else if (isFlexRayFrame()) {
        m_u.frInfo.slotId = v;
    }
}

bool XBusFrame::isCanFrame() const
{
    return (((m_protocolId&PROTOCOL_ID_CAN_MASK) == PROTOCOL_ID_CAN1)
            ||((m_protocolId&PROTOCOL_ID_CAN_MASK) == PROTOCOL_ID_CAN2)
            ||(m_protocolId == PROTOCOL_ID_CAN1_FD)
            ||(m_protocolId == PROTOCOL_ID_CAN2_FD));
}

bool XBusFrame::isLinFrame() const
{
    return ((m_protocolId == PROTOCOL_ID_LIN1)
            ||(m_protocolId == PROTOCOL_ID_LIN2));
}

bool XBusFrame::isFlexRayFrame() const
{
    return (m_protocolId == PROTOCOL_ID_FLEXRAY);
}

bool XBusFrame::isISOTPFrame() const
{
    return (m_protocolId == PROTOCOL_ID_ISO15765_CAN1)
            || (m_protocolId == PROTOCOL_ID_ISO15765_CAN2);
}

/*!
 * \brief XBusFrame::dataSizeList
 * \param type 0 - STD, 1 - FD
 * \return
 */
QStringList XBusFrame::dataSizeList(int format)
{
    int maxSize = (format == FormatCANFD) ? 15 : 8;
    QStringList sl;

/*
    if (!AppGlobals::instance().isFDSupport()) {
        maxSize = 8;
    }
*/
    for (int i = 0; i <= maxSize; i++) {
        sl << QString::number(dlc2DataSize(i));
    }
    return sl;
}

