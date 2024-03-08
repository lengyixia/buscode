#ifndef SERVICE_DIAGSESSIONCTRL_H
#define SERVICE_DIAGSESSIONCTRL_H

#include <QWidget>
#include "servicebase.h"

namespace Ui {
class Service_DiagSessionCtrl;
}

class Service_DiagSessionCtrl : public QWidget,public ServiceBase
{
    Q_OBJECT

public:
    explicit Service_DiagSessionCtrl(ModelItem* item,QWidget *parent = nullptr);
    ~Service_DiagSessionCtrl();

private:
    Ui::Service_DiagSessionCtrl *ui;
};

#endif // SERVICE_DIAGSESSIONCTRL_H
