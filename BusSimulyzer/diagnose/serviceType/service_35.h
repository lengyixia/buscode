#ifndef SERVICE_35_H
#define SERVICE_35_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_35;
}

class Service_35 : public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_35(ModelItem* item,QWidget *parent = nullptr);
    ~Service_35();

private slots:


private:
    Ui::Service_35 *ui;
};

#endif // SERVICE_35_H
