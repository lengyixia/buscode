#ifndef SERVICE_3E_H
#define SERVICE_3E_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_3e;
}

class Service_3e : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_3e(ModelItem* item,QWidget *parent = nullptr);
    ~Service_3e();

private:
    Ui::Service_3e *ui;
};

#endif // SERVICE_3E_H
