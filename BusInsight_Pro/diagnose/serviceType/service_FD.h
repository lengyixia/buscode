#ifndef SERVICE_FD_H
#define SERVICE_FD_H

#include <QWidget>
#include <qprocess.h>
#include "servicebase.h"
#include "srecfile.h"

namespace Ui {
class Service_FD;
}

struct DownloadContent {
    quint8 dataFormatIdentifier;
    quint8 addressIdentifier;
    QByteArray memAddress;
    QByteArray memSize;
    QByteArray data;
    QString fileName;
};

class Service_FD :public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_FD(ModelItem* item,QWidget *parent = nullptr);
    ~Service_FD();

    QByteArray hexString2ByteArray(const QString &s);


    void setFileName(const QString &fileName);
    int parseFileToDownloadInfo(const QString &fileName);
    void clearDownloadList();
    void setMemoryAddress(const QByteArray &memoryAddress);
    void setMemorySize(const QByteArray &memorySize);
    void setAddressAndLengthFormatIdentifier(const quint8 &addressAndLengthFormatIdentifier);
    void setDataFormatIdentifier(const quint8 &dataFormatIdentifier);
    void updateRawData();

    quint8 dataFormatIdentifier(){return m_dataFormatIdentifier;}
    quint8 addressAndLengthFormatIdentifier(){return m_addressAndLengthFormatIdentifier;}
    QByteArray memoryAddress(){return m_memoryAddress;}
    QByteArray memorySize(){return m_memorySize;}
private slots:
    void on_pbLoadFirmware0xFD_clicked();

    void on_cmbDataFormatIdentifier0xFD_currentIndexChanged(int index);

    void on_cmbAddressAndLengthFormatIdentifier0xFD_currentIndexChanged(int index);

    void on_leMemoryAddress0xFD_editingFinished();

    void on_leMemorySize0xFD_editingFinished();

private:
    Ui::Service_FD *ui;

    QString m_fileName;
    QString m_downloadfuncBlockFilePath;
    QVector<DownloadContent*> m_downloadInfo;
    QProcess *m_process = nullptr;
    SrecFile *m_pFullSrecordFile;
    quint64 m_totalSize = 0;

    QByteArray m_requestBytes;
    quint8 m_dataFormatIdentifier;
    quint8 m_addressAndLengthFormatIdentifier;
    QByteArray m_memoryAddress;
    QByteArray m_memorySize;
};

#endif // SERVICE_FD_H
