#ifndef SERVICE_84_H
#define SERVICE_84_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_84;
}

class Service_84 : public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_84(ModelItem* item,QWidget *parent = nullptr);
    ~Service_84();

private slots:


private:
    Ui::Service_84 *ui;
};

#endif // SERVICE_84_H
