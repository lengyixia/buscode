#ifndef PROT_ISO17987_H
#define PROT_ISO17987_H

#include <QObject>
#include "prot_tplayer.h"
#include <QSettings>


class DoLIN : public UDSTPLayerBase
{
    Q_OBJECT
public:
    explicit DoLIN(IProject *p, int bus, QObject *parent = nullptr);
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
//    ISO15765Settings m_settings;
    quint32 m_txId, m_rxId, m_txFCId, m_rxFCId;
//    QSet<quint8> m_ssBusProtocol;
};

#endif // PROT_ISO17987_H
