#ifndef SERVICE_19_H
#define SERVICE_19_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_19;
}

class Service_19 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_19(ModelItem* item,QWidget *parent = nullptr);
    ~Service_19();

private:
    Ui::Service_19 *ui;
};

#endif // SERVICE_19_H
