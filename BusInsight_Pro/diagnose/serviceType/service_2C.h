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
    explicit Service_2C(ModelItem* item,QWidget *parent = nullptr);
    ~Service_2C();

private slots:



private:
    Ui::Service_2C *ui;
};

#endif // SERVICE_2C_H
