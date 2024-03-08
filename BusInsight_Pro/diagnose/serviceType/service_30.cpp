#include "service_30.h"
#include "ui_service_30.h"

Service_30::Service_30(ModelItem* item,QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_30)
{
    ui->setupUi(this);
}

Service_30::~Service_30()
{
    delete ui;
}
