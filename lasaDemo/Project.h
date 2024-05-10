#pragma once

#include <QObject>
#include <QObject>
#include <memory>
#include "AppSingleton.h"
#include "wizbus_message.h"

class BusDataFrame;

class Project : public QObject
{
    Q_OBJECT
public:
    explicit Project(QObject *parent = nullptr);

signals:
    void readyRead(const std::vector<std::shared_ptr<BusDataFrame>> &dataframes);

public slots:
    void onRecvNewMsg(const std::vector<std::shared_ptr<wizbus::RxDataMessage>> &msgs);

public:
    WB_HANDLE m_handle;
};
