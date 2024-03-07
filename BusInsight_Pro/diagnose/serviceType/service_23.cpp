#include "service_23.h"
#include "ui_service_23.h"

Service_23::Service_23(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_23)
{
    ui->setupUi(this);
}

Service_23::~Service_23()
{
    delete ui;
}
