#ifndef PROT_TPLAYER_H
#define PROT_TPLAYER_H
/// @date: 2023.08.30 change by name
/// @brief:
#include <QObject>
#include <QMetaType>

#include "iproject.h"

class ISO15765Settings;

typedef enum {
    CONFIRM,
    FF_INDICATION,
    INDICATION,
} NetworkNotificationType_t;

typedef enum {
    N_OK,                   // sender and receiver
    N_TIMEOUT_A,            // sender and receiver
    N_TIMEOUT_Bs,           // sender only
    N_TIMEOUT_Cr,           // receiver only
    N_WRONG_SN,             // receiver only
    N_INVALID_FS,           // sneder only
    N_UNEXP_PDU,            // receiver only
    N_WFT_OVRN,             //
    N_BUFFER_OVFLW,         // sender only
    N_ERROR,                // sender and receiver
} N_Result_t;

typedef struct {
/*
    MType Mtype;
    quint8 N_SA;
    quint8 N_TA;
    N_TAtype N_TAtype;
    quint8 N_AE;
    bool valid;
*/
    quint32 id;
    NetworkNotificationType_t NotificationType;
    N_Result_t N_Resut;
    QByteArray MessageData;
} NetworkNotification_t;

class UDSTPLayerBase : public QObject
{
    Q_OBJECT
public:
    explicit UDSTPLayerBase(IProject *p, int bus, QObject *parent = nullptr);
    int bus() const {return m_bus;}
    virtual void sendRawData(const QByteArray &ba) = 0;

    /*!
     * \brief send
     *
     * This service is used to request the transfer of data. If necessary, the
     * network layer segments the data.
     *
     */
    virtual void initilaize() {}
    virtual void send(quint32 id, const QByteArray &data) = 0;
    void setBus(int bus);

protected:


signals:
    /*!
     * \brief indication
     *
     * This signal is used to provide notifications(received data and status)
     * to uplayers
     *
     */
    void indication(const NetworkNotification_t &notify);

protected:
    IProject *m_pro;
    int m_bus = -1;
};
#endif // PROT_TPLAYER_H
