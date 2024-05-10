#pragma once

#include <QObject>
#include <QThread>

class RecvThread : public QThread
{
    Q_OBJECT
public:
    explicit RecvThread(QObject *parent = nullptr);
protected:
    void run() override;
};
