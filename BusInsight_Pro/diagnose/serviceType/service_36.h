#ifndef SERVICE_36_H
#define SERVICE_36_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_36;
}

class Service_36 : public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_36(ModelItem* item,QWidget *parent = nullptr);
    ~Service_36();

private slots:


private:
    Ui::Service_36 *ui;
};

#endif // SERVICE_36_H
