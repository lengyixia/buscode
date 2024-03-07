#include "service_16.h"
#include "ui_service_16.h"

Service_16::Service_16(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_16)
{
    ui->setupUi(this);
}

Service_16::~Service_16()
{
    delete ui;
}
