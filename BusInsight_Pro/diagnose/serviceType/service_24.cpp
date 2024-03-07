#include "service_24.h"
#include "ui_service_24.h"

Service_24::Service_24(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_24)
{
    ui->setupUi(this);
}

Service_24::~Service_24()
{
    delete ui;
}
