#ifndef SERVICE_FD_H
#define SERVICE_FD_H

#include <QWidget>
#include <qprocess.h>
#include "servicebase.h"
#include "srecfile.h"

namespace Ui {
class Service_FD;
}

class Service_FD :public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_FD(ModelItem* item,QWidget *parent = nullptr);
    ~Service_FD();

    QByteArray hexString2ByteArray(const QString &s);

private slots:
    void on_pbLoadFirmware0xFD_clicked();

private:
    Ui::Service_FD *ui;
    int parseFileToDownloadInfo(const QString &fileName,QList<DownloadContent>& ret);

    QString m_downloadfuncBlockFilePath;
    QByteArray m_memoryAddress;

    quint64 m_memorySize=0;
    quint8 dataFormatIdentifier=0;
    quint8 addressAndLengthIdentifier=0;
    // 默认
    quint8 m_memorySizeLen=2;
    quint8 m_addressLen=2;
};

#endif // SERVICE_FD_H
