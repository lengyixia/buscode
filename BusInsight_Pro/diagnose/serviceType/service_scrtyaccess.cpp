#include "service_scrtyaccess.h"
#include "ui_service_scrtyaccess.h"

Service_ScrtyAccess::Service_ScrtyAccess(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_ScrtyAccess)
{
    ui->setupUi(this);
}

Service_ScrtyAccess::~Service_ScrtyAccess()
{
    delete ui;
}
