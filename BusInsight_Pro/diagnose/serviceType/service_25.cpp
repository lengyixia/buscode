#include "service_25.h"
#include "ui_service_25.h"

Service_25::Service_25(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_25)
{
    ui->setupUi(this);
}

Service_25::~Service_25()
{
    delete ui;
}
