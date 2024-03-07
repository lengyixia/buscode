#include "service_21.h"
#include "ui_service_21.h"

Service_21::Service_21(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_21)
{
    ui->setupUi(this);
}

Service_21::~Service_21()
{
    delete ui;
}
