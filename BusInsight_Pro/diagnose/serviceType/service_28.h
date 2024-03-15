#ifndef SERVICE_28_H
#define SERVICE_28_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_28;
}

class Service_28 :public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_28(ModelItem* item,QWidget *parent = nullptr);
    ~Service_28();

private slots:



    void on_cmbControlType0x28_currentIndexChanged(int index);

    void on_ckSuppressPosRes0x28_toggled(bool checked);

    void on_cbNormalComm0x28_toggled(bool checked);

    void on_cbNetworkManagement0x28_toggled(bool checked);

    void on_rbAllNetworks0x28_clicked();

    void on_rbThisNetwork0x28_clicked();

    void on_rbSpecificNetwork0x28_clicked();

    void on_cbSpecificNetwork0x28_currentIndexChanged(int index);

private:
    Ui::Service_28 *ui;
};

#endif // SERVICE_28_H
