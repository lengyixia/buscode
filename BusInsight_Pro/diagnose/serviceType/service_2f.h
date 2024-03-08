#ifndef SERVICE_2F_H
#define SERVICE_2F_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_2f;
}

class Service_2f : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_2f(ModelItem* item,QWidget *parent = nullptr);
    ~Service_2f();

private:
    Ui::Service_2f *ui;
};

#endif // SERVICE_2F_H
