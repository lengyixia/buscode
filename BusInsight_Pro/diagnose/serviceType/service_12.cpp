#include "service_12.h"
#include "ui_service_12.h"

Service_12::Service_12(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_12)
{
    ui->setupUi(this);
}

Service_12::~Service_12()
{
    delete ui;
}
