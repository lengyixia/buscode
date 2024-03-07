#include "service_10.h"
#include "ui_service_10.h"

Service_10::Service_10(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_10)
{
    ui->setupUi(this);
}

Service_10::~Service_10()
{
    delete ui;
}
