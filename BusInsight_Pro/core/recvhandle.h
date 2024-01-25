#ifndef RECVHANDLE_H
#define RECVHANDLE_H

#include <QObject>
#include <memory>
#include "appsingleton.h"
#include "wizbus_message.h"
class BusDataFrame;

class RecvHandle : public QObject
{
    Q_OBJECT
public:
    explicit RecvHandle(QObject *parent = nullptr);

signals:
    void readyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes);

public slots:
    void onRecvNewMsg(const std::vector<std::shared_ptr<wizbus::RxDataMessage>> &msgs);

public:
    WB_HANDLE m_handle;
};

#endif // RECVHANDLE_H
