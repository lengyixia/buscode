#pragma once
#include"Debus_Types.h"
#include <QObject>
#define ARRAY_LEN 1024
class DataReceiver : public QObject
{
    Q_OBJECT
public:
    explicit DataReceiver(QObject *parent = nullptr);

public slots:
    void onCurPortChanged(const QString portName);
    void onStart(bool start);

private:
    QByteArray m_curPort;
    c_uint8_t m_receiveCache[ARRAY_LEN]{0};
    c_uint16_t m_dataLen{ARRAY_LEN};


signals:
    void sigReceivedData(const QString requestID);

};

