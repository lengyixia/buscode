#ifndef SERVICE_15_H
#define SERVICE_15_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_15;
}

class Service_15 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_15(ModelItem* item,QWidget *parent = nullptr);
    ~Service_15();

private:
    Ui::Service_15 *ui;
};

#endif // SERVICE_15_H
