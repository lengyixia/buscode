#ifndef INETCLIENT_H
#define INETCLIENT_H

#include "qxnetlib_global.h"
#include "netframe.h"

#include <QObject>

XNL_BEGIN_NAMESPACE

class INetClientPrivate;

/*!
 * \brief The INetClient class
 *
 * This is the common class interface to provide CAN network client functions.
 * - CAN message tx/rx
 * - CAN signal tx/rx(monitor)
 *
 */
class XNLSHARED_EXPORT INetClient : public QObject
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(INetClient)
public:
    explicit INetClient(QObject *parent = nullptr);
    ~INetClient();

    /*!
     * \brief setServerAddress
     *
     * When INetClient object constructing, it auto connects to the IEngine
     * Server with default address 127.0.0.1 and port 8000.
     *
     * This function configure the server port and address if different with
     * the default settings.
     *
     * \param port IEngine Server port
     * \param ip IEngine Server ip address
     */
    void setServerAddress(int port = 8000, const QString &ip = "127.0.0.1");

    /*!
     * \brief connectDevice
     *
     * Connect to the specified device.
     *
     * \param devName The device name.
     * \return true if successful, false otherwise.
     */
    bool connectDevice(const QString &devName);

    /*!
     * \brief disconnectDevice
     *
     * Disconnect the current working device.
     *
     * \return true if successful, false otherwise.
     */
    bool disconnectDevice();

    /*!
     * \brief isConnected
     *
     * Check whether the client has connected to any device.
     *
     * \return true if connected, false otherwise.
     */
    bool isConnected() const;

    /*!
     * \brief availableDevices
     *
     * Gets names of the devices avaiable. These devices can be connected by
     * the client later.
     *
     * \return Names of avaiable devices
     */
    QStringList availableDevices() const;

    /*!
     * \brief getDevInfo
     *
     * Gets information concerning the device currently connected. This
     * function can return information such as device model, release version
     * and so on.
     *
     * \return device information
     */
    QString getDevInfo();

    /*!
     * \brief sendFrame
     *
     * Sends data to the device as a INetFrame object.
     *
     * \param frame
     */
//    void sendFrame(const INetFrame &frame);

    /*!
     * \brief sendRawData
     *
     * Sends data to the device as an array of raw bytes.
     *
     * \param raw
     */
    void sendRawData(const QByteArray &raw);

    /*!
     * \brief getLibVersion
     *
     * Get the SDK version, which is a string in format as "A.B.C".
     * A is major version, B is minor version, and C is test version.
     *
     * \return An string contain the current sdk version.
     */
    QString getLibVersion() const;

    void startRxWorker();

    void stopRxWorker();

signals:
    /*!
     * \brief devConnStateChanged
     *
     * Signals that the connection state has been changed.
     *
     * \param isConnected
     */
    void devConnStateChanged(bool isConnected);

    /*!
     * \brief messageReceived
     *
     * Signals that a CAN message frame received.
     *
     * \param frame
     */
    void frameReceived();

    /*!
     * \brief rteSignalUpdated
     *
     * This Qt signal is emitted on following conditions:
     *
     * When a signal has been received
     *
     * If there is a update bit has been defined for the signal, this update bit
     * must to be set
     *
     * If there is no update bit has been defined for the signal, emit the Qt
     * signal directly.
     *
     * NOTICE that the update bit should be a signal which named as XXX_UB when
     * signal is a group.
     *
     * When received signal is a signal group, then all group signals in the signal
     * group must be extract and emit Qt signal with it's physical value.
     *
     *\param signalId
     *
     * signal ID as index of the global array. Notice that only signal(exclude
     * signal group) will be emitted.
     *
     * \param value physical value of the signal
     */
    void rteSignalUpdated(int signalId, double value);

    /*!
     * \brief rteSignalAliveTimeout
     *
     * This Qt signal is emmited when a signal or signal group alive timeout.
     *
     * \param signalId ID of a signal or signal group
     */
    void rteSignalAliveTimeout(int signalId);

    /*!
     * \brief rteSignalRecovered
     *
     * This Qt signal is emmited when a signal or signal group is received from
     * ALIVE-TIMEOUT state.
     *
     * \param signalId ID of a signal or signal group
     */
    void rteSignalRecovered(int signalId);

    void netFrameReceived(const NetFramePointer &netframePtr);

public slots:
    /*!
     * \brief rteSetEcuActive
     *
     * To indicate whether a ECU active signal is received
     *
     * \param isActived true to active ECU, false deactive
     */
    void rteSetEcuActive(bool isActived);

private:
    INetClientPrivate * const d_ptr;
    Q_DISABLE_COPY(INetClient)
};

XNL_END_NAMESPACE

#endif // INETCLIENT_H
