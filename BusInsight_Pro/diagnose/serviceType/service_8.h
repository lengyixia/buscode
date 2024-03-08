#ifndef SERVICE_8_H
#define SERVICE_8_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_8;
}

class Service_8 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_8(ModelItem* item,QWidget *parent = nullptr);
    ~Service_8();

private:
    Ui::Service_8 *ui;
};

#endif // SERVICE_8_H
