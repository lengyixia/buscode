#ifndef Service_FC_H
#define Service_FC_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_31;
}

class Service_31 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_31(ModelItem* item,QWidget *parent = nullptr);
    ~Service_31();

private:
    Ui::Service_31 *ui;
};

#endif // Service_FC_H
