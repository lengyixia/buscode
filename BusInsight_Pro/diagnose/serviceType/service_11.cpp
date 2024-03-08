#include "service_11.h"
#include "ui_service_11.h"

Service_11::Service_11(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_11)
{
    ui->setupUi(this);
}

Service_11::~Service_11()
{
    delete ui;
}
