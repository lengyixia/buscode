#ifndef SERVICE_3D_H
#define SERVICE_3D_H

#include <QWidget>
#include "servicebase.h"
namespace Ui {
class Service_3D;
}

class Service_3D :public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_3D(ModelItem* item,QWidget *parent = nullptr);
    ~Service_3D();

private slots:


private:
    Ui::Service_3D *ui;
};

#endif // SERVICE_3D_H
