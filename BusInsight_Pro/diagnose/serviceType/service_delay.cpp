#include "service_delay.h"
#include "ui_service_delay.h"

Service_Delay::Service_Delay(ModelItem *item, QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_Delay)
{
    ui->setupUi(this);
    ui->setupUi(this);
    ui->leServiceName0xFE->setText(item->Name);
    int num=*(int*)item->userDefineData.data();
    ui->leDelay0xFE->setText(QString::number(num));
}

Service_Delay::~Service_Delay()
{
    delete ui;
}
