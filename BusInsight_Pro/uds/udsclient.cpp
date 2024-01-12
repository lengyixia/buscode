#include "udsclient.h"
#include "wizbus_basic.h"
#include "wizbus_docan.h"
#include <QTimer>
#include <QDebug>
#include <QEventLoop>
#include "wizbus_dolin.h"
#include "xbusframe.h"
//#include "diagnosticsettingdialog.h"

/// @date: 2023.08.30 change by name
/// @brief:
extern int m_udsResult;
UDSClient::UDSClient(UDSTPLayerBase *tpLayer, QObject *parent,QString name,UDSTPType m_tplayertype)
    : QObject(parent)
    , chnname(name),
      m_tpLayer(tpLayer),
    m_tplayertype(m_tplayertype)
{
    m_sendTimer = new QTimer(this);
    m_sendTimer->setSingleShot(true);
    QObject::connect(m_sendTimer, &QTimer::timeout, this, [this]() { processQueue(); });

    m_responseTimer = new QTimer(this);
    m_responseTimer->setSingleShot(true);
    QObject::connect(m_responseTimer, &QTimer::timeout, this, [this]() { processQueue(); });

    connect(m_tpLayer, &UDSTPLayerBase::indication, this, &UDSClient::handleResponse);
}

void UDSClient::updatetptype(UDSTPType m_tptype)
{
    m_tplayertype = m_tptype;
}

void UDSClient::passid(m_reqandresID &mreqres)
{
    reqid = mreqres.reqid;
    resid = mreqres.resid;
    mbrscheck = mreqres.brsCheck;
}
void UDSClient::handleResponse(const NetworkNotification_t &notify)
{
    const QByteArray &payload = notify.MessageData;
    qDebug() << tr("UDSClient::handleResponse I(0x%1) T(%2), R(%3) D(%4)").\
                    arg(notify.id, 4, 16, QChar('0')).\
                    arg(notify.NotificationType).\
                    arg(notify.N_Resut).\
                    arg(payload.toHex(' ').constData());

    if (m_state != State::Receive)
        return;

    if (notify.NotificationType == CONFIRM) {

    } else {
        UDSResponse response(payload);
        if (!response.isValid()) {
            qDebug() << "Response is not valid";
            return;
        }

//        if (response.serviceId() != m_current.request.serviceId() && response.serviceId() != 0x7F) {
//            return;
//        }

        if (response.isNegative()) {
            if (response.responseCode() == UDSResponse::eRequestCorrectlyReceived_ResponsePending) {
                m_responseTimer->start(UDS_P2_STAR_TIMER_INTERVAL);
        #ifndef F_NO_DEBUG
                qDebug() << QObject::tr("Negative pending got, change interval to %1").arg(m_responseTimer->interval());
        #endif
                emit negativePendingReceived(payload);
                return;
            }
        } else {
            // positive response

        }

        m_sendTimer->stop();
        m_responseTimer->stop();
        processQueueElement(response, m_current);

        m_state = Schedule; // reschedule, even if empty
        // TODO clear RX/TX buffer
        QTimer::singleShot(m_interFrameDelayMilliseconds, [this]() { processQueue(); });

    }

}

void UDSClient::processQueueElement(const UDSResponse &response,
                                     const QueueElement &element)
{
    element.reply->setRawResult(response);
    element.reply->setFinished(true);
}

void UDSClient::sendFrame(quint32 id, const QByteArray &data)
{
    m_tpLayer->send(id, data);
}

void UDSClient::scheduleNextRequest()
{
    m_state = Schedule;
    // TODO clear send/receive buffer
    // fix the error: "QObject::startTimer: Timers cannot be started from another thread"
    QTimer::singleShot(m_interFrameDelayMilliseconds, this, SLOT(processQueue()));
    //QTimer::singleShot(m_interFrameDelayMilliseconds, [this]() { processQueue(); });
}

void UDSClient::processQueue()
{
    auto writeAdu = [this]() {
#ifndef F_NO_DEBUG
        qDebug() << tr("isotp send: %1").arg(m_current.adu.toHex().constData());
#endif
        sendFrame(m_current.request.id(), m_current.adu);
//        m_sendTimer->start(m_interFrameDelayMilliseconds);
//        processQueue();
    };
    switch (m_state) {
    case Schedule:
        m_current = QueueElement();
        if (!m_queue.isEmpty()) {
            m_current = m_queue.dequeue();
            if (!m_current.reply.isNull()) {
                m_state = Send;
                processQueue();
                // QTimer::singleShot(0, [writeAdu]() { writeAdu(); });
            } else {
                // the element is wrong, just skip to process next one
                QTimer::singleShot(0, [this]() { processQueue(); });
            }
        } else {
            m_state = Idle;
        }
        break;
    case Send:
        // send timeout will always happen
        if (m_current.reply.isNull()) {
            scheduleNextRequest();
        } else {
            //emit q->pduCatched(m_current.request.pdu(), false);

            writeAdu();
            m_state = Receive;
            m_responseTimer->start(m_current.responseTimeout);
        }
        break;
    case Receive:
        // receive timeout will only happen after successful send
        if (m_current.reply.isNull()) {
            scheduleNextRequest();
        } else {
            if (m_current.reply) {
                m_current.reply->setError(UDSReply::TimeoutError, QObject::tr("Response timeout."));
            }
            scheduleNextRequest();
        }
        break;

    case Idle:
    default:
        Q_ASSERT_X(false, "processQueue", QByteArray("unexpected state: ").append(m_state));
        break;

    }
}

void UDSClient::setTpLayer(UDSTPLayerBase *tpLayer)
{
    disconnect(m_tpLayer, &UDSTPLayerBase::indication, this, &UDSClient::handleResponse);
    m_tpLayer = tpLayer;
    connect(m_tpLayer, &UDSTPLayerBase::indication, this, &UDSClient::handleResponse);
}

void UDSClient::curservicetype(int index)
{
    curtype = index;
}

UDSReply *UDSClient::sendRequest(quint32 id, const QByteArray &pdu, int timeout)
{
    int ll  = pdu.length();
    if (m_tplayertype == UDSTPType::UDSOverCan)
    {
        wb_uint16_t m_len =1000;        
        wb_uint8_t m = 0 ;
//        QString nmame = chnname;

        wbOpenChn((wb_int8_t*)chnname.toUtf8().constData(),m_len);
        wbEnableDoCanByChn((wb_int8_t*)chnname.toUtf8().constData(),true);
        bool o =true;
        quint32 id1 = reqid.toUInt(&o,16);
        wbSetDoCanIds((wb_int8_t*)chnname.toUtf8().constData(),(wb_uint32_t)reqid.toUInt(&o,16),(wb_uint32_t)resid.toUInt(&o,16));
        wbSendDoCanData((wb_int8_t*)chnname.toUtf8().constData(),(wb_uint8_t*)pdu.data(),(wb_uint16_t)ll,m);
    }
    else if (m_tplayertype == UDSTPType::UDSOverLIN)
    {
        if (curtype == 0)
        {
            wbSendDoLinData((wb_int8_t*)chnname.toUtf8().constData(),(wb_uint8_t*)pdu.data(),(wb_uint16_t)ll);
        }
        else if (curtype == 1)
        {
            unsigned char data = '\0';
            int len = 0;
            wbSendDoLinData((wb_int8_t*)chnname.toUtf8().constData(),(wb_uint8_t*)&data,(wb_uint16_t)len);
        }
        else
        {

        }

    }


    UDSRequest request(id, pdu);
    auto reply = new UDSReply();
    QueueElement element(reply, request, timeout);
    element.adu = request.adu();
    m_queue.enqueue(element);

    if (m_state == Idle) {
        scheduleNextRequest();
    }
    return reply;
}

void UDSClient::revData(QByteArray mdata)
{
    m_recData = mdata;
}

/*!
 * \brief UDSClient::sendRequestNoResponse
 *
 * We send request without response as a pure CAN frame
 *
 * \param id
 * \param pdu
 * \return
 */
bool UDSClient::sendRequestNoResponse(quint32 id, const QByteArray &pdu)
{
    QByteArray buffer, ba;
	quint8 dlen;

    ba = XBusFrame::buildHeader(id, m_tpLayer->bus());
    buffer.append(ba);

    dlen = (quint8)(pdu.size());
    buffer.append(dlen);
    buffer.append(pdu);

    m_tpLayer->sendRawData(buffer);
    return true;
}

void UDSClient::sendTestPresent(quint32 id)
{
    QByteArray pdu = QByteArrayLiteral("\x3e\x80");
    sendRequestNoResponse(id, pdu);
}

int UDSClient::request(quint32 id, const QByteArray &requestPdu, QByteArray &responsePdu,
                       bool isSuppressPositiveResponse, int timeout)
{
//    Q_UNUSED(isSuppressPositiveResponse);
    int ret = static_cast<int>(UDSReply::NoError);

//    bool isSPR = false;
//    if (requestPdu.size() >= 2) {
//        isSPR = requestPdu.at(1)&0x80?true:false;
//    }

    if (isSuppressPositiveResponse) {
        // no response need, return immediatly without waiting
        sendRequestNoResponse(id, requestPdu);
        return ret;
    }

    UDSReply *reply = sendRequest(id, requestPdu, timeout);

#ifndef F_NO_DEBUG
    qDebug() << tr("isotp sended request, waiting for response");
#endif
    QEventLoop loop;
    QObject::connect(reply, &UDSReply::finished, &loop, &QEventLoop::quit);
    loop.exec();
#ifndef F_NO_DEBUG
    qDebug() << tr("isotp reply error = %1, data = %2").\
                arg(reply->error()).\
                arg(reply->result().toHex(' ').constData());
#endif
    if (m_tplayertype == UDSTPType::UDSOverCan)
    {
        responsePdu = m_recData;
    }
    else
    {
        responsePdu = reply->result() ;
    }

//    ret = static_cast<int>(reply->error());
    ret = m_udsResult*(-1);//a
    delete reply;

    return ret;
}

UDSResponse::UDSResponse(const QByteArray &adu)
    : UDSAdu(adu)
{
    m_isValid = false;

    if (m_rawData.isEmpty())
        return;

    if (m_rawData.at(0) != UDS_NEGATIVE_RESPONSE_SID) { // positive response
        // e.g. 71(0x31+0x40) 01 02 03
        m_serviceId = m_rawData.at(0) - 0x40;
        if (m_rawData.size() > 1) {
            m_data = m_rawData.mid(1);
        }
    } else {
        if (adu.size() < 3) {
            qDebug() << "Negative repsponse but response code missing";
            return;
        }
        m_responseType = eTypeNegativeResponse;
        m_serviceId = m_rawData.at(1);
        m_responseCode = m_rawData.at(2);
    }

    m_isValid = true;
}

quint8 UDSResponse::serviceId() const
{
    return m_serviceId;
}

UDSRequest::UDSRequest(quint32 id, const QByteArray &adu)
    : UDSAdu(adu)
{
    m_isValid = false;

    if (m_rawData.isEmpty())
        return;

    m_id = id;
    m_serviceId = m_rawData.at(0);
    if (m_rawData.size() > 1) {
        m_data = m_rawData.mid(1);
    }

    m_isValid = true;
}

quint8 UDSRequest::serviceId() const
{
    return m_serviceId;
}
