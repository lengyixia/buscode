#ifndef SERVICE_13_H
#define SERVICE_13_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_13;
}

class Service_13 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_13(ModelItem* item,QWidget *parent = nullptr);
    ~Service_13();

private:
    Ui::Service_13 *ui;
};

#endif // SERVICE_13_H
