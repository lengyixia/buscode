
#ifndef SERVICE_2A_H
#define SERVICE_2A_H

#include <QWidget>
#include "servicebase.h"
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


private:
    Ui::Service_2A *ui;
};

#endif // SERVICE_2A_H
