#ifndef INetFRAME_H
#define INetFRAME_H

#include "icanlib_global.h"

#include <QByteArray>

ICB_BEGIN_NAMESPACE

class INetClient;
class INetDb;
class INetFramePrivate;

class ICANLIBSHARED_EXPORT INetFrame
{
    Q_DECLARE_PRIVATE(INetFrame)
public:
    enum ParseOption {
        ParseAll            = 0,
        ParseOnlyCommand    = 1
    };

    INetFrame(INetDb *db = NULL);
    INetFrame(const QByteArray &pdu, int parseFlag, INetDb *db = NULL);
    INetFrame(quint32 id, const QByteArray &data, int bus = 0, INetDb *db = NULL);
    INetFrame(const INetFrame &other);
    INetFrame &operator=(const INetFrame &other);
    virtual ~INetFrame();

    /*!
     * \brief protocolId
     *
     * Gets the protocol id of the frame.
     *
     * \return The internal protocol id
     */
    quint8 protocolId() const;

    /*!
     * \brief cmdId
     *
     * Gets the command id of the frame.
     *
     * \return
     */
    quint8 cmdId() const;

    /*!
     * \brief hasTimeStamp
     *
     * Gets the timestamp flag of the frame.
     *
     * \return True if the frame has timestamp value at the tailer.
     */
    bool hasTimeStamp() const;

    /*!
     * \brief bus
     *
     * Gets CAN bus id. We currently support only 3 buses, CAN1, CAN2 and LIN.
     *
     * \return bus id, 0 means CA1, 1 means CAN2, 2 means LIN
     */
    int bus() const;

    /*!
     * \brief setBus
     *
     * Sets CAN bus.
     *
     * \param i bus id, 0 means CA1, 1 means CAN2, 2 means LIN
     */
    void setBus(int i);

    /*!
     * \brief dlc
     *
     * Gets CAN message length.
     *
     * \return
     */
    int dlc() const;

    /*!
     * \brief setDlc
     *
     * Sets CAN message length.
     *
     * \param dlc
     */
    void setDlc(int dlc);

    /*!
     * \brief id
     *
     * Gets CAN message ID.
     *
     * \return
     */
    quint32 id() const;

    /*!
     * \brief setId
     *
     * Sets CAN message ID.
     *
     * \param v
     */
    void setId(quint32 v);

    /*!
     * \brief data
     *
     * Gets message data.
     *
     * \return
     */
    QByteArray data() const;

    /*!
     * \brief sdu
     *
     * Service data unit. Well, it's same as data, just provide for preventing
     * from comflict with variable.
     *
     * \return An array of raw bytes in the frame data.
     */
    QByteArray sdu() const;

    /*!
     * \brief setData
     *
     * Sets message data.
     *
     * \param data
     */
    void setData(const QByteArray &data);

    /*!
     * \brief setDataItem
     *
     * Sets one byte of the message data at position i with character ch.
     *
     * \param i
     * \param ch
     */
    void setDataItem(int i, char ch);

    /*!
     * \brief timestamp
     *
     * Gets timestamp of the frame.
     *
     * \return
     */
    quint64 timestamp() const;

    /*!
     * \brief isValid
     *
     * Is frame a valid message.
     *
     * \return True if valid, false otherwise.
     */
    bool isValid() const;

    /*!
     * \brief isReceived
     *
     * Is frame received from bus
     *
     * \return True if received frame, false otherwise.
     */
    bool isReceived() const;

    /*!
     * \brief isCANFrame
     *
     * Is frame a CAN message.
     *
     * \return True if CAN frame, false otherwise.
     */
    bool isCANFrame() const;

    /*!
     * \brief isLINFrame
     *
     * Check whether it's a LIN frame.
     *
     * \return True if it's a LIN frame, false otherwise.
     */
    bool isLINFrame() const;

    /*!
     * \brief isInternal
     *
     * Is frame a command frame which only report from ICITS device.
     *
     * \return True if it's command frame, false otherwise.
     */
    bool isCommand() const;

    /*!
     * \brief isUpgrade
     *
     * Check whether it's a upgrade frame.
     *
     * \return True if it's a upgrade frame, false otherwise.
     */
    bool isUpgrade() const;

    /*!
     * \brief isConfigCommand
     *
     * Check whether it's a config command frame.
     *
     * \return True if it's a config command frame, false otherwise.
     */
    bool isConfigCommand() const;

    /*!
     * \brief isProtocolCommand
     *
     * Check whether it's a protocol command frame.
     *
     * \return True if it's a protocol command frame, false otherwise.
     */
    bool isProtocolCommand() const;

    /*!
     * \brief isISOTPMessage
     *
     * Check whether it's a isotp(15765-2) frame.
     *
     * \return True if it's a ISOTP frame, false otherwise.
     */
    bool isISOTPMessage() const;

    /*!
     * \brief attachDatabase
     *
     * Attach a database to the frame.
     *
     * \param db The database of the bus.
     */
    void attachDatabase(INetDb *db);

    /*!
     * \brief attachDatabase
     *
     * Attach a database to the frame.
     *
     * \param nc The INetClient object which has a valid database.
     * \param bus The bus of the client object.
     */
    void attachDatabase(INetClient *nc, int bus = 0);

    /*!
     * \brief getCANMsgCycleTime
     *
     * Gets the default cycle time of a message in the attached dbc file.
     *
     * \return The cycle time if successful, -1 otherwise.
     */
    int getCANMsgCycleTime() const;

    /*!
     * \brief setCANMsgDefaultData
     *
     * Sets the CAN frame data with default data defined in database file.(If
     * there is none, the fill the data with all zero.)
     *
     */
    void setCANMsgDefaultData();

    /*!
     * \brief getSignalPhyValue
     *
     * Gets the physical signal value, which has been calucated with factor and
     * offset in database.
     * The function has not supported yet.
     *
     * \param name The signal name.
     * \return Physical value of the signal.
     */
    double getSignalPhyValue(const QString &name) const;

    /*!
     * \brief setSignalPhyValue
     *
     * Sets the physical signal value, which has been calucated with factor and
     * offset in database.
     *
     * \param name The signal name.
     * \param value Physical value of the signal.
     * \return 0 if successful, -1 otherwise.
     */
    int setSignalPhyValue(const QString &name, double value);

    /*!
     * \brief getSignalRawValue
     *
     * Gets the signal raw value, which presents on the bus.
     * The function has not supported yet.
     *
     * \param name The signal name.
     * \return Raw value of the signal.
     */
    quint64 getSignalRawValue(const QString &name) const;

    /*!
     * \brief setSignalRawValue
     *
     * Sets the signal raw value, which presents on the bus.
     *
     * \param name The signal name.
     * \param value Raw value of the signal.
     * \return
     */
    int setSignalRawValue(const QString &name, quint64 value);

protected:
    friend ICANLIBSHARED_EXPORT QDebug operator<<(QDebug dbg, const INetFrame &frame);
    INetFrame(INetFramePrivate &d);

    INetFramePrivate *d_ptr;
    int *m_refCount;
};

ICB_END_NAMESPACE

//Q_DECLARE_METATYPE(ICB_NAMESPACE::INetFrame);

#endif // INETFRAME_H
