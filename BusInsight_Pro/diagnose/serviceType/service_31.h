#ifndef Service_FC_H
#define Service_FC_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_31;
}

class Service_31 :public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_31(ModelItem* item,QWidget *parent = nullptr);
    ~Service_31();

private slots:



    void on_cmbRoutineControlType0x31_currentIndexChanged(int index);

    void on_ckSuppressPosRes0x31_toggled(bool checked);

    void on_leRoutineIdentifier0x31_editingFinished();

private:
    Ui::Service_31 *ui;
};

#endif // Service_FC_H
