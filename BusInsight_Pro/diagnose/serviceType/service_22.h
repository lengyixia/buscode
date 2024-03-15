#ifndef SERVICE_22_H
#define SERVICE_22_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_22;
}

class Service_22 :public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_22(ModelItem* item,QWidget *parent = nullptr);
    ~Service_22();

private slots:


private:
    Ui::Service_22 *ui;
};

#endif // SERVICE_22_H
