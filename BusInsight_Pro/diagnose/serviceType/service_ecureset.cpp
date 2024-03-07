#include "service_ecureset.h"
#include "ui_service_ecureset.h"

Service_ECUReset::Service_ECUReset(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_ECUReset)
{
    ui->setupUi(this);
}

Service_ECUReset::~Service_ECUReset()
{
    delete ui;
}
