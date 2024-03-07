#ifndef SERVICE_14_H
#define SERVICE_14_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_14;
}

class Service_14 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_14(ModelItem* item,QWidget *parent = nullptr);
    ~Service_14();

private:
    Ui::Service_14 *ui;
};

#endif // SERVICE_14_H
