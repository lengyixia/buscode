#ifndef SERVICE_24_H
#define SERVICE_24_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_24;
}

class Service_24 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_24(ModelItem* item,QWidget *parent = nullptr);
    ~Service_24();

private:
    Ui::Service_24 *ui;
};

#endif // SERVICE_24_H
