#include "service_9.h"
#include "ui_service_9.h"

Service_9::Service_9(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_9)
{
    ui->setupUi(this);
}

Service_9::~Service_9()
{
    delete ui;
}
