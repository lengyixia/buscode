#ifndef CANOBJECT_H
#define CANOBJECT_H

#include <QObject>
#include <memory>
#include "appsingleton.h"
#include "wizbus_message.h"
class BusDataFrame;

/// @date: 2023.10.09 change by whm
/// @brief:该对象使用AppSingleton实现单例
/// 用于将接收线程收到的can消息传递给trace窗口
class CanObject : public QObject
{
    Q_OBJECT
public:
    CanObject(QObject *parent = nullptr);

signals:
    void readyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes);
    //void readyRead(const std::vector<std::shared_ptr<wizbus::RxDataMessage>> &msgs);
    //void busloadUpdate(const QString &vname,int value);

public slots:
    void onRecvNewMsg(const std::vector<std::shared_ptr<wizbus::RxDataMessage>> &msgs);

public:
    WB_HANDLE m_recvHandle = nullptr;
};

#endif // CANOBJECT_H
