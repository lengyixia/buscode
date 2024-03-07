#ifndef SERVICE_12_H
#define SERVICE_12_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_12;
}

class Service_12 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_12(ModelItem* item,QWidget *parent = nullptr);
    ~Service_12();

private:
    Ui::Service_12 *ui;
};

#endif // SERVICE_12_H
