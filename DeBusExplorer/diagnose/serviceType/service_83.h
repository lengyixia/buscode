#ifndef SERVICE_83_H
#define SERVICE_83_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_83;
}

class Service_83 : public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_83(ModelItem* item,QWidget *parent = nullptr);
    ~Service_83();

private slots:


private:
    Ui::Service_83 *ui;
};

#endif // SERVICE_83_H
