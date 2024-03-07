#include "service_delay.h"
#include "ui_service_delay.h"

Service_Delay::Service_Delay(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_Delay)
{
    ui->setupUi(this);
}

Service_Delay::~Service_Delay()
{
    delete ui;
}
