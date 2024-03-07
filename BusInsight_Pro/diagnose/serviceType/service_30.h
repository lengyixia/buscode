#ifndef SERVICE_30_H
#define SERVICE_30_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_30;
}

class Service_30 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_30(ModelItem* item,QWidget *parent = nullptr);
    ~Service_30();

private:
    Ui::Service_30 *ui;
};

#endif // SERVICE_30_H
