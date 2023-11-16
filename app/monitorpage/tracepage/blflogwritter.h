#ifndef BLFLOGWRITTER_H
#define BLFLOGWRITTER_H

#include <QObject>
#include <vector>
#include <memory>
#include "busdataframe.h"
#include "binlog.h"

class BlfLogWritter : public QObject
{
    Q_OBJECT
public:
    BlfLogWritter(const QString &fileName,QObject *parent = nullptr);
    ~BlfLogWritter();

    bool startLog();
    void appendNewFrame(const std::shared_ptr<BusDataFrame> &frame);

private:
    void stopLog();
    bool initCanHead();
    bool openFile();

private:
    QString m_fileName;

    bool m_bSuccess = true;
    HANDLE m_blfFile = INVALID_HANDLE_VALUE;
    VBLCANMessage2 m_canFrm;
    VBLCANFDMessage64 m_canFdFrm;
};

#endif // BLFLOGWRITTER_H
