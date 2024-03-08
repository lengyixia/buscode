#ifndef SERVICE_11_H
#define SERVICE_11_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_11;
}

class Service_11 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_11(ModelItem* item,QWidget *parent = nullptr);
    ~Service_11();

private:
    Ui::Service_11 *ui;
};

#endif // SERVICE_11_H
