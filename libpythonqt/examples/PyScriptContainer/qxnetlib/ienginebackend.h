#ifndef IENGINEBACKEND_H
#define IENGINEBACKEND_H

#include "hal.h"

#include <QTimer>

XNL_BEGIN_NAMESPACE

class IEngineBackendPrivate;

class IEngineBackend : public HAL
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(IEngineBackend)
public:
    explicit IEngineBackend(QObject *parent = nullptr);
    ~IEngineBackend();

    bool isConnected();
    bool isDisconnected();

public slots:
    void requestAvailableDevices();
    void setServerAddress(const QString &ip, quint16 port);
    bool connectDevice(const QString &devName);
    bool disconnectDevice();
    void halWrite(const QByteArray &data);

private:
    IEngineBackendPrivate * const d_ptr;
    Q_DISABLE_COPY(IEngineBackend)
};

XNL_END_NAMESPACE

#endif // IENGINEBACKEND_H
