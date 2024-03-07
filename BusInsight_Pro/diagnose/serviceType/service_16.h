#ifndef SERVICE_16_H
#define SERVICE_16_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_16;
}

class Service_16 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_16(ModelItem* item,QWidget *parent = nullptr);
    ~Service_16();

private:
    Ui::Service_16 *ui;
};

#endif // SERVICE_16_H
