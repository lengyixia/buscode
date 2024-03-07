#include "service_7.h"
#include "ui_service_7.h"

Service_7::Service_7(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_7)
{
    ui->setupUi(this);
}

Service_7::~Service_7()
{
    delete ui;
}
