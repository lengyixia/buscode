#include "service_19.h"
#include "ui_service_19.h"

Service_19::Service_19(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_19)
{
    ui->setupUi(this);
}

Service_19::~Service_19()
{
    delete ui;
}
