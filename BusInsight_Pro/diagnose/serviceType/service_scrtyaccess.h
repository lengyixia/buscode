#ifndef SERVICE_SCRTYACCESS_H
#define SERVICE_SCRTYACCESS_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_ScrtyAccess;
}

class Service_ScrtyAccess : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_ScrtyAccess(ModelItem* item,QWidget *parent = nullptr);
    ~Service_ScrtyAccess();

private:
    Ui::Service_ScrtyAccess *ui;
};

#endif // SERVICE_SCRTYACCESS_H
