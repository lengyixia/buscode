#ifndef SERVICE_FB_H
#define SERVICE_FB_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_FB;
}

class Service_FB :public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_FB(ModelItem* item,QWidget *parent = nullptr);
    ~Service_FB();

private slots:



private:
    Ui::Service_FB *ui;
};

#endif // SERVICE_FB_H
