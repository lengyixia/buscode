#ifndef SERVICE_SCRTYACCESS_H
#define SERVICE_SCRTYACCESS_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_ScrtyAccess;
}

class Service_ScrtyAccess :public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_ScrtyAccess(ModelItem* item,QWidget *parent = nullptr);
    ~Service_ScrtyAccess();

private slots:

    void on_cmbAccessType0x27_currentIndexChanged(int index);

    void on_ckSuppressPosRes0x27_toggled(bool checked);

    void on_leSeedAndKey0x27_editingFinished();

private:
    Ui::Service_ScrtyAccess *ui;
};

#endif // SERVICE_SCRTYACCESS_H
