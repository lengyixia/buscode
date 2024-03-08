#ifndef SERVICE_28_H
#define SERVICE_28_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_28;
}

class Service_28 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_28(ModelItem* item,QWidget *parent = nullptr);
    ~Service_28();

private:
    Ui::Service_28 *ui;
};

#endif // SERVICE_28_H
