#include "service_18.h"
#include "ui_service_18.h"

Service_18::Service_18(ModelItem* item,QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_18)
{
    ui->setupUi(this);
}

Service_18::~Service_18()
{
    delete ui;
}
