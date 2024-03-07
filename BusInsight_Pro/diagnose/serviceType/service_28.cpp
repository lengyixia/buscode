#include "service_28.h"
#include "ui_service_28.h"

Service_28::Service_28(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_28)
{
    ui->setupUi(this);
}

Service_28::~Service_28()
{
    delete ui;
}
