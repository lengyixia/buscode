#ifndef SERVICE_10_H
#define SERVICE_10_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_10;
}

class Service_10 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_10(ModelItem* item,QWidget *parent = nullptr);
    ~Service_10();

private:
    Ui::Service_10 *ui;
};

#endif // SERVICE_10_H
