#include "service_17.h"
#include "ui_service_17.h"

Service_17::Service_17(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_17)
{
    ui->setupUi(this);
}

Service_17::~Service_17()
{
    delete ui;
}
