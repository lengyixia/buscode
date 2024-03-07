#ifndef SERVICE_17_H
#define SERVICE_17_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_17;
}

class Service_17 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_17(ModelItem* item,QWidget *parent = nullptr);
    ~Service_17();

private:
    Ui::Service_17 *ui;
};

#endif // SERVICE_17_H
