
#ifndef SERVICE_2A_H
#define SERVICE_2A_H

#include <QWidget>
#include "servicebase.h"
#include <QStandardItemModel>
namespace Ui {
class Service_2A;
}

class Service_2A : public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_2A(ModelItem* item,QWidget *parent = nullptr);
    ~Service_2A();

private slots:


    void on_cmbTransmissionMode0x2A_currentIndexChanged(int index);

    void on_pbAddPeriodicIdentifier0x2A_clicked();

    void on_pbDelPeriodicIdentifier0x2A_clicked();
    void itemDataChanged();
    void updateTableIndex();
    void addItemsList(const QStringList&);
private:
    Ui::Service_2A *ui;
    QStandardItemModel* Service2aModel;
};

#endif // SERVICE_2A_H
