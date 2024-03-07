#ifndef SERVICE_26_H
#define SERVICE_26_H

#include <QWidget>
#include "servicebase.h"
namespace Ui {
class Service_26;
}

class Service_26 : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_26(ModelItem* item,QWidget *parent = nullptr);
    ~Service_26();

private:
    Ui::Service_26 *ui;
};

#endif // SERVICE_26_H
