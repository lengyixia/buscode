#ifndef SERVICE_25_H
#define SERVICE_25_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_25;
}

class Service_25 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_25(ModelItem* item,QWidget *parent = nullptr);
    ~Service_25();

private:
    Ui::Service_25 *ui;
};

#endif // SERVICE_25_H
