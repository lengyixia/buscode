#include "service_20.h"
#include "ui_service_20.h"

Service_20::Service_20(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_20)
{
    ui->setupUi(this);
}

Service_20::~Service_20()
{
    delete ui;
}
