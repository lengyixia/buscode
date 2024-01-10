#ifndef UDSSESSION_H
#define UDSSESSION_H
/// @date: 2023.08.30 change by name
/// @brief:
/*!
 * UDSClient is a serial communication client. That is to say, it can process
 * one request in a time. Only a response has been received or request timeout,
 * the next request can be processed.
 *
 * The main function of this class is connection management and service
 * execution.
 *
 *
 *
 */

#include <QObject>
#include <QPointer>
#include <QQueue>

#include "prot_tplayer.h"

#define UDS_NEGATIVE_RESPONSE_SID       0x7F
#define UDS_P2_TIMER_INTERVAL           500
#define UDS_P2_STAR_TIMER_INTERVAL      3000

typedef struct {

    QString reqid;
    QString resid;
    char brsCheck;
} m_reqandresID;

class UDSAdu
{
public:
    UDSAdu() = default;
    UDSAdu(const QByteArray &adu):m_rawData(adu) {}

    quint32 id() const {return m_id;}
    QByteArray adu() const {return m_rawData;}
    QByteArray pdu() const {return m_data;}
    bool isValid() const {return m_isValid;}

protected:
    quint32 m_id; // tx id
    QByteArray m_data;
    QByteArray m_rawData;
    bool m_isValid = true;
};

class UDSRequest : public UDSAdu
{
public:
    UDSRequest() = default;
    //UDSRequest(quint32 id, quint32 sid, const QByteArray &pdu);
    UDSRequest(quint32 id, const QByteArray &adu);

    quint8 serviceId() const;

private:
    quint8 m_serviceId;
};

class UDSResponse : public UDSAdu
{
public:
    enum {
        eTypePositiveResponse,
        eTypeNegativeResponse
    };

    enum {
        ePositiveResponse                               = 0,
        eGeneralReject                                  = 0x10,
        eServiceNotSupported                            = 0x11,
        eSubFunctionNotSupported                        = 0x12,
        eIncorrectMessageLegthOrInvalidFormat           = 0x13,
        eResponseTooLong                                = 0x14,
        eBusyRepeatRequest                              = 0x21,
        eConditionsNotCorrect                           = 0x22,
        eRequestSequenceError                           = 0x24,
        eNoResponseFromSubnetComponent                  = 0x25,
        eFailurePreventsExecutionOfRequestedAction      = 0x26,
        eRequestOutOfRange                              = 0x31,
        eSecurityAccessDenied                           = 0x33,
        eInvalidKey                                     = 0x35,
        eExceedNumberOfAttempts                         = 0x36,
        eRequiredTimeDelayNotExpired                    = 0x37,
        eUploadDownloadNotAccepted                      = 0x70,
        eTransferDataSuspended                          = 0x71,
        eGeneralProgrammingFailure                      = 0x72,
        eWrongBlockSequenceCounter                      = 0x73,
        eRequestCorrectlyReceived_ResponsePending       = 0x78,
        eSubFunctionNotSupportedInActiveSession         = 0x7E,
        eServiceNotSupportedInActiveSession             = 0x7F,
        eRpmTooHigh                                     = 0x81,
        eRpmTooLow                                      = 0x82,
        eEngineIsRunning                                = 0x83,
        eEngineIsNotRunning                             = 0x84,
        eEngineRunTimeTooLow                            = 0x85,
        eTemperatureTooHigh                             = 0x86,
        eTemperatureTooLow                              = 0x87,
        eVehicleSpeedTooHigh                            = 0x88,
        eVehicleSpeedTooLow                             = 0x89,
        eThrottlePedalTooHigh                           = 0x8A,
        eThrottlePedalTooLow                            = 0x8B,
        eTransmissionRangeNotInNeutral                  = 0x8C,
        eTransmissionRangeNotInGear                     = 0x8D,
        eISOSAEReserved                                 = 0x8E,
        eBrakeSwitchNotClosed                           = 0x8F,
        eShifterLeverNotInPark                          = 0x90,
        eTorqueConverterClutchLocked                    = 0x91,
        eVoltageTooHigh                                 = 0x92,
        eVoltageTooLow                                  = 0x93,

        // Defined by ISO-15764. Offset of 0x38 is defined within UDS standard (ISO-14229)
        eGeneralSecurityViolation                       = 0x38 + 0,
        eSecuredModeRequested                           = 0x38 + 1,
        eInsufficientProtection                         = 0x38 + 2,
        eTerminationWithSignatureRequested              = 0x38 + 3,
        eAccessDenied                                   = 0x38 + 4,
        eVersionNotSupported                            = 0x38 + 5,
        eSecuredLinkNotSupported                        = 0x38 + 6,
        eCertificateNotAvailable                        = 0x38 + 7,
        eAuditTrailInformationNotAvailable              = 0x38 + 8
    };

    UDSResponse() = default;
    UDSResponse(const QByteArray &adu);
    bool isNegative() const {return (m_responseType == eTypeNegativeResponse);}
    bool isPositive() const {return (m_responseType != eTypeNegativeResponse);}
    quint8 responseCode() const {return m_responseCode;}

    quint8 serviceId() const;

private:
    bool m_responseType = eTypePositiveResponse;
    quint8 m_responseCode = ePositiveResponse;
    quint8 m_serviceId;
};

class UDSReply : public QObject
{
    Q_OBJECT

public:
    enum Error {
        NoError,
        ReadError,
        WriteError,
        ConnectionError,
        ConfigurationError,
        TimeoutError,
        ProtocolError,
        ReplyAbortedError,
        NegativePending,
        UnknownError
    };

    void setRawResult(const UDSResponse &response)
    {
        m_response = response;
    }
    void setFinished(bool isFinished)
    {
        m_finished = isFinished;
        if (isFinished)
            emit finished();
    }
    void setError(Error error, const QString &errorText)
    {
        m_error = error;
        m_errorText = errorText;
        emit errorOccurred(error);
        setFinished(true);
    }

    QByteArray result() const {return m_response.adu();}
    Error error() const {return m_error;}
    QString errorString() const {return m_errorText;}

signals:
    void finished();
    void errorOccurred(Error error);

private:
    UDSResponse m_response;
    bool m_finished = false;
    Error m_error = NoError;
    QString m_errorText;
};

struct QueueElement
{
    QueueElement() = default;
    QueueElement(UDSReply *r, const UDSRequest &req, int timeout = UDS_P2_TIMER_INTERVAL)
        : request(req), reply(r), adu(req.adu()), responseTimeout(timeout)
    {

    }
    bool operator==(const QueueElement &other) const {
        return reply == other.reply;
    }

    UDSRequest request;
    QPointer<UDSReply> reply;
    QByteArray adu;
    int responseTimeout;
};


class UDSServiceBase {

};

class UDSService10 : public UDSServiceBase
{
public:
    UDSRequest makeRequest();
    QString intepretResponse();
};

//template <typename T, typename D = T>
//class Singleton
//{
//    friend D;

//public:
//    static T& instance();

//private:
//    Singleton() = default;
//    ~Singleton() = default;
//    Singleton( const Singleton& ) = delete;
//    Singleton& operator=( const Singleton& ) = delete;
//};

//template <typename T, typename D>
//T& Singleton<T, D>::instance()
//{
//    static D inst;
//    return inst;
//}

//class UDSServiceManager : public Singleton<UDSServiceManager>
//{
//public:
//    UDSService10 &srv10() {return m_service10;}

//private:
//    UDSService10 m_service10;
//};

class UDSClient : public QObject
{
    Q_OBJECT
public:
    enum State {
        Idle,
        Schedule,
        Send,
        Receive,
    } m_state = Idle;

    explicit UDSClient(UDSTPLayerBase *tpLayer, QObject *parent = nullptr,QString name="",UDSTPType m_tplayertype = UDSOverCan);

    UDSReply *sendRequest(quint32 id, const QByteArray &pdu, int timeout = UDS_P2_TIMER_INTERVAL);
    bool sendRequestNoResponse(quint32 id, const QByteArray &pdu);
    void sendTestPresent(quint32 id);
    void scheduleNextRequest();
    void processQueueElement(const UDSResponse &response, const QueueElement &element);
    void sendFrame(quint32 id, const QByteArray &data);
    UDSTPLayerBase *tplayer() const {return m_tpLayer;}
	/// @date: 2023.08.30 change by ly
    /// @brief:
    void passid(m_reqandresID &mreqres);
    void updatetptype(UDSTPType m_tptype);
    QString reqid;
    QString resid;
    char mbrscheck;
    void revData(QByteArray mdata);
    QByteArray m_recData;
    UDSTPType m_tplayertype=UDSOverCan;
    /*!
     *
     * This is a blocking function which send request UDS pdu to the lower
     * layer. The function returns only response received or timeout.
     *
     * \brief request
     * \param id
     * \param requestPdu
     * \param responsePdu
     * \param timeout
     * \param isSuppressPositiveResponse
     * \return 0 means success, others fail
     */
    int request(quint32 id, const QByteArray &requestPdu, QByteArray &responsePdu,
                bool isSuppressPositiveResponse = false, int timeout = UDS_P2_STAR_TIMER_INTERVAL);

    void setTpLayer(UDSTPLayerBase *tpLayer);
    QString chnname;
    int curtype = 0;
signals:
    void replyFinished();
    void negativePendingReceived(const QByteArray &adu);

public slots:
    void handleResponse(const NetworkNotification_t &notify);
    void processQueue();
    void curservicetype(int index);

private:
    UDSTPLayerBase *m_tpLayer;
    QQueue<QueueElement> m_queue;
    QueueElement m_current;
    QByteArray m_responseBuffer;
    QTimer *m_sendTimer;
    QTimer *m_responseTimer;

    int m_responseTimeoutDuration = 1000;
    int m_interFrameDelayMilliseconds = 2; // A approximated value of 1.750 msec.
};

#endif // UDSSESSION_H
