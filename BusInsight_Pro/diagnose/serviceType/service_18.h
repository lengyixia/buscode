#ifndef SERVICE_18_H
#define SERVICE_18_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_18;
}

class Service_18 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_18(ModelItem* item,QWidget *parent = nullptr);
    ~Service_18();

private:
    Ui::Service_18 *ui;
};

#endif // SERVICE_18_H
