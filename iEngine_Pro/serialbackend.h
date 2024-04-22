#ifndef SERIALBACKEND_H
#define SERIALBACKEND_H

#include "canconnection.h"

#include <QObject>

class SerialBackendPrivate;

class SerialBackend : public CANConnection
{
    Q_OBJECT
    Q_DECLARE_PRIVATE(SerialBackend)
public:
    explicit SerialBackend(QString devName,QObject* parent);
    virtual ~SerialBackend();
    static QStringList getDeviceList();
public slots:
     int open()override;
     int close()override;
     int write(const QByteArray& arr )override;
     int readAll(QByteArray&)override;
     void startAutoRead()override;
     void stopAutoRead()override;

private:

    SerialBackendPrivate * const d_ptr;
    QByteArray lastLeft;
};

#endif // SERIALBACKEND_H
