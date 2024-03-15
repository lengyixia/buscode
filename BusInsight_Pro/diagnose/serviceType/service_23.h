#ifndef SERVICE_23_H
#define SERVICE_23_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_23;
}

class Service_23 : public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_23(ModelItem* item,QWidget *parent = nullptr);
    ~Service_23();

private slots:


    void on_cmbMemoryAddrLength0x23_currentIndexChanged(int index);

    void on_memoryAddr_editingFinished();

    void on_cmbMemorySizeLength0x23_currentIndexChanged(int index);

    void on_leMemorySize0x23_editingFinished();

private:
    Ui::Service_23 *ui;
};

#endif // SERVICE_23_H
