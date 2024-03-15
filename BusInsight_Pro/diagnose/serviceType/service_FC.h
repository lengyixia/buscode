#ifndef SERVICE_FC_H
#define SERVICE_FC_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_FC;
}

class Service_FC :public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_FC(ModelItem* item,QWidget *parent = nullptr);
    ~Service_FC();

private slots:



private:
    Ui::Service_FC *ui;
};

#endif // SERVICE_FC_H
