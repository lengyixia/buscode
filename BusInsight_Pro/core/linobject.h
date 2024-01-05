#ifndef LINOBJECT_H
#define LINOBJECT_H

#include <QObject>
#include <memory>
#include "appsingleton.h"
#include "wizbus_message.h"
class BusDataFrame;

class LinObject : public QObject
{
    Q_OBJECT
public:
    LinObject(QObject *parent = nullptr);

signals:
    void readyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes);

public slots:
    void onRecvNewMsg(const std::vector<std::shared_ptr<wizbus::RxDataMessage>> &msgs);

public:
    WB_HANDLE m_recvHandle = nullptr;
};

#endif // LINOBJECT_H
