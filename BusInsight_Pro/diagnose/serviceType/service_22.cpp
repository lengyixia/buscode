#include "service_22.h"
#include "ui_service_22.h"

Service_22::Service_22(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_22)
{
    ui->setupUi(this);
}

Service_22::~Service_22()
{
    delete ui;
}
