#include "service_14.h"
#include "ui_service_14.h"

Service_14::Service_14(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_14)
{
    ui->setupUi(this);
}

Service_14::~Service_14()
{
    delete ui;
}
