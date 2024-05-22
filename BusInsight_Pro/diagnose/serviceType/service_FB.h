#ifndef SERVICE_FB_H
#define SERVICE_FB_H

#include <QWidget>
#include "servicebase.h"
#include "notifier.h"
#include "stringdata.h"
#include<QStandardItemModel>

namespace Ui {
class Service_FB;
}

struct DIDData {
      quint16 id;
      QByteArray data;
};

class Service_FB :public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_FB(ModelItem* item,QWidget *parent = nullptr);
    ~Service_FB();

    QByteArray hexString2ByteArray(const QString &s)
    {
        QString tmpStr = s;
        return QByteArray::fromHex(s.toLatin1());
    }

    QString formatByteArray(const QByteArray *pba);
    QString formatHexNumber(uint64_t input);


private slots:
    void on_pbAddDataIdentifier0xFB_clicked();

    void on_pbDeleteIdentifier0xFB_clicked();

    void on_pbDeleteAllIdentifiers0xFB_clicked();

    void on_pbLoadDIDFromCsv0xFB_clicked();

    void itemDataChanged();

private:
    Ui::Service_FB *ui;


    void initReadDIDService();
    void updateReadDIDTableblViewIndex();

    QStandardItemModel *m_readDIDModel;

    void addItemsList(const QStringList&);
    void collectDataToStrData(QtCSV::StringData &data);
};

#endif // SERVICE_FB_H
