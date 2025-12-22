#ifndef SERVICE_34_H
#define SERVICE_34_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_34;
}

class Service_34 : public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_34(ModelItem* item,QWidget *parent = nullptr);
    ~Service_34();

private slots:



private:
    Ui::Service_34 *ui;
};

#endif // SERVICE_34_H
