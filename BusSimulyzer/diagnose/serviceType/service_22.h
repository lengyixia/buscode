#ifndef SERVICE_22_H
#define SERVICE_22_H

#include <QWidget>
#include "servicebase.h"
#include <QStandardItemModel>

#define NOTIFY_SUPPORT
#include "writer.h"
#include "stringdata.h"
#include "notifier.h"

namespace Ui {
class Service_22;
}

class Service_22 :public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_22(ModelItem* item,QWidget *parent = nullptr);
    ~Service_22();

private slots:


    void on_pb_AddDataIdentifier_RDByIdentifier_clicked();

    void on_pb_DeleteIdentifier_clicked();

    void on_pbReadDIDDeleteAll_clicked();

    void on_pbLoadDIDFromCsv_clicked();

    void on_pbExportToCsv0x22_clicked();


    void itemDataChanged();

private:
    Ui::Service_22 *ui;

    void updateReadDIDTableblViewIndex();

    QStandardItemModel *m_readDIDModel;

    void addItemsList(const QStringList&);
    void collectDataToStrData(QtCSV::StringData &data);
    void recvDiagnoseData(const QByteArray& data)override;
};

#endif // SERVICE_22_H
