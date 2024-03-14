#ifndef SERVICE_85_H
#define SERVICE_85_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_85;
}

class Service_85 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_85(ModelItem* item,QWidget *parent = nullptr);
    ~Service_85();

private:
    Ui::Service_85 *ui;
};

#endif // SERVICE_85_H
