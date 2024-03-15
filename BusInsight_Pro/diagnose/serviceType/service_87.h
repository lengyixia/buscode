#ifndef SERVICE_87_H
#define SERVICE_87_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_87;
}

class Service_87 : public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_87(ModelItem* item,QWidget *parent = nullptr);
    ~Service_87();

private slots:



private:
    Ui::Service_87 *ui;
};

#endif // SERVICE_87_H
