#ifndef SERVICE_DIAGSESSIONCTRL_H
#define SERVICE_DIAGSESSIONCTRL_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_DiagSessionCtrl;
}

class Service_DiagSessionCtrl : public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_DiagSessionCtrl(ModelItem* item,QWidget *parent = nullptr);
    ~Service_DiagSessionCtrl();

private slots:


    void on_cmbDiagSession0x10_currentIndexChanged(int index);

    void on_ckSuppressPosRes0x10_toggled(bool checked);

private:
    Ui::Service_DiagSessionCtrl *ui;
};

#endif // SERVICE_DIAGSESSIONCTRL_H
