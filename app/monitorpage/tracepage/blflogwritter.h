#ifndef BLFLOGWRITTER_H
#define BLFLOGWRITTER_H

#include <QObject>
#include <vector>
#include <memory>
#include "wizbus_message.h"
#include "binlog.h"

class BlfLogWritter : public QObject
{
    Q_OBJECT
public:
    BlfLogWritter(const QString &fileName,QObject *parent = nullptr);
    ~BlfLogWritter();

    bool startLog();

private:
    void stopLog();
    bool initCanHead();
    bool openFile();

private slots:
    void onCanMsgReadyRead(const std::vector<std::shared_ptr<wizbus::RxDataMessage>> &msgs);

private:
    QString m_fileName;

    bool m_bSuccess = true;
    HANDLE m_blfFile = INVALID_HANDLE_VALUE;
    VBLCANMessage2 m_canFrm;
    VBLCANFDMessage64 m_canFdFrm;
};

#endif // BLFLOGWRITTER_H
