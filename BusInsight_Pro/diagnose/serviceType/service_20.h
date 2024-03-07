#ifndef SERVICE_20_H
#define SERVICE_20_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_20;
}

class Service_20 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_20(ModelItem* item,QWidget *parent = nullptr);
    ~Service_20();

private:
    Ui::Service_20 *ui;
};

#endif // SERVICE_20_H
