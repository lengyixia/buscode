#include "service_15.h"
#include "ui_service_15.h"

Service_15::Service_15(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_15)
{
    ui->setupUi(this);
}

Service_15::~Service_15()
{
    delete ui;
}
