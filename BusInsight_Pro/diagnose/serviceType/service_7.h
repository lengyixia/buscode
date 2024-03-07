#ifndef SERVICE_7_H
#define SERVICE_7_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_7;
}

class Service_7 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_7(ModelItem* item,QWidget *parent = nullptr);
    ~Service_7();

private:
    Ui::Service_7 *ui;
};

#endif // SERVICE_7_H
