#include "service_27.h"
#include "ui_service_27.h"

Service_27::Service_27(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_27)
{
    ui->setupUi(this);
}

Service_27::~Service_27()
{
    delete ui;
}
