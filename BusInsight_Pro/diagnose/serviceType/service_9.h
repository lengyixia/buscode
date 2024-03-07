#ifndef SERVICE_9_H
#define SERVICE_9_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_9;
}

class Service_9 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_9(ModelItem* item,QWidget *parent = nullptr);
    ~Service_9();

private:
    Ui::Service_9 *ui;
};

#endif // SERVICE_9_H
