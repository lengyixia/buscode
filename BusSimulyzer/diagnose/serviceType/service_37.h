#ifndef SERVICE_37_H
#define SERVICE_37_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_37;
}

class Service_37 : public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_37(ModelItem* item,QWidget *parent = nullptr);
    ~Service_37();

private slots:



private:
    Ui::Service_37 *ui;
};

#endif // SERVICE_37_H
