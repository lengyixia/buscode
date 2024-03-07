#ifndef SERVICE_21_H
#define SERVICE_21_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_21;
}

class Service_21 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_21(ModelItem* item,QWidget *parent = nullptr);
    ~Service_21();

private:
    Ui::Service_21 *ui;
};

#endif // SERVICE_21_H
