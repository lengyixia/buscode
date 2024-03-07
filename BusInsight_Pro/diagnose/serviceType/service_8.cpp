#include "service_8.h"
#include "ui_service_8.h"

Service_8::Service_8(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_8)
{
    ui->setupUi(this);
}

Service_8::~Service_8()
{
    delete ui;
}
