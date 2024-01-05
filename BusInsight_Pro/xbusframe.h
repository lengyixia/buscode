#ifndef XBUSFRAME_H
#define XBUSFRAME_H

#include <QByteArray>
#include <QVariant>

#include "xcommdefine.h"
/// @date: 2023.08.30 change by name
/// @brief:
class XBusFrame
{
public:
    enum FrameFormat {
        FormatCAN   = 0,
        FormatCANFD = 1
    };

    enum FrameProtocol {
        FrameCAN            = 0,
        FrameLIN,
        FrameFlexRay
    };

	enum FrameType {
		UnknownFrame		= 0x0,
		DataFrame			= 0x1,
		ErrorFrame			= 0x2,
		RemoteRequestFrame	= 0x3,
		InvalidFrame		= 0x4
	};

	enum ParseOption {
		ParseAll            = 0,
		ParseOnlyCommand    = 1
	};

    static const quint16 FR_INDICATOR_MASK  = 0x00F8;
    static const quint8 FR_CHANNEL_MASK     = 0x03;
    static const quint8 FR_CYCLEOFFSET_MAX  = 64;
    static const quint8 FR_DATALENGTH_MAX   = 254;
    enum FRConstants {
        FR_BIT_TXMODE       = 2,
    };

    enum class FRFlagBitPos : quint8 {
        eStartup            = 3,
        eSync,
        eNullFrame,
        ePayloadPreamble,
        eReserved
    };
    enum class FRFrameFlag : quint16 {
        eStartup            = (0x0001 << (int)FRFlagBitPos::eStartup),
        eSync               = (0x0001 << (int)FRFlagBitPos::eSync),
        eNullFrame          = (0x0001 << (int)FRFlagBitPos::eNullFrame),
        ePayloadPreamble    = (0x0001 << (int)FRFlagBitPos::ePayloadPreamble),
        eReserved           = (0x0001 << (int)FRFlagBitPos::eReserved)
    };

    enum class FRChannel : quint8 {
        eChannelB   = 0x01,
        eChannelA   = 0x02,
        eChannelAB  = 0x03
    };
    enum class FRTxMode : quint8 {
        eEvent,
        eCyclic
    };

    XBusFrame(int bus = BUS_CAN1);
    XBusFrame(int bus, bool rx, quint32 id, const QByteArray &pdu);
    XBusFrame(const QByteArray &data, int parseFlag = ParseAll);
	XBusFrame(int bus, bool tm, bool rx, bool cc, bool ck, const QByteArray &data);
    virtual ~XBusFrame();
    QByteArray getPureRawData();
	QByteArray buildLinFrame(/*quint8 id, */QByteArray &data, quint8 chksum = 0);
	QString getCompleCodeString();
    int getBitCount();
    quint64 getNsLength(quint32 baudrate, int bitCount = 0);
    static quint8 dataSize2Dlc(quint8 dataSize);
    static quint8 getProtocolIdByBusIndex(quint8 bus);
	static int getBusTypeByProtocolId(quint8 value);
	static quint8 getBusTypeValue(int index);
	static QString getBusTypeDescriptionByValue(quint8 value);
	static QString getBusTypeDescriptionByIndex(int index);
    static int getBusTypeByDescription(QString description);
	static QStringList getBusTypeDescriptions();
    static QStringList getPhyBusTypeDescriptions();
    static QStringList getCanBusTypeDescriptions();
    static QStringList getLinBusTypeDescriptions();
	static bool isCommandFrame(const QByteArray &data);
	static bool isUpgradeFrame(const QByteArray &data);
	static void packFrame(QByteArray &data);
	static QByteArray packFrame(const QByteArray &data);
	static bool isFrameError(QString ccodeStr);
    static QByteArray buildFrTxFrame(quint16 flags, quint16 slotId,
                                     quint8 offset, quint8 repetition, quint8 channel, quint8 txMode,
                                     const QByteArray &data);
    static QByteArray buildHeader(quint32 id, int bus, bool isFD = false, bool tm = false, bool rx = false, FrameType type = FrameType::DataFrame);
	static QByteArray buildTailer(bool tm, quint16 timestamp);
    static QByteArray buildIdArray(quint32 id, int bus, FrameType type = FrameType::DataFrame);
	static quint8 linCalculateChecksum(const QByteArray &data, quint8 id, bool isParityInc = true);
	static quint8 linCalculateIdParity(quint8 id);
    static QStringList dataSizeList(int format = XBusFrame::FormatCAN);
    static QStringList getFormatStrings(int bus = BUS_CAN1);

	quint8 protocolId() const { return m_protocolId; }
	int bus() const { return m_bus; }
	void setBus(int i) { m_bus = i; }
    int dataLen() const;
    void setDataLen(int dataSize);
    int dlc() const;
    void setDlc(int dlc);
    quint32 id() const;
    void setId(quint32 v);

	const QByteArray payload() const { return m_data; }
	QByteArray &payload() { return m_data; }
	void setPayload(const QByteArray &data) { m_data = data; }
	void setPayload(int i, char ch) {
		if (i < m_data.count()) {
			m_data[i] = ch;
		}
	}
    const QByteArray data() const { return m_data; }
    QByteArray &data() { return m_data; }
    void setData(const QByteArray &data) { m_data = data; }
    void setData(int i, char ch) {
        if (i < m_data.count()) {
            m_data[i] = ch;
        }
    }

	quint64 timestamp() const { return m_timestamp; }
	bool isValid() { return m_isValidFrame; }
    bool isReceived()const { return !m_isTxFrame; }
	bool hasTimeStamp() { return m_isTimeStampInc; }
    bool isCanFrame() const;
    bool isLinFrame() const;
    bool isFlexRayFrame() const;
    bool isISOTPFrame() const;
	quint8 completeCode() const { return m_completeCode; }
    void setCompleteCode(const quint8 &completeCode){m_completeCode = completeCode;}
	quint8 cmdId() const { return m_u.cmdId; }
	bool isCommandFrame() { return ((m_protocolId == PROTOCOL_ID_CONFIGURATION)||(m_isCommand)); }
	bool isUpgradeFrame() { return (m_protocolId == PROTOCOL_ID_UPGRADE); }
	bool isConfigCommandFrame() { return (m_protocolId == PROTOCOL_ID_CONFIGURATION); }
	bool isProtocolCommandFrame() { return m_isCommand; }
    bool hasFlexibleDataRateFormat() const { return (m_u.canInfo.isFlexibleDataRate & 0x1); }
    void setFlexibleDataRateFormat(bool isFlexibleData)
    {
        m_u.canInfo.isFlexibleDataRate = (isFlexibleData & 0x1);
    }
    QString format() const;
    void setFormat(QString s);
	void setTimestamp(const quint64 &timestamp);
	void setIsTxFrame(bool isTxFrame);

    quint16 frFlags() const {return m_u.frInfo.flags;}
    void setFrFlags(quint16 v) {m_u.frInfo.flags = v;}
    quint8 frOffset() const {return m_u.frInfo.offset;}
    void setFrOffset(quint8 v) {m_u.frInfo.offset = v;}
    quint8 frRepetition() const {return m_u.frInfo.repetition;}
    void setFrRepetition(quint8 v) {m_u.frInfo.repetition = v;}
    quint8 frCycleCount() const {return m_u.frInfo.cycleCount;}
    void setFrCycleCount(quint8 v) {m_u.frInfo.cycleCount = v;}
    quint8 frChannel() const {return m_u.frInfo.channel;}
    void setFrChannel(quint8 v) {m_u.frInfo.channel = v;}
    quint8 frTxMode() const {return m_u.frInfo.txMode;}
    void setFrTxMode(quint8 v) {m_u.frInfo.txMode = v;}
    QString frChannelStr() const;
    void setFrChannelStr(QString s);
    QString frSyncStr() const;
    void setFrSyncStr(QString s);
    QString frTxModeStr() const;
    void setFrTxModeStr(QString s);
    static QList<int> frRepetitionValidValues();
    static QStringList frChannelValidValues();
    enum FRSyncValues {
        FR_SYNC_NONE,
        FR_SYNC_SYNC,
        FR_SYNC_STARTUP
    };
    static QStringList frSyncValidValues();
    static QStringList frTxModeValidValues();

    bool getNeedDelete() const;
    void setNeedDelete(bool value);

protected:

    // header information
    quint8 m_protocolId;
    quint8 m_isCommand:1;	// is CAN command
	quint8 m_isTxFrame:1;
	quint8 m_isTimeStampInc:1;
	quint8 m_isValidFrame:1;
	quint8 m_bus:4;

	union {
		quint8 cmdId;

		struct CANInfo {
			// frame properties
			quint8 isExtendedFrame:1;
			quint8 version:5;
			quint8 isValidFrameId:1;
            quint8 isFlexibleDataRate:1;

			// frame content
            quint32 id;     // acts as container for error codes too
            quint8 	type;   // max of 8 frame types
		} canInfo;

		struct LINInfo {
			// frame properties

			// frame content
			quint8  id:6;
			quint8 	parity:2;
			quint8  cksum;
		} linInfo;

        struct FlexRayInfo {
            quint16 flags;
            quint16 slotId;
            quint8 offset;      // cycle offset
            quint8 repetition;  // cycle repetition
            quint8 cycleCount;  //
            quint8 channel; //channel A:2  channel B:1  channel AB:3
            quint8 txMode;
        } frInfo;
	} m_u;

	quint8 reserved[3];
	QByteArray m_data; // msg data, no include header and tailer
	quint8 m_completeCode;
	quint64 m_timestamp;

private:
    bool needDelete = false;
	static const quint8 linVersion;
	void setLINId(quint8 id);
	int parseCanFrame(const QByteArray &data, int offset, bool isCompleteCodeInc = true);
	int parseLinFrame(const QByteArray &data, int offset, bool isCompleteCodeInc = true, bool isChecksumInc = true);
    int parseFlexRayFrame(const QByteArray &data, int offset, bool isCompleteCodeInc = true);
    void initFrameAttributes();
};

#endif // XBUSFRAME_H

