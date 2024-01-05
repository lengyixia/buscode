#ifndef PROT_ISO15765_H
#define PROT_ISO15765_H

#include <QObject>
#include "prot_tplayer.h"
#include <QSettings>

/*!
 * \brief The ISO15765Settings struct
 *
 * ID: bit 31 = 1 to indicate it's a extended ID
 */
class ISO15765Settings {
public:
    static const quint8 TX_BITMASK_PADDING = 0x01;
    static const quint8 TX_BITMASK_STMIN   = 0x02;
    static const quint8 TX_BITMASK_XD      = 0x04;
    static const quint8 TX_BITMASK_DISPLAY = 0x08;
    static const quint8 RX_BITMASK_XD      = 0x04;
    static const quint8 RX_BITMASK_DISPLAY = 0x01;
    static const quint8 FC_BITMASK_PADDING = 0x01;
    static const quint8 FC_BITMASK_FS      = 0x04;

    void fromSettings(QSettings *);
    void toSettings(QSettings *) const;

    bool equals(const ISO15765Settings &s) const;

    // tx options
    // CAN 1: C4 06 XX YY ID1 ID2 [ID3 ID4]opt [XD]opt
    // CAN 2: CC 06 XX YY ID1 ID2 [ID3 ID4]opt [XD]opt
    quint32 rxFcId = 0;                 // ID1 ID2 [ID3 ID4]
    bool isTxExtIdIncluded = false;     // XX.bit2
    quint8 txExtId = 0;                 // none exist in protocol
    bool isRxFcExtIdIncluded = false;   // none exist in protocol
    quint8 rxFcExtId = 0;               // XD
    bool isTxFramePadding = true;       // XX.bit0
    quint8 txFramingPaddingValue = 0;   // none exist in protocol
    bool isOverwriteRxFcStMin = false;  // XX.bit1
    /*!
     * \brief stMinValue
     * separation time for tx CF
     */
    quint8 stMinValue = 0;

    /*!
     * \brief isCanMsgDisplayed, XX.bit3
     * true: display only the ISO TP message
     * false: display both individual CAN frames and the ISO TP message
     */
    bool isTxOnlyIsotpMsgDisplayed = false;

    // rx options
    // CAN 1: C4 07 XX ID1 ID2 [ID3 ID4]opt [XD]opt ID1m ID2m [ID3m ID4m]opt [XDm]opt
    // CAN 2: CC 07 XX ID1 ID2 [ID3 ID4]opt [XD]opt ID1m ID2m [ID3m ID4m]opt [XDm]opt
    quint32 rxId = 0;
    quint32 rxIdMask = 0x7FF;
    bool isRxExtIdIncluded = false;     // XX.bit2
    /*!
     * \brief rxExtId
     * XD
     */
    quint8 rxExtId = 0;                 // XD
    quint8 rxExtIdMask = 0xFF;

    /*!
     * \brief isCanMsgDisplayed XX.bit0
     * true: display only the ISO TP message
     * false: display both individual CAN frames and the ISO TP message
     */
    bool isRxOnlyIsotpMsgDisplayed = false;

    // tx flow control options
    // CAN 1: C4 08 XX YY ZZ ID1 ID2 [ID3 ID4] [XD]opt
    // CAN 2: CC 08 XX YY ZZ ID1 ID2 [ID3 ID4] [XD]opt
    quint32 txFcId = 0;
    bool isTxFcExtIdIncluded = false;   // none exist in protocol
    quint8 txFcExtId = 0;               // XD
    bool isTxFcPadding = true;          // XX.bit0
    quint8 txFcPaddingValue = 0;        // none exist in protocol
    /*!
     * \brief txFcFsValue XX.bit2
     * XX bit 2 = 0:  FS = 0 clear to send consecutive frames
     * XX bit 2 = 1:  FS = 1 wait to send CFs
     */
    quint8 txFcFsValue = 0;
    quint8 txFcBlockSize = 0;           // YY
    quint8 txFcStMin = 0;               // ZZ
};

inline bool operator==(const ISO15765Settings &p1, const ISO15765Settings &p2)
{ return p1.equals(p2); }
inline bool operator!=(const ISO15765Settings &p1, const ISO15765Settings &p2)
{ return !p1.equals(p2); }

class ISOTPAdu
{
public:
    enum Type {
        eCommand,
        eData
    };

    enum CommandCode {
        eCmdCAN1 = 0xC0,
        eCmdCAN2 = 0xC8
    };

    enum FunctionCode {
        eInvalid                    = 0x00,
        eDataSend                   = 0x05, // indicate a data frame
        eConfTxOptRxFCId            = 0x06,
        eConfRxOptRxId              = 0x07,
        eConfFCOptTxFCId            = 0x08,
        eConfPaddingValueId         = 0x09,
        eUndefinedFunctionCode      = 0x100
    };

    enum PaddingValueCode {
        eTxDataPadding              = 0x01,
        eTxFcPadding                = 0x02,
        eTxBoth                     = 0x03
    };

    enum ErrorCode {
        eSuccessfulTransmission     = 0x00,
        eTxFIFOWriteError           = 0x01,
        eMissFC4FF                  = 0x02,
        eTxBusError                 = 0x03,
        eNoConfigured               = 0x04,
        eMsgOutOfOrder              = 0x05,
        eCANIsBusy                  = 0x06
    };

    ISOTPAdu() = default;
    ISOTPAdu(const QByteArray &adu, const ISO15765Settings &s);
    ISOTPAdu(FunctionCode code,
             quint32 id,
             const QByteArray &pdu,
             const ISO15765Settings &s,
             int bus = 0);

    Type type() const {return m_type;}
    ErrorCode errCode() const {return m_errCode;}
    bool isValid() const {return m_isValid;}
    bool isReceived() const {return !m_isTxFrame;}
    int bus() const {return m_bus;}
    quint32 id() const {return m_id;}
    QByteArray adu() const {return m_rawData;}
    QByteArray pdu() const {return m_data;}

    /*!
     * \brief buildIdArray
     * \param id
     * \param isExtended if isExtended == true, no need check id
     * \return
     */
    static QByteArray buildIdArray(quint32 id, bool isExtended = false);
    QByteArray buildDataAdu(quint32 id, const QByteArray &pdu, int bus = 0);
#if 0
    static QByteArray buildCmdTxOptAdu(quint32 rxFCId, quint8 xx = 0x01, // add padding
                                       quint8 yy = 0, quint8 xd = 0, int bus = 0);
    static QByteArray buildCmdRxOptAdu(quint32 rxId, quint32 rxIdMask = 0, quint8 xx = 0, quint8 xd = 0, quint8 xdMask = 0, int bus = 0);
    static QByteArray buildCmdFCOptAdu(quint32 txFCId, quint8 xx = 0,
                                       quint8 yy = 0, quint8 zz = 0, quint8 xd = 0, int bus = 0);
#endif

private:
    int m_bus;
    bool m_isTxFrame;
    bool m_isValid;
    Type m_type = eCommand;
    ErrorCode m_errCode = eSuccessfulTransmission;
    FunctionCode m_code = eInvalid;
    quint32 m_id;
    QByteArray m_data;
    QByteArray m_rawData;
    ISO15765Settings m_settings;
};

class ISO15765 : public UDSTPLayerBase
{
    Q_OBJECT
public:
    explicit ISO15765(IProject *p, int bus, QObject *parent = nullptr);
    quint32 getRxId() const;

    virtual void initilaize();
    virtual void send(quint32 id, const QByteArray &data) ;
    void sendRawData(const QByteArray &ba);
    void setSettings(const ISO15765Settings &s, bool isAlwaysSetting = true);
    const ISO15765Settings &settings() const;

public slots:
    void handleResponse(const QByteArray &raw);
    void initProtocols(bool isConnected);

private:
    void applySettings();
    ISO15765Settings m_settings;
    quint32 m_txId, m_rxId, m_txFCId, m_rxFCId;
//    QSet<quint8> m_ssBusProtocol;
};

#endif // PROT_ISO15765_H
