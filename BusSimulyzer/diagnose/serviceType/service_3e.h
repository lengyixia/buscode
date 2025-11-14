#ifndef SERVICE_3E_H
#define SERVICE_3E_H

#include <QWidget>
#include "servicebase.h"
namespace Ui {
class Service_3e;
}

class Service_3e :public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_3e(ModelItem* item,QWidget *parent = nullptr);
    ~Service_3e();

private slots:


    void on_cmbSubFunction0x3E_currentIndexChanged(int index);

    void on_ckSuppressPosRes0x3E_toggled(bool checked);

private:
    Ui::Service_3e *ui;
};

#endif // SERVICE_3E_H
