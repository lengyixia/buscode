#ifndef HAL_H
#define HAL_H

#include "qxnetlib_global.h"
#include "concurrentqueue.h"

#include <QObject>
#include <QByteArray>
#include <QStringList>

XNL_BEGIN_NAMESPACE

class HAL : public QObject
{
	Q_OBJECT
public:
    const int MAX_RXQUEUE_SIZE = 20000;
    const int MAX_TXQUEUE_SIZE = 20000;

    HAL(QObject *parent = nullptr);
    virtual ~HAL();
    virtual bool isConnected() = 0;
    virtual bool isDisconnected() = 0;
    QString devName() const {return m_devName;}
    moodycamel::ConcurrentQueue<QByteArray>& getRxQueue();
    moodycamel::ConcurrentQueue<QByteArray>& getTxQueue();
    quint64 txCount() const;
    void setTxCount(int v = -1);
    quint64 rxCount() const;
    void setRxCount(int v = -1);
    quint64 rxErrCount() const;
    void setRxErrCount(int v = -1);
    quint64 txErrCount() const;
    void setTxErrCount(int v = -1);

public slots:
//    void sendFrame(const INetFrame &frame);
    void sendRawData(const QByteArray &raw);
    virtual void requestAvailableDevices() = 0;
    virtual void setServerAddress(const QString &ip, quint16 port) = 0;
    virtual bool connectDevice(const QString &devName) = 0;
    virtual bool disconnectDevice() = 0;

signals:
    void devConnected();
    void devDisconnected();
    void devListChanged(const QStringList devList);
    void pduCatched(const QByteArray &pdu, bool rx = true);
    void frameReceived();

protected:
    void handleFullData(const QByteArray &raw);
    bool putFrameInRxQueue(const QByteArray &block);
    virtual void close() {}
    virtual void halWrite(const QByteArray &) {}

    moodycamel::ConcurrentQueue<QByteArray> m_rxQueue;
    moodycamel::ConcurrentQueue<QByteArray> m_txQueue;
    int m_rxQueueSize = MAX_RXQUEUE_SIZE;
    int m_txQueueSize = MAX_RXQUEUE_SIZE;

    QString m_devName;
    quint64 m_txCount = 0;
    quint64 m_rxCount = 0;
    quint64 m_txErrCount = 0;
    quint64 m_rxErrCount = 0;

private:

};

XNL_END_NAMESPACE

#endif
