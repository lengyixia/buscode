#include "Service_FD.h"
#include "ui_Service_FD.h"

Service_FD::Service_FD(ModelItem* item,QWidget *parent)
    : QWidget(parent),ServiceBase(item)
    , ui(new Ui::Service_FD)
{
    ui->setupUi(this);

    //初始化
}

Service_FD::~Service_FD()
{
    delete ui;
}
