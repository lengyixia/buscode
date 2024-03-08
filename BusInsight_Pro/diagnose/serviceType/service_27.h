#ifndef SERVICE_27_H
#define SERVICE_27_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_27;
}

class Service_27 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_27(ModelItem* item,QWidget *parent = nullptr);
    ~Service_27();

private:
    Ui::Service_27 *ui;
};

#endif // SERVICE_27_H
