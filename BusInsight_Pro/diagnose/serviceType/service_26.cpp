#include "service_26.h"
#include "ui_service_26.h"

Service_26::Service_26(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_26)
{
    ui->setupUi(this);
}

Service_26::~Service_26()
{
    delete ui;
}
