#ifndef SERVICE_ECURESET_H
#define SERVICE_ECURESET_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_ECUReset;
}

class Service_ECUReset : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_ECUReset(ModelItem* item,QWidget *parent = nullptr);
    ~Service_ECUReset();

private:
    Ui::Service_ECUReset *ui;
};

#endif // SERVICE_ECURESET_H
