#ifndef SERVICE_FD_H
#define SERVICE_FD_H

#include <QWidget>
#include <qprocess.h>
#include <QTableWidgetItem>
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
    static void startDiagnose(int protocol,const QByteArray &name,int option,DiagnoseScriptPara &scriptPara,const ModelItem *item);

private slots:
    void on_pbLoadFirmware0xFD_clicked();
    void on_tableWidget_itemChanged(QTableWidgetItem *clickeditem);

    void on_cmbDataFormatIdentifier0xFD_currentIndexChanged(int index);

private:
    Ui::Service_FD *ui;
    int parseFileToDownloadInfo(const QString &fileName,QList<DownloadContent>& ret);
    void updatePageInfoByLoadedFile();

    QString m_loadedFile;
};

#endif // SERVICE_FD_H
