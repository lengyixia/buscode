#ifndef SERVICE_FD_H
#define SERVICE_FD_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_FD;
}

class Service_FD :public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_FD(ModelItem* item,QWidget *parent = nullptr);
    ~Service_FD();

private slots:



private:
    Ui::Service_FD *ui;
};

#endif // SERVICE_FD_H
