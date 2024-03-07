#include "service_13.h"
#include "ui_service_13.h"

Service_13::Service_13(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_13)
{
    ui->setupUi(this);
}

Service_13::~Service_13()
{
    delete ui;
}
