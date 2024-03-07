#include "service_diagsessionctrl.h"
#include "ui_service_diagsessionctrl.h"

Service_DiagSessionCtrl::Service_DiagSessionCtrl(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_DiagSessionCtrl)
{
    ui->setupUi(this);
}

Service_DiagSessionCtrl::~Service_DiagSessionCtrl()
{
    delete ui;
}
