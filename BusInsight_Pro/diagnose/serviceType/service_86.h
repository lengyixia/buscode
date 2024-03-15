#ifndef SERVICE_86_H
#define SERVICE_86_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_86;
}

class Service_86 :public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_86(ModelItem* item,QWidget *parent = nullptr);
    ~Service_86();

private slots:



private:
    Ui::Service_86 *ui;
};

#endif // SERVICE_86_H
