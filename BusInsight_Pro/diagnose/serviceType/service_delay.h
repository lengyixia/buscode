#ifndef SERVICE_DELAY_H
#define SERVICE_DELAY_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_Delay;
}

class Service_Delay :public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_Delay(ModelItem* item,QWidget *parent = nullptr);
    ~Service_Delay();



private slots:
    void on_leDelay0xFE_editingFinished();

private:
    Ui::Service_Delay *ui;
};

#endif // SERVICE_DELAY_H
