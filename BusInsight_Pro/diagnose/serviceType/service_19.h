#ifndef Service_2e_H
#define Service_2e_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_19;
}

class Service_19 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_19(ModelItem* item,QWidget *parent = nullptr);
    ~Service_19();

private:
    Ui::Service_19 *ui;
};

#endif // Service_2e_H
