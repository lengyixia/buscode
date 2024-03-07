#include "service_31.h"
#include "ui_service_31.h"

Service_31::Service_31(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_31)
{
    ui->setupUi(this);
}

Service_31::~Service_31()
{
    delete ui;
}
