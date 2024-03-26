#ifndef SERVICE_2C_H
#define SERVICE_2C_H

#include <QWidget>
#include "servicebase.h"
namespace Ui {
class Service_2C;
}

class Service_2C : public ServiceBase
{
    Q_OBJECT

public:
    enum DEFINITION_TYPE {
        defineByIdentifier = 1,
        defineByMemoryAddress,
        clearDynamicallyDefinedDataIdentifier
    };
    explicit Service_2C(ModelItem* item,QWidget *parent = nullptr);
    ~Service_2C();

private slots:



    void on_cmbDefineByIdentifier0x2C_currentIndexChanged(int index);

    void on_cmbDidNumberUpper0x2C_currentIndexChanged(int index);

    void on_cmbDidNumberLower0x2C_currentIndexChanged(int index);

private:
    Ui::Service_2C *ui;
};

#endif // SERVICE_2C_H
