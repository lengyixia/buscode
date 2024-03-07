#include "service_34.h"
#include "ui_service_34.h"

Service_34::Service_34(ModelItem* item,QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_34)
{
    ui->setupUi(this);
}

Service_34::~Service_34()
{
    delete ui;
}
